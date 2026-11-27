#include <stdio.h>
#include <libubus.h>
#include <libubox/blobmsg.h>
#include <stdint.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <net/if.h>
#include <string.h>
//clean
#include <inttypes.h>

#include "ubus_utils.h"
#include "log_utils.h"
#include "system_time.h"
#include "ram_memory.h"
#include "network_interface.h"

struct ubus_context *configure_ubus(){
    struct ubus_context *ctx = ubus_connect(NULL);
    if (!ctx){
        log_critical_m("Unable to configure ubus\n");
        return NULL;
    }
	return ctx;
}

// combine uptime and memory

static void callback_uptime(struct ubus_request *req, int type, struct blob_attr *msg){
	(void)type;
	
	if (!msg){
		log_error_m("Empty ubus context metrics passed");
		return;
	}
	struct blob_attr *tb[UPTIME_MAX] = {0};

	struct system_time *system_time = req->priv;

	blobmsg_parse(time_response_policy, UPTIME_MAX, tb, blob_data(msg), blob_len(msg));

	if(tb[UPTIME]){
		log_info_m("Received uptime");
		system_time->time = blobmsg_get_u32(tb[UPTIME]);
	} else {
		log_error_m("Unable to get uptimes\n");
	}
}

static void callback_memory(struct ubus_request *req, int type, struct blob_attr *msg){
	(void)type;
	
	if (!msg){
		log_error_m("Empty ubus context metrics passed");
		return;
	}
	
	struct memory_info *memory_info = req->priv;

	struct blob_attr *general_memory_tb[GENERAL_MEMORY_MAX] = {0};

	// check for error
	blobmsg_parse(general_memory_response_policy, GENERAL_MEMORY_MAX, general_memory_tb, blob_data(msg), blob_len(msg));

	if(general_memory_tb[GENERAL_MEMORY]){
		log_info_m("Received general memory");
	} else {
		return;
	}

	struct blob_attr *specific_memory_tb[MEMORY_MAX] = {0};

	// check
	blobmsg_parse(memory_response_policy, MEMORY_MAX, specific_memory_tb, blobmsg_data(general_memory_tb[GENERAL_MEMORY]), blobmsg_data_len(general_memory_tb[GENERAL_MEMORY]));

	if (specific_memory_tb[TOTAL_MEMORY] && specific_memory_tb[FREE_MEMORY]){
		log_info_m("Received total memory and free memory");
		uint64_t total = blobmsg_get_u64(specific_memory_tb[TOTAL_MEMORY]);
		uint64_t free_mem = blobmsg_get_u64(specific_memory_tb[FREE_MEMORY]);

		// printf("RAW TOTAL: %" PRIu64 "\n", total);
		// printf("RAW FREE: %" PRIu64 "\n", free_mem);

		memory_info->total_ram = total;
		memory_info->free_ram = free_mem;
	} else {
		log_error_m("Unable to get memory");
	}
}

static void callback_network_device(struct ubus_request *req, int type, struct blob_attr *msg){
	// TODO We will need to call two callbacks and traverse the list each time, fix it 
	if (!req || !msg){
		log_error_m("Invalid arguments passed to network device cb");
		return;
	}
	
	struct blob_attr *device;
	int rem;
	struct network_interface *head = NULL;
	struct network_interface *tail = NULL;

	struct network_interface **req_interface = req->priv;
	if (req_interface == NULL) {
		log_error_m("Null interface is passed to network callback");
		return;
	}

	// maybe blobmsg
	blob_for_each_attr(device, msg, rem){
		const char *name;
		uint64_t rx_bytes, tx_bytes;
		if (blobmsg_type(device) != BLOBMSG_TYPE_TABLE){
			continue;
		}
		name = blobmsg_name(device);
		
		if (name == NULL || strcasecmp(name, "lo") == 0 || name[0] == '\0') continue;

		struct blob_attr *interfaces_statistics[STATISTICS_MAX] = {0};
		blobmsg_parse(statistics_response_policy, STATISTICS_MAX, interfaces_statistics, blobmsg_data(device), blobmsg_data_len(device));
		
		if (!interfaces_statistics[STATISTICS]){
			continue;
		}
		struct blob_attr *interfaces_bytes[BYTES_MAX] = {0};
		
		// check it
		if (blobmsg_parse(bytes_response_policy, BYTES_MAX, interfaces_bytes, blobmsg_data(interfaces_statistics[STATISTICS]), blobmsg_data_len(interfaces_statistics[STATISTICS])) != 0){
			log_error_m("Failed to parse interface bytes from interfaces statistics");
			return;
		}
	
		if (!interfaces_bytes[RX_BYTES] || !interfaces_bytes[TX_BYTES]){
			continue;
		}

		rx_bytes = blobmsg_get_u64(interfaces_bytes[RX_BYTES]);
		tx_bytes = blobmsg_get_u64(interfaces_bytes[TX_BYTES]);

		// insufficient interface if it has no rx_bytes or tx_bytes
		if (rx_bytes == 0 || tx_bytes == 0){
			continue;
		}

		struct network_interface *new_interface;
		new_interface = calloc(1, sizeof(struct network_interface));
		if (new_interface == NULL){
			log_error_m("Failed to calloc for new interface");
			goto cleanup_network_cb;
		}

		snprintf(new_interface->name, sizeof(new_interface->name), "%s", name);
		new_interface->received_data_amount = rx_bytes;
		new_interface->transmitted_data_amount = tx_bytes;

		if (head == NULL){
			head = new_interface;
			tail = new_interface;
		} else {
			tail->next = new_interface;
			tail = tail->next;
		}
	}

	if (head == NULL){
		log_error_m("Failed to collect any interfaces");
		return; 
	}

	// struct network_interface *return_interface = req->priv;
	*req_interface = head;
	return;

cleanup_network_cb:
	free_network_interface(head);
}

static void callback_network_address(struct ubus_request *req, int type, struct blob_attr *msg){
	if (!req || !req->priv || !msg){
		log_error_m("Invalid arguments passed to network address cb");
		return;
	}
	// char *ip, *mask, *name;
	// int rem;

	struct network_interface **network_interface = req->priv;

	struct blob_attr *interface_tb[INTERFACE_MAX] = {0};
	blobmsg_parse(interface_response_policy, INTERFACE_MAX, interface_tb, blob_data(msg), blob_len(msg));

	if (interface_tb[INTERFACE]){
		log_debug_m("Received list of interfaces");
	} else {
		log_error_m("Failed to collect list of interfaces");
		return;
	}

	struct blob_attr *current = {0};

	for (struct network_interface *next_interface = *network_interface; next_interface != NULL; next_interface = next_interface->next){
		struct blob_attr *device[DEVICE_INFO_MAX] = {0};
		char *ip, *mask, *name, *ipv4;
		int rem;
		blobmsg_for_each_attr(current, interface_tb[INTERFACE], rem){
			// follow this standart
			if (blobmsg_parse(device_info_response_policy, DEVICE_INFO_MAX, device, blobmsg_data(current), blobmsg_data_len(current))){
				log_error_m("Failed to parse device info");
				continue;
			}

			if (!device[DEVICE_NAME] || !device[IPV4_ADDRESS]){
				log_debug_m("Empty device info values");
				continue;
			}

			name = blobmsg_get_string(device[DEVICE_NAME]);
			ipv4 = blobmsg_get_string(device[IPV4_ADDRESS]);


			if (strcasecmp(name, next_interface->name) != 0){
				// log_debug_m("Found matching interface name");
				continue;
			}

			log_debug_m("Found matching interface name");
			// ipv4 is an array
			struct blob_attr *current_address = {0};
			int address_rem;

			blobmsg_for_each_attr(current_address, device[IPV4_ADDRESS], address_rem){
				struct blob_attr *address[ADDRESS_MAX] = {0};
				
				if (blobmsg_parse(address_response_policy, ADDRESS_MAX, address, blobmsg_data(current_address), blobmsg_data_len(current_address))){
					log_error_m("Failed to parse address from device info");
					continue;
				}
				
				if (!address[ADDRESS] || !address[NETMASK]){
					log_error_m("Failed to parse data for addresses from device info");
					continue;
				}

				// next_interface->ip = blobmsg_get_string(address[ADDRESS]);
				snprintf(next_interface->ip, sizeof(next_interface->ip), "%s", blobmsg_get_string(address[ADDRESS]));
				// snprintf(next_interface->netmask, sizeof(next_interface->netmask), "%s", blobmsg_get_string(address[NETMASK]));
				next_interface->netmask = blobmsg_get_u32(address[NETMASK]);
				log_debug_m("Received ip and netmask for network interface");
				break;
			}

			if (next_interface->ip[0] == '\0'){
				// next_interface->netmask == '\0'
				log_error_m("No ip addresses or netmasks were found");
			}

			break;
			// might get through and give it nothing
		}

	}
}


static int ubus_get_one(struct ubus_context *ctx, char *process, char *method, ubus_data_handler_t callback, void *data){
	if (!ctx || !process || !method || !callback){
		log_error_m("Null values passed to ubus_get_one");
		return -1;
	}
	
	uint32_t id;
	int lookup = ubus_lookup_id(ctx, process, &id); 
	if (lookup != UBUS_STATUS_OK){
		// fprintf(stderr, "Couldn't find the object: %s\n", ubus_strerror(lookup));
		log_error_m("Couldn't find the system object\n");
		return 1;
	}
	
	int invoke = ubus_invoke(ctx, id, method, NULL, callback, data, 5000);
	if (invoke != UBUS_STATUS_OK){
		// fprintf(stderr, "Couldn't invoke the object: %s\n", ubus_strerror(invoke));
		log_error_m("Couldn't invoke info object");
		return 1;
	}
	return 0;
}

int ubus_get_uptime(struct ubus_context *ctx, struct system_time *system_time){
	if (ctx == NULL){
		log_error_m("Ubus context is not provided for uptime");
		return -1;
	}

	if (!system_time){
		log_error_m("System time provided is NULL");
		return -1;
	}

	if (ubus_get_one(ctx, "system", "info", callback_uptime, system_time) != 0){
		log_error_m("Failed to collect uptime");
		return 1;
	}
	
	return 0;
}

int ubus_get_memory(struct ubus_context *ctx, struct memory_info *memory_info){
	if (ctx == NULL){
		log_error_m("Ubus context is not provided for memory");
		return -1;
	}

	if (!memory_info){
		log_error_m("System time provided is NULL");
		return -1;
	}

	if (ubus_get_one(ctx, "system", "info", callback_memory, memory_info) != 0){
		log_error_m("Failed to collect memory");
		return 1;
	}
	
	return 0;
}

int ubus_get_network_interfaces(struct ubus_context *ctx, struct network_interface **network_interface){
	// get interfaces names and rx bytes, tx bytes with network.device status
	// collect ip addresses and netmasks with network.interface dump
	// match ip addresses l3 device and interface
	if (network_interface == NULL || ctx == NULL){
		return -1;
	}

	// struct network_interface *head;
	// struct network_interface *tail = *network_interface;
	// while (tail->next != NULL){
	// 	tail = tail->next;
	// }

	if (ubus_get_one(ctx, "network.device", "status", callback_network_device, network_interface) != 0){
		log_error_m("Failed to collect info of network interfaces");
		return 1;
	}

	// do something with return, might get through

	if (ubus_get_one(ctx, "network.interface", "dump", callback_network_address, network_interface) != 0){
		log_error_m("Failed to collect ip addresses and netmasks for interfaces");
		return 1;
	}


	// maybe check between calls
	if (*network_interface == NULL){
		return 1;
	} else {
		return 0;
	}
	// maybe free at the beginning 
	// free_network_interface(network_interface);
	// *network_interface = head;
}
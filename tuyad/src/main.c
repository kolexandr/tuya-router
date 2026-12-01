#include <stdio.h>
#include <libubus.h>
#include <stdlib.h>
#include <tuyalink_core.h>
#include <uci.h>

#include "signal_utils.h"
#include "log_utils.h"
#include "ubus_utils.h"
#include "uci_utils.h"
#include "metrics.h"
#include "payload.h"
#include "tuya_client.h"


int main(){
	tuya_mqtt_context_t *tuya_ctx; 
	struct ubus_context *ubus_ctx;
	struct uci_context *uci_ctx;
	struct credentials_tuya *credentials;
	struct metrics metrics = {0};
	char *payload;

	ubus_ctx = configure_ubus();
	if (ubus_ctx == NULL){
		log_critical_m("Failed to connect ubus");
		exit(EXIT_FAILURE);
	}


	// if something fails, we need to close ubus or uci
	uci_ctx = uci_alloc_context();
	if (uci_ctx == NULL){
		log_critical_m("Failed to allocate UCI context");
		exit(EXIT_FAILURE);
	}

	credentials = configure_credentials(uci_ctx);
	if (credentials == NULL){
		log_critical_m("Failed to configure credentials from /etc/config");
		exit(EXIT_FAILURE);
	}

	tuya_ctx = establish_connection(credentials);
	if (tuya_ctx == NULL){
		log_critical_m("Failed to establish connection with Tuya");
	}

	configure_log();

	//check if configured
	configure_signals();

	while(!is_interrupted()){
		if (collect_metrics(ubus_ctx, &metrics) !=0 ){
			log_error_m("Failed to collect metrics");
			// sleep(5);
			wait_tuya(tuya_ctx, 5);
			continue;
		}

		// struct network_interface *tmp_ptr = metrics.interfaces;
		// printf("%u\n", metrics.uptime.time);
		// printf("Total ram memory: %" PRIu64 "\n\nFree ram memory: %" PRIu64 "\n\n", metrics.ram_memory.total_ram, metrics.ram_memory.free_ram);
		// printf("CPU usage: %f\n", metrics.cpu_usage.cpu_percentage);
		// while (tmp_ptr != NULL){
		// 	printf("Interface name: %s\n", tmp_ptr->name);
		// 	printf("Interface rx_bytes: %"PRIu64 "\n", tmp_ptr->received_data_amount);
		// 	printf("Interface tx_bytes: %"PRIu64 "\n", tmp_ptr->transmitted_data_amount);
		// 	printf("Interface ip addr: %s\n Interface netmask: %"PRIu32 "\n\n" , tmp_ptr->ip, tmp_ptr->netmask);
		// 	tmp_ptr = tmp_ptr->next;
		// }

		payload = metrics_to_payload(&metrics);
		if (payload != NULL){
			puts(payload);
			free(payload);
		} else {
			log_error_m("Failed to generate payload");
		}

		send_data_tuya(tuya_ctx, payload, credentials);
		
		free_metrics(&metrics);
		wait_tuya(tuya_ctx, 5);
		// sleep(5);
	}

	log_info_m("Safe shutdown, releasing memory and services");

	disconnect_tuya(tuya_ctx);
	free(credentials);
	ubus_free(ubus_ctx);
	uci_free_context(uci_ctx);

	return 0;
}
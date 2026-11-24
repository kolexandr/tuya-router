#include <stdio.h>
#include <libubus.h>
#include <libubox/blobmsg.h>
#include <stdint.h>
#include <stdlib.h>
//clean
#include <inttypes.h>

#include "ubus_utils.h"
#include "log_utils.h"
#include "system_time.h"
#include "ram_memory.h"

enum {
	UPTIME,
	UPTIME_MAX
};

enum {
	GENERAL_MEMORY,
	GENERAL_MEMORY_MAX
};

enum {
	TOTAL_MEMORY,
	FREE_MEMORY,
	MEMORY_MAX
};

static const struct blobmsg_policy time_response_policy[] = {
	[UPTIME] = {.name = "uptime", .type = BLOBMSG_TYPE_INT32},
};

static const struct blobmsg_policy general_memory_response_policy[] = {
	[GENERAL_MEMORY] = {.name = "memory", .type = BLOBMSG_TYPE_TABLE},
};

static const struct blobmsg_policy memory_response_policy[] = {
	[TOTAL_MEMORY] = {.name = "total", .type = BLOBMSG_TYPE_INT64},
	[FREE_MEMORY] = {.name = "free", .type = BLOBMSG_TYPE_INT64},
};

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
		int64_t total = blobmsg_get_u64(specific_memory_tb[TOTAL_MEMORY]);
		uint64_t free_mem = blobmsg_get_u64(specific_memory_tb[FREE_MEMORY]);

		printf("RAW TOTAL: %" PRIu64 "\n", total);
		printf("RAW FREE: %" PRIu64 "\n", free_mem);

		memory_info->total_ram = total;
		memory_info->free_ram = free_mem;
	} else {
		log_error_m("Unable to get memory");
	}
}

static void callback_network_interface(){
	
}


static int ubus_get_one(struct ubus_context *ctx, char *process, char *method, ubus_data_handler_t callback,void *data){
	if (!ctx || !process || !method || !callback || !data){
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
	
	int invoke = ubus_invoke(ctx, id, method, NULL, callback, data, 3000);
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
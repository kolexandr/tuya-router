#include <libubus.h>
#include <libubox/blobmsg.h>

#include "system_time.h"
#include "ram_memory.h"
#include "network_interface.h"

#ifndef UBUS_UTILS_H
#define UBUS_UTILS_H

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

enum {
    STATISTICS,
    STATISTICS_MAX
};

enum {
    RX_BYTES,
    TX_BYTES,
    BYTES_MAX
};

enum {
	IPV4_ADDRESS,
	DEVICE_NAME,
	DEVICE_INFO_MAX,
};

enum {
	ADDRESS,
	NETMASK,
	ADDRESS_MAX
};

enum {
	INTERFACE,
	INTERFACE_MAX
};

static const struct blobmsg_policy interface_response_policy[] = {
	[INTERFACE] = {.name = "interface", .type = BLOBMSG_TYPE_ARRAY},
};

static const struct blobmsg_policy device_info_response_policy[] = {
	[DEVICE_NAME] = {.name = "l3_device", .type = BLOBMSG_TYPE_STRING},
	[IPV4_ADDRESS] = {.name = "ipv4-address", .type = BLOBMSG_TYPE_ARRAY},
};

static const struct blobmsg_policy address_response_policy[] = {
	[ADDRESS] = {.name = "address", .type = BLOBMSG_TYPE_STRING},
	[NETMASK] = {.name = "mask", .type = BLOBMSG_TYPE_INT32},
};

static const struct blobmsg_policy statistics_response_policy[] = {
    [STATISTICS] = {.name = "statistics", .type = BLOBMSG_TYPE_TABLE},
};

static const struct blobmsg_policy bytes_response_policy[] = {
    [RX_BYTES] = {.name = "rx_bytes", .type = BLOBMSG_TYPE_INT64}, 
    [TX_BYTES] = {.name = "tx_bytes", .type = BLOBMSG_TYPE_INT64}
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

struct ubus_context *configure_ubus();

int ubus_get_uptime(struct ubus_context *ctx, struct system_time *system_time);

int ubus_get_memory(struct ubus_context *ctx, struct memory_info *memory_info);

int ubus_get_network_interfaces(struct ubus_context *ctx, struct network_interface **network_interface);

#endif
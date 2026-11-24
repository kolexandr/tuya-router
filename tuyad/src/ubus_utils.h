#include <libubus.h>

#include "system_time.h"
#include "ram_memory.h"
#include "network_interface.h"

#ifndef UBUS_UTILS_H
#define UBUS_UTILS_H

struct ubus_context *configure_ubus();

int ubus_get_uptime(struct ubus_context *ctx, struct system_time *system_time);

int ubus_get_memory(struct ubus_context *ctx, struct memory_info *memory_info);

int ubus_get_network_interfaces(struct ubus_context *ctx, struct network_interface *network_interface);

#endif
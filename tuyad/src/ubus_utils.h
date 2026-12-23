#include <libubus.h>
#include <libubox/blobmsg.h>

#ifndef UBUS_UTILS_H
#define UBUS_UTILS_H

enum {
	ESP_ACTION_RC,
	ESP_ACTION_MESSAGE,
	__ESP_ACTION_MAX
};

static const struct blobmsg_policy esp_policy[__ESP_ACTION_MAX] = {
	[ESP_ACTION_RC] = {.name = "rc", .type = BLOBMSG_TYPE_INT32},
	[ESP_ACTION_MESSAGE] = {.name = "msg", .type = BLOBMSG_TYPE_STRING}
};

struct esp_response{
	uint32_t rc;
	char *msg;
};

struct ubus_context *configure_ubus();

int esp_led_action(struct ubus_context *ctx, const char *port, uint32_t pin, const char *action, struct esp_response *response);

#endif
#ifndef ESP_UBUS_UTILS_H
#define ESP_UBUS_UTILS_H

#include <libubus.h>
#include <libubox/blobmsg.h>
#include "payload.h"

#include "payload.h"

enum response_type {
	RESPONSE_TYPE_NO_DATA,
	RESPONSE_TYPE_SENSOR_DATA
};

struct sensor_data {
	uint32_t humidity;
	double temperature;
};

struct esp_response{
	uint32_t rc;
	char *msg;
	enum response_type type;
	union {
		struct sensor_data sensor;
	} data;
};

enum {
	ESP_ACTION_RC,
	ESP_ACTION_MESSAGE,
	__ESP_ACTION_MAX
};

enum {
	ESP_SENSOR_ACTION_RC,
	ESP_SENSOR_ACTION_MESSAGE,
	ESP_SENSOR_ACTION_DATA,
	__ESP_SENSOR_ACTION_MAX
};

enum {
	SENSOR_DATA_HUMIDITY,
	SENSOR_DATA_TEMPERATURE,
	__SENSOR_DATA_MAX
};

static const struct blobmsg_policy esp_policy[__ESP_ACTION_MAX] = {
	[ESP_ACTION_RC] = {.name = "rc", .type = BLOBMSG_TYPE_INT32},
	[ESP_ACTION_MESSAGE] = {.name = "msg", .type = BLOBMSG_TYPE_STRING}
};

static const struct blobmsg_policy esp_sensor_policy[__ESP_SENSOR_ACTION_MAX] = {
	[ESP_SENSOR_ACTION_RC] = {.name = "rc", .type = BLOBMSG_TYPE_INT32},
	[ESP_SENSOR_ACTION_MESSAGE] = {.name = "msg", .type = BLOBMSG_TYPE_STRING},
	[ESP_SENSOR_ACTION_DATA] = {.name = "data", .type = BLOBMSG_TYPE_TABLE}
};

static const struct blobmsg_policy sensor_data_policy[__SENSOR_DATA_MAX] = {
	[SENSOR_DATA_HUMIDITY] = {.name = "humidity", .type = BLOBMSG_TYPE_INT32},
	[SENSOR_DATA_TEMPERATURE] = {.name = "temperature", .type = BLOBMSG_TYPE_DOUBLE}
};

struct ubus_context *configure_ubus();

int esp_led_action(struct ubus_context *ctx, struct led_info *led_info, const char *action, struct esp_response *response);

int esp_sensor_action(struct ubus_context *ctx, struct sensor_info *sensor_info, const char *action, struct esp_response *response);

#endif
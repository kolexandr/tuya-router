#ifndef TUYA_ACTIONS_H
#define TUYA_ACTIONS_H

#include <libubus.h>
#include "tuyalink_core.h"

int action_esp_led(struct tuya_mqtt_context *ctx, struct ubus_context *ubus_ctx, struct credentials_tuya *credentials, const char *data, const char *action);

int action_esp_sensor(struct tuya_mqtt_context *ctx, struct ubus_context *ubus_ctx, struct credentials_tuya *credentials, const char *data, const char *action);

#endif
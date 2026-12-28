#ifndef TUYA_CLIENT_H
#define TUYA_CLIENT_H

#include "tuyalink_core.h"
#include <libubus.h>
#include <inttypes.h>
#include "uci_utils.h"

void wait_tuya(tuya_mqtt_context_t *client, unsigned int seconds);

int handle_send_tuya(struct tuya_mqtt_context *ctx, const char *response, struct credentials_tuya *credentials);

tuya_mqtt_context_t *establish_connection(struct credentials_tuya *credentials, struct ubus_context *ubus_context);

void disconnect_tuya(tuya_mqtt_context_t *client);

#endif

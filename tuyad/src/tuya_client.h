#ifndef TUYA_CLIENT_H
#define TUYA_CLIENT_H

#include "tuyalink_core.h"

void wait_tuya(tuya_mqtt_context_t *client, unsigned int seconds);

// tuya_mqtt_context_t *establish_connection(struct credentials_tuya *credentials, struct ubus_context *ctx);

tuya_mqtt_context_t *establish_connection(struct ubus_context *ctx);


void disconnect_tuya(tuya_mqtt_context_t *client);

#endif

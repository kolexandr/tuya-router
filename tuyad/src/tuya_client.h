#ifndef TUYA_CLIENT_H
#define TUYA_CLIENT_H

#include "tuyalink_core.h"

// int logging_tuya(struct arguments *config);

void wait_tuya(tuya_mqtt_context_t *client, unsigned int seconds);

// int send_data_tuya(tuya_mqtt_context_t *client, char *payload, struct arguments *arguments);

// tuya_mqtt_context_t *establish_connection();

void disconnect_tuya(tuya_mqtt_context_t *client);

#endif
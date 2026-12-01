#ifndef TUYA_CLIENT_H
#define TUYA_CLIENT_H

#include "tuyalink_core.h"
#include "uci_utils.h"

// int logging_tuya(struct arguments *credentials_tuya);

void wait_tuya(tuya_mqtt_context_t *client, unsigned int seconds);

int send_data_tuya(tuya_mqtt_context_t *client, char *payload, struct credentials_tuya *credentials);

tuya_mqtt_context_t *establish_connection(struct credentials_tuya *credentials);

void disconnect_tuya(tuya_mqtt_context_t *client);

#endif
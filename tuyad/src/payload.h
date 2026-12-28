#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdio.h>

#include "esp_ubus_utils.h"

struct led_info{
    char *port;
    uint32_t pin;
};

struct sensor_info{
    char *port;
    uint32_t pin;
    char *model;
    char *sensor;
};

// dev
struct esp_response;

int convert_tuya_led(const char *data, struct led_info *led_info);

int convert_tuya_sensor(const char *data, struct sensor_info *sensor_info);

int find_action_tuya(char *data, char **action_code);

int write_to_file(FILE *file, char *text);

char *esp_response_to_json(struct esp_response *response);

char *esp_response_sensor_to_json(struct esp_response *response);

#endif
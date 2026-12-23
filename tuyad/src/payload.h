#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdio.h>

struct led_info{
    char port[20];
    uint32_t pin;
};

struct sensor_info{
    char port[20];
    uint32_t pin;
    char model[10];
    char sensor[10];
};

int convert_tuya_led(const char *data, char **port, uint32_t *pin);

int find_action_tuya(char *data, char **action_code);

int write_to_file(FILE *file, char *text);




#endif
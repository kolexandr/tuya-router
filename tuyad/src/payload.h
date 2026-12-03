#ifndef PAYLOAD_H
#define PAYLOAD_H

#include "metrics.h"
#include <stdio.h>

int find_action_tuya(char *data, char **action_code, char **text);

int write_to_file(FILE *file, char *text);

char *convert_tuya_json_to_text(char *data);;

const char *metrics_to_payload(struct metrics *metrics);

void free_payload(const char *payload);


#endif
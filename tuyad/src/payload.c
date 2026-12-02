#include <stdio.h>
#include <json-c/json.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "metrics.h"
#include "log_utils.h"

// static char *get_string_from_json(json_object *text){
//     char *text_string, *response;
//     if (json_object_get_type(text) == json_type_null){
//         log_error_m("Failed to get json type");
//         return NULL;
//     } 
//     text_string = json_object_get_string(text);
//     if (text_string != NULL){
//         size_t size = strlen(text_string) + 1; 
//         if ((response = malloc(size)) != NULL){
//             memcpy(response, text_string, size);
//             return response;
//         }
//     }
//     return NULL;
// }

char *find_action_tuya(char *data){
    json_object *json = json_object_new_string(data);
    // json_new

    if (json == NULL){
        log_error_m("The object is not json | Action tuya");
        return NULL;
    }
    
    json_object *action = json_object_object_get(json, "actionCode");

    if (action == NULL){
        log_error_m("Failed to get actionCode from tuya's message");
        goto error_tuya_action;
    }

    char *action_string;
    
    action_string = json_object_get_string(action);

    if (action_string == NULL){
        log_error_m("Failed to parse string from json");
        goto error_tuya_action;
    }
    // before returning, cat to another string and free object, because it will free char * as well

    // char *response = strdup(action_string);
    char *response;
    snprintf(response, 100, "%s", action_string);
    // json_object_Delete(json);
    json_object_put(json);
    return response;

error_tuya_action:
    json_object_put(json);
    return NULL;
}

void free_action_tuya(char *data){
    if (data != NULL){
        free(data);
    }
}

int write_to_file(FILE *file, char *text){
    if (file == NULL || text == NULL){
        log_error_m("Invalid arguments for writing to file");
        return -1;
    }

    if (fprintf(file, "%s\n", text) < 0){
        return 1;
    }
    return 0;
}

char *convert_tuya_json_to_text(char *data){
    json_object *json = json_object_new_string(data);
    
    if (json == json_type_null){
        log_error_m("The object is not json | Convert json to text");
        return NULL;
    }

    json_object *params = json_object_object_get(json, "inputParams");
    json_object *text = json_object_object_get(params, "text");

    if (params == NULL || text == NULL){
        log_error_m("Failed to find params or text in tuya's message");
        goto error_convert_tuya;
    }

    char *text_string;
    text_string = json_object_get_string(text);

    if (text_string == NULL){
        log_error_m("Failed to parse string from json");
        goto error_convert_tuya;
    }

    char *response = strdup(text_string);
    json_object_put(json);

    return response;

error_convert_tuya:
    json_object_put(json);
    return NULL;
}

void free_tuya_response_json(char *response){
    if (response != NULL){
        log_debug_m("Tuya response json was freed");
        free(response);
    }
}

char *metrics_to_payload(struct metrics *metrics){
    if (metrics == NULL){
        log_error_m("Invalid input received for parameter 'metrics'\n");
        return NULL;
    }
    json_object *root = json_object_new_object();
    if (root == NULL){
        log_error_m("Failed to create root JSON'\n");
        return NULL;
    }

    json_object *uptime = json_object_new_double((double)metrics->uptime.time);

    json_object *total_ram = json_object_new_double((double)metrics->ram_memory.total_ram);

    json_object *free_ram = json_object_new_double((double)metrics->ram_memory.free_ram);

    json_object_object_add(root, "uptime", uptime);
    json_object_object_add(root, "total_ram", total_ram);
    json_object_object_add(root, "free_ram", free_ram);

    
    json_object *network_interfaces = json_object_new_array();

    if (network_interfaces == NULL){
        log_error_m("Failed to create 'network_interfaces' in json\n");
        goto error;
    }

    for (struct network_interface *current = metrics->interfaces; current != NULL; current = current->next){
        json_object *interface = json_object_new_object();
        if (interface == NULL){
            log_error_m("Failed to create 'interface' in JSON\n");
            goto error;
        }

        // ip might be null and any other too
        json_object *name = json_object_new_string(current->name);
        json_object *ip = json_object_new_string(current->ip);
        json_object *netmask = json_object_new_int(current->netmask);
        
        json_object *rx_bytes = json_object_new_uint64(current->received_data_amount);
        json_object *tx_bytes = json_object_new_uint64(current->transmitted_data_amount);

        if (json_object_object_add(interface, "name", name) != 0 ||
            json_object_object_add(interface, "ip", ip) != 0 ||
            json_object_object_add(interface, "netmask", netmask) != 0 || 
            json_object_object_add(interface, "rx_bytes", rx_bytes) != 0 || 
            json_object_object_add(interface, "tx_bytes", tx_bytes) != 0){
                
            log_error_m("Failed to add json object to interface");
            goto error;
        }

        // char *string_json = json_object_PrintUnformatted(interface);
        // if (string_json == NULL){
        //     goto error;
        // }

        json_object_array_add(network_interfaces, interface);
    }
    if (json_object_object_add(root, "network_interfaces", network_interfaces) != 0 ){
        log_error_m("Failed to add network interfaces to root json");
    }

    char *payload = json_object_to_json_string(root);
    char *response = strdup(payload);
    json_object_put(root);
    // puts(response);
    return response;

error:
    json_object_put(root);
    return NULL;
}

void free_payload(char *payload){
    if (payload == NULL){
        return;
    }
    free(payload);
    log_debug_m("Payload was freed");
}


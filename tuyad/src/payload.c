#include <stdio.h>
#include <json-c/json.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "metrics.h"
#include "log_utils.h"


int find_action_tuya(char *data, char **action_code, char **text){
    if (data == NULL){
        log_error_m("NULL data was passed to find action tuya");
        return 1;
    }
    
    json_object *json = json_tokener_parse(data);
    json_object *action_json = NULL;
    json_object *params_json = NULL;
    json_object *text_json = NULL;

    if (!json){
        log_error_m("The object is not json | Action tuya");
        return 1;
    }
    
    if (!json_object_is_type(json, json_type_object)){
        log_error_m("Invalid Tuya message type");
        goto error_tuya_action;
    }

    if (!json_object_object_get_ex(json, "actionCode", &action_json) || !json_object_is_type(action_json, json_type_string)){
        log_error_m("Wrong type message or no actionCode in Action tuya");
        goto error_tuya_action;
    }

    if (!json_object_object_get_ex(json, "inputParams", &params_json) || !json_object_is_type(params_json, json_type_object)){
        log_error_m("Wrong type message or no inputParams in Action tuya");
        goto error_tuya_action;
    }

    if (!json_object_object_get_ex(params_json, "text", &text_json) || !json_object_is_type(text_json, json_type_string)){
        log_error_m("Wrong type message or no text in Action tuya");
        goto error_tuya_action;
    }

    const char *action_string = json_object_get_string(action_json);
    const char *text_string = json_object_get_string(text_json);

    if (!action_string || !text_string){
        log_error_m("Failed to get string from actionCode");
        goto error_tuya_action;
    }

    *action_code = strdup(action_string);
    *text = strdup(text_string);

    if (!*action_code || !*text){
        log_error_m("Failed to strdup an action string");
        free(*action_code);
        free(*text);
        goto error_tuya_action;
    }
    
    json_object_put(json);
    return 0;

error_tuya_action:
    json_object_put(json);
    return 1;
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

const char *metrics_to_payload(struct metrics *metrics){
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
        
        json_object_array_add(network_interfaces, interface);
    }
    if (json_object_object_add(root, "network_interfaces", network_interfaces) != 0 ){
        log_error_m("Failed to add network interfaces to root json");
    }

    const char *payload = json_object_to_json_string(root);
    const char *response = strdup(payload);
    json_object_put(root);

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


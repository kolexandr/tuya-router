#include <stdio.h>
#include <json-c/json.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "log_utils.h"

// int params

int find_action_tuya(char *data, char **action_code){
    if (data == NULL){
        log_error_m("NULL data was passed to find action tuya");
        return -1;
    }
    

    // split to another function

    json_object *json = json_tokener_parse(data);
    json_object *action_json = NULL;
    // json_object *params_json = NULL;
    // json_object *text_json = NULL;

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

    // if (!json_object_object_get_ex(json, "inputParams", &params_json) || !json_object_is_type(params_json, json_type_object)){
    //     log_error_m("Wrong type message or no inputParams in Action tuya");
    //     goto error_tuya_action;
    // }

    // check what action code it is, collect corresponding input params or not if discover devices
    char *action = json_object_get_string(action_json);
    if (!action){
        goto error_tuya_action;
    }

    *action_code = strdup(action);

    if (!*action_code){
        goto error_tuya_action;
    }

    // NEXT return action in string compare in tuya and act correponding ubus call


    // if (!json_object_object_get_ex(params_json, "text", &text_json) || !json_object_is_type(text_json, json_type_string)){
    //     log_error_m("Wrong type message or no text in Action tuya");
    //     goto error_tuya_action;
    // }

    // const char *action_string = json_object_get_string(action_json);
    // const char *text_string = json_object_get_string(text_json);

    // if (!action_string || !text_string){
    //     log_error_m("Failed to get string from actionCode");
    //     goto error_tuya_action;
    // }

    // *action_code = strdup(action_string);
    // *text = strdup(text_string);

    // if (!*action_code || !*text){
    //     log_error_m("Failed to strdup an action string");
    //     free(*action_code);
    //     free(*text);
    //     goto error_tuya_action;
    // }
    
    json_object_put(json);
    return 0;

error_tuya_action:
    json_object_put(json);
    return 1;
}

int convert_tuya_led(const char *data, char **port, uint32_t *pin){
    if (data == NULL){
        return -1;
    }

    json_object *json = json_tokener_parse(data);
    if (!json){
        log_error_m("Failed to parse json string");
        return 1;
    }

    if (!json_object_is_type(json, json_type_object)){
        log_error_m("Json type is not object");
        return 1;
    }

    json_object *params_json, *port_json, *pin_json;
    if (!json_object_object_get_ex(json, "inputParams", &params_json) || !json_object_is_type(params_json, json_type_object)){
        log_error_m("Failed to get inputParams");
        goto error_convert_on;
    }

    if (!json_object_object_get_ex(params_json, "port", &port_json) || !json_object_is_type(port_json, json_type_string)){
        log_error_m("Port is not json string");
        goto error_convert_on;
    }

    if (!json_object_object_get_ex(params_json, "pin", &pin_json) || !json_object_is_type(pin_json, json_type_int)){
        log_error_m("Pin is not json int");
        goto error_convert_on;
    }

    const char *port_string = json_object_get_string(port_json);

    if (!port_string){
        log_error_m("Failed to get string port from json");
        goto error_convert_on;
    }

    *pin = json_object_get_int(pin_json);
    // check int
    *port = strdup(port_string);

    if (!*port){
        log_error_m("Failed to strdup port");
        goto error_convert_on;
    }

    json_object_put(json);
    return 0;

error_convert_on:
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


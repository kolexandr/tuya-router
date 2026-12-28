#include <stdio.h>
#include <json-c/json.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "log_utils.h"
#include "esp_ubus_utils.h"
#include "payload.h"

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

// no need for second pointer
int convert_tuya_led(const char *data, struct led_info *led_info){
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
        goto error_convert_led;
    }

    if (!json_object_object_get_ex(params_json, "port", &port_json) || !json_object_is_type(port_json, json_type_string)){
        log_error_m("Port is not json string");
        goto error_convert_led;
    }

    if (!json_object_object_get_ex(params_json, "pin", &pin_json) || !json_object_is_type(pin_json, json_type_int)){
        log_error_m("Pin is not json int");
        goto error_convert_led;
    }

    const char *port_string = json_object_get_string(port_json);

    if (!port_string){
        log_error_m("Failed to get string port from json");
        goto error_convert_led;
    }


    if (!led_info){
        log_error_m("Failed to convert led info");
        return 1;
    }

    // for some reason does not hold port
    led_info->pin = json_object_get_int(pin_json);
    // check int
    led_info->port = strdup(port_string);

    if (!led_info->port){
        log_error_m("Failed to strdup port");
        goto error_convert_led;
    }

    json_object_put(json);
    return 0;

error_convert_led:
    json_object_put(json);
    return 1;
}

int convert_tuya_sensor(const char *data, struct sensor_info *sensor_info){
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
        goto error_convert_sensor;
    }

    json_object *params_json, *port_json, *pin_json, *model_json, *sensor_json;
    if (!json_object_object_get_ex(json, "inputParams", &params_json) || !json_object_is_type(params_json, json_type_object)){
        log_error_m("Failed to get inputParams");
        goto error_convert_sensor;
    }

    if (!json_object_object_get_ex(params_json, "port", &port_json) || !json_object_is_type(port_json, json_type_string)){
        log_error_m("Port is not json string");
        goto error_convert_sensor;
    }

    if (!json_object_object_get_ex(params_json, "pin", &pin_json) || !json_object_is_type(pin_json, json_type_int)){
        log_error_m("Pin is not json int");
        goto error_convert_sensor;
    }

    if (!json_object_object_get_ex(params_json, "sensor", &sensor_json) || !json_object_is_type(sensor_json, json_type_string)){
        log_error_m("Sensor is not json string");
        goto error_convert_sensor;
    }

    if (!json_object_object_get_ex(params_json, "model", &model_json) || !json_object_is_type(model_json, json_type_string)){
        log_error_m("Model is not json string");
        goto error_convert_sensor;
    }

    const char *port_string = json_object_get_string(port_json);

    if (!port_string){
        log_error_m("Failed to get string port from json");
        goto error_convert_sensor;
    }

    const char *sensor_string = json_object_get_string(sensor_json);

    if (!sensor_string){
        log_error_m("Failed to get string sensor from json");
        goto error_convert_sensor;
    }

    const char *model_string = json_object_get_string(model_json);

    if (!model_string){
        log_error_m("Failed to get string model from json");
        goto error_convert_sensor;
    }

    // *led_info = malloc(sizeof(struct led_info));

    // for some reason does not hold port
    sensor_info->pin = json_object_get_int(pin_json);
    // check int
    // check each strdup
    sensor_info->port = strdup(port_string);
    sensor_info->sensor = strdup(sensor_string);
    sensor_info->model = strdup(model_string);

    // check each strdup
    if (!sensor_info->port){
        log_error_m("Failed to strdup port");
        goto error_convert_sensor;
    }

    json_object_put(json);
    return 0;

error_convert_sensor:
    json_object_put(json);
    return 1;
}

static int esp_response_add_sensor_data(struct json_object *root, struct esp_response *response){
    if (!root || !response){
        return -1;
    }

    struct json_object *data = json_object_new_object();
    if (!data){
        return 1;
    }

    struct json_object *humidity = json_object_new_int(response->data.sensor.humidity);
    if (!humidity){
        return 1;
    }

    struct json_object *temperature = json_object_new_double(response->data.sensor.temperature);
    if (!temperature){
        return 1;
    }

    if (json_object_object_add(data, "humidity", humidity)){
        return 1;
    }

    if (json_object_object_add(data, "temperature", temperature)){
        return 1;
    }

    if (json_object_object_add(root, "data", data)){
        return 1;
    }
}

char *esp_response_to_json(struct esp_response *response){
    if (!response){
        log_error_m("NULL response was passed to create json");
        return NULL;
    }

    struct json_object *root = json_object_new_object();
    if (!root){
        log_error_m("Failed to create root json object");
        return NULL;
    }

    struct json_object *msg = json_object_new_string(response->msg ? response->msg : "");
    if (!msg){
        log_error_m("Failed to create msg json object");
        goto error_esp_response;
    }

    struct json_object *rc = json_object_new_int(response->rc);
    if (!rc){
        log_error_m("Failed to create rc json object");
        goto error_esp_response;
    }

    if (json_object_object_add(root, "rc", rc) != 0){
        log_error_m("Failed to add rc to root json");
        goto error_esp_response;
    }

    if (json_object_object_add(root, "msg", msg) != 0){
        log_error_m("Failed to add msg to root json");
        goto error_esp_response;
    }

    switch (response->type){
        case RESPONSE_TYPE_SENSOR_DATA:
            esp_response_add_sensor_data(root, response);
            break;
        case RESPONSE_TYPE_NO_DATA:
        default:
            break;
    }

    const char *payload = json_object_to_json_string(root);

    if (!payload){
        log_error_m("Failed to generate string json root");
        goto error_esp_response;
    }

    char *response_payload = strdup(payload);

    if (!response_payload){
        log_error_m("Failed to generate response payload string");
        goto error_esp_response;
    }

    json_object_put(root);
    return response_payload;

error_esp_response:
    json_object_put(root);
    return NULL;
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


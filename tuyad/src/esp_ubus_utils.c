#include <stdio.h>
#include <libubus.h>
#include <libubox/blobmsg.h>
#include <libubox/blobmsg_json.h>

#include "esp_ubus_utils.h"
#include "log_utils.h"
#include "payload.h"

static int rc = 0;

struct ubus_context *configure_ubus(){
    struct ubus_context *ctx = ubus_connect(NULL);
    if (!ctx){
        return NULL;
    }
	return ctx;
}

static void esp_buffer_led_add(struct blob_buf *b, struct led_info *led_info){
    blob_buf_init(b, 0);

    blobmsg_add_string(b, "port", led_info->port);
    blobmsg_add_u32(b, "pin", led_info->pin);
}

static void esp_buffer_sensor_add(struct blob_buf *b, struct sensor_info *sensor_info){
    blob_buf_init(b, 0);

    blobmsg_add_string(b, "port", sensor_info->port);
    blobmsg_add_u32(b, "pin", sensor_info->pin);
    blobmsg_add_string(b, "sensor", sensor_info->sensor);
    blobmsg_add_string(b, "model", sensor_info->model);
}

static int parse_blob_to_response(struct blob_attr *msg, struct esp_response *response){
    if (!response || !msg){
        return 1;
    }

    struct blob_attr *tb[__ESP_ACTION_MAX] = {0};
    blobmsg_parse(esp_policy, __ESP_ACTION_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[ESP_ACTION_RC] || !tb[ESP_ACTION_MESSAGE]){
        log_error_m("Missing fields in ubus response");
        return 1;
    }

    response->rc = blobmsg_get_u32(tb[ESP_ACTION_RC]);
    char *msg_str = blobmsg_get_string(tb[ESP_ACTION_MESSAGE]);
    response->msg = msg_str ? strdup(msg_str) : NULL;
    return 0;
}

static int parse_sensor_blob_to_response(struct blob_attr *msg, struct esp_response *response){
    if (!response || !msg){
        return 1;
    }

    struct blob_attr *tb[__ESP_SENSOR_ACTION_MAX] = {0};
    blobmsg_parse(esp_sensor_policy, __ESP_SENSOR_ACTION_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[ESP_SENSOR_ACTION_RC] || !tb[ESP_SENSOR_ACTION_MESSAGE]){
        log_error_m("Missing fields in ubus response");
        return 1;
    }

    response->rc = blobmsg_get_u32(tb[ESP_ACTION_RC]);
    char *msg_str = blobmsg_get_string(tb[ESP_ACTION_MESSAGE]);
    response->msg = msg_str ? strdup(msg_str) : NULL;
    
    if (!tb[ESP_SENSOR_ACTION_DATA]){
        response->type = RESPONSE_TYPE_NO_DATA;
        log_info_m("No data returned from sensor");
        return 0;
    }

    struct blob_attr *data_tb[__SENSOR_DATA_MAX] = {0};
    blobmsg_parse(sensor_data_policy, __ESP_SENSOR_ACTION_MAX, data_tb, blobmsg_data(tb[ESP_SENSOR_ACTION_DATA]), blobmsg_len(tb[ESP_SENSOR_ACTION_DATA]));
    
    if (!data_tb[SENSOR_DATA_HUMIDITY] || !data_tb[SENSOR_DATA_TEMPERATURE]){
        response->type = RESPONSE_TYPE_NO_DATA;
        log_info_m("Missing humidity and temperature fields in data");
        return 0;
    }

    uint32_t humidity;
    double temperature;

    // check number
    humidity = blobmsg_get_u32(data_tb[SENSOR_DATA_HUMIDITY]);
    temperature = blobmsg_get_double(data_tb[SENSOR_DATA_TEMPERATURE]);

    response->data.sensor.humidity = humidity;
    response->data.sensor.temperature = temperature;

    return 0;
}

// return exact response from esp
static void esp_action_cb(struct ubus_request *req, int type, struct blob_attr *msg){
    if (!req->priv){
        rc = -1;
        return;
    }
    struct esp_response *response = (struct esp_response *)req->priv;
    if (!response){
        log_error_m("NULL response passed to esp_actions_cb");
        rc = -1;
        return;
    }

    if (!msg){
        log_error_m("No message received in esp_action_cb");
        rc = -1;
        return;
    }

    switch(response->type){
        case RESPONSE_TYPE_NO_DATA:
            if (parse_blob_to_response(msg, response) != 0){
                rc = 1;
            }
            break;
        case RESPONSE_TYPE_SENSOR_DATA:
            if (parse_sensor_blob_to_response(msg, response) != 0){
                rc = 1;
            }
            break;
        default:
            log_error_m("Failed to read response type");
            rc = -1;
            break;
    }
}

// make general action 
// differentiate buffer content
int esp_led_action(struct ubus_context *ctx, struct led_info *led_info, const char *action, struct esp_response *response){
    if (!ctx || !led_info->port || !action || !response){
        log_error_m("NULL values are passed to esp_led_action");
        return -1;
    }

    rc = 0;
    uint32_t id;
    static struct blob_buf b = {0};
    esp_buffer_led_add(&b, led_info);


    if (ubus_lookup_id(ctx, "esp_device", &id)){
        log_error_m("Failed to find esp_device ubus service");
        rc = 1;
        goto cleanup_led_action;
    }

    int ret = ubus_invoke(ctx, id, action, b.head, esp_action_cb, response, 3000);
    if (ret != 0) {
        printf("Failed to invoke esp_device '%s' (port=%s, pin=%u): %s (%d)",
                    action, led_info->port, led_info->pin, ubus_strerror(ret), ret);
        rc = 1;
        goto cleanup_led_action;
    }
    // dev
    printf("Response code: %u\n", response->rc);
    printf("Message: %s\n", response->msg);
    log_info_m("Led action was performed successfully");

cleanup_led_action:
    blob_buf_free(&b);
    return rc;
}

int esp_sensor_action(struct ubus_context *ctx, struct sensor_info *sensor_info, const char *action, struct esp_response *response){
    if (!ctx || !sensor_info->port || !sensor_info->sensor || !sensor_info->model || !action || !response){
        log_error_m("NULL values are passed to esp_led_action");
        return -1;
    }

    rc = 0;
    uint32_t id;
    static struct blob_buf b = {0};
    esp_buffer_sensor_add(&b, sensor_info);

    if (ubus_lookup_id(ctx, "esp_device", &id)){
        log_error_m("Failed to find esp_device ubus service");
        rc = 1;
        goto cleanup_sensor_action;
    }

    int ret = ubus_invoke(ctx, id, action, b.head, esp_action_cb, response, 3000);
    if (ret != 0) {
        printf("Failed to invoke esp_device '%s' (port=%s, pin=%u): %s (%d)",
                    action, sensor_info->port, sensor_info->pin, ubus_strerror(ret), ret);
        rc = 1;
        goto cleanup_sensor_action;
    }
    
    // dev
    printf("Response code: %u\n", response->rc);
    printf("Message: %s\n", response->msg);
    printf("Humidity: %d\n", response->data.sensor.humidity);
    printf("Temperature: %f\n", response->data.sensor.temperature);
    log_info_m("Sensor action was performed successfully");

cleanup_sensor_action:
    blob_buf_free(&b);
    return rc;
}
#include <stdio.h>
#include <libubus.h>
#include <libubox/blobmsg.h>
#include <libubox/blobmsg_json.h>

#include "ubus_utils.h"
#include "log_utils.h"
#include "payload.h"

// set for the whole operation
static int rc = 0;

struct ubus_context *configure_ubus(){
    struct ubus_context *ctx = ubus_connect(NULL);
    if (!ctx){
        return NULL;
    }
	return ctx;
}

// return exact response from esp
static void esp_action_cb(struct ubus_request *req, int type, struct blob_attr *msg){
    struct esp_response *response = (struct esp_response *)req->priv;
    // for every action we get response, use it for each one
    if (!response){
        return;
    }

    if (!msg){
        log_error_m("No message received in esp_action_cb");
        rc = 1;
        return;
    }

    struct blob_attr *tb[__ESP_ACTION_MAX] = {0};
    blobmsg_parse(esp_policy, __ESP_ACTION_MAX, tb, blob_data(msg), blob_len(msg));

    if (!tb[ESP_ACTION_RC] || !tb[ESP_ACTION_MESSAGE]){
        log_error_m("Missing fields are received in esp_action_cb");
        rc = 1;
        return;
    }

    response->rc = blobmsg_get_u32(tb[ESP_ACTION_RC]);
    char *msg_str = blobmsg_get_string(tb[ESP_ACTION_MESSAGE]);
    // free later
    response->msg = msg_str ? strdup(msg_str) : NULL;
}

// accept struct led_info
int esp_led_action(struct ubus_context *ctx, struct led_info *led_info, const char *action, struct esp_response *response){
    if (!ctx || !led_info->port || !action || !response){
        log_error_m("NULL values are passed to esp_led_action");
        return -1;
    }

    rc = 0;
    uint32_t id;
    // make blob_attr
    // blob_attr
    // blobmsg_add_string();
    // struct esp_response *response;
    // split this function
    static struct blob_buf b = {0};
    blob_buf_init(&b, 0);

    blobmsg_add_string(&b, "port", led_info->port);
    blobmsg_add_u32(&b, "pin", led_info->pin);

    // struct blob_attr *msg = b.head;
    // end split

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
    if (!ctx || !sensor_info->port || !action || !response){
        log_error_m("NULL values are passed to esp_led_action");
        return -1;
    }

    rc = 0;
    uint32_t id;
    // make blob_attr
    // blob_attr
    // blobmsg_add_string();
    // struct esp_response *response;
    // split this function
    static struct blob_buf b = {0};
    blob_buf_init(&b, 0);

    blobmsg_add_string(&b, "port", sensor_info->port);
    blobmsg_add_u32(&b, "pin", sensor_info->pin);
    blobmsg_add_string(&b, "sensor", sensor_info->sensor);
    blobmsg_add_string(&b, "model", sensor_info->model);
    // struct blob_attr *msg = b.head;
    // end split

    if (ubus_lookup_id(ctx, "esp_device", &id)){
        log_error_m("Failed to find esp_device ubus service");
        rc = 1;
        goto cleanup_led_action;
    }

    int ret = ubus_invoke(ctx, id, action, b.head, esp_action_cb, response, 3000);
    if (ret != 0) {
        printf("Failed to invoke esp_device '%s' (port=%s, pin=%u): %s (%d)",
                    action, sensor_info->port, sensor_info->pin, ubus_strerror(ret), ret);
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
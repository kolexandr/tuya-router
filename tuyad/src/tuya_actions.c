#include <stdio.h>
#include <libubus.h>
#include "tuyalink_core.h"
#include "log.h"

#include "tuya_client.h"
#include "signal_utils.h"
#include "payload.h"
#include "log_utils.h"
#include "esp_ubus_utils.h"

int action_esp_led(struct tuya_mqtt_context *ctx, struct ubus_context *ubus_ctx, const char *data, const char *action){
    if (!ctx || !data || !action){
        log_error_m("NULL values are passed to action esp led");
        return -1;
    }
    
    int rc = 1;
    struct led_info led_info = {0};
    struct esp_response response = {0};
    response.type = RESPONSE_TYPE_NO_DATA;
    if (convert_tuya_led(data, &led_info) != 0){
        log_error_m("Failed to convert tuya message for led");
        return rc;
    }

    // dev
    printf("%s %d\n", led_info.port, led_info.pin);

    if (esp_led_action(ubus_ctx, &led_info, action, &response) != 0){
        log_error_m("Failed to turn on led");
        goto cleanup_esp_led;
    }

    char *payload = esp_response_to_json(&response);

    if (!payload){
        log_error("Failed to generate response");
        goto cleanup_esp_led;
    }

    handle_send_tuya(ctx, payload);
    free(payload);
    rc = 0;
cleanup_esp_led:
    // dev
    free(led_info.port);
    free(response.msg);
    return rc;
}

int action_esp_sensor(struct tuya_mqtt_context *ctx, struct ubus_context *ubus_ctx, const char *data, const char *action){
    if (!ctx || !data || !action){
        log_error_m("NULL values are passed to action esp led");
        return -1;
    }
    
    int rc = 1;
    struct sensor_info sensor_info = {0};
    struct esp_response response = {0};
    response.type = RESPONSE_TYPE_SENSOR_DATA;
    if (convert_tuya_sensor(data, &sensor_info) != 0){
        log_error_m("Failed to convert tuya message for led");
        return rc;
    }

    // dev
    printf("%s %d\n", sensor_info.port, sensor_info.pin);

    if (esp_sensor_action(ubus_ctx, &sensor_info, action, &response) != 0){
        log_error_m("Failed to make sensor action");
        goto cleanup_esp_led;
    }

    char *payload = esp_response_to_json(&response);

    if (!payload){
        log_error("Failed to generate response");
        goto cleanup_esp_led;
    }

    handle_send_tuya(ctx, payload);
    free(payload);
    rc = 0;
cleanup_esp_led:
    // dev
    free(sensor_info.port);
    free(sensor_info.sensor);
    free(sensor_info.model);
    free(response.msg);
    return rc;
}
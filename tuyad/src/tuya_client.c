#include <stdio.h>
#include <time.h>
#include <inttypes.h>
#include <libubus.h>
#include "tuyalink_core.h"
#include "tuya_error_code.h"
#include "tuya_log.h"
#include "tuya_cacert.h"
#include "log.h"

#include "tuya_client.h"
#include "signal_utils.h"
#include "payload.h"
#include "log_utils.h"
#include "ubus_utils.h"

#include <syslog.h>


// remove it
char *DeviceID = "262fc26e16c62ad133o6zk";
char *DeviceSecret = "xZLvICp28VCANxME";

enum {
    SDK_TRACE = LOG_TRACE,
    SDK_DEBUG = LOG_DEBUG,
    SDK_INFO = LOG_INFO,
    SDK_WARN = LOG_WARN,
    SDK_ERROR = LOG_ERROR,
    SDK_FATAL = LOG_FATAL
};

#undef LOG_DEBUG
#undef LOG_INFO

tuya_mqtt_context_t client_instance;
struct ubus_context *ubus_ctx = NULL; 

void wait_tuya(tuya_mqtt_context_t *client, unsigned int seconds){
    struct timespec start, now;
    clock_gettime(CLOCK_MONOTONIC, &start);

    while (!is_interrupted()){
        tuya_mqtt_loop(client);

        clock_gettime(CLOCK_MONOTONIC, &now);
        double elapsed = (now.tv_sec - start.tv_sec) + (now.tv_nsec - start.tv_nsec) / 1e9;

        if (elapsed >= seconds){
            break;
        }

        struct timespec pause = {.tv_nsec = 100000000};
        nanosleep(&pause, NULL);
    }
}

int handle_send_tuya(struct tuya_mqtt_context *ctx, const char *response){
    if (!ctx || !response){
        return 1;
    }

    return tuyalink_thing_property_report(ctx, DeviceID, response);
}

static int action_esp_led(struct tuya_mqtt_context *ctx, const char *data, const char *action){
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

static int action_esp_sensor(struct tuya_mqtt_context *ctx, const char *data, const char *action){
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

static void tuya_syslog_callback_custom(log_Event *event){
    int priority;

    switch (event->level){
        case SDK_TRACE:
        case SDK_DEBUG:
            priority = SDK_DEBUG;
            break;
        case SDK_INFO:
            priority = SDK_INFO;
            break;
        case SDK_WARN:
            priority = LOG_WARN;
            break;
        case SDK_ERROR:
            priority = LOG_ERROR;
            break;
        case SDK_FATAL:
            priority = LOG_FATAL;
            break;
        default:
            priority = LOG_NOTICE;
            break;
    }

    char message[1024];

    vsnprintf(message, sizeof(message), event->fmt, event->ap);

    syslog(priority, "%s:%d: %s", event->file, event->line, message);
}

int logging_tuya(void){
    if (log_add_callback(tuya_syslog_callback_custom, NULL, LOG_DEBUG) != 0){
        return 1;
    }

    log_set_quiet(true);
    return 0;
}

static int handle_action_execute_tuya(tuya_mqtt_context_t *ctx, const tuyalink_message_t *msg){
    if (!ctx){
        log_error_m("Empty context is passed to handle_action_execute_tuya");
        return -1;
    }
    
    char *action_code = NULL;
    int response = 1;

    if ((find_action_tuya(msg->data_string, &action_code)) != 0){
        log_error_m("Failed to indentify action code");
        goto cleanup_action;
    }


    if (strcmp(action_code, "on") == 0){
        if (action_esp_led(ctx, msg->data_string, "on") != 0){
            log_error_m("Failed to make action led on");
            goto cleanup_action;
        }
        log_info_m("Led on action was performed successfully");
        response = 0;
        goto cleanup_action;
    } else if (strcmp(action_code, "off") == 0){
        if (action_esp_led(ctx, msg->data_string, "off") !=0){
            log_error_m("Failed to make action led off");
            goto cleanup_action;
        }
        log_info_m("Led off action was performed successfully");
        response = 0;
        goto cleanup_action;
    } else if (strcmp(action_code, "get") == 0){
        if (action_esp_sensor(ctx, msg->data_string, "get") !=0){
            log_error_m("Failed to make action sensor get");
            goto cleanup_action;
        }
        log_info_m("Sensor get action was performed successfully");
        response = 0;
        goto cleanup_action;
    }

cleanup_action:
    free(action_code);
    return response;
}

static void on_connect(){
    TY_LOGI("on connected");
}

static void on_disconnect(){
    TY_LOGI("on disconnect");
}

static void on_messages(tuya_mqtt_context_t *context, void *user_data, const tuyalink_message_t *msg){
    (void) context;
    (void) user_data;
    
    if (msg == NULL){
        return;
    }

    switch (msg->type){
        case THING_TYPE_ACTION_EXECUTE:
            if (handle_action_execute_tuya(context, msg) != 0){
                log_error_m("Failed to handle action Tuya");
            } else {
                log_info_m("Successfully handled action from Tuya");
            }
            break;
        default:
            break;
    }
} 


// tuya_mqtt_context_t *establish_connection(struct credentials_tuya *credentials, struct ubus_context *ctx){


tuya_mqtt_context_t *establish_connection(struct ubus_context *ubus_context){
    if (logging_tuya() != 0){
        log_error_m("Failed to configure logging for Tuya SDK");
        return NULL;
    }

    if (!ubus_context){
        log_error_m("NULL UBUS context was passed to establist connection");
        return NULL;
    }

    ubus_ctx = ubus_context;

    int ret = OPRT_OK;
    tuya_mqtt_context_t *client = &client_instance;

    ret = tuya_mqtt_init(client, &(const tuya_mqtt_config_t){
        .host = "m1.tuyacn.com",
        .port = 8883,
        .cacert = tuya_cacert_pem,
        .cacert_len = sizeof(tuya_cacert_pem),
        // dev remove
        .device_id = DeviceID,
        .device_secret = DeviceSecret,
        // change to credentials
        // .device_id = credentials->DeviceID,
        // .device_secret = credentials->DeviceSecret,
        .keepalive = 100,
        .timeout_ms = 2000,
        .on_connected = on_connect,
        .on_disconnect = on_disconnect,
        .on_messages = on_messages
    });

    if (ret != OPRT_OK){
        TY_LOGE("Tuya initialization failed");
        return NULL;
    }

    ret = tuya_mqtt_connect(client);
    
    if (ret != OPRT_OK){
        TY_LOGE("Tuya connection failed");
        tuya_mqtt_deinit(client);
        return NULL;
    }

    return client;
}

void disconnect_tuya(tuya_mqtt_context_t *client){
    tuya_mqtt_disconnect(client);
    tuya_mqtt_deinit(client);
}

#include <stdio.h>
#include <libubus.h>
#include <libubox/blobmsg.h>

#include "ubus_utils.h"
#include "log_utils.h"
#include "payload.h"

struct ubus_context *configure_ubus(){
    struct ubus_context *ctx = ubus_connect(NULL);
    if (!ctx){
        return NULL;
    }
	return ctx;
}

static void esp_action_cb(struct ubus_request *req, int type, struct blob_attr *msg){
    struct esp_response response = {0};
    // for every action we get response, use it for each one
}

// accept struct led_info
int esp_led_action(){
    // find ubus by id
    // lookup
    // invoke (use esp_action_cb) 
    // we get response, so we need to send it in tuya somehow
}

int esp_sensor_action(){

}
#include <stdio.h>
#include <libubus.h>
#include <stdlib.h>
#include <tuyalink_core.h>

#include "signal_utils.h"
#include "log_utils.h"
#include "esp_ubus_utils.h"
#include "tuya_client.h"

int main(){
	tuya_mqtt_context_t *tuya_ctx = NULL; 
	struct ubus_context *ubus_ctx = NULL;
	// struct uci_context *uci_ctx = NULL;
	// struct credentials_tuya *credentials = NULL;
	int result = EXIT_SUCCESS;
	
	if (configure_signals() != 0){
		log_critical_m("Failed to configure signals");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_debug_m("Signals were configured");

	configure_log();
	log_debug_m("Logging was configured");


	ubus_ctx = configure_ubus();
	if (ubus_ctx == NULL){
		log_critical_m("Failed to connect ubus");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_debug_m("Ubus context was configured");

	// uci_ctx = uci_alloc_context();
	// if (uci_ctx == NULL){
	// 	log_critical_m("Failed to allocate UCI context");
	// 	result = EXIT_FAILURE;
	// 	goto cleanup;
	// }
	// log_debug_m("Uci context was configured");

	// credentials = configure_credentials(uci_ctx);
	// if (credentials == NULL){
	// 	log_critical_m("Failed to configure credentials from /etc/config");
	// 	result = EXIT_FAILURE;
	// 	goto cleanup;
	// }
	// log_info_m("Credentials for tuya were collected");

	tuya_ctx = establish_connection(ubus_ctx);
	if (tuya_ctx == NULL){
		log_critical_m("Failed to establish connection with Tuya");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_info_m("Connection with Tuya was established");

	while (!is_interrupted()){
		// just expose wait for tuya action message

		wait_tuya(tuya_ctx, 15);
	}

	log_info_m("Safe shutdown, releasing memory and services");

cleanup:

	if (tuya_ctx){
		disconnect_tuya(tuya_ctx);
	}
	
	if (ubus_ctx){
		ubus_free(ubus_ctx);
	}
	
	// if (uci_ctx){
	// 	uci_free_context(uci_ctx);
	// }

	close_log();

	return result;
}

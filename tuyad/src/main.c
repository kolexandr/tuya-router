#include <stdio.h>
#include <libubus.h>
#include <stdlib.h>
#include <tuyalink_core.h>
#include <uci.h>

#include "signal_utils.h"
#include "log_utils.h"
#include "ubus_utils.h"
#include "uci_utils.h"
#include "metrics.h"
#include "payload.h"
#include "tuya_client.h"


int main(){
	tuya_mqtt_context_t *tuya_ctx = NULL; 
	struct ubus_context *ubus_ctx = NULL;
	struct uci_context *uci_ctx = NULL;
	struct credentials_tuya *credentials = NULL;
	struct metrics metrics = {0};
	const char *payload;
	int result = EXIT_SUCCESS;

	configure_log();
	log_debug_m("Logging was configured");


	ubus_ctx = configure_ubus();
	if (ubus_ctx == NULL){
		log_critical_m("Failed to connect ubus");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_debug_m("Ubus context was configured");

	uci_ctx = uci_alloc_context();
	if (uci_ctx == NULL){
		log_critical_m("Failed to allocate UCI context");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_debug_m("Uci context was configured");

	credentials = configure_credentials(uci_ctx);
	if (credentials == NULL){
		log_critical_m("Failed to configure credentials from /etc/config");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_info_m("Credentials for tuya were collected");

	tuya_ctx = establish_connection(credentials);
	if (tuya_ctx == NULL){
		log_critical_m("Failed to establish connection with Tuya");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_info_m("Connection with Tuya was established");
	
	if (configure_signals() != 0){
		log_critical_m("Failed to configure signals");
		result = EXIT_FAILURE;
		goto cleanup;
	}
	log_debug_m("Signals were configured");

	while(!is_interrupted()){
		if (collect_metrics(ubus_ctx, &metrics) !=0 ){
			log_error_m("Failed to collect metrics");
			wait_tuya(tuya_ctx, 15);
			continue;
		}
		log_info_m("Metrics were collected successfully");

		payload = metrics_to_payload(&metrics);
		if (payload){
			log_debug_m("Payload was generated successfully");
			send_data_tuya(tuya_ctx, payload, credentials);
			free_payload(payload);
		} else {
			log_error_m("Failed to generate payload");
		}

		free_metrics(&metrics);
		wait_tuya(tuya_ctx, 15);
	}

	log_info_m("Safe shutdown, releasing memory and services");

cleanup:

	if (tuya_ctx){
		disconnect_tuya(tuya_ctx);
	}
	
	if (credentials){
		free(credentials);
	}

	if (ubus_ctx){
		ubus_free(ubus_ctx);
	}
	
	if (uci_ctx){
		uci_free_context(uci_ctx);
	}

	close_log();

	return result;
}
#include <stdio.h>
#include <libubus.h>
#include <stdlib.h>

#include "signal_utils.h"
#include "log_utils.h"
#include "ubus_utils.h"
#include "metrics.h"
#include "payload.h"


int main(){
	struct ubus_context *ctx;
	struct metrics metrics = {0};
	char *payload;

	ctx = configure_ubus();
	if (ctx == NULL){
		exit(EXIT_FAILURE);
	}

	configure_log();
	configure_signals();

	while(!is_interrupted()){
		if (collect_metrics(ctx, &metrics) !=0 ){
			log_error_m("Failed to collect metrics");
			sleep(5);
			continue;
		}

		struct network_interface *tmp_ptr = metrics.interfaces;
		printf("%u\n", metrics.uptime.time);
		printf("Total ram memory: %" PRIu64 "\n\nFree ram memory: %" PRIu64 "\n\n", metrics.ram_memory.total_ram, metrics.ram_memory.free_ram);
		printf("CPU usage: %f\n", metrics.cpu_usage.cpu_percentage);
		while (tmp_ptr != NULL){
			printf("Interface name: %s\n", tmp_ptr->name);
			printf("Interface rx_bytes: %"PRIu64 "\n", tmp_ptr->received_data_amount);
			printf("Interface tx_bytes: %"PRIu64 "\n", tmp_ptr->transmitted_data_amount);
			printf("Interface ip addr: %s\n Interface netmask: %"PRIu32 "\n\n" , tmp_ptr->ip, tmp_ptr->netmask);
			tmp_ptr = tmp_ptr->next;
		}

		payload = metrics_to_payload(&metrics);
		if (payload != NULL){
			puts(payload);
			free(payload);
		} else {
			log_error_m("Failed to generate payload");
		}
		
		free_metrics(&metrics);
		sleep(5);
	}

	log_info_m("Safe shutdown, releasing memory, freeing ubus");
	ubus_free(ctx);
	
	return 0;
}
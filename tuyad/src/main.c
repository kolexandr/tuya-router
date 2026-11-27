#include <stdio.h>
#include <libubus.h>
#include <stdlib.h>

#include "signal_utils.h"
#include "log_utils.h"
#include "ubus_utils.h"
#include "metrics.h"


int main(){
	struct ubus_context *ctx;
	struct metrics metrics = {0};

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
		printf("%u\n", metrics.uptime.time);
		printf("% " PRIu64 "%\n" PRIu64 "\n\n", metrics.ram_memory.total_ram, metrics.ram_memory.free_ram);
		while (metrics.interfaces != NULL){
			printf("%s\n", metrics.interfaces->name);
			printf("%"PRIu64 "\n", metrics.interfaces->received_data_amount);
			printf("%"PRIu64 "\n", metrics.interfaces->transmitted_data_amount);
			printf("%s\n%"PRIu32 "\n\n" , metrics.interfaces->ip, metrics.interfaces->netmask);
			metrics.interfaces = metrics.interfaces->next;
		}
		free_metrics(&metrics);
		sleep(5);
	}

	log_info_m("Safe shutdown, releasing memory, freeing ubus");
	ubus_free(ctx);
	
	return 0;
}
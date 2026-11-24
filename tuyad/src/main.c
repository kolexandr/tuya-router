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
			sleep(5);
			continue;
		}
		printf("%u\n", metrics.uptime.time);
		printf("% " PRIu64 "%" PRIu64 "\n", metrics.ram_memory.total_ram, metrics.ram_memory.free_ram);
		sleep(5);
	}

	log_info_m("Safe shutdown, releasing memory, freeing ubus");
	ubus_free(ctx);
	
	return 0;
}
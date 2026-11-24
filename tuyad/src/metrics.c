#include <stdio.h>
#include <sys/sysinfo.h>
#include <libubus.h>

#include "metrics.h"
// #include "cpu_usage.h"
#include "system_time.h"
#include "ram_memory.h"
#include "network_interface.h"
#include "log_utils.h"
#include "ubus_utils.h"

int collect_metrics(struct ubus_context *ctx, struct metrics *metrics){
    if (!ctx){
        log_error_m("Empty ubus context metrics passed");
        return -1;
    }

    if (metrics == NULL){
        log_error_m("Null pointer metrics passed");
        return -1;
    }
    
   

    // if (get_cpu_info(&metrics->cpu_usage) != 0){
    //     log_error_m("Failed to collect cpu times\n");
    //     return 1;
    // }
    // log_debug_m("CPU usage was collected succesfully");
    if(ubus_get_uptime(ctx, &metrics->uptime) != 0){
        log_error_m("Failed to collect system time");
        return 1;
    }
    log_debug_m("System time was collected succesfully");
    if (ubus_get_memory(ctx, &metrics->ram_memory) != 0){
        log_error_m("Failed to collect ram memory");
        return 1;
    }
    log_debug_m("Memory info was collected succesfully");
    // if (get_network_interfaces(&metrics->interfaces) != 0){
    //     log_error_m("Failed to collect network interfaces");
    //     return 1;
    // }
    // log_debug_m("Network interfaces was collected succesfully");
    return 0;
}

void free_metrics(struct metrics *metrics){
    if (metrics == NULL){
        return;
    }
    log_debug_m("Metrics are freed");
    free_network_interface(metrics->interfaces);
    metrics->interfaces = NULL;
}
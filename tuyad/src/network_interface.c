#include <stdio.h> 
#include <stdlib.h>
#include "network_interface.h"


void free_network_interface(struct network_interface *n_interface){
    if (n_interface == NULL){
        return;
    }
    
    struct network_interface *temp;
    while(n_interface != NULL){
        temp = n_interface->next;
        free(n_interface);
        n_interface = temp;
    }
    n_interface = NULL;
}
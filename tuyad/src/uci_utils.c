#include <uci.h>
#include <string.h>
#include <stdlib.h>

#include "uci_utils.h"
#include "log_utils.h"

struct credentials_tuya *configure_credentials(struct uci_context *ctx){
    if (ctx == NULL){
        return NULL;
    }

    struct credentials_tuya *credentials;
    credentials = malloc(sizeof(struct credentials_tuya));
    if (credentials == NULL){
        log_error_m("Failed to allocate on heap credentials");
        return NULL;
    }

    struct uci_ptr ptr;
    struct uci_package *config;
    struct uci_section *section;

    struct uci_option *ProductID;
    struct uci_option *DeviceID;
    struct uci_option *DeviceSecret;

    int rc = 0;
    rc = uci_load(ctx, "tuyad_sct", &config);

    if (rc != UCI_OK){
        log_error_m("Failed to load uci config file to ctx");
        return NULL;
    }

    section = uci_lookup_section(ctx, config, "tuyad");

    if (section == NULL){
        log_error_m("Failed to lookup section");
        return NULL;
    }

    ProductID = uci_lookup_option(ctx, section, "ProductID");
    DeviceID = uci_lookup_option(ctx, section, "DeviceID");
    DeviceSecret = uci_lookup_option(ctx, section, "DeviceSecret");

    if (ProductID == NULL || DeviceID == NULL || DeviceSecret == NULL){
        log_error_m("Failed to lookup options");
        return NULL;
    }

    snprintf(credentials->ProductID, sizeof(char) * 100, "%s", ProductID->v.string);
    snprintf(credentials->DeviceID, sizeof(char) * 100, "%s", DeviceID->v.string);
    snprintf(credentials->DeviceSecret, sizeof(char) * 100, "%s", DeviceSecret->v.string);
    
    return credentials;
}

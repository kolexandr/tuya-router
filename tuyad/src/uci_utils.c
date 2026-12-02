#include <uci.h>s
#include <stdlib.h>

#include "uci_utils.h"
#include "log_utils.h"

struct credentials_tuya *configure_credentials(struct uci_context *ctx){
    if (ctx == NULL){
        log_error_m("NULL uci context was passed to configure credentials");
        return NULL;
    }

    struct credentials_tuya *credentials;

    credentials = malloc(sizeof(struct credentials_tuya));
    if (credentials == NULL){
        log_error_m("Failed to allocate on heap credentials");
        return NULL;
    }

    struct uci_package *config;
    struct uci_section *section;

    struct uci_option *ProductID;
    struct uci_option *DeviceID;
    struct uci_option *DeviceSecret;

    int rc = 0;
    rc = uci_load(ctx, "tuyad", &config);

    if (rc != UCI_OK){
        log_error_m("Failed to load uci config file to ctx");
        uci_free_context(ctx);
        return NULL;
    }

    section = uci_lookup_section(ctx, config, "tuyad_sct");

    if (section == NULL){
        log_error_m("Failed to lookup section");
        return NULL;
    }

    ProductID = uci_lookup_option(ctx, section, "product_id");
    DeviceID = uci_lookup_option(ctx, section, "device_id");
    DeviceSecret = uci_lookup_option(ctx, section, "device_secret");

    if (ProductID == NULL || DeviceID == NULL || DeviceSecret == NULL){
        log_error_m("Failed to lookup options");
        return NULL;
    }

    if (ProductID->v.string[0] == '\0' || DeviceID->v.string[0] == '\0' || DeviceSecret->v.string[0] == '\0'){
        log_error_m("Configuration variables are empty");
        return NULL;
    }

    snprintf(credentials->ProductID, sizeof(credentials->ProductID), "%s", ProductID->v.string);
    snprintf(credentials->DeviceID, sizeof(credentials->DeviceID), "%s", DeviceID->v.string);
    snprintf(credentials->DeviceSecret, sizeof(credentials->DeviceSecret), "%s", DeviceSecret->v.string);

    uci_unload(ctx, config);
    return credentials;
}

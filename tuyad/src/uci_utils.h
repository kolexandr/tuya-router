#ifndef UCI_UTILS_H
#define UCI_UTILS_H

struct credentials_tuya {
    char *ProductID;
    char *DeviceID;
    char *DeviceSecret;
};


struct credentials_tuya *configure_credentials(struct uci_context *ctx);

#endif
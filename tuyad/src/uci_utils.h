#ifndef UCI_UTILS_H
#define UCI_UTILS_H

struct credentials_tuya {
    char ProductID[100];
    char DeviceID[100];
    char *DeviceSecret[100];
};


struct credentials_tuya *configure_credentials(struct uci_context *ctx);

#endif
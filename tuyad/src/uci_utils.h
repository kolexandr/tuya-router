struct config {
    char *ProductID;
    char *DeviceID;
    char *DeviceSecret;
};


struct config *get_config(struct uci_context *ctx);

void free_config(struct config);
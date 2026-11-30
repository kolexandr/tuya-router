#include <uci.h>

#include "uci_utils.h"
#include "log_utils.h"

struct config *get_config(struct uci_context *ctx);

void free_config(struct config);
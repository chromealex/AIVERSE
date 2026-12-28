#include "Host.h"

static const nemi_script_host *bound;

void nemi_scripts_bind(const nemi_script_host *host) { bound = host; }

#define NEMI_X(result, name, parameters, arguments) result nemi_##name parameters { return bound->name arguments; }
#define NEMI_V(name, parameters, arguments) void nemi_##name parameters { bound->name arguments; }
NEMI_SCRIPT_HOST(NEMI_X, NEMI_V)

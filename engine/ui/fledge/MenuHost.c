#include "MenuHost.h"

static const nemi_menu_host *bound;
void nemi_menus_bind(const nemi_menu_host *host) { bound = host; }

#define NEMI_X(result, name, parameters, arguments) result nemi_menu_##name parameters { return bound->name arguments; }
#define NEMI_V(name, parameters, arguments) void nemi_menu_##name parameters { bound->name arguments; }
NEMI_MENU_HOST(NEMI_X, NEMI_V)

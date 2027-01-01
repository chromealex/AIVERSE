#include "GlslangHost.h"

static const nemi_glslang_host *bound;
void nemi_glslang_bind(const nemi_glslang_host *host) { bound = host; }

#define NEMI_X(result, name, parameters, arguments) result glslang_##name parameters { return bound->name arguments; }
#define NEMI_V(name, parameters, arguments) void glslang_##name parameters { bound->name arguments; }
NEMI_GLSLANG_HOST(NEMI_X, NEMI_V)

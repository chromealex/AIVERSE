#include "Interpreter.h"
#include <string.h>

static fledge_value bonus(void *user, const fledge_value *args, int32_t count) {
    (void)user;
    if (count != 1 || args[0].kind != FLEDGE_INT || args[0].i < 0 || args[0].i > INT64_MAX / 2)
        return fledge_error("invalid Pulse bonus");
    return fledge_int(args[0].i * 2);
}

int32_t nemi_script_bindings(const char *id, const NemiScriptBinding **bindings) {
    static const NemiScriptBinding method = {"fn bonus(value:long) -> long", bonus, NULL};
    *bindings = id && strcmp(id, "pulse") == 0 ? &method : NULL;
    return *bindings ? 1 : 0;
}

#include "Interpreter.h"
#include <cstring>

namespace {
fledge_value bonus(void *user, const fledge_value *args, int32_t count) {
    const auto factor = *static_cast<const int64_t *>(user);
    if (count != 1 || args[0].kind != FLEDGE_INT || args[0].i < 0 || args[0].i > INT64_MAX / factor)
        return fledge_error("invalid Pulse bonus");
    return fledge_int(args[0].i * factor);
}
}

extern "C" int32_t nemi_script_bindings(const char *id, const NemiScriptBinding **bindings) {
    static int64_t factor = 2;
    static const NemiScriptBinding method{"fn bonus(value:long) -> long", bonus, &factor};
    *bindings = id && std::strcmp(id, "pulse") == 0 ? &method : nullptr;
    return *bindings ? 1 : 0;
}

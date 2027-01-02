#include "fledge_pulse.h"

fledge_program* pulse_open(const char* source, char** error) {
    fledge_context* context = fledge_context_new();
    if (!context) return NULL;
    fledge_program* program = NULL;
    // Force the interpreter even if the caller's environment prefers machine code.
    if (!fledge_context_jit(context, 0) && !fledge_allow(context, "none", error))
        program = fledge_context_compile(context, source, error);
    fledge_context_free(context);
    if (!program) return NULL;
    if (fledge_is_jit(program)) {
        fledge_free(program);
        return NULL;
    }
    fledge_set_memory(program, 1024 * 1024);
    fledge_set_steps(program, 4096);
    return program;
}

int pulse_tick(fledge_program* program, uint32_t now, int64_t period, int64_t amount,
               int64_t* pulse, char** error) {
    if (!program || period < 1 || amount < 0 || !pulse) return 1;
    const fledge_value args[] = {fledge_int(now), fledge_int(period), fledge_int(amount), fledge_int(*pulse)};
    fledge_value result = fledge_none();
    int status = fledge_call(program, "tick", args, 4, &result, error);
    if (status) return status;
    if (result.kind != FLEDGE_INT) return 1;
    *pulse = result.i;
    return 0;
}

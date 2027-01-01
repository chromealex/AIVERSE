// libfledge owns a separate interpreter runtime. Export only the host API.
#include "Interpreter.h"
#include <stdlib.h>
#include <string.h>

struct NemiScript {
    fledge_program *program;
    char *error;
    const char *problem;
    int64_t seats[254], roster[254], grants[508], resource;
    int32_t count, used;
    unsigned char granted[254];
    int32_t live_slot; // one-based, zero for independently owned scripts
};

static _Thread_local NemiScript *live[NEMI_SCRIPT_MAX_LIVE];
static _Thread_local int32_t live_count;
// No allocation on overflow. Tick rejects this handle before touching its buffers.
static NemiScript live_limit = {.problem = "live Fledge script limit reached"};

static fledge_value live_players(void *user, const fledge_value *args, int32_t n) {
    NemiScript *s = user;
    (void)args; (void)n;
    memcpy(s->roster, s->seats, s->count * sizeof(int64_t));
    return fledge_array(s->roster, s->count);
}

static fledge_value give(void *user, const fledge_value *args, int32_t n) {
    NemiScript *s = user;
    if (n != 3 || args[1].i != s->resource || s->used >= s->count)
        return fledge_error("invalid script grant");
    for (int i = 0; i < s->count; ++i) {
        if (s->seats[i] != args[0].i) continue;
        if (s->granted[i]) return fledge_error("duplicate script grant");
        s->granted[i] = 1;
        s->grants[2*s->used] = args[0].i;
        s->grants[2*s->used+1] = args[2].i;
        ++s->used;
        return fledge_none();
    }
    return fledge_error("unknown grant recipient");
}

NemiScript *nemi_script_compile(const char *source, const NemiScriptBinding *bindings, int32_t count) {
    NemiScript *s = calloc(1, sizeof(*s));
    if (!s) return NULL;
    s->problem = "cannot initialize Fledge script";
    fledge_context *c = fledge_context_new();
    if (!c) return s;
    if (!source || count < 0 || (count && !bindings) || fledge_context_jit(c, 0) ||
        fledge_allow(c, "none", &s->error) ||
        fledge_context_host(c, "fn live_players() -> [long]", live_players, s) ||
        fledge_context_host(c, "fn give(player,resource,amount:long)", give, s)) goto done;
    for (int i = 0; i < count; ++i) {
        const NemiScriptBinding *b = bindings + i;
        if (!b->signature || !b->call || fledge_context_host(c, b->signature, b->call, b->user)) goto done;
    }
    s->program = fledge_context_compile(c, source, &s->error);
    if (!s->program || fledge_is_jit(s->program)) goto done;
    fledge_set_memory(s->program, 1024 * 1024);
    fledge_set_steps(s->program, 4096);
    s->problem = NULL;
done:
    fledge_context_free(c);
    return s;
}

NemiScript *nemi_script_open(const char *source) { return nemi_script_compile(source, NULL, 0); }

NemiScript *nemi_script_open_live(const char *source) {
    if (live_count == NEMI_SCRIPT_MAX_LIVE) return &live_limit;
    NemiScript *s = nemi_script_open(source);
    if (s) {
        live[live_count++] = s;
        s->live_slot = live_count;
    }
    return s;
}

const char *nemi_script_error(NemiScript *s) {
    if (!s) return "cannot allocate Fledge script";
    return s->error ? s->error : s->problem ? s->problem : "";
}

int32_t nemi_script_tick(NemiScript *s, const int64_t *inputs, const int64_t *players,
                         int32_t count, int64_t *output, int32_t capacity) {
    if (!s || s->error || s->problem || !inputs || !output || count < 0 || count > 254 ||
        (count && !players) || capacity < 1 + 2 * count) return -1;
    s->count = count;
    s->used = 0;
    memset(s->granted, 0, count);
    s->resource = inputs[2];
    if (count) memcpy(s->seats, players, count * sizeof(int64_t));
    fledge_value args[4], result = fledge_none();
    for (int i = 0; i < 4; ++i) args[i] = fledge_int(inputs[i]);
    if (fledge_call(s->program, "tick", args, 4, &result, &s->error) || result.kind != FLEDGE_INT) {
        s->problem = "expected tick with four long inputs and an integer result";
        return -1;
    }
    output[0] = result.i;
    memcpy(output+1, s->grants, 2 * s->used * sizeof(int64_t));
    return s->used;
}

void nemi_script_close(NemiScript *s) {
    if (!s || s == &live_limit) return;
    if (s->live_slot) {
        int32_t slot = s->live_slot - 1;
        if (slot >= live_count || live[slot] != s) return; // foreign thread
        --live_count;
        if (slot != live_count) {
            live[slot] = live[live_count];
            live[slot]->live_slot = slot + 1;
        }
        live[live_count] = NULL;
    }
    if (s->program) fledge_free(s->program);
    if (s->error) fledge_free_error(s->error);
    free(s);
}

void nemi_script_close_live(void) {
    while (live_count) nemi_script_close(live[live_count - 1]);
}

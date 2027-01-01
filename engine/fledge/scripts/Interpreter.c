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
    const int64_t *order;
    const char *order_name;
    int32_t order_length, accepted;
    int32_t live_slot; // one-based, zero for independently owned scripts
};

static _Thread_local NemiScript *live[NEMI_SCRIPT_MAX_LIVE];
static _Thread_local int32_t live_count;
// No allocation on overflow. Tick rejects this handle before touching its buffers.
static NemiScript live_limit = {.problem = "live Fledge script limit reached"};

static fledge_value order_word(void *user, const fledge_value *args, int32_t n) {
    NemiScript *s = user;
    if (!s->order || n != 1 || args[0].i < 0 || args[0].i >= s->order_length)
        return fledge_error("invalid order index");
    return fledge_int(s->order[args[0].i]);
}

static fledge_value order_name(void *user, const fledge_value *args, int32_t n) {
    NemiScript *s = user;
    (void)args; (void)n;
    return s->order ? fledge_str(s->order_name) : fledge_error("no active order");
}

static fledge_value order_accept(void *user, const fledge_value *args, int32_t n) {
    NemiScript *s = user;
    if (!s->order || n != 1) return fledge_error("no active order");
    s->accepted = args[0].i != 0;
    return fledge_none();
}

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

// libfledge replaces a host by name. Check the same ASCII identifier
// before registration, independently of spacing and parameter types.
static size_t binding_name(const char *signature, const char **name) {
    const char *spaces = " \t\r\n\v\f";
    signature += strspn(signature, spaces);
    if (strncmp(signature, "fn ", 3)) return 0;
    signature += 3;
    *name = signature + strspn(signature, spaces);
    return strspn(*name, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789");
}

NemiScript *nemi_script_compile(const char *source, const NemiScriptBinding *bindings, int32_t count) {
    NemiScript *s = calloc(1, sizeof(*s));
    if (!s) return NULL;
    s->problem = "cannot initialize Fledge script";
    fledge_context *c = fledge_context_new();
    if (!c) return s;
    const NemiScriptBinding standard[] = {
        {"fn order(index:long) -> long", order_word, s},
        {"fn order_name() -> str", order_name, s},
        {"fn order_accept(value:bool)", order_accept, s},
        {"fn live_players() -> [long]", live_players, s},
        {"fn give(player,resource,amount:long)", give, s}
    };
    if (!source || count < 0 || (count && !bindings) || fledge_context_jit(c, 0) ||
        fledge_allow(c, "none", &s->error)) goto done;
    for (int i = 0; i < count; ++i) {
        const NemiScriptBinding *b = bindings + i;
        const char *name;
        if (!b->signature || !b->call) goto done;
        size_t length = binding_name(b->signature, &name);
        if (!length) goto done;
        for (size_t j = 0; j < sizeof(standard) / sizeof(*standard); ++j) {
            const char *reserved;
            if (binding_name(standard[j].signature, &reserved) == length && !memcmp(name, reserved, length)) {
                s->problem = "reserved Fledge script binding";
                goto done;
            }
        }
        if (fledge_context_host(c, b->signature, b->call, b->user)) goto done;
    }
    for (size_t i = 0; i < sizeof(standard) / sizeof(*standard); ++i) {
        if (fledge_context_host(c, standard[i].signature, standard[i].call, s)) goto done;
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

static NemiScript *track_live(NemiScript *s) {
    if (s) {
        live[live_count++] = s;
        s->live_slot = live_count;
    }
    return s;
}

NemiScript *nemi_script_open_live(const char *source) {
    if (live_count == NEMI_SCRIPT_MAX_LIVE) return &live_limit;
    return track_live(nemi_script_open(source));
}

NemiScript *nemi_script_open_module(const char *id, const char *source) {
    if (live_count == NEMI_SCRIPT_MAX_LIVE) return &live_limit;
    const NemiScriptBinding *bindings = NULL;
    int32_t count = 0;
    const char *problem = !id || !*id ? "invalid Fledge script module id" : NULL;
#if defined(NEMI_SCRIPT_HAS_BINDINGS) && NEMI_SCRIPT_HAS_BINDINGS
    if (!problem && source) {
        count = nemi_script_bindings(id, &bindings);
        if (live_count == NEMI_SCRIPT_MAX_LIVE) return &live_limit;
        if (count < 0 || (count && !bindings)) problem = "cannot load Fledge script bindings";
    }
#endif
    if (problem) {
        NemiScript *s = calloc(1, sizeof(*s));
        if (s) s->problem = problem;
        return track_live(s);
    }
    return track_live(nemi_script_compile(source, bindings, count));
}

const char *nemi_script_error(NemiScript *s) {
    if (!s) return "cannot allocate Fledge script";
    return s->error ? s->error : s->problem ? s->problem : "";
}

int32_t nemi_script_hooks(NemiScript *s) {
    if (!s || s->error || s->problem) return -1;
    fledge_value mask = fledge_none();
    int status = fledge_call(s->program, "hooks", NULL, 0, &mask, &s->error);
    // The pinned ABI uses status 1 for both absence and bad arguments.
    // Only the missing-function diagnostic selects the original tick API.
    if (status == 1 && s->error && strstr(s->error, "FDG0005")) {
        fledge_free_error(s->error);
        s->error = NULL;
        return 1;
    }
    if (status || mask.kind != FLEDGE_INT || mask.i < 1 || mask.i > 15) {
        s->problem = "invalid script hook mask";
        return -1;
    }
    return (int32_t)mask.i;
}

static int32_t invoke(NemiScript *s, const char *entry, const int64_t *inputs, const int64_t *players,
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
    if (fledge_call(s->program, entry, args, 4, &result, &s->error) || result.kind != FLEDGE_INT) {
        s->problem = "expected hook with four long inputs and an integer result";
        return -1;
    }
    output[0] = result.i;
    memcpy(output+1, s->grants, 2 * s->used * sizeof(int64_t));
    return s->used;
}

int32_t nemi_script_tick(NemiScript *s, const int64_t *inputs, const int64_t *players,
                         int32_t count, int64_t *output, int32_t capacity) {
    return invoke(s, "tick", inputs, players, count, output, capacity);
}

int32_t nemi_script_order(NemiScript *s, int32_t hook, const char *name,
    const int64_t *words, int32_t length, const int64_t *inputs, const int64_t *players,
    int32_t count, int64_t *output, int32_t capacity, int64_t *accepted) {
    if (!s || s->error || s->problem || s->order || !name || !words || length < 12 || !accepted) return -1;
    const char *entry;
    switch (hook) {
        case 2: entry = "command"; break;
        case 4: entry = "script_command"; break;
        case 8: entry = "filter_command"; break;
        default: return -1;
    }
    s->order = words;
    s->order_length = length;
    s->order_name = name;
    s->accepted = hook == 8;
    int32_t result = invoke(s, entry, inputs, players, count, output, capacity);
    s->order = NULL;
    s->order_name = NULL;
    s->order_length = 0;
    if (result >= 0) *accepted = s->accepted;
    return result;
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

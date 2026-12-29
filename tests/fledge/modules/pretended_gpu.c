// A graphics device that draws nothing, for tests of modules that use engine/fledge/gpu.fdg: it keeps a sum of everything that it is asked for,
// so a module that asks for something else gets another sum. See pretended_gpu.fdg.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const int64_t *row;
    const void *data;
    int64_t bytes;
    const char *text[6];
} PretendedMore; // NemiGpuMore of gpu.c

typedef struct Pretended {
    int64_t (*call)(struct Pretended *, int32_t, int64_t, int64_t, const PretendedMore *);
    int64_t *list;
    int64_t set[16]; // what pretended_set() gave: see the constants of pretended_gpu.fdg
    int64_t made;
    uint64_t sum, dice;
} Pretended;

static void pretended_add(Pretended *d, uint64_t v) {
    d->sum = (d->sum ^ v) * 1099511628211ull;
    d->sum ^= d->sum >> 29;
}

static void pretended_bytes(Pretended *d, const void *p, int64_t n) {
    const unsigned char *from = p;
    pretended_add(d, (uint64_t)n);
    for (int64_t i = 0; from && i < n; ++i) pretended_add(d, from[i]);
}

static int pretended_good(Pretended *d) {
    d->dice = d->dice * 6364136223846793005ull + 1442695040888963407ull;
    return (int64_t)((d->dice >> 33) % 1000) >= d->set[0];
}

static int64_t pretended_call(Pretended *d, int32_t op, int64_t a, int64_t b, const PretendedMore *more) {
    enum { CREATE_BUFFER = 0, DESTROY_BUFFER = 5, CREATE_KERNEL = 9, CREATE_COMPUTE = 10, STATE = 37, CAN = 38, FACT = 39, NAME = 40, LAST_ERROR = 41 };
    if (op == STATE) {
        if (a == 0) return !d->set[5];
        if (a == 6) return !d->set[6];
        return a >= 1 && a <= 4 ? d->set[a] : 0;
    }
    if (op == CAN) return d->set[8];
    if (op == FACT) return a == 0 ? d->set[7] : 0;
    if (op == NAME || op == LAST_ERROR) return (int64_t)(intptr_t)"pretended";
    pretended_add(d, (uint64_t)op);
    pretended_add(d, (uint64_t)a);
    pretended_add(d, (uint64_t)b);
    if (more) {
        for (int i = 0; more->row && op == CREATE_BUFFER && i < 3; ++i) pretended_add(d, (uint64_t)more->row[i]);
        pretended_bytes(d, more->data, more->data ? more->bytes : 0);
        for (int i = 0; more->text[0] && (op == CREATE_BUFFER || op == CREATE_KERNEL || op == CREATE_COMPUTE) && i < 1; ++i)
            pretended_bytes(d, more->text[i], (int64_t)strlen(more->text[i]));
    }
    if (op == DESTROY_BUFFER) return 0;
    if (!pretended_good(d)) return 0;
    return op == CREATE_BUFFER || op == CREATE_KERNEL || op == CREATE_COMPUTE ? ++d->made : 1;
}

void *pretended_new(void) {
    Pretended *d = calloc(1, sizeof *d);
    d->call = pretended_call;
    d->set[1] = 1;
    d->set[7] = 3;
    d->made = 100;
    d->sum = 1469598103934665603ull;
    return d;
}
void pretended_set(void *d, int32_t what, int64_t value) { ((Pretended *)d)->set[what] = value; }
uint64_t pretended_sum(void *d) { return ((Pretended *)d)->sum; }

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

enum { PRETENDED_ANSWERS = 64, PRETENDED_READS = 1 << 16, PRETENDED_SCOPES = 256, PRETENDED_BUFFERS = 1 << 16 };

typedef struct Pretended {
    int64_t (*call)(struct Pretended *, int32_t, int64_t, int64_t, const PretendedMore *);
    int64_t *list;
    int64_t set[16]; // what pretended_set() gave: see the constants of pretended_gpu.fdg
    int64_t made;
    uint64_t sum, dice;
    struct PretendedAnswer { uint32_t *words; int32_t part[3], next; } answer[PRETENDED_ANSWERS]; // of pretended_answer()
    int32_t answers, played;
    struct PretendedRead { const uint32_t *words; int64_t bytes, fence; } read[PRETENDED_READS];
    int32_t reads;
    struct PretendedScope { int64_t tag, fence; } scope[PRETENDED_SCOPES];
    int32_t scopes;
    int64_t size[PRETENDED_BUFFERS]; // of the buffer with this number; 0: none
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

// What a read brings, with ANSWERS: one of 16 bytes begins the next answer with its counters, the next two are its ranges and draws.
static int64_t pretended_read(Pretended *d, int64_t bytes) {
    if (d->reads == PRETENDED_READS) return 0;
    struct PretendedRead *r = &d->read[d->reads++];
    if (bytes == 16 && d->played < d->answers) ++d->played;
    struct PretendedAnswer *a = d->played ? &d->answer[d->played - 1] : 0;
    int64_t part = 0;
    if (a && bytes == 16) a->next = 0;
    if (a && a->next < 3) {
        r->words = a->words;
        for (int i = 0; i < a->next; ++i) r->words += a->part[i];
        part = 4 * (int64_t)a->part[a->next++];
    }
    uint32_t *copy = calloc(1, (size_t)bytes + 4); // answers go when new ones come
    if (part) memcpy(copy, r->words, (size_t)(part < bytes ? part : bytes));
    r->words = copy;
    r->bytes = bytes;
    r->fence = d->set[3];
    return d->reads;
}

static int64_t pretended_time(Pretended *d, int64_t *to) {
    for (int i = 0; i < d->scopes; ++i) {
        const struct PretendedScope s = d->scope[i];
        if (s.fence > d->set[4]) continue;
        memmove(d->scope + i, d->scope + i + 1, sizeof s * (size_t)(--d->scopes - i));
        to[0] = s.tag, to[1] = (100 + s.fence % 10) * 1000000, to[2] = s.fence % 23 != 0;
        return 1;
    }
    return 0;
}

static int64_t pretended_call(Pretended *d, int32_t op, int64_t a, int64_t b, const PretendedMore *more) {
    enum { CREATE_BUFFER = 0, DESTROY_BUFFER = 5, CREATE_KERNEL = 9, CREATE_COMPUTE = 10, COMPUTE_UNIFORMS = 17, BUFFER_INFO = 6, READ_BUFFER = 24, READ_SIZE = 32, READ_TAKE = 33, BEGIN_SCOPE = 47, TAKE_TIMES = 49, STATE = 37, CAN = 38, FACT = 39, NAME = 40, LAST_ERROR = 41,
           CREATE_TEXTURE = 64, CREATE_SHADER = 75, CREATE_PIPELINE = 78, WARM = 82, SET_UNIFORMS = 95 };
    if (op == STATE) {
        if (a == 0) return !d->set[5];
        if (a == 6) return !d->set[6];
        return a >= 1 && a <= 4 ? d->set[a] : 0;
    }
    if (op == CAN) return d->set[8];
    if (op == FACT) return a == 0 ? d->set[7] : a == 1 ? d->set[12] : a == 3 ? d->set[10] : a == 4 ? d->set[11] : 0;
    if (op == NAME || op == LAST_ERROR) return (int64_t)(intptr_t)"pretended";
    if (d->set[9] && (op == READ_SIZE || op == READ_TAKE)) {
        if (a < 1 || a > d->reads || !d->read[a - 1].words) return 0;
        const struct PretendedRead r = d->read[a - 1];
        if (op == READ_SIZE) return r.fence <= d->set[4] ? r.bytes : -1;
        if (more && more->data) return memcpy((void *)more->data, r.words, (size_t)more->bytes), more->bytes;
        return 0;
    }
    if (d->set[9] && op == BUFFER_INFO) {
        int64_t *to = (int64_t *)more->data;
        if (a < 1 || a >= PRETENDED_BUFFERS || !d->size[a]) return 0;
        to[0] = d->size[a], to[1] = 1, to[2] = 1;
        return 1;
    }
    if (d->set[9] && op == TAKE_TIMES) return pretended_time(d, (int64_t *)more->data);
    pretended_add(d, (uint64_t)op);
    pretended_add(d, (uint64_t)a);
    if (op == COMPUTE_UNIFORMS || op == SET_UNIFORMS) pretended_bytes(d, (const void *)(intptr_t)b, a >> 32); // b is where they are
    else pretended_add(d, (uint64_t)b);
    if (more) {
        for (int i = 0; more->row && op == CREATE_BUFFER && i < 3; ++i) pretended_add(d, (uint64_t)more->row[i]);
        pretended_bytes(d, more->data, more->data ? more->bytes : 0);
        const int texts = op == CREATE_SHADER ? 6 : op == CREATE_BUFFER || op == CREATE_KERNEL || op == CREATE_COMPUTE || op == CREATE_TEXTURE || op == CREATE_PIPELINE;
        for (int i = 0; i < texts && more->text[i]; ++i) pretended_bytes(d, more->text[i], (int64_t)strlen(more->text[i]));
    }
    if (op == DESTROY_BUFFER) {
        if (a > 0 && a < PRETENDED_BUFFERS) d->size[a] = 0;
        return 0;
    }
    if (!pretended_good(d)) return op == WARM ? 2 : 0;
    if (op == WARM) return 0;
    if (d->set[9] && op == READ_BUFFER) return pretended_read(d, a >> 32);
    if (d->set[9] && op == BEGIN_SCOPE) return d->scopes < PRETENDED_SCOPES ? (d->scope[d->scopes++] = (struct PretendedScope){a, d->set[3]}, 1) : 0;
    if (op == CREATE_BUFFER && d->made + 1 < PRETENDED_BUFFERS) d->size[d->made + 1] = more->row[2];
    return op == CREATE_BUFFER || op == CREATE_KERNEL || op == CREATE_COMPUTE || op == CREATE_TEXTURE || op == CREATE_SHADER || op == CREATE_PIPELINE ? ++d->made : 1;
}

void *pretended_new(void) {
    static int64_t none[8 + 3 * 256 + 128]; // as in DeviceDoor.cpp: a list that takes no command
    Pretended *d = calloc(1, sizeof *d);
    d->list = none;
    d->call = pretended_call;
    d->set[1] = 1;
    d->set[7] = 3;
    d->made = 100;
    d->sum = 1469598103934665603ull;
    return d;
}
void pretended_set(void *d, int32_t what, int64_t value) { ((Pretended *)d)->set[what] = value; }
uint64_t pretended_sum(void *d) { return ((Pretended *)d)->sum; }

void pretended_clear(void *of) {
    Pretended *d = of;
    for (int i = 0; i < d->answers; ++i) free(d->answer[i].words);
    d->answers = d->played = 0;
}
void pretended_answer(void *of, const uint32_t *words, int32_t counters, int32_t ranges, int32_t draws) {
    Pretended *d = of;
    if (d->answers == PRETENDED_ANSWERS) return;
    struct PretendedAnswer *a = &d->answer[d->answers++];
    const size_t n = 4 * (size_t)(counters + ranges + draws);
    a->words = malloc(n + 4);
    memcpy(a->words, words, n);
    a->part[0] = counters, a->part[1] = ranges, a->part[2] = draws, a->next = 0;
}
void *pretended_kernel(int32_t i) { return (void *)(intptr_t)(i + 1); }

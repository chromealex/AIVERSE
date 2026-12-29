// How a module of Fledge calls a graphics device (gpu.fdg): a door is a pointer to a struct that starts with this function.
// A part of the generated C, see WITH_C in tools/fledge/generate.py.
#include <stdint.h>
#include <string.h>

#ifdef NEMI_FLEDGE_PART
#define NEMI_GPU(type, name) static inline type x_nemi_gpu_##name
#else   // `fledge test`
#define NEMI_GPU(type, name) type nemi_gpu_##name
#endif

typedef struct {
    const int64_t *row;       // numbers that describe something
    const void *data;         // bytes to take, or where to put an answer
    int64_t bytes;            // of the data
    const char *text[6];      // sources and a label
} NemiGpuMore;

typedef struct NemiGpuDoor {
    int64_t (*call)(struct NemiGpuDoor *, int32_t op, int64_t a, int64_t b, const NemiGpuMore *);
    int64_t *list;            // of commands, see gpu_list.fdg; one that takes nothing if the device has none
} NemiGpuDoor;

NEMI_GPU(int64_t, ask)(NemiGpuDoor *d, int32_t op, int64_t a, int64_t b) { return d->call(d, op, a, b, 0); }
NEMI_GPU(int64_t, row)(NemiGpuDoor *d, int32_t op, int64_t a, int64_t b, const int64_t *row) {
    const NemiGpuMore more = {.row = row};
    return d->call(d, op, a, b, &more);
}
NEMI_GPU(int64_t, data)(NemiGpuDoor *d, int32_t op, int64_t a, int64_t b, const void *data, int64_t bytes) {
    NemiGpuMore more;   // clearing the rest would take longer than the call
    more.data = data;
    more.bytes = bytes;
    return d->call(d, op, a, b, &more);
}
NEMI_GPU(int64_t, uniforms)(NemiGpuDoor *d, int32_t op, int32_t slot, const void *data, int64_t bytes) {
    return d->call(d, op, (uint32_t)slot | bytes << 32, (int64_t)(intptr_t)data, 0);
}
NEMI_GPU(int64_t, make)(NemiGpuDoor *d, int32_t op, int64_t a, const int64_t *row, const void *data, int64_t bytes, const char *label) {
    const NemiGpuMore more = {.row = row, .data = data, .bytes = bytes, .text = {label}};
    return d->call(d, op, a, 0, &more);
}
NEMI_GPU(int64_t, shader)(NemiGpuDoor *d, int32_t op, const int64_t *row, const char *label, const char *a, const char *b, const char *c,
                        const char *e, const char *f) {
    const NemiGpuMore more = {.row = row, .text = {label, a, b, c, e, f}};
    return d->call(d, op, 0, 0, &more);
}
NEMI_GPU(const char *, text)(NemiGpuDoor *d, int32_t op) { return (const char *)(intptr_t)d->call(d, op, 0, 0, 0); }
NEMI_GPU(int64_t, bits)(float x) {
    uint32_t v;
    memcpy(&v, &x, 4);
    return v;
}
NEMI_GPU(float, float)(int64_t v) {
    const uint32_t w = (uint32_t)v;
    float x;
    memcpy(&x, &w, 4);
    return x;
}
NEMI_GPU(void *, list)(NemiGpuDoor *d) { return d->list; }
NEMI_GPU(int64_t, get)(const int64_t *list, int32_t i) { return list[i]; }
NEMI_GPU(void, set)(int64_t *list, int32_t i, int64_t v) { list[i] = v; }
NEMI_GPU(void, fill)(int64_t to, const void *data, int64_t bytes) { memcpy((void *)(intptr_t)to, data, (size_t)bytes); }
NEMI_GPU(int64_t, address)(void *p) { return (int64_t)(intptr_t)p; }
NEMI_GPU(void *, none)(void) { return 0; }
NEMI_GPU(void *, pointer)(int64_t address) { return (void *)(intptr_t)address; }
NEMI_GPU(int64_t, two)(NemiGpuDoor *d, int32_t op, const int64_t *row, const uint32_t *words, const void *data, int64_t bytes) {
    const NemiGpuMore more = {.row = row, .data = data, .bytes = bytes, .text = {(const char *)words}};
    return d->call(d, op, 0, 0, &more);
}
NEMI_GPU(const char *, name)(NemiGpuDoor *d, int32_t op, int64_t a, int64_t b) { return (const char *)(intptr_t)d->call(d, op, a, b, 0); }
NEMI_GPU(const char *, word)(NemiGpuDoor *d, int32_t op, int64_t a, const char *asked) {
    const NemiGpuMore more = {.text = {asked}};
    return (const char *)(intptr_t)d->call(d, op, a, 0, &more);
}
NEMI_GPU(int64_t, tell)(NemiGpuDoor *d, int32_t op, int64_t a, int64_t b, const char *said) {
    const NemiGpuMore more = {.text = {said}};
    return d->call(d, op, a, b, &more);
}
// Objects with memory of their own that Fledge code owns, see rooms.fdg.
#if defined(NEMI_FLEDGE_PART) || defined(NEMI_FLEDGE_LIBRARY)
typedef struct fl_memory fl_memory;
fl_memory *nemi_fdg_memory_new(int64_t bytes);
fl_memory *nemi_fdg_memory_use(fl_memory *m);
int32_t nemi_fdg_memory_free(fl_memory *m);
#else   // `fledge test` has no such memories: everything is in one
typedef void fl_memory;
#define nemi_fdg_memory_new(bytes) ((void)(bytes), (void *)"")
#define nemi_fdg_memory_use(m) (m)
#define nemi_fdg_memory_free(m) ((void)(m), 1)
#endif
#include <stdlib.h>
typedef struct {
    NemiGpuDoor door;         // whoever asks calls this
    void *answers;            // a function value
    fl_memory *room;
} NemiRoomDoor;

NEMI_GPU(void *, room)(int64_t bytes) { return nemi_fdg_memory_new(bytes); }
NEMI_GPU(void *, room_here)(void) {
    fl_memory *now = nemi_fdg_memory_use(0);
    nemi_fdg_memory_use(now);
    return now;
}
NEMI_GPU(int32_t, room_end)(void *room) { return nemi_fdg_memory_free((fl_memory *)room); }
NEMI_GPU(int64_t, inside)(void *room, void *f, void *door, int64_t a, int64_t b, void *at) {
    fl_memory *before = nemi_fdg_memory_use((fl_memory *)room);
    const int64_t r = ((int64_t (*)(void *, void *, int64_t, int64_t, void *)) * (void **)f)(f, door, a, b, at);
    nemi_fdg_memory_use(before);
    return r;
}
static int64_t nemi_room_answer(NemiGpuDoor *d, int32_t what, int64_t a, int64_t b, const NemiGpuMore *more) {
    NemiRoomDoor *r = (NemiRoomDoor *)d;
    fl_memory *before = nemi_fdg_memory_use(r->room);
    const int64_t v = ((int64_t (*)(void *, int32_t, int64_t, int64_t, void *)) * (void **)r->answers)(
        r->answers, what, a, b, more ? (void *)(intptr_t)more->data : 0);
    nemi_fdg_memory_use(before);
    return v;
}
NEMI_GPU(void *, room_door)(void *room, void *f) {
    NemiRoomDoor *r = (NemiRoomDoor *)calloc(1, sizeof *r);
    if (!r) abort();
    r->door.call = nemi_room_answer;
    r->answers = f;
    r->room = (fl_memory *)room;
    return r;
}
NEMI_GPU(void, room_door_end)(void *door) { free(door); }

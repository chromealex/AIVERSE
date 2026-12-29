// What codecs_apple.fdg, tls_apple.fdg and camera_apple.fdg cannot say with numbers and addresses alone: times, which Apple passes as structs of 24 bytes, and the
// functions that Apple's libraries call. Nothing here needs Apple's headers, so the tests run it on Linux too.
#include <stdint.h>
#if defined(_WIN32) || defined(__EMSCRIPTEN__)
int64_t nemi_system_box_new(int64_t retain, int64_t release) { return 0; }
void nemi_system_box_free(int64_t box) {}
_Bool nemi_system_box_take(int64_t box, int64_t *row) { return 0; }
int64_t nemi_system_box_count(int64_t box) { return 0; }
int64_t nemi_system_box_picture(void) { return 0; }
int64_t nemi_system_box_sample(void) { return 0; }
int64_t nemi_system_media_feed(void) { return 0; }
int32_t nemi_system_media_encode(int64_t f, int64_t session, int64_t image, int64_t time, int64_t duration) { return -1; }
void nemi_system_media_complete(int64_t f, int64_t session) {}
void nemi_system_media_moment(int64_t f, int64_t sample, int64_t *out) {}
int64_t nemi_system_tls_read(void) { return 0; }
int64_t nemi_system_tls_write(void) { return 0; }
void nemi_system_tls_free(int64_t p) {}
double nemi_system_media_double(int64_t f, int64_t object, int64_t selector) { return 0; }
void nemi_system_media_set_time(int64_t f, int64_t object, int64_t selector, int64_t value, int32_t scale) {}
int64_t nemi_system_camera_picture(int64_t room) { return 0; }
#else
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int64_t value;
    int32_t scale;
    uint32_t flags;
    int64_t epoch;
} moment; // CMTime

// Results in the order in which they came, from any thread
typedef struct result {
    struct result *next;
    int64_t row[9];
} result;
typedef struct {
    pthread_mutex_t lock;
    result *first, **last;
    int64_t count;
    void *(*retain)(void *);
    void (*release)(void *);
} box;

#define BOX(n) ((box *)(intptr_t)(n))

int64_t nemi_system_box_new(int64_t retain, int64_t release) {
    box *b = calloc(1, sizeof *b);
    if (!b) return 0;
    pthread_mutex_init(&b->lock, NULL);
    b->last = &b->first;
    b->retain = (void *(*)(void *))(intptr_t)retain;
    b->release = (void (*)(void *))(intptr_t)release;
    return (int64_t)(intptr_t)b;
}

_Bool nemi_system_box_take(int64_t n, int64_t *row) {
    box *b = BOX(n);
    pthread_mutex_lock(&b->lock);
    result *r = b->first;
    if (r) {
        b->first = r->next;
        if (!b->first) b->last = &b->first;
    }
    pthread_mutex_unlock(&b->lock);
    if (r) memcpy(row, r->row, sizeof r->row);
    free(r);
    return r != NULL;
}

void nemi_system_box_free(int64_t n) {
    int64_t row[9];
    while (nemi_system_box_take(n, row))
        if (row[2]) BOX(n)->release((void *)(intptr_t)row[2]);
    pthread_mutex_destroy(&BOX(n)->lock);
    free(BOX(n));
}

int64_t nemi_system_box_count(int64_t n) {
    pthread_mutex_lock(&BOX(n)->lock);
    const int64_t count = BOX(n)->count;
    pthread_mutex_unlock(&BOX(n)->lock);
    return count;
}

static void put(box *b, int32_t status, uint32_t flags, void *object, moment time, moment duration) {
    result *r = malloc(sizeof *r);
    if (!r) return;
    if (object) b->retain(object);
    *r = (result){NULL, {status, flags, (int64_t)(intptr_t)object, time.value, time.scale, time.flags, duration.value, duration.scale, duration.flags}};
    pthread_mutex_lock(&b->lock);
    *b->last = r;
    b->last = &r->next;
    b->count++;
    pthread_mutex_unlock(&b->lock);
}

// VTDecompressionOutputCallback and VTCompressionOutputCallback
static void picture(void *b, void *unused, int32_t status, uint32_t flags, void *image, moment time, moment duration) { put(b, status, flags, image, time, duration); }
static void sample(void *b, void *unused, int32_t status, uint32_t flags, void *coded) {
    const moment none = {0, 0, 0, 0};
    put(b, status, flags, coded, none, none);
}
int64_t nemi_system_box_picture(void) { return (int64_t)(intptr_t)picture; }
int64_t nemi_system_box_sample(void) { return (int64_t)(intptr_t)sample; }

// AudioConverterComplexInputDataProc: gives what `from` describes (codecs_apple.fdg, _fill).
typedef struct {
    uint32_t count;
    struct {
        uint32_t channels, bytes;
        void *data;
    } one;
} buffers; // AudioBufferList
typedef struct {
    int64_t data, bytes, channels, frame, end;
    struct {
        int64_t start;
        uint32_t frames, bytes;
    } about; // AudioStreamPacketDescription
} source;
static int32_t feed(void *converter, uint32_t *packets, buffers *to, void **about, void *self) {
    source *from = self;
    if (about) *about = NULL;
    if (from->bytes <= 0) {
        *packets = 0;
        to->one.bytes = 0;
        to->one.data = NULL;
        return from->end ? 0 : 0x7265656c;
    }
    int64_t give = from->bytes;
    if (from->frame) {
        if (*packets && give > *packets * from->frame) give = *packets * from->frame;
        *packets = (uint32_t)(give / from->frame);
    } else {
        *packets = 1;
        from->about.start = 0;
        from->about.frames = 0;
        from->about.bytes = (uint32_t)give;
        if (about) *about = &from->about;
    }
    to->count = 1;
    to->one.channels = (uint32_t)from->channels;
    to->one.bytes = (uint32_t)give;
    to->one.data = (void *)(intptr_t)from->data;
    from->data += give;
    from->bytes -= give;
    return 0;
}
int64_t nemi_system_media_feed(void) { return (int64_t)(intptr_t)feed; }

// VTCompressionSessionEncodeFrame with times in microseconds
int32_t nemi_system_media_encode(int64_t f, int64_t session, int64_t image, int64_t time, int64_t duration) {
    const moment at = {time, 1000000, 1, 0}, lasts = {duration, 1000000, 1, 0};
    return ((int32_t(*)(void *, void *, moment, moment, void *, void *, uint32_t *))(intptr_t)f)((void *)(intptr_t)session, (void *)(intptr_t)image, at, lasts, NULL, NULL, NULL);
}

// VTCompressionSessionCompleteFrames for all
void nemi_system_media_complete(int64_t f, int64_t session) {
    const moment all = {0, 0, 0, 0};
    ((int32_t(*)(void *, moment))(intptr_t)f)((void *)(intptr_t)session, all);
}

// A function that gives a time: its value, scale and flags
void nemi_system_media_moment(int64_t f, int64_t of, int64_t *out) {
    const moment m = ((moment(*)(void *))(intptr_t)f)((void *)(intptr_t)of);
    out[0] = m.value;
    out[1] = m.scale;
    out[2] = m.flags;
}

// SSLReadFunc and SSLWriteFunc over memory: the first five numbers of tls_apple.fdg
typedef struct {
    int64_t input, left, output, room, size;
} line;
static int32_t tls_read(const void *of, void *to, size_t *bytes) {
    line *l = (line *)of;
    const size_t wanted = *bytes, n = wanted < (size_t)l->left ? wanted : (size_t)l->left;
    if (n) memcpy(to, (const void *)(intptr_t)l->input, n);
    l->input += (int64_t)n;
    l->left -= (int64_t)n;
    *bytes = n;
    return n < wanted ? -9803 : 0; // errSSLWouldBlock
}
static int32_t tls_write(const void *of, const void *from, size_t *bytes) {
    line *l = (line *)of;
    if (l->size + (int64_t)*bytes > l->room) {
        const int64_t room = (l->size + (int64_t)*bytes) * 2;
        void *more = realloc((void *)(intptr_t)l->output, (size_t)room);
        if (!more) {
            *bytes = 0;
            return -9803;
        }
        l->output = (int64_t)(intptr_t)more;
        l->room = room;
    }
    memcpy((char *)(intptr_t)l->output + l->size, from, *bytes);
    l->size += (int64_t)*bytes;
    return 0;
}
int64_t nemi_system_tls_read(void) { return (int64_t)(intptr_t)tls_read; }
int64_t nemi_system_tls_write(void) { return (int64_t)(intptr_t)tls_write; }
void nemi_system_tls_free(int64_t p) { free((void *)(intptr_t)p); }

// ---- for camera_apple.fdg: messages of Objective-C with floats and times
double nemi_system_media_double(int64_t f, int64_t object, int64_t selector) {
    return ((double (*)(void *, void *))(intptr_t)f)((void *)(intptr_t)object, (void *)(intptr_t)selector);
}
void nemi_system_media_set_time(int64_t f, int64_t object, int64_t selector, int64_t value, int32_t scale) {
    const moment t = {value, scale, 1, 0};
    ((void (*)(void *, void *, moment))(intptr_t)f)((void *)(intptr_t)object, (void *)(intptr_t)selector, t);
}

// captureOutput:didOutputSampleBuffer:fromConnection: of the class that camera_apple.fdg makes. An object of it has room for one address: that of a
// function of the host and what goes with it, 0 after the end.
typedef struct {
    void (*picture)(void *self, void *buffer);
    void *self;
} viewer;
static void *(*room_of)(void *);
static void camera_picture(void *self, void *selector, void *output, void *buffer, void *connection) {
    (void)selector;
    (void)output;
    (void)connection;
    const viewer *to = *(viewer *const *)room_of(self);
    if (to) to->picture(to->self, buffer);
}
int64_t nemi_system_camera_picture(int64_t room) { // object_getIndexedIvars
    room_of = (void *(*)(void *))(intptr_t)room;
    return (int64_t)(intptr_t)camera_picture;
}
#endif

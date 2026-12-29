// Written by bind.py from head.c and messages.txt. Do not edit.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#if defined(__APPLE__)
#include <TargetConditionals.h>
#include <dlfcn.h>
#include <objc/message.h>
#include <objc/runtime.h>
typedef struct { double x, y; } Pair;
typedef struct { double x, y, width, height; } Rect;
#if defined(__x86_64__)
#define SEND_RECT objc_msgSend_stret
#else
#define SEND_RECT objc_msgSend
#endif

// An object that a framework has under a name, such as NSPasteboardTypeString; null when this system does not have it.
void *nemi_apple_constant(const char *name) {
    void *const *p = (void *const *)dlsym(RTLD_DEFAULT, name);
    return p ? *p : 0;
}
// A function without arguments, or with one number, that only some of the systems have; -1 when it is not there.
int32_t nemi_apple_ask(const char *name, int32_t a) {
    int32_t (*f)(int32_t) = (int32_t (*)(int32_t))dlsym(RTLD_DEFAULT, name);
    return f ? f(a) : -1;
}
_Bool nemi_apple_is_desktop(void) { return TARGET_OS_OSX; }

// constrainFrameRect:toScreen: of a window that stays where it is put, also beyond all screens
static Rect keep_place(id self, SEL s, Rect frame, id screen) {
    (void)self, (void)s, (void)screen;
    return frame;
}
void nemi_apple_keep_place(void *of) { class_addMethod((Class)of, sel_registerName("constrainFrameRect:toScreen:"), (IMP)keep_place, "{CGRect={CGPoint=dd}{CGSize=dd}}@:{CGRect={CGPoint=dd}{CGSize=dd}}@"); }

// The method of the class above `of`, for a class that adds to it
static struct objc_super above(void *o, void *of) { return (struct objc_super){(id)o, class_getSuperclass((Class)of)}; }
void nemi_apple_super(void *o, void *of, void *s) {
    struct objc_super up = above(o, of);
    ((void (*)(struct objc_super *, SEL))objc_msgSendSuper)(&up, (SEL)s);
}
_Bool nemi_apple_super_yes(void *o, void *of, void *s) {
    struct objc_super up = above(o, of);
    return ((BOOL (*)(struct objc_super *, SEL))objc_msgSendSuper)(&up, (SEL)s);
}
void nemi_apple_super_pair(void *o, void *of, void *s, double x, double y) {
    struct objc_super up = above(o, of);
    ((void (*)(struct objc_super *, SEL, Pair))objc_msgSendSuper)(&up, (SEL)s, (Pair){x, y});
}
void nemi_apple_super_bool(void *o, void *of, void *s, _Bool v) {
    struct objc_super up = above(o, of);
    ((void (*)(struct objc_super *, SEL, BOOL))objc_msgSendSuper)(&up, (SEL)s, v);
}

// An object that lives as long as another one and is found by a name
void nemi_apple_attach(void *o, void *name, void *value) { objc_setAssociatedObject((id)o, name, (id)value, OBJC_ASSOCIATION_RETAIN); }
void *nemi_apple_attached(void *o, void *name) { return (void *)objc_getAssociatedObject((id)o, name); }
void nemi_apple_copy(void *to, const void *from, int64_t n) { memcpy(to, from, (size_t)n); }
_Bool nemi_apple_null(const void *p) { return !p; }
void *nemi_apple_nothing(void) { return 0; }

static id fresh(void *of) { return ((id (*)(Class, SEL))objc_msgSend)((Class)of, sel_registerName("alloc")); }
#define SELECTOR(name) static SEL s; if (!s) s = sel_registerName(name)
void nemi_apple_rate(void *o, float least, float most, float wished) { // CAFrameRateRange
    typedef struct { float least, most, wished; } Range;
    SELECTOR("setPreferredFrameRateRange:");
    ((void (*)(id, SEL, Range))objc_msgSend)((id)o, s, (Range){least, most, wished});
}
int32_t nemi_apple_main(int32_t argc, void *argv, void *of) { // UIApplicationMain, which only the phone has
    int32_t (*start)(int32_t, void *, void *, void *) = (int32_t (*)(int32_t, void *, void *, void *))dlsym(RTLD_DEFAULT, "UIApplicationMain");
    return start ? start(argc, argv, 0, of) : 1;
}

// Calls a block that a framework gave, with a number or an object.
void nemi_apple_answer(void *block, int64_t value) { ((void (**)(void *, int64_t))block)[2](block, value); }

// The side of the engine for web requests (engine/system/http/HttpApple.cpp). `call` is the request that http_send got.
struct NemiAppleHttp {
    _Bool (*redirects)(int64_t call);                                       // whether it may follow the server elsewhere
    _Bool (*accepts)(int64_t call, int32_t status, int64_t size);           // the answer begins; size -1: not known
    void (*header)(int64_t call, const char *name, int64_t name_size, const char *value, int64_t value_size);
    _Bool (*body)(int64_t call, const void *bytes, int64_t size);           // false: no more of it
    void (*ended)(int64_t call, int64_t error, const char *text, int64_t text_size); // once, last; error 0: all came
};
static struct NemiAppleHttp http;
void nemi_apple_set_http(const void *host) { http = *(const struct NemiAppleHttp *)host; }
_Bool nemi_apple_http_redirects(int64_t call) { return http.redirects(call); }
_Bool nemi_apple_http_accepts(int64_t call, int32_t status, int64_t size) { return http.accepts(call, status, size); }
void nemi_apple_http_header(int64_t call, const char *name, int64_t n, const char *value, int64_t m) { http.header(call, name, n, value, m); }
_Bool nemi_apple_http_body(int64_t call, const void *bytes, int64_t size) { return http.body(call, bytes, size); }
void nemi_apple_http_ended(int64_t call, int64_t error, const char *text, int64_t n) { http.ended(call, error, text, n); }

// The side of the engine for plugins (engine/platform/apple/PluginsApple.mm)
struct NemiApplePlugins {
    void (*answered)(int64_t call, _Bool ok, const char *text, int64_t size);
    void *(*call)(void *plugin, void *method, void *args, void *reply); // the reason of an exception, else null
};
static struct NemiApplePlugins plugins;
void nemi_apple_set_plugins(const void *host) { plugins = *(const struct NemiApplePlugins *)host; }
void nemi_apple_plugin_answered(int64_t call, _Bool ok, const char *text, int64_t n) { plugins.answered(call, ok, text, n); }
void *nemi_apple_plugin_call(void *plugin, void *method, void *args, void *reply) { return plugins.call(plugin, method, args, reply); }
// Takes an attached object away: of many threads only one gets it.
extern int objc_sync_enter(void *o), objc_sync_exit(void *o);
void *nemi_apple_claim(void *o, void *name) {
    objc_sync_enter(o);
    id v = objc_getAssociatedObject((id)o, name);
    if (v) {
        ((id (*)(id, SEL))objc_msgSend)(v, sel_registerName("retain"));
        objc_setAssociatedObject((id)o, name, 0, OBJC_ASSOCIATION_RETAIN);
    }
    objc_sync_exit(o);
    return v;
}

// ---- augmented reality: matrices of 4 x 4 numbers and points, which travel in registers for vectors
typedef float Four __attribute__((vector_size(16))); // simd_float4; simd_float3 travels like it
typedef struct { Four columns[4]; } Matrix; // simd_float4x4
typedef struct { double a, b, c, d, x, y; } Affine; // CGAffineTransform
#if defined(__x86_64__)
#define SEND_BIG objc_msgSend_stret
#else
#define SEND_BIG objc_msgSend
#endif
void nemi_apple_transform(void *o, float *row, int32_t at) {
    SELECTOR("transform");
    const Matrix m = ((Matrix (*)(id, SEL))SEND_BIG)((id)o, s);
    if (o) memcpy(row + at, &m, sizeof(m));
}
void nemi_apple_projection(void *o, int64_t orientation, double w, double h, double from, double to, float *row, int32_t at) {
    SELECTOR("projectionMatrixForOrientation:viewportSize:zNear:zFar:");
    const Matrix m = ((Matrix (*)(id, SEL, int64_t, Pair, double, double))SEND_BIG)((id)o, s, orientation, (Pair){w, h}, from, to);
    if (o) memcpy(row + at, &m, sizeof(m));
}
void nemi_apple_picture_place(void *o, int64_t orientation, double w, double h, float *six) {
    SELECTOR("displayTransformForOrientation:viewportSize:");
    const Affine t = ((Affine (*)(id, SEL, int64_t, Pair))SEND_BIG)((id)o, s, orientation, (Pair){w, h});
    const double all[6] = {t.a, t.b, t.c, t.d, t.x, t.y};
    for (int i = 0; i < 6; ++i) six[i] = (float)all[i];
}
void nemi_apple_point(void *o, void *s, float *row, int32_t at) {
    const Four p = ((Four (*)(id, SEL))objc_msgSend)((id)o, (SEL)s);
    for (int i = 0; i < 3; ++i) row[at + i] = p[i];
}
void *nemi_apple_anchor(void *of, const float *place) {
    Matrix m;
    memcpy(&m, place, sizeof(m));
    SELECTOR("initWithTransform:");
    return ((id (*)(id, SEL, Matrix))objc_msgSend)(fresh(of), s, m);
}
// The outline of a plane as pairs x, z; gives how many
int32_t nemi_apple_outline(void *geometry, float *row, int32_t at, int32_t most) {
    static SEL count, points;
    if (!points) count = sel_registerName("boundaryVertexCount"), points = sel_registerName("boundaryVertices");
    const int64_t n = ((int64_t (*)(id, SEL))objc_msgSend)((id)geometry, count);
    const Four *all = ((const Four *(*)(id, SEL))objc_msgSend)((id)geometry, points);
    const int32_t given = !all ? 0 : n < most ? (int32_t)n : most;
    for (int32_t i = 0; i < given; ++i) row[at + 2 * i] = all[i][0], row[at + 2 * i + 1] = all[i][2];
    return given;
}
// The bytes of a CVPixelBuffer, whose functions a framework brought into the program. `sizes` gets width, height and bytes from line to line of the
// picture, or with `planes` those of its first two. False when it is not such a picture; after true `unlock` is due.
static int64_t video(const char *name, void *buffer, size_t plane) {
    int64_t (*f)(void *, size_t) = (int64_t (*)(void *, size_t))dlsym(RTLD_DEFAULT, name);
    return f ? f(buffer, plane) : 0;
}
_Bool nemi_apple_lock(void *buffer, _Bool planes, int64_t format, int32_t *sizes) {
    if (!buffer || (format && (video("CVPixelBufferGetPixelFormatType", buffer, 0) & 0xffffffff) != format)) return 0;
    if (planes && video("CVPixelBufferGetPlaneCount", buffer, 0) < 2) return 0;
    if ((int32_t)video("CVPixelBufferLockBaseAddress", buffer, 1)) return 0;
    const char *const whole[3] = {"CVPixelBufferGetWidth", "CVPixelBufferGetHeight", "CVPixelBufferGetBytesPerRow"};
    const char *const part[3] = {"CVPixelBufferGetWidthOfPlane", "CVPixelBufferGetHeightOfPlane", "CVPixelBufferGetBytesPerRowOfPlane"};
    for (int i = 0; i < (planes ? 6 : 3); ++i) sizes[i] = (int32_t)video((planes ? part : whole)[i % 3], buffer, (size_t)(i / 3));
    return 1;
}
void nemi_apple_unlock(void *buffer) { video("CVPixelBufferUnlockBaseAddress", buffer, 1); }
void *nemi_apple_pixels(void *buffer, _Bool planes, int32_t plane) {
    return (void *)(intptr_t)video(planes ? "CVPixelBufferGetBaseAddressOfPlane" : "CVPixelBufferGetBaseAddress", buffer, (size_t)plane);
}

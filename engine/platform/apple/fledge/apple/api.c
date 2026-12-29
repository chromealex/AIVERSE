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
int64_t nemi_apple_count(void *o) { SELECTOR("count"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_at(void *o, int64_t a0) { SELECTOR("objectAtIndex:"); return (void *)((id (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_apple_list(void) { SELECTOR("array"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)objc_getClass("NSMutableArray"), s); }
void nemi_apple_add(void *o, void *a0) { SELECTOR("addObject:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_value_of(void *o, void *a0) { SELECTOR("objectForKey:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_dictionary_of(void *a0, void *a1) { SELECTOR("dictionaryWithObject:forKey:"); return (void *)((id (*)(id, SEL, id, id))objc_msgSend)((id)objc_getClass("NSDictionary"), s, (id)a0, (id)a1); }
int64_t nemi_apple_utf8(void *o, int64_t a0) { SELECTOR("lengthOfBytesUsingEncoding:"); return ((int64_t (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
int64_t nemi_apple_length(void *o) { SELECTOR("length"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int32_t nemi_apple_unit(void *o, int64_t a0) { SELECTOR("characterAtIndex:"); return (int32_t)((uint16_t (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_apple_joined(void *o, void *a0) { SELECTOR("stringByAppendingPathComponent:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
_Bool nemi_apple_path_exists(void *o, void *a0) { SELECTOR("fileExistsAtPath:"); return (_Bool)((BOOL (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_data(void *a0, int64_t a1) { SELECTOR("dataWithBytes:length:"); return (void *)((id (*)(id, SEL, void *, int64_t))objc_msgSend)((id)objc_getClass("NSData"), s, (void *)a0, (int64_t)a1); }
void *nemi_apple_url(void *a0) { SELECTOR("URLWithString:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)objc_getClass("NSURL"), s, (id)a0); }
_Bool nemi_apple_is_file(void *o) { SELECTOR("isFileURL"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_application(void) { SELECTOR("sharedApplication"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)objc_getClass("NSApplication"), s); }
_Bool nemi_apple_set_policy(void *o, int64_t a0) { SELECTOR("setActivationPolicy:"); return (_Bool)((BOOL (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_apple_set_menu(void *o, void *a0) { SELECTOR("setMainMenu:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_submenu(void *o, void *a0) { SELECTOR("setSubmenu:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_new_menu_item(void *o, void *a0, void *a1, void *a2) { SELECTOR("initWithTitle:action:keyEquivalent:"); return (void *)((id (*)(id, SEL, id, void *, id))objc_msgSend)(fresh(o), s, (id)a0, (void *)a1, (id)a2); }
void nemi_apple_add_item(void *o, void *a0) { SELECTOR("addItem:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_delegate(void *o, void *a0) { SELECTOR("setDelegate:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_activate(void *o, _Bool a0) { SELECTOR("activateIgnoringOtherApps:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
_Bool nemi_apple_is_active(void *o) { SELECTOR("isActive"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_register_defaults(void *o, void *a0) { SELECTOR("registerDefaults:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
_Bool nemi_apple_open_url(void *o, void *a0) { SELECTOR("openURL:"); return (_Bool)((BOOL (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_begin_activity(void *o, int64_t a0, void *a1) { SELECTOR("beginActivityWithOptions:reason:"); return (void *)((id (*)(id, SEL, int64_t, id))objc_msgSend)((id)o, s, (int64_t)a0, (id)a1); }
void nemi_apple_end_activity(void *o, void *a0) { SELECTOR("endActivity:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_timer(double a0, void *a1, void *a2, void *a3, _Bool a4) { SELECTOR("timerWithTimeInterval:target:selector:userInfo:repeats:"); return (void *)((id (*)(id, SEL, double, id, void *, id, BOOL))objc_msgSend)((id)objc_getClass("NSTimer"), s, (double)a0, (id)a1, (void *)a2, (id)a3, (BOOL)a4); }
void nemi_apple_add_timer(void *o, void *a0, void *a1) { SELECTOR("addTimer:forMode:"); ((void (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
void *nemi_apple_new_window(void *o, double a0, double a1, double a2, double a3, int64_t a4, int64_t a5, _Bool a6) { SELECTOR("initWithContentRect:styleMask:backing:defer:"); return (void *)((id (*)(id, SEL, Rect, int64_t, int64_t, BOOL))objc_msgSend)(fresh(o), s, (Rect){a0, a1, a2, a3}, (int64_t)a4, (int64_t)a5, (BOOL)a6); }
void *nemi_apple_new_view(void *o, double a0, double a1, double a2, double a3) { SELECTOR("initWithFrame:"); return (void *)((id (*)(id, SEL, Rect))objc_msgSend)(fresh(o), s, (Rect){a0, a1, a2, a3}); }
void *nemi_apple_new_area(void *o, double a0, double a1, double a2, double a3, int64_t a4, void *a5, void *a6) { SELECTOR("initWithRect:options:owner:userInfo:"); return (void *)((id (*)(id, SEL, Rect, int64_t, id, id))objc_msgSend)(fresh(o), s, (Rect){a0, a1, a2, a3}, (int64_t)a4, (id)a5, (id)a6); }
void nemi_apple_add_area(void *o, void *a0) { SELECTOR("addTrackingArea:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_first_front(void *o) { SELECTOR("orderFrontRegardless"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_center(void *o) { SELECTOR("center"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_hide(void) { SELECTOR("hide"); ((void (*)(id, SEL))objc_msgSend)((id)objc_getClass("NSCursor"), s); }
void nemi_apple_unhide(void) { SELECTOR("unhide"); ((void (*)(id, SEL))objc_msgSend)((id)objc_getClass("NSCursor"), s); }
void nemi_apple_set_least_size(void *o, double a0, double a1) { SELECTOR("setContentMinSize:"); ((void (*)(id, SEL, Pair))objc_msgSend)((id)o, s, (Pair){a0, a1}); }
void nemi_apple_set_aspect(void *o, double a0, double a1) { SELECTOR("setContentAspectRatio:"); ((void (*)(id, SEL, Pair))objc_msgSend)((id)o, s, (Pair){a0, a1}); }
void nemi_apple_set_behavior(void *o, int64_t a0) { SELECTOR("setCollectionBehavior:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_apple_set_title(void *o, void *a0) { SELECTOR("setTitle:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_released(void *o, _Bool a0) { SELECTOR("setReleasedWhenClosed:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_set_moves(void *o, _Bool a0) { SELECTOR("setAcceptsMouseMovedEvents:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_set_background(void *o, void *a0) { SELECTOR("setBackgroundColor:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_color(double a0, double a1, double a2, double a3) { SELECTOR("colorWithSRGBRed:green:blue:alpha:"); return (void *)((id (*)(id, SEL, double, double, double, double))objc_msgSend)((id)objc_getClass("NSColor"), s, (double)a0, (double)a1, (double)a2, (double)a3); }
void nemi_apple_set_view(void *o, void *a0) { SELECTOR("setContentView:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_content_view(void *o) { SELECTOR("contentView"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
Rect nemi_apple_frame(void *o) { SELECTOR("frame"); return ((Rect (*)(id, SEL))SEND_RECT)((id)o, s); }
Rect nemi_apple_visible_frame(void *o) { SELECTOR("visibleFrame"); return ((Rect (*)(id, SEL))SEND_RECT)((id)o, s); }
Rect nemi_apple_bounds(void *o) { SELECTOR("bounds"); return ((Rect (*)(id, SEL))SEND_RECT)((id)o, s); }
void nemi_apple_set_origin(void *o, double a0, double a1) { SELECTOR("setFrameOrigin:"); ((void (*)(id, SEL, Pair))objc_msgSend)((id)o, s, (Pair){a0, a1}); }
void nemi_apple_set_frame(void *o, double a0, double a1, double a2, double a3, _Bool a4) { SELECTOR("setFrame:display:"); ((void (*)(id, SEL, Rect, BOOL))objc_msgSend)((id)o, s, (Rect){a0, a1, a2, a3}, (BOOL)a4); }
void nemi_apple_order_back(void *o, void *a0) { SELECTOR("orderBack:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_order_front(void *o, void *a0) { SELECTOR("makeKeyAndOrderFront:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
_Bool nemi_apple_make_first(void *o, void *a0) { SELECTOR("makeFirstResponder:"); return (_Bool)((BOOL (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_toggle_fullscreen(void *o, void *a0) { SELECTOR("toggleFullScreen:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
int64_t nemi_apple_style(void *o) { SELECTOR("styleMask"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_is_miniaturized(void *o) { SELECTOR("isMiniaturized"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_is_visible(void *o) { SELECTOR("isVisible"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_window_of(void *o) { SELECTOR("window"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_screen_of(void *o) { SELECTOR("screen"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_scale_of(void *o) { SELECTOR("backingScaleFactor"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_layer_of(void *o) { SELECTOR("layer"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_set_layer_scale(void *o, double a0) { SELECTOR("setContentsScale:"); ((void (*)(id, SEL, double))objc_msgSend)((id)o, s, (double)a0); }
void nemi_apple_set_wants_layer(void *o, _Bool a0) { SELECTOR("setWantsLayer:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_set_redraw(void *o, int64_t a0) { SELECTOR("setLayerContentsRedrawPolicy:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_apple_set_sync(void *o, _Bool a0) { SELECTOR("setDisplaySyncEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
Rect nemi_apple_safe_insets(void *o) { SELECTOR("safeAreaInsets"); return ((Rect (*)(id, SEL))SEND_RECT)((id)o, s); }
void nemi_apple_add_cursor_area(void *o, double a0, double a1, double a2, double a3, void *a4) { SELECTOR("addCursorRect:cursor:"); ((void (*)(id, SEL, Rect, id))objc_msgSend)((id)o, s, (Rect){a0, a1, a2, a3}, (id)a4); }
void nemi_apple_renew_cursors(void *o, void *a0) { SELECTOR("invalidateCursorRectsForView:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
Pair nemi_apple_place_of(void *o) { SELECTOR("locationInWindow"); return ((Pair (*)(id, SEL))objc_msgSend)((id)o, s); }
Pair nemi_apple_place_in(void *o, double a0, double a1, void *a2) { SELECTOR("convertPoint:fromView:"); return ((Pair (*)(id, SEL, Pair, id))objc_msgSend)((id)o, s, (Pair){a0, a1}, (id)a2); }
int64_t nemi_apple_flags(void *o) { SELECTOR("modifierFlags"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_delta_x(void *o) { SELECTOR("deltaX"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_delta_y(void *o) { SELECTOR("deltaY"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_scroll_x(void *o) { SELECTOR("scrollingDeltaX"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_scroll_y(void *o) { SELECTOR("scrollingDeltaY"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_is_precise(void *o) { SELECTOR("hasPreciseScrollingDeltas"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_magnification(void *o) { SELECTOR("magnification"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
int32_t nemi_apple_key_code(void *o) { SELECTOR("keyCode"); return (int32_t)((uint16_t (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_is_repeat(void *o) { SELECTOR("isARepeat"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_characters(void *o) { SELECTOR("characters"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_new_bitmap(void *o, void *a0, int64_t a1, int64_t a2, int64_t a3, int64_t a4, _Bool a5, _Bool a6, void *a7, int64_t a8, int64_t a9, int64_t a10) { SELECTOR("initWithBitmapDataPlanes:pixelsWide:pixelsHigh:bitsPerSample:samplesPerPixel:hasAlpha:isPlanar:colorSpaceName:bitmapFormat:bytesPerRow:bitsPerPixel:"); return (void *)((id (*)(id, SEL, void *, int64_t, int64_t, int64_t, int64_t, BOOL, BOOL, id, int64_t, int64_t, int64_t))objc_msgSend)(fresh(o), s, (void *)a0, (int64_t)a1, (int64_t)a2, (int64_t)a3, (int64_t)a4, (BOOL)a5, (BOOL)a6, (id)a7, (int64_t)a8, (int64_t)a9, (int64_t)a10); }
void *nemi_apple_bitmap_data(void *o) { SELECTOR("bitmapData"); return ((void * (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_new_image(void *o, double a0, double a1) { SELECTOR("initWithSize:"); return (void *)((id (*)(id, SEL, Pair))objc_msgSend)(fresh(o), s, (Pair){a0, a1}); }
void nemi_apple_add_picture(void *o, void *a0) { SELECTOR("addRepresentation:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_new_cursor(void *o, void *a0, double a1, double a2) { SELECTOR("initWithImage:hotSpot:"); return (void *)((id (*)(id, SEL, id, Pair))objc_msgSend)(fresh(o), s, (id)a0, (Pair){a1, a2}); }
void *nemi_apple_text_of_kind(void *o, void *a0) { SELECTOR("stringForType:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
int64_t nemi_apple_clear(void *o) { SELECTOR("clearContents"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_set_text(void *o, void *a0, void *a1) { SELECTOR("setString:forType:"); return (_Bool)((BOOL (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
_Bool nemi_apple_set_data(void *o, void *a0, void *a1) { SELECTOR("setData:forType:"); return (_Bool)((BOOL (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
_Bool nemi_apple_is_speaking(void *o) { SELECTOR("isSpeaking"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_stop_speaking(void *o, int64_t a0) { SELECTOR("stopSpeakingAtBoundary:"); return (_Bool)((BOOL (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void *nemi_apple_utterance(void *a0) { SELECTOR("speechUtteranceWithString:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)objc_getClass("AVSpeechUtterance"), s, (id)a0); }
void *nemi_apple_voice(void *a0) { SELECTOR("voiceWithLanguage:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)objc_getClass("AVSpeechSynthesisVoice"), s, (id)a0); }
void nemi_apple_set_voice(void *o, void *a0) { SELECTOR("setVoice:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_speak(void *o, void *a0) { SELECTOR("speakUtterance:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
_Bool nemi_apple_voice_over(void *o) { SELECTOR("isVoiceOverEnabled"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_allowed(void *a0) { SELECTOR("authorizationStatusForMediaType:"); return ((int64_t (*)(id, SEL, id))objc_msgSend)((id)objc_getClass("AVCaptureDevice"), s, (id)a0); }
void nemi_apple_ask_for(void *a0, void *a1) { SELECTOR("requestAccessForMediaType:completionHandler:"); ((void (*)(id, SEL, id, id))objc_msgSend)((id)objc_getClass("AVCaptureDevice"), s, (id)a0, (id)a1); }
_Bool nemi_apple_is_pressed(void *o) { SELECTOR("isPressed"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
float nemi_apple_value(void *o) { SELECTOR("value"); return ((float (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_name_of(void *o) { SELECTOR("vendorName"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_new_phone_window(void *o, void *a0) { SELECTOR("initWithWindowScene:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)(fresh(o), s, (id)a0); }
void *nemi_apple_new_recognizer(void *o, void *a0, void *a1) { SELECTOR("initWithTarget:action:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)(fresh(o), s, (id)a0, (void *)a1); }
void nemi_apple_add_recognizer(void *o, void *a0) { SELECTOR("addGestureRecognizer:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_scrolls(void *o, int64_t a0) { SELECTOR("setAllowedScrollTypesMask:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_apple_set_touches(void *o, void *a0) { SELECTOR("setAllowedTouchTypes:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_many_touches(void *o, _Bool a0) { SELECTOR("setMultipleTouchEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_set_content_scale(void *o, double a0) { SELECTOR("setContentScaleFactor:"); ((void (*)(id, SEL, double))objc_msgSend)((id)o, s, (double)a0); }
double nemi_apple_native_scale(void *o) { SELECTOR("nativeScale"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
Pair nemi_apple_place_of_touch(void *o, void *a0) { SELECTOR("locationInView:"); return ((Pair (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
Pair nemi_apple_moved_by(void *o, void *a0) { SELECTOR("translationInView:"); return ((Pair (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_moved_by(void *o, double a0, double a1, void *a2) { SELECTOR("setTranslation:inView:"); ((void (*)(id, SEL, Pair, id))objc_msgSend)((id)o, s, (Pair){a0, a1}, (id)a2); }
int64_t nemi_apple_touch_type(void *o) { SELECTOR("type"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_buttons(void *o) { SELECTOR("buttonMask"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_hid_code(void *o) { SELECTOR("keyCode"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_is_first(void *o) { SELECTOR("isFirstResponder"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_become_first(void *o) { SELECTOR("becomeFirstResponder"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_resign_first(void *o) { SELECTOR("resignFirstResponder"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_observe(void *o, void *a0, void *a1, void *a2, void *a3) { SELECTOR("addObserver:selector:name:object:"); ((void (*)(id, SEL, id, void *, id, id))objc_msgSend)((id)o, s, (id)a0, (void *)a1, (id)a2, (id)a3); }
Rect nemi_apple_rect_of(void *o) { SELECTOR("CGRectValue"); return ((Rect (*)(id, SEL))SEND_RECT)((id)o, s); }
Rect nemi_apple_rect_from(void *o, double a0, double a1, double a2, double a3, void *a4) { SELECTOR("convertRect:fromCoordinateSpace:"); return ((Rect (*)(id, SEL, Rect, id))SEND_RECT)((id)o, s, (Rect){a0, a1, a2, a3}, (id)a4); }
void *nemi_apple_display_link(void *a0, void *a1) { SELECTOR("displayLinkWithTarget:selector:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)objc_getClass("CADisplayLink"), s, (id)a0, (void *)a1); }
void nemi_apple_add_link(void *o, void *a0, void *a1) { SELECTOR("addToRunLoop:forMode:"); ((void (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
void nemi_apple_set_paused(void *o, _Bool a0) { SELECTOR("setPaused:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_layout_now(void *o) { SELECTOR("layoutIfNeeded"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_set_scene(void *o, void *a0) { SELECTOR("setWindowScene:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_root(void *o, void *a0) { SELECTOR("setRootViewController:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_show_window(void *o) { SELECTOR("makeKeyAndVisible"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_later(void *o, void *a0, void *a1, _Bool a2) { SELECTOR("performSelectorOnMainThread:withObject:waitUntilDone:"); ((void (*)(id, SEL, void *, id, BOOL))objc_msgSend)((id)o, s, (void *)a0, (id)a1, (BOOL)a2); }
_Bool nemi_apple_answers(void *o, void *a0) { SELECTOR("respondsToSelector:"); return (_Bool)((BOOL (*)(id, SEL, void *))objc_msgSend)((id)o, s, (void *)a0); }
void *nemi_apple_number_of(_Bool a0) { SELECTOR("numberWithBool:"); return (void *)((id (*)(id, SEL, BOOL))objc_msgSend)((id)objc_getClass("NSNumber"), s, (BOOL)a0); }
void nemi_apple_put(void *o, void *a0, void *a1) { SELECTOR("setObject:forKeyedSubscript:"); ((void (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
_Bool nemi_apple_open_in_place(void *o) { SELECTOR("openInPlace"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_give_url(void *o, void *a0, void *a1, void *a2) { SELECTOR("application:openURL:options:"); return (_Bool)((BOOL (*)(id, SEL, id, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1, (id)a2); }
_Bool nemi_apple_give_activity(void *o, void *a0, void *a1, void *a2) { SELECTOR("application:continueUserActivity:restorationHandler:"); return (_Bool)((BOOL (*)(id, SEL, id, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1, (id)a2); }
void nemi_apple_open_outside(void *o, void *a0, void *a1, void *a2) { SELECTOR("openURL:options:completionHandler:"); ((void (*)(id, SEL, id, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1, (id)a2); }
void nemi_apple_paste(void *o, void *a0) { SELECTOR("setString:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_paste_data(void *o, void *a0, void *a1) { SELECTOR("setData:forPasteboardType:"); ((void (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
_Bool nemi_apple_contains(void *o, void *a0) { SELECTOR("containsObject:"); return (_Bool)((BOOL (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_only(void *o, _Bool a0) { SELECTOR("setPlaysHapticsOnly:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_set_shutdown(void *o, _Bool a0) { SELECTOR("setAutoShutdownEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
_Bool nemi_apple_start_engine(void *o, void *a0) { SELECTOR("startAndReturnError:"); return (_Bool)((BOOL (*)(id, SEL, void *))objc_msgSend)((id)o, s, (void *)a0); }
void *nemi_apple_new_engine(void *o, void *a0) { SELECTOR("initAndReturnError:"); return (void *)((id (*)(id, SEL, void *))objc_msgSend)(fresh(o), s, (void *)a0); }
void *nemi_apple_engine_for(void *o, void *a0) { SELECTOR("createEngineWithLocality:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_new_parameter(void *o, void *a0, float a1) { SELECTOR("initWithParameterID:value:"); return (void *)((id (*)(id, SEL, id, float))objc_msgSend)(fresh(o), s, (id)a0, (float)a1); }
void *nemi_apple_new_change(void *o, void *a0, float a1, double a2) { SELECTOR("initWithParameterID:value:relativeTime:"); return (void *)((id (*)(id, SEL, id, float, double))objc_msgSend)(fresh(o), s, (id)a0, (float)a1, (double)a2); }
void *nemi_apple_new_event(void *o, void *a0, void *a1, double a2, double a3) { SELECTOR("initWithEventType:parameters:relativeTime:duration:"); return (void *)((id (*)(id, SEL, id, id, double, double))objc_msgSend)(fresh(o), s, (id)a0, (id)a1, (double)a2, (double)a3); }
void *nemi_apple_new_pattern(void *o, void *a0, void *a1, void *a2) { SELECTOR("initWithEvents:parameters:error:"); return (void *)((id (*)(id, SEL, id, id, void *))objc_msgSend)(fresh(o), s, (id)a0, (id)a1, (void *)a2); }
void *nemi_apple_looped_player(void *o, void *a0, void *a1) { SELECTOR("createAdvancedPlayerWithPattern:error:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void *nemi_apple_player_of(void *o, void *a0, void *a1) { SELECTOR("createPlayerWithPattern:error:"); return (void *)((id (*)(id, SEL, id, void *))objc_msgSend)((id)o, s, (id)a0, (void *)a1); }
void nemi_apple_set_loop(void *o, _Bool a0) { SELECTOR("setLoopEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
_Bool nemi_apple_play(void *o, double a0, void *a1) { SELECTOR("startAtTime:error:"); return (_Bool)((BOOL (*)(id, SEL, double, void *))objc_msgSend)((id)o, s, (double)a0, (void *)a1); }
_Bool nemi_apple_stop_player(void *o, double a0, void *a1) { SELECTOR("stopAtTime:error:"); return (_Bool)((BOOL (*)(id, SEL, double, void *))objc_msgSend)((id)o, s, (double)a0, (void *)a1); }
_Bool nemi_apple_change(void *o, void *a0, double a1, void *a2) { SELECTOR("sendParameters:atTime:error:"); return (_Bool)((BOOL (*)(id, SEL, id, double, void *))objc_msgSend)((id)o, s, (id)a0, (double)a1, (void *)a2); }
_Bool nemi_apple_has_haptics(void *o) { SELECTOR("supportsHaptics"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_end_engine(void *o, void *a0) { SELECTOR("stopWithCompletionHandler:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_request(void *a0, int64_t a1, double a2) { SELECTOR("requestWithURL:cachePolicy:timeoutInterval:"); return (void *)((id (*)(id, SEL, id, int64_t, double))objc_msgSend)((id)objc_getClass("NSMutableURLRequest"), s, (id)a0, (int64_t)a1, (double)a2); }
void nemi_apple_set_method(void *o, void *a0) { SELECTOR("setHTTPMethod:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_header(void *o, void *a0, void *a1) { SELECTOR("setValue:forHTTPHeaderField:"); ((void (*)(id, SEL, id, id))objc_msgSend)((id)o, s, (id)a0, (id)a1); }
void nemi_apple_set_body(void *o, void *a0) { SELECTOR("setHTTPBody:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_cookies(void *o, _Bool a0) { SELECTOR("setHTTPShouldSetCookies:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_set_credentials(void *o, void *a0) { SELECTOR("setURLCredentialStorage:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_cache(void *o, void *a0) { SELECTOR("setURLCache:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_most_time(void *o, double a0) { SELECTOR("setTimeoutIntervalForResource:"); ((void (*)(id, SEL, double))objc_msgSend)((id)o, s, (double)a0); }
void *nemi_apple_session(void *a0, void *a1, void *a2) { SELECTOR("sessionWithConfiguration:delegate:delegateQueue:"); return (void *)((id (*)(id, SEL, id, id, id))objc_msgSend)((id)objc_getClass("NSURLSession"), s, (id)a0, (id)a1, (id)a2); }
void *nemi_apple_data_task(void *o, void *a0) { SELECTOR("dataTaskWithRequest:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_set_note(void *o, void *a0) { SELECTOR("setTaskDescription:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_note(void *o) { SELECTOR("taskDescription"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_as_number(void *o) { SELECTOR("longLongValue"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_expected(void *o) { SELECTOR("expectedContentLength"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_status(void *o) { SELECTOR("statusCode"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_header(void *o, void *a0) { SELECTOR("objectForKey:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void *nemi_apple_bytes(void *o) { SELECTOR("bytes"); return ((void * (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_error_code(void *o) { SELECTOR("code"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_cancel(void *o) { SELECTOR("cancel"); ((void (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_info(void *o, void *a0) { SELECTOR("objectForInfoDictionaryKey:"); return (void *)((id (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
_Bool nemi_apple_conforms(void *o, void *a0) { SELECTOR("conformsToProtocol:"); return (_Bool)((BOOL (*)(id, SEL, void *))objc_msgSend)((id)o, s, (void *)a0); }
void *nemi_apple_new_object(void *o) { SELECTOR("new"); return (void *)((id (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_of_json(void *a0, int64_t a1, void *a2) { SELECTOR("JSONObjectWithData:options:error:"); return (void *)((id (*)(id, SEL, id, int64_t, void *))objc_msgSend)((id)objc_getClass("NSJSONSerialization"), s, (id)a0, (int64_t)a1, (void *)a2); }
void *nemi_apple_json(void *a0, int64_t a1, void *a2) { SELECTOR("dataWithJSONObject:options:error:"); return (void *)((id (*)(id, SEL, id, int64_t, void *))objc_msgSend)((id)objc_getClass("NSJSONSerialization"), s, (id)a0, (int64_t)a1, (void *)a2); }
void *nemi_apple_long_of(int64_t a0) { SELECTOR("numberWithLongLong:"); return (void *)((id (*)(id, SEL, int64_t))objc_msgSend)((id)objc_getClass("NSNumber"), s, (int64_t)a0); }
_Bool nemi_apple_is_key(void *o) { SELECTOR("isKeyWindow"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_new_text(void *o, void *a0, int64_t a1) { SELECTOR("initWithData:encoding:"); return (void *)((id (*)(id, SEL, id, int64_t))objc_msgSend)(fresh(o), s, (id)a0, (int64_t)a1); }
_Bool nemi_apple_is_supported(void *o) { SELECTOR("isSupported"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_can_see(void *o, int64_t a0) { SELECTOR("supportsFrameSemantics:"); return (_Bool)((BOOL (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_apple_set_seen(void *o, int64_t a0) { SELECTOR("setFrameSemantics:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_apple_set_planes(void *o, int64_t a0) { SELECTOR("setPlaneDetection:"); ((void (*)(id, SEL, int64_t))objc_msgSend)((id)o, s, (int64_t)a0); }
void nemi_apple_set_light(void *o, _Bool a0) { SELECTOR("setLightEstimationEnabled:"); ((void (*)(id, SEL, BOOL))objc_msgSend)((id)o, s, (BOOL)a0); }
void nemi_apple_run_session(void *o, void *a0, int64_t a1) { SELECTOR("runWithConfiguration:options:"); ((void (*)(id, SEL, id, int64_t))objc_msgSend)((id)o, s, (id)a0, (int64_t)a1); }
void nemi_apple_add_anchor(void *o, void *a0) { SELECTOR("addAnchor:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
void nemi_apple_remove_anchor(void *o, void *a0) { SELECTOR("removeAnchor:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
double nemi_apple_taken_at(void *o) { SELECTOR("timestamp"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_tracking(void *o) { SELECTOR("trackingState"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_brightness(void *o) { SELECTOR("ambientIntensity"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
double nemi_apple_warmth(void *o) { SELECTOR("ambientColorTemperature"); return ((double (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_picture(void *o) { SELECTOR("capturedImage"); return ((void * (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_depth_map(void *o) { SELECTOR("depthMap"); return ((void * (*)(id, SEL))objc_msgSend)((id)o, s); }
void *nemi_apple_sureness(void *o) { SELECTOR("confidenceMap"); return ((void * (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_alignment(void *o) { SELECTOR("alignment"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_class_of_plane(void *o) { SELECTOR("classification"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
float nemi_apple_wide(void *o) { SELECTOR("width"); return ((float (*)(id, SEL))objc_msgSend)((id)o, s); }
float nemi_apple_high(void *o) { SELECTOR("height"); return ((float (*)(id, SEL))objc_msgSend)((id)o, s); }
_Bool nemi_apple_is_tracked(void *o) { SELECTOR("isTracked"); return (_Bool)((BOOL (*)(id, SEL))objc_msgSend)((id)o, s); }
int64_t nemi_apple_orientation(void *o) { SELECTOR("interfaceOrientation"); return ((int64_t (*)(id, SEL))objc_msgSend)((id)o, s); }
void nemi_apple_remove(void *o, void *a0) { SELECTOR("removeObjectForKey:"); ((void (*)(id, SEL, id))objc_msgSend)((id)o, s, (id)a0); }
#endif

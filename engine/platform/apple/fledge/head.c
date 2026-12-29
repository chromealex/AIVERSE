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

// The side of the engine for web requests (engine/pack/http/HttpApple.cpp). `call` is the request that http_send got.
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

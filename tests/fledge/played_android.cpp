// See played_android.h. The names are those of libandroid, libEGL, libGLESv3 and liblog.
#include "played_android.h"
#include <cstring>

#define API extern "C" __attribute__((visibility("default")))
PlayedPhone& phone() {
    static PlayedPhone p;
    return p;
}
namespace {
std::string n(const void* p) { return std::to_string(reinterpret_cast<intptr_t>(p)); }
std::string n(int64_t v) { return std::to_string(v); }
std::string list(const int* a) {
    std::string out;
    while (*a != 0x3038) out += n(int64_t(*a++)) + " ";
    return out;
}
struct Open {
    const PlayedPhone::File* file;
    int64_t at = 0;
};
void* handle(intptr_t v) { return reinterpret_cast<void*>(v); }
}

API int __android_log_write(int kind, const char* tag, const char* text) {
    auto& p = phone();
    const std::lock_guard<std::mutex> only(p.lock);
    p.logged.push_back(std::to_string(kind) + " " + tag + ": " + text);
    return 1;
}

API int __system_property_get(const char* name, char* out) {
    std::strcpy(out, std::strcmp(name, "debug.nemi.args") == 0 ? phone().arguments.c_str() : "");
    return int(std::strlen(out));
}

API int ANativeWindow_getWidth(void*) { return phone().bufferWidth ? phone().bufferWidth : phone().width; }
API int ANativeWindow_getHeight(void*) { return phone().bufferHeight ? phone().bufferHeight : phone().height; }
API int ANativeWindow_setBuffersGeometry(void* w, int width, int height, int format) {
    phone().line("buffers " + n(w) + " " + n(int64_t(width)) + " " + n(int64_t(height)) + " " + n(int64_t(format)));
    phone().bufferWidth = width;
    phone().bufferHeight = height;
    return 0;
}
API void* AConfiguration_new() { return handle(71); }
API void AConfiguration_delete(void* c) { phone().line("configuration away " + n(c)); }
API void AConfiguration_fromAssetManager(void* c, void* assets) { phone().line("configuration " + n(c) + " of " + n(assets)); }
API int AConfiguration_getDensity(void*) { return phone().density; }

API void* eglGetDisplay(void* of) { phone().line("display " + n(of)); return handle(11); }
API unsigned eglInitialize(void* d, int*, int*) { phone().line("initialize " + n(d)); return 1; }
API unsigned eglTerminate(void* d) { phone().line("terminate " + n(d)); return 1; }
API unsigned eglChooseConfig(void* d, const int* wish, void** out, int room, int* count) {
    phone().line("config " + n(d) + ": " + list(wish) + "room " + n(int64_t(room)));
    *count = phone().noConfig > 0 ? 0 : 1;
    if (phone().noConfig-- > 0) return 1;
    *out = handle(12);
    return 1;
}
API void* eglCreateContext(void* d, void* config, void* shared, const int* wish) {
    phone().line("context " + n(d) + " " + n(config) + " " + n(shared) + ": " + list(wish));
    return handle(13);
}
API unsigned eglDestroyContext(void* d, void* c) { phone().line("context away " + n(d) + " " + n(c)); return 1; }
API const char* eglQueryString(void*, int what) { return what == 0x3055 ? phone().extensions.c_str() : ""; }
API unsigned eglMakeCurrent(void* d, void* draw, void* read, void* c) {
    phone().line("current " + n(d) + " " + n(draw) + " " + n(read) + " " + n(c));
    return !(draw && phone().noCurrent-- > 0);
}
API void* eglCreateWindowSurface(void* d, void* config, void* window, const int*) {
    static intptr_t count = 20;
    phone().line("surface " + n(d) + " " + n(config) + " " + n(window));
    return handle(++count);
}
API unsigned eglDestroySurface(void* d, void* s) { phone().line("surface away " + n(d) + " " + n(s)); return 1; }
API unsigned eglQuerySurface(void*, void*, int what, int* out) {
    *out = what == 0x3057 ? ANativeWindow_getWidth(nullptr) : what == 0x3056 ? ANativeWindow_getHeight(nullptr) : -1;
    return 1;
}
API unsigned eglSwapInterval(void* d, int frames) { phone().line("interval " + n(d) + " " + n(int64_t(frames))); return 1; }
API unsigned eglSwapBuffers(void* d, void* s) { phone().line("show " + n(d) + " " + n(s)); return 1; }
API const char* glGetString(unsigned what) { return what == 0x1F01 ? phone().gpu.c_str() : ""; }

API void* AAssetManager_open(void* manager, const char* path, int mode) {
    phone().line("open " + n(manager) + " " + path + " " + n(int64_t(mode)));
    for (const auto& f : phone().files)
        if (f.path == path) return new Open{&f};
    return nullptr;
}
API void AAsset_close(Open* a) { phone().line("close " + a->file->path); delete a; }
API int64_t AAsset_getLength64(Open* a) { return int64_t(a->file->bytes.size()); }
API long AAsset_getLength(Open* a) { return long(a->file->bytes.size()); }
API const void* AAsset_getBuffer(Open* a) { return !a->file->readable ? nullptr : a->file->mapped ? a->file->mapped : a->file->bytes.data(); }
API int AAsset_isAllocated(Open* a) { return a->file->mapped ? 0 : 1; }
API int64_t AAsset_seek64(Open* a, int64_t to, int from) {
    phone().line("seek " + n(to) + " " + n(int64_t(from)));
    return a->at = to;
}
API int AAsset_read(Open* a, void* to, size_t bytes) {
    phone().line("read " + n(int64_t(bytes)));
    std::memcpy(to, a->file->bytes.data() + a->at, bytes);
    a->at += int64_t(bytes);
    return int(bytes);
}
API int madvise(void* from, size_t bytes, int what) {   // instead of the one of the system: what the game gives back
    for (const auto& f : phone().files)
        if (f.mapped && from >= f.mapped && from < f.mapped + f.bytes.size())
            phone().line("back " + f.path + " " + n(int64_t(static_cast<char*>(from) - f.mapped)) + " " + n(int64_t(bytes)) + " " + n(int64_t(what)));
    return 0;
}

API int AInputQueue_getEvent(void*, void** out) {
    auto& p = phone();
    const std::lock_guard<std::mutex> only(p.lock);
    if (p.next >= p.events.size()) return -1;
    *out = &p.events[p.next++];
    return 0;
}
API int AInputQueue_preDispatchEvent(void*, PlayedPhone::Event* e) { return e->early; }
API void AInputQueue_finishEvent(void* q, PlayedPhone::Event* e, int handled) {
    phone().line("finish " + n(q) + " " + n(int64_t(e->kind)) + " " + n(int64_t(e->code)) + " " + n(int64_t(handled)));
}
API int AInputEvent_getType(PlayedPhone::Event* e) { return e->kind; }
API int AKeyEvent_getKeyCode(PlayedPhone::Event* e) { return e->code; }

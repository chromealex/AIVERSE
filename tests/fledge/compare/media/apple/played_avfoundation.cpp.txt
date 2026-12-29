// AVFoundation and the runtime of Objective-C, played for tests/fledge/apple_camera.cpp: cameras, formats and pictures made from the seed, notes of
// everything that changes something, and a refusal at the call that the test names. Only for x86-64: objc_msgSend answers in a register for numbers
// and in one for floats at once, and finds a time behind the registers.
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#define API extern "C" __attribute__((visibility("default")))

namespace {

struct Time {
    int64_t value;
    int32_t scale;
    uint32_t flags;
    int64_t epoch;
};
struct Thing {
    std::string kind, text;
    int count = 1;
    bool pooled = false;
    std::vector<Thing*> items;
    int width = 0, height = 0, place = 0;
    double least = 0, most = 0;
    Thing *active = nullptr, *viewer = nullptr;
    bool running = false;
    void* room[4] = {};   // of a viewer
    void* call = nullptr;
    uint32_t code = 0;
    std::vector<uint8_t> data;
    int line[2] = {};
    Time time{};
};

uint64_t g_sum;
uint32_t g_random;
int g_call, g_failAt, g_living, g_pools;
std::string g_notes;
bool g_say;
std::vector<Thing*> g_cameras, g_pooled;
Thing *g_session, *g_output, *g_class, *g_made;

void note(const std::string& s) {
    for (const char c : s) g_sum = (g_sum ^ uint8_t(c)) * 0x100000001b3ull;
    if (g_say) g_notes += s + "\n";
}
uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}
bool fails() { return ++g_call == g_failAt; }
Thing* thing(const char* kind, std::string text = "") {
    auto* t = new Thing;
    t->kind = kind;
    t->text = std::move(text);
    ++g_living;
    return t;
}
void drop(Thing* t) {
    if (!t || --t->count > 0) return;
    for (Thing* i : t->items) drop(i);
    if (t == g_session) g_session = nullptr;
    if (t == g_output) g_output = nullptr;
    --g_living;
    delete t;
}
Thing* keep(Thing* t) {
    if (t) ++t->count;
    return t;
}
Thing* pooled(Thing* t) {
    if (g_pools == 0) note("without a pool: " + t->kind);
    g_pooled.push_back(t);
    return t;
}
Thing* word(const char* s) {   // lives as long as the program
    auto* t = new Thing;
    t->kind = "NSString";
    t->text = s;
    t->count = 1 << 30;
    return t;
}
std::string number(int64_t v) { return " " + std::to_string(v); }
std::string about(Thing* t) { return t ? " " + t->kind + ":" + t->text + number(t->width) + "x" + std::to_string(t->height) : " none"; }

Thing* format(int w, int h) {
    Thing* f = thing("format");
    f->width = w;
    f->height = h;
    Thing* ranges = thing("NSArray");
    f->items.push_back(ranges);
    for (uint32_t i = chance(3) + (chance(5) ? 1 : 0); i > 0; --i) {
        Thing* r = thing("range");
        r->most = chance(4) == 0 ? 29.97 : double(5 + chance(12) * 5);
        r->least = std::min(r->most, double(1 + chance(30)));
        ranges->items.push_back(r);
    }
    return f;
}
Thing* camera(int i) {
    Thing* c = thing("camera", "id-" + std::to_string(i));
    c->place = int(chance(3));
    Thing* formats = thing("NSArray");
    c->items.push_back(formats);
    static constexpr int kSizes[][2] = {{640, 480}, {1280, 720}, {1920, 1080}, {352, 288}, {3840, 2160}};
    for (uint32_t k = chance(9); k > 0; --k) {
        const auto& s = kSizes[chance(5)];
        formats->items.push_back(format(s[0], s[1]));
    }
    c->active = formats->items.empty() ? nullptr : formats->items[chance(uint32_t(formats->items.size()))];
    c->items.push_back(thing("NSString", "id-" + std::to_string(i)));
    c->items.push_back(thing("NSString", "Camera \xd0\x96 " + std::to_string(i)));
    return c;
}

struct Answer {
    int64_t whole;
    double real;
};
Answer yes(bool y) { return {int64_t(y) | 0x5500, 0}; }   // only the lowest byte of a BOOL is defined
Answer object(Thing* t) { return {int64_t(reinterpret_cast<intptr_t>(t)), 0}; }

} // namespace

#define WORD(n) API Thing* n; Thing* n = word(#n);
WORD(AVCaptureDeviceTypeBuiltInWideAngleCamera) WORD(AVCaptureDeviceTypeExternal) WORD(AVCaptureDeviceTypeExternalUnknown)
WORD(AVCaptureDeviceTypeContinuityCamera) WORD(AVMediaTypeVideo) WORD(kCVPixelBufferPixelFormatTypeKey)

// ---- for the test
API void played_start(uint32_t seed, int failAt, bool say) {
    for (Thing* c : g_cameras) drop(c);
    g_cameras.clear();
    g_random = seed;
    g_call = 0;
    g_failAt = failAt;
    g_sum = 0xcbf29ce484222325ull;
    g_say = say;
    g_notes.clear();
    for (uint32_t i = 0, n = chance(4); i < n; ++i) g_cameras.push_back(camera(int(i)));
}
API uint64_t played_sum() { return g_sum; }
API const char* played_notes() { return g_notes.c_str(); }
API int played_living() {
    for (Thing* c : g_cameras) drop(c);
    g_cameras.clear();
    return g_living;
}
// A picture of the running camera
API void played_picture() {
    if (!g_session || !g_session->running || !g_output || !g_output->viewer || !g_made) return;
    Thing* b = thing("sample");
    static constexpr uint32_t kKinds[] = {0x34323076, 0x34323076, 0x34323066, 0x78343230};
    b->width = 2 + int(chance(40)) * 2;
    b->height = chance(6) == 0 ? 578 : 2 + int(chance(30)) * 2;
    b->code = kKinds[chance(4)];
    for (int& l : b->line) l = b->width + int(chance(3)) * 16;
    b->data.resize(size_t(b->line[0] * b->height + b->line[1] * b->height));
    for (uint8_t& p : b->data) p = uint8_t(chance(256));
    static constexpr Time kTimes[] = {{12345678901, 1000000000, 1, 0}, {100, 600, 1, 0}, {5, 1, 0, 0}, {777, 1000000, 1, 0}, {-333, 90000, 3, 0}};
    b->time = kTimes[chance(5)];
    reinterpret_cast<void (*)(void*, const char*, void*, void*, void*)>(g_made->call)(g_output->viewer, "captureOutput:didOutputSampleBuffer:fromConnection:", g_output, b, nullptr);
    drop(b);
}

// ---- the runtime
API void* objc_autoreleasePoolPush() { return reinterpret_cast<void*>(intptr_t(++g_pools)); }
API void objc_autoreleasePoolPop(void* p) {
    if (reinterpret_cast<intptr_t>(p) != g_pools--) note("another pool");
    for (Thing* t : g_pooled) drop(t);
    g_pooled.clear();
}
API Thing* objc_getClass(const char* name) {
    static std::map<std::string, Thing*> all;
    Thing*& c = all[name];
    if (!c) c = word(name), c->kind = "class";
    return c;
}
API Thing* objc_lookUpClass(const char*) { return g_made; }
API Thing* objc_allocateClassPair(Thing* parent, const char* name, size_t extra) {
    if (parent->text != "NSObject" || extra) note("a strange class");
    g_class = word(name);
    return g_class;
}
API void objc_registerClassPair(Thing* c) { g_made = c; }
API const char* sel_registerName(const char* name) {
    static std::map<std::string, int> all;
    return all.try_emplace(name).first->first.c_str();
}
API bool class_addMethod(Thing* c, const char* name, void* call, const char* kinds) {
    if (std::strcmp(name, "captureOutput:didOutputSampleBuffer:fromConnection:") || std::strcmp(kinds, "v@:@^{opaqueCMSampleBuffer=}@")) note("a strange method");
    c->call = call;
    return true;
}
API Thing* objc_getProtocol(const char* name) { return objc_getClass(name); }
API bool class_addProtocol(Thing*, Thing*) { return true; }
API Thing* class_createInstance(Thing* c, size_t room) {
    if (c != g_made || room > sizeof c->room) note("a strange object");
    return thing("viewer");
}
API void* object_getIndexedIvars(Thing* t) { return t->room; }
API Thing* dispatch_queue_create(const char*, void*) { return thing("queue"); }
API void dispatch_release(Thing* q) {
    if (q->kind != "queue") note("not a queue");
    drop(q);
}

API Answer objc_msgSend(Thing* self, const char* name, Thing* a, Thing* b, Thing* c, void*, Time time) {
    const std::string to = name;
    if (!self) return {0, 0};
    if (self->kind == "class") {
        if (to == "array") return object(pooled(thing("NSArray")));
        if (to == "alloc") return object(thing(self->text.c_str()));
        if (to == "numberWithUnsignedInt:") return object(pooled(thing("NSNumber", std::to_string(uint32_t(reinterpret_cast<intptr_t>(a))))));
        if (to == "dictionaryWithObject:forKey:") {
            Thing* t = thing("NSDictionary", b->text + "=" + a->text);
            return object(pooled(t));
        }
        if (to == "discoverySessionWithDeviceTypes:mediaType:position:") {
            for (Thing* t : a->items) note("type " + t->text);
            note("media " + b->text + number(reinterpret_cast<intptr_t>(c)));
            Thing* found = thing("found");
            Thing* list = thing("NSArray");
            for (Thing* t : g_cameras) list->items.push_back(keep(t));
            found->items.push_back(list);
            return object(pooled(found));
        }
        if (to == "deviceWithUniqueID:") {
            for (Thing* t : g_cameras)
                if (t->text == a->text) return object(t);
            return {0, 0};
        }
        if (to == "authorizationStatusForMediaType:") return {fails() || a != AVMediaTypeVideo ? 2 : 3, 0};
        if (to == "deviceInputWithDevice:error:") {
            if (fails()) return {0, 0};
            Thing* t = thing("input");
            t->items.push_back(keep(a));
            return object(pooled(t));
        }
    }
    if (to == "init") {
        note("new " + self->kind);
        if (self->kind == "AVCaptureSession") g_session = self;
        if (self->kind == "AVCaptureVideoDataOutput") g_output = self;
        return object(self);
    }
    if (to == "release") return drop(self), Answer{0, 0};
    if (to == "count") return {int64_t(self->items.size()), 0};
    if (to == "objectAtIndex:") return object(self->items.at(size_t(reinterpret_cast<intptr_t>(a))));
    if (to == "addObject:" && a) return self->items.push_back(keep(a)), Answer{0, 0};
    if (to == "UTF8String") return {int64_t(reinterpret_cast<intptr_t>(self->text.c_str())), 0};
    if (to == "devices" || to == "formats" || to == "videoSupportedFrameRateRanges") return object(self->items[0]);
    if (to == "uniqueID") return object(self->items[1]);
    if (to == "localizedName") return object(self->items[2]);
    if (to == "position") return {self->place, 0};
    if (to == "formatDescription") return object(self);
    if (to == "maxFrameRate") return {0x7777, self->most};
    if (to == "minFrameRate") return {0x7777, self->least};
    if (to == "activeFormat") return object(self->active);
    std::string say = to + about(self);
    if (to.starts_with("setActiveVideoM")) say += number(time.value) + "/" + std::to_string(time.scale) + "." + std::to_string(time.flags) + number(time.epoch);
    else if (to == "setAlwaysDiscardsLateVideoFrames:") say += number(reinterpret_cast<intptr_t>(a) & 255);
    else if (to == "lockForConfiguration:") say += "";
    else if (to == "setSampleBufferDelegate:queue:") say += about(a) + about(b), self->viewer = a;
    else if (to.ends_with(':')) say += about(a);
    note(say);
    if (to == "setActiveFormat:") self->active = a;
    if (to == "addInput:" || to == "addOutput:") self->items.push_back(keep(a));
    if (to == "startRunning") self->running = true;
    if (to == "stopRunning") self->running = false;
    if (to == "canAddInput:" || to == "canAddOutput:" || to == "lockForConfiguration:") return yes(!fails());
    return {0, 0};
}

// ---- CoreFoundation, CoreMedia, CoreVideo
API Thing* CFStringCreateWithBytes(void*, const char* p, long n, uint32_t code, unsigned char) {
    if (code != 0x08000100) return nullptr;
    return thing("NSString", std::string(p, size_t(n)));
}
API int64_t CMVideoFormatDescriptionGetDimensions(Thing* f) { return f ? int64_t(f->height) << 32 | f->width : 0; }
API Thing* CMSampleBufferGetImageBuffer(Thing* b) { return chance(9) ? b : nullptr; }
API Time CMSampleBufferGetPresentationTimeStamp(Thing* b) { return b->time; }
API int CVPixelBufferLockBaseAddress(Thing*, uint64_t flags) {
    note("lock" + number(int64_t(flags)));
    return chance(9) ? 0 : -6660;
}
API int CVPixelBufferUnlockBaseAddress(Thing*, uint64_t flags) {
    note("unlock" + number(int64_t(flags)));
    return 0;
}
API uint32_t CVPixelBufferGetPixelFormatType(Thing* b) { return b->code; }
API size_t CVPixelBufferGetWidth(Thing* b) { return size_t(b->width); }
API size_t CVPixelBufferGetHeight(Thing* b) { return size_t(b->height); }
API void* CVPixelBufferGetBaseAddressOfPlane(Thing* b, size_t i) { return b->data.data() + (i ? b->line[0] * b->height : 0); }
API size_t CVPixelBufferGetBytesPerRowOfPlane(Thing* b, size_t i) { return size_t(b->line[i]); }

// A played libcamera2ndk with the image reader of libmediandk, for tests/fledge/android_camera.cpp: cameras by numbers from a seed. It writes down
// what it is asked, and the pictures come when the test says so.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace {
uint64_t g_sum;
uint32_t g_random;
int g_living, g_failAt, g_calls;

void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) g_sum = (g_sum ^ static_cast<const uint8_t*>(data)[i]) * 0x100000001b3ull;
}
void add(int64_t v) { add(&v, sizeof v); }
void step(const char* name) { add(name, std::strlen(name) + 1); }
uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}
bool fails() { return ++g_calls == g_failAt; }

struct Thing {
    const char* kind;
    explicit Thing(const char* k) : kind(k) { ++g_living; }
    ~Thing() { --g_living; }
};
struct About : Thing {
    std::vector<int32_t> streams, ranges;
    uint8_t side = 0;
    using Thing::Thing;
};
struct Reader : Thing {
    int w = 0, h = 0;
    void** listener = nullptr;
    using Thing::Thing;
};
struct Image : Thing {
    int w, h, lines[3], bytes[3], step;
    int64_t time;
    std::vector<uint8_t> all;
    size_t at[3];
    using Thing::Thing;
};
struct Entry {
    uint32_t tag;
    uint8_t type;
    uint32_t count;
    const void* data;
};
struct Ids {
    int n;
    const char** names;
};
Reader* g_reader;
void** g_device;
const char* const kNames[] = {"0", "1", "2", "legacy/3"};
int g_cameras;

void make(void** out, const char* kind) { *out = new Thing(kind); }
int end(void* p, const char* name) {
    step(name);
    add(int64_t(p != nullptr));
    delete static_cast<Thing*>(p);
    return 0;
}
} // namespace

#define API extern "C" __attribute__((visibility("default")))

API void played_start(uint32_t seed, int failAt) {
    g_sum = 0xcbf29ce484222325ull; g_random = seed * 7919u + 17u; g_failAt = failAt; g_calls = 0; g_living = 0; g_reader = nullptr;
    g_cameras = int(chance(5));
}
API uint64_t played_sum() { return g_sum; }
API int played_living() { return g_living; }
API void played_picture() {
    if (g_reader && g_reader->listener) reinterpret_cast<void (*)(void*, void*)>(g_reader->listener[1])(g_reader->listener[0], g_reader);
}
API void played_trouble(int error) {
    if (!g_device) return;
    if (error) reinterpret_cast<void (*)(void*, void*, int)>(g_device[2])(g_device[0], nullptr, error);
    else reinterpret_cast<void (*)(void*, void*)>(g_device[1])(g_device[0], nullptr);
}

API void* ACameraManager_create() { step("manager"); return new Thing("manager"); }
API void ACameraManager_delete(void* p) { end(p, "no manager"); }
API int ACameraManager_getCameraIdList(void*, Ids** out) {
    step("ids");
    if (fails()) return -10000;
    auto* ids = new Ids{g_cameras, new const char*[4]};
    ++g_living;
    for (int i = 0; i < 4; ++i) ids->names[i] = kNames[i];
    *out = ids;
    return 0;
}
API void ACameraManager_deleteCameraIdList(Ids* ids) { step("no ids"); --g_living; delete[] ids->names; delete ids; }
API int ACameraManager_getCameraCharacteristics(void*, const char* id, void** out) {
    step("about"); step(id);
    if (fails() || (std::strcmp(id, "gone") == 0)) return -10001;
    auto* a = new About("about");
    const int sizes[][2] = {{640, 480}, {1280, 720}, {1920, 1080}, {320, 240}, {33, 17}, {64, 48}};
    for (uint32_t i = chance(8); i > 0; --i) {
        const auto& s = sizes[chance(6)];
        a->streams.insert(a->streams.end(), {chance(3) ? 0x23 : 0x100, s[0], s[1], chance(5) == 0 ? 1 : 0});
    }
    for (uint32_t i = chance(4); i > 0; --i) a->ranges.insert(a->ranges.end(), {int32_t(chance(30)), int32_t(15 + 15 * chance(4))});
    a->side = uint8_t(chance(4));
    *out = static_cast<Thing*>(a);
    return 0;
}
API void ACameraMetadata_free(void* p) { step("no about"); delete static_cast<About*>(static_cast<Thing*>(p)); }
API int ACameraMetadata_getConstEntry(void* p, uint32_t tag, Entry* out) {
    step("entry"); add(int64_t(tag));
    if (fails()) return -10004;
    auto* a = static_cast<About*>(static_cast<Thing*>(p));
    out->tag = tag;
    if (tag == 0x80005) *out = {tag, 0, chance(6) ? 1u : 0u, &a->side};
    else if (tag == 0xd000a) *out = {tag, 1, uint32_t(a->streams.size()), a->streams.data()};
    else *out = {tag, 1, uint32_t(a->ranges.size()), a->ranges.data()};
    return 0;
}
API int ACameraManager_openCamera(void*, const char* id, void** callbacks, void** out) {
    step("open"); step(id);
    if (fails()) return chance(2) ? -10013 : -10012;
    g_device = callbacks;
    make(out, "device");
    return 0;
}
API int ACameraDevice_close(void* p) { g_device = nullptr; return end(p, "close"); }
API int ACaptureSessionOutputContainer_create(void** out) { step("container"); make(out, "container"); return 0; }
API void ACaptureSessionOutputContainer_free(void* p) { end(p, "no container"); }
API int ACaptureSessionOutput_create(void* window, void** out) { step("output"); add(int64_t(window == g_reader)); make(out, "output"); return 0; }
API void ACaptureSessionOutput_free(void* p) { end(p, "no output"); }
API int ACaptureSessionOutputContainer_add(void* a, void* b) { step("add output"); step(static_cast<Thing*>(a)->kind); step(static_cast<Thing*>(b)->kind); return 0; }
API int ACameraOutputTarget_create(void* window, void** out) { step("target"); add(int64_t(window == g_reader)); make(out, "target"); return 0; }
API void ACameraOutputTarget_free(void* p) { end(p, "no target"); }
API int ACameraDevice_createCaptureRequest(void* d, int kind, void** out) {
    step("request"); step(static_cast<Thing*>(d)->kind); add(int64_t(kind));
    if (fails()) return -10005;
    make(out, "request");
    return 0;
}
API void ACaptureRequest_free(void* p) { end(p, "no request"); }
API int ACaptureRequest_addTarget(void* r, void* t) { step("add target"); step(static_cast<Thing*>(r)->kind); step(static_cast<Thing*>(t)->kind); return 0; }
API int ACaptureRequest_setEntry_i32(void* r, uint32_t tag, uint32_t count, const int32_t* v) {
    step("set"); step(static_cast<Thing*>(r)->kind); add(int64_t(tag)); add(v, count * 4);
    return 0;
}
API int ACameraDevice_createCaptureSession(void* d, void* outputs, void** callbacks, void** out) {
    step("session"); step(static_cast<Thing*>(d)->kind); step(static_cast<Thing*>(outputs)->kind);
    if (fails()) return -10009;
    make(out, "session");
    for (int i = 1; i < 4; ++i) reinterpret_cast<void (*)(void*, void*)>(callbacks[i])(callbacks[0], *out);
    return 0;
}
API int ACameraCaptureSession_setRepeatingRequest(void* s, void* callbacks, int count, void** requests, int* number) {
    step("repeat"); step(static_cast<Thing*>(s)->kind); add(int64_t(callbacks == nullptr) + int64_t(number == nullptr)); add(int64_t(count)); step(static_cast<Thing*>(requests[0])->kind);
    return fails() ? -10006 : 0;
}
API int ACameraCaptureSession_stopRepeating(void* s) { step("stop"); step(static_cast<Thing*>(s)->kind); return 0; }
API void ACameraCaptureSession_close(void* p) { end(p, "no session"); }

API int AImageReader_new(int w, int h, int format, int most, void** out) {
    step("reader"); add(int64_t(w)); add(int64_t(h)); add(int64_t(format)); add(int64_t(most));
    if (fails()) return -10000;
    g_reader = new Reader("reader");
    g_reader->w = w; g_reader->h = h;
    *out = g_reader;
    return 0;
}
API void AImageReader_delete(void* p) { step("no reader"); g_reader = nullptr; delete static_cast<Reader*>(p); }
API int AImageReader_setImageListener(void* r, void** listener) { step("listener"); static_cast<Reader*>(r)->listener = listener; return 0; }
API int AImageReader_getWindow(void* r, void** out) { step("window"); *out = r; return fails() ? -10000 : 0; }
API int AImageReader_acquireLatestImage(void* reader, void** out) {
    step("image");
    if (fails()) return -30001;
    if (chance(8) == 0) { *out = nullptr; return 0; }
    auto* r = static_cast<Reader*>(reader);
    auto* i = new Image("image");
    i->w = chance(20) ? r->w : 0; i->h = r->h;
    i->time = int64_t(chance(1000000)) * 1000003;
    const int cw = (i->w + 1) / 2, ch = (i->h + 1) / 2, kind = int(chance(5));   // pairs, pairs turned, planes, planes with a step of 2, of 3
    i->step = kind < 2 ? 2 : kind - 1;
    i->lines[0] = i->w + int(chance(3)) * 16 - (chance(20) == 0);
    for (int p = 1; p < 3; ++p) i->lines[p] = cw * i->step + int(chance(3)) * 8;
    if (kind < 2) i->lines[2] = i->lines[1];
    i->bytes[0] = i->lines[0] * i->h;
    for (int p = 1; p < 3; ++p) i->bytes[p] = i->lines[p] * (ch - 1) + (cw - 1) * i->step + 1 - (chance(12) == 0);
    i->at[0] = 0; i->at[1] = size_t(i->bytes[0]) + 1; i->at[2] = i->at[1] + size_t(i->bytes[1]) + 8;
    if (kind == 0) i->at[2] = i->at[1] + 1;
    if (kind == 1) i->at[2] = i->at[1] - 1;
    if (i->w) i->all.resize(i->at[2] + size_t(i->bytes[2] + i->bytes[1]) + 16);
    else i->all.resize(4096), i->at[1] = i->at[2] = 0;
    uint32_t x = g_random;
    for (uint8_t& b : i->all) b = uint8_t((x = x * 1664525u + 1013904223u) >> 24);
    if (chance(15) == 0) i->step = 0;
    *out = i;
    return 0;
}
API void AImage_delete(void* p) { step("no image"); delete static_cast<Image*>(p); }
API int AImage_getWidth(Image* i, int* w) { *w = i->w; return 0; }
API int AImage_getHeight(Image* i, int* h) { *h = i->h; return 0; }
API int AImage_getTimestamp(Image* i, int64_t* t) { *t = i->time; return 0; }
API int AImage_getPlaneData(Image* i, int p, uint8_t** data, int* bytes) {
    if (fails()) return -30002;
    *data = i->all.data() + i->at[p]; *bytes = i->bytes[p];
    return 0;
}
API int AImage_getPlaneRowStride(Image* i, int p, int* out) { *out = i->lines[p]; return 0; }
API int AImage_getPlanePixelStride(Image* i, int p, int* out) { add(int64_t(p)); *out = i->step; return 0; }

// A played libmediandk for tests/fledge/android_codecs.cpp: codecs that answer in every way that Android allows, by numbers from a seed, and
// write down what they are asked.
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <sys/types.h>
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
} // namespace

struct AMediaFormat {
    std::map<std::string, std::string> all;
    AMediaFormat() { ++g_living; }
    ~AMediaFormat() { --g_living; }
    void put(const char* key, int32_t v) { all[key] = std::string(reinterpret_cast<char*>(&v), 4); }
};
struct Info {
    int32_t offset, size;
    int64_t time;
    uint32_t flags;
};
struct AMediaCodec {
    bool encoder, sound, configured = false, ended = false;
    int width = 64, height = 32, changes = 0, color = 0, gave = 0;
    std::vector<uint8_t> in, out;
    std::deque<std::pair<int64_t, uint32_t>> ready;
    std::vector<int> held;
    AMediaCodec(bool e, bool s) : encoder(e), sound(s) { ++g_living; }
    ~AMediaCodec() { --g_living; }
};

#define API extern "C" __attribute__((visibility("default")))

API void played_start(uint32_t seed, int failAt) { g_sum = 0xcbf29ce484222325ull; g_random = seed * 7919u + 17u; g_failAt = failAt; g_calls = 0; g_living = 0; }
API uint64_t played_sum() { return g_sum; }
API int played_living() { return g_living; }

API AMediaFormat* AMediaFormat_new() { return new AMediaFormat; }
API int AMediaFormat_delete(AMediaFormat* f) { delete f; return 0; }
API bool AMediaFormat_getInt32(AMediaFormat* f, const char* key, int32_t* v) {
    const auto it = f->all.find(key);
    if (it == f->all.end() || it->second.size() != 4) return false;
    std::memcpy(v, it->second.data(), 4);
    return true;
}
API void AMediaFormat_setInt32(AMediaFormat* f, const char* key, int32_t v) { f->put(key, v); }
API void AMediaFormat_setString(AMediaFormat* f, const char* key, const char* v) { f->all[key] = v; }
API void AMediaFormat_setBuffer(AMediaFormat* f, const char* key, const void* data, size_t n) { f->all[key] = std::string(static_cast<const char*>(data), n) + "#"; }

static AMediaCodec* make(const char* kind, bool encoder) {
    step(kind); add(int64_t(encoder));
    return fails() ? nullptr : new AMediaCodec(encoder, kind[0] == 'a');
}
API AMediaCodec* AMediaCodec_createDecoderByType(const char* kind) { return make(kind, false); }
API AMediaCodec* AMediaCodec_createEncoderByType(const char* kind) { return make(kind, true); }
API int AMediaCodec_delete(AMediaCodec* c) { step("delete"); delete c; return 0; }
API int AMediaCodec_configure(AMediaCodec* c, const AMediaFormat* f, void* window, void* secret, uint32_t flags) {
    step("configure"); add(int64_t(window != nullptr) + int64_t(secret != nullptr)); add(int64_t(flags));
    for (const auto& [key, value] : f->all) add(key.data(), key.size()), add(value.data(), value.size()), add(int64_t(value.size()));
    if (f->all.count("width")) std::memcpy(&c->width, f->all.at("width").data(), 4), std::memcpy(&c->height, f->all.at("height").data(), 4);
    c->color = int(chance(6));
    return fails() ? -10000 : 0;
}
API int AMediaCodec_start(AMediaCodec*) { step("start"); return fails() ? -1 : 0; }
API int AMediaCodec_stop(AMediaCodec*) { step("stop"); return 0; }
API int AMediaCodec_flush(AMediaCodec* c) { step("flush"); c->ready.clear(); c->ended = false; return 0; }
API ssize_t AMediaCodec_dequeueInputBuffer(AMediaCodec* c, int64_t wait) {
    step("input?"); add(wait);
    if (fails()) return -10000;
    if (c->ready.size() >= 3 || chance(6) == 0) return -1;
    return ssize_t(chance(4));
}
API uint8_t* AMediaCodec_getInputBuffer(AMediaCodec* c, size_t i, size_t* size) {
    step("input"); add(int64_t(i));
    if (fails()) return nullptr;
    c->in.assign(c->encoder && !c->sound ? size_t(c->width + 48) * size_t(c->height + 16) * 2 : c->encoder ? 1500 + 1000 * chance(9) : 4096, 0xee);
    if (fails()) c->in.resize(2);
    *size = c->in.size();
    return c->in.data();
}
API int AMediaCodec_queueInputBuffer(AMediaCodec* c, size_t i, off_t offset, size_t size, uint64_t time, uint32_t flags) {
    step("put"); add(int64_t(i)); add(int64_t(offset)); add(int64_t(size)); add(int64_t(time)); add(int64_t(flags));
    add(c->in.data(), size);
    if (fails()) return -1;
    if (size || !c->sound) c->ready.push_back({int64_t(time), flags});
    else c->ready.push_back({int64_t(time), flags});
    return 0;
}
static int lines(const AMediaCodec* c) { return c->height + (c->changes ? 16 : 0); }
static int line(const AMediaCodec* c) { return c->width + (c->changes ? 32 : 0); }
API ssize_t AMediaCodec_dequeueOutputBuffer(AMediaCodec* c, Info* info, int64_t wait) {
    step("output?"); add(wait);
    if (fails()) return -10000;
    if (c->ready.empty() || (wait == 0 && chance(3) == 0)) return -1;
    if (chance(9) == 0) return -3;
    if (c->changes < 2 && chance(3) == 0) { ++c->changes; return -2; }
    auto [time, flags] = c->ready.front();
    std::vector<uint8_t>& o = c->out;
    const uint32_t offset = chance(3) * 4;
    o.assign(offset, 1);
    uint32_t told = 0;
    if (c->encoder && !c->gave++ && chance(4)) {
        told = 2;
        const uint8_t sets[] = {0, 0, 0, 1, 0x67, 100, 0, 31, 0xac, 0, 0, 0, 1, 0x68, 0xee, 0x3c, 0x80};
        if (c->sound) o.insert(o.end(), {0x12, 0x10});
        else o.insert(o.end(), sets, sets + (chance(4) ? sizeof sets : 9));
    } else {
        c->ready.pop_front();
        told = flags & 4 ? 4 : chance(2);
        size_t size = c->encoder ? 6 + chance(300) : c->sound ? chance(900) : size_t(line(c)) * size_t(lines(c)) * 2;
        if (told & 4 && chance(2)) size = 0;
        if (!c->encoder && !c->sound && chance(40) == 0) size = 100;
        if (c->encoder && !c->sound) o.insert(o.end(), {0, 0, 1, uint8_t(chance(9) ? 0x65 : 0x67)}), size += size ? 0 : 1;
        for (size_t i = 0; i < size; ++i) o.push_back(uint8_t(chance(256)));
    }
    *info = {int32_t(offset), int32_t(o.size() - offset), time, told};
    if (chance(30) == 0) info->size += 5000000;
    return ssize_t(chance(4));
}
API uint8_t* AMediaCodec_getOutputBuffer(AMediaCodec* c, size_t i, size_t* size) {
    step("output"); add(int64_t(i));
    if (fails()) return nullptr;
    *size = c->out.size();
    return c->out.data();
}
API int AMediaCodec_releaseOutputBuffer(AMediaCodec*, size_t i, bool shown) { step("back"); add(int64_t(i)); add(int64_t(shown)); return 0; }
API AMediaFormat* AMediaCodec_getOutputFormat(AMediaCodec* c) {
    step("format");
    if (fails()) return nullptr;
    auto* f = new AMediaFormat;
    if (c->sound) {
        if (!c->encoder) f->put("sample-rate", 48000), f->put("channel-count", int(chance(3)));
        if (c->encoder && chance(3) == 0) f->put("encoder-delay", int(chance(2)) * 1600);
        return f;
    }
    const int colors[] = {19, 21, 39, 0x7F420888, 0x7FA30C00, 0x7FA30C03};
    if (chance(8)) f->put("color-format", colors[c->color]);
    if (chance(8)) f->put("width", c->width), f->put("height", c->height);
    if (c->changes) f->put("stride", line(c)), f->put("slice-height", chance(5) ? lines(c) : 0);
    if (chance(2)) f->put("crop-left", int(chance(4))), f->put("crop-top", int(chance(4))), f->put("crop-right", c->width - 1 - int(chance(3))), f->put("crop-bottom", c->height - 1 - int(chance(3)));
    if (chance(40) == 0) f->put("crop-right", -3);
    return f;
}
API AMediaFormat* AMediaCodec_getInputFormat(AMediaCodec* c) {
    step("wanted");
    if (fails()) return nullptr;
    auto* f = new AMediaFormat;
    if (chance(2)) f->put("stride", c->width + 32), f->put("slice-height", c->height + 16);
    return f;
}
API int AMediaCodec_getName(AMediaCodec*, char** name) {
    step("name");
    if (fails()) return -1;
    *name = strdup(chance(2) ? "c2.android.aac.encoder" : "c2.vendor.aac.encoder.with.a.rather.long.name.that.nobody.would.give");
    return 0;
}
API void AMediaCodec_releaseName(AMediaCodec*, char* name) { step("name back"); std::free(name); }

// The functions of CoreFoundation, CoreMedia, CoreVideo, VideoToolbox and AudioToolbox that the codecs call, played for
// tests/fledge/apple_codecs.cpp: they write down what they are told, give pictures, samples and sound that depend on it, and fail at the call
// that the test names. The declarations here are those of Apple, without its headers.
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
    int count = 1;
    std::string say;                              // for the notes
    std::map<const void*, const void*> items;     // a dictionary
    std::vector<uint8_t> data;                    // a block, or the bytes of a picture
    std::vector<std::vector<uint8_t>> sets;
    Thing *block = nullptr, *format = nullptr, *list = nullptr;
    Time time{}, decoded{}, lasts{};
    int width = 0, height = 0, line[2] = {}, prefix = 4;
    uint32_t kind = 0;
    void (*back)() = nullptr;
    void* to = nullptr;
    std::vector<std::pair<Thing*, Time>> late;    // what the encoder still holds
    int channels = 0, rate = 0, coded = 0, step = 0;
    std::vector<uint8_t> held;
};

uint64_t g_sum;
uint32_t g_random;
int g_call, g_failAt, g_living;
bool g_text;
std::string g_notes;

void note(const std::string& s) {
    for (const char c : s) g_sum = (g_sum ^ uint8_t(c)) * 0x100000001b3ull;
    if (g_text) g_notes += s + "\n";
}
std::string number(int64_t v) { return " " + std::to_string(v); }
std::string sum(const void* p, size_t n) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 0x100000001b3ull;
    return " " + std::to_string(n) + ":" + std::to_string(h % 1000000007);
}
std::string said(Time t) { return number(t.value) + "/" + std::to_string(t.scale) + "." + std::to_string(t.flags); }
uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}
bool fails() { return ++g_call == g_failAt; }
Thing* thing(std::string say) {
    ++g_living;
    auto* t = new Thing;
    t->say = std::move(say);
    return t;
}
void drop(Thing* t) {
    if (!t || --t->count > 0) return;
    drop(t->block);
    drop(t->format);
    drop(t->list);
    for (auto& l : t->late) drop(l.first);
    --g_living;
    delete t;
}
Thing* of(const void* p) { return static_cast<Thing*>(const_cast<void*>(p)); }
std::string name(const void* p) { return p ? of(p)->say : "none"; }

Thing* text(const char* s) {
    auto* t = new Thing;   // lives as long as the program
    t->count = 1 << 30;
    t->say = s;
    return t;
}

Time timeFor(int64_t us) {   // the same time in one of several scales
    switch (chance(6)) {
    case 0: return {us * 3 / 125, 24000, 1, 0};
    case 1: return {us, 1000000000, 1, 0};
    case 2: return {us, 0, 0, 0};
    case 3: return {-us, 600, 1, 0};
    case 4: return {us * 2 + 1, 2000000, 3, 0};
    default: return {us, 1000000, 1, 0};
    }
}

Thing* picture(int w, int h, uint32_t kind) {
    auto* t = thing("picture");
    const int wide = kind == 0x78343230 || kind == 0x78663230 ? 2 : 1;
    t->width = w;
    t->height = h;
    t->kind = kind;
    t->line[0] = w * wide + int(chance(3)) * 16;
    t->line[1] = (w + 1) / 2 * 2 * wide + int(chance(3)) * 16;
    t->data.resize(size_t(t->line[0] * h + t->line[1] * ((h + 1) / 2)));
    return t;
}

} // namespace

#define TEXT(n) API Thing* const n = text(#n);
TEXT(kCFBooleanTrue) TEXT(kCFBooleanFalse) TEXT(kCVPixelBufferPixelFormatTypeKey) TEXT(kCVPixelBufferWidthKey) TEXT(kCVPixelBufferHeightKey)
TEXT(kCVPixelBufferIOSurfacePropertiesKey) TEXT(kCMSampleAttachmentKey_NotSync) TEXT(kVTCompressionPropertyKey_RealTime)
TEXT(kVTCompressionPropertyKey_AllowFrameReordering) TEXT(kVTCompressionPropertyKey_ProfileLevel) TEXT(kVTProfileLevel_H264_High_AutoLevel)
TEXT(kVTCompressionPropertyKey_AverageBitRate) TEXT(kVTCompressionPropertyKey_MaxKeyFrameInterval)
TEXT(kVTCompressionPropertyKey_MaxKeyFrameIntervalDuration) TEXT(kVTCompressionPropertyKey_ExpectedFrameRate)
TEXT(kVTCompressionPropertyKey_ColorPrimaries) TEXT(kVTCompressionPropertyKey_TransferFunction) TEXT(kVTCompressionPropertyKey_YCbCrMatrix)
TEXT(kCVImageBufferColorPrimaries_ITU_R_709_2) TEXT(kCVImageBufferTransferFunction_ITU_R_709_2) TEXT(kCVImageBufferYCbCrMatrix_ITU_R_709_2)
TEXT(kCVImageBufferColorPrimariesKey) TEXT(kCVImageBufferTransferFunctionKey) TEXT(kCVImageBufferYCbCrMatrixKey)
API const int64_t kCFTypeDictionaryKeyCallBacks = 1, kCFTypeDictionaryValueCallBacks = 2;
API const Time kCMTimeInvalid = {0, 0, 0, 0};

// ---- for the test
API void played_start(uint32_t seed, int failAt, bool texts) {
    g_random = seed;
    g_call = 0;
    g_failAt = failAt;
    g_text = texts;
    g_notes.clear();
}
API uint64_t played_sum() { return g_sum; }
API int played_living() { return g_living; }
API const char* played_notes() { return g_notes.c_str(); }

// ---- CoreFoundation
API const void* CFRetain(const void* p) {
    ++of(p)->count;
    return p;
}
API void CFRelease(const void* p) { drop(of(p)); }
API Thing* CFNumberCreate(void*, long kind, const void* v) {
    if (kind == 13) {
        double d;
        std::memcpy(&d, v, 8);
        return thing(std::to_string(d));
    }
    return thing(std::to_string(*static_cast<const int32_t*>(v)));
}
API Thing* CFDictionaryCreate(void*, const void** keys, const void** values, long n, const void* a, const void* b) {
    std::string s = "{";
    for (long i = 0; i < n; ++i) s += name(keys[i]) + "=" + name(values[i]) + ",";
    return thing(s + (a == &kCFTypeDictionaryKeyCallBacks && b == &kCFTypeDictionaryValueCallBacks ? "}" : "?"));
}
API long CFArrayGetCount(const void* p) { return of(p)->step; }
API const void* CFArrayGetValueAtIndex(const void* p, long) { return p; }
API const void* CFDictionaryGetValue(const void* p, const void* key) {
    const auto it = of(p)->items.find(key);
    return it == of(p)->items.end() ? nullptr : it->second;
}
API unsigned char CFDictionaryGetValueIfPresent(const void* p, const void* key, const void** out) {
    if (const void* v = CFDictionaryGetValue(p, key)) *out = v;
    return CFDictionaryGetValue(p, key) != nullptr;
}
API unsigned char CFBooleanGetValue(const void* p) { return p == kCFBooleanTrue; }

// ---- CoreMedia
API Time CMTimeMake(int64_t v, int32_t scale) { return {v, scale, 1, 0}; }
API Time CMTimeConvertScale(Time t, int32_t scale, uint32_t) {
    __extension__ using Wide = __int128;
    const Wide up = Wide(t.value) * scale;
    const Wide half = t.scale / 2;
    return {int64_t((up >= 0 ? up + half : up - half) / t.scale), scale, t.flags, 0};
}
static int32_t formatOf(size_t n, const uint8_t* const* p, const size_t* size, int prefix, const char* kind, Thing** out) {
    std::string s = kind + number(prefix);
    for (size_t i = 0; i < n; ++i) s += sum(p[i], size[i]);
    note(s);
    if (fails()) return -1;
    *out = thing("format");
    return 0;
}
API int32_t CMVideoFormatDescriptionCreateFromH264ParameterSets(void*, size_t n, const uint8_t* const* p, const size_t* size, int prefix, Thing** out) {
    return formatOf(n, p, size, prefix, "h264", out);
}
API int32_t CMVideoFormatDescriptionCreateFromHEVCParameterSets(void*, size_t n, const uint8_t* const* p, const size_t* size, int prefix, void* more, Thing** out) {
    return formatOf(n, p, size, prefix, more ? "?" : "hevc", out);
}
API int32_t CMVideoFormatDescriptionGetH264ParameterSetAtIndex(Thing* f, size_t i, const uint8_t** p, size_t* size, size_t* n, int* prefix) {
    if (f->step || (p && i >= f->sets.size())) return -1;
    if (p) *p = f->sets[i].empty() ? nullptr : f->sets[i].data();
    if (size) *size = i < f->sets.size() ? f->sets[i].size() : 0;
    if (n) *n = f->sets.size();
    if (prefix) *prefix = f->prefix;
    return 0;
}
API int32_t CMBlockBufferCreateWithMemoryBlock(void*, void* data, size_t size, void*, void*, size_t from, size_t length, uint32_t flags, Thing** out) {
    if (fails() || data || from || length != size || flags != 1) return -1;
    *out = thing("block");
    (*out)->data.resize(size);
    return 0;
}
API int32_t CMBlockBufferReplaceDataBytes(const void* data, Thing* b, size_t at, size_t n) {
    std::memcpy(b->data.data() + at, data, n);
    return 0;
}
API size_t CMBlockBufferGetDataLength(Thing* b) { return b->data.size(); }
API int32_t CMBlockBufferCopyDataBytes(Thing* b, size_t at, size_t n, void* to) {
    std::memcpy(to, b->data.data() + at, n);
    return 0;
}
API int32_t CMBlockBufferGetDataPointer(Thing* b, size_t, size_t* piece, size_t* all, char** out) {   // not whole when its size is odd
    *all = b->data.size();
    *piece = b->data.size() % 2 ? b->data.size() / 2 : b->data.size();
    *out = reinterpret_cast<char*>(b->data.data());
    return 0;
}
API int32_t CMSampleBufferCreateReady(void*, Thing* block, Thing* format, long n, long times, const Time* time, long sizes, const size_t* size, Thing** out) {
    note("sample" + number(n) + number(times) + number(sizes) + number(int64_t(size[0])) + said(time[0]) + said(time[1]) + said(time[2]) + sum(block->data.data(), block->data.size()));
    if (fails()) return -1;
    *out = thing("sample");
    (*out)->block = block;
    ++block->count;
    (*out)->format = format;
    ++format->count;
    (*out)->lasts = time[0];
    (*out)->time = time[1];
    return 0;
}
API Thing* CMSampleBufferGetSampleAttachmentsArray(Thing* s, unsigned char) { return s->list; }
API Time CMSampleBufferGetPresentationTimeStamp(Thing* s) { return s->time; }
API Time CMSampleBufferGetDecodeTimeStamp(Thing* s) { return s->decoded; }
API Time CMSampleBufferGetDuration(Thing* s) { return s->lasts; }
API Thing* CMSampleBufferGetDataBuffer(Thing* s) { return s->block; }
API Thing* CMSampleBufferGetFormatDescription(Thing* s) { return s->format; }

// ---- CoreVideo
API int32_t CVPixelBufferLockBaseAddress(Thing* p, uint64_t flags) {
    if (flags == 1 && fails()) return -1;
    p->step += flags == 1 ? 1 : 100;
    return 0;
}
API int32_t CVPixelBufferUnlockBaseAddress(Thing* p, uint64_t flags) {
    p->step -= flags == 1 ? 1 : 100;
    return 0;
}
API uint32_t CVPixelBufferGetPixelFormatType(Thing* p) { return p->kind; }
API size_t CVPixelBufferGetWidth(Thing* p) { return size_t(p->width); }
API size_t CVPixelBufferGetHeight(Thing* p) { return size_t(p->height); }
API void* CVPixelBufferGetBaseAddressOfPlane(Thing* p, size_t plane) { return p->step ? p->data.data() + (plane ? p->line[0] * p->height : 0) : nullptr; }
API size_t CVPixelBufferGetBytesPerRowOfPlane(Thing* p, size_t plane) { return size_t(p->line[plane]); }
API int32_t CVPixelBufferPoolCreatePixelBuffer(void*, Thing* session, Thing** out) {
    if (fails()) return -1;
    *out = picture(session->width, session->height, 0x34323076);
    return 0;
}
API void CVPixelBufferRelease(Thing* p) { drop(p); }
API void CVBufferSetAttachment(Thing* p, const void* key, const void* value, uint32_t mode) { p->say += name(key) + name(value) + number(mode); }

// ---- VideoToolbox, pictures from samples
using OnPicture = void (*)(void*, void*, int32_t, uint32_t, Thing*, Time, Time);
API int32_t VTDecompressionSessionCreate(void*, Thing* format, void* how, const void* wishes, void* const* back, Thing** out) {
    note("decoder " + name(format) + " " + name(how) + " " + name(wishes));
    if (fails()) return -1;
    *out = thing("decoder");
    (*out)->back = reinterpret_cast<void (*)()>(back[0]);
    (*out)->to = back[1];
    return 0;
}
static void decoded(Thing* d, int64_t us) {
    const uint32_t kinds[] = {0x34323076, 0x34323076, 0x34323066, 0x78343230, 0x78663230, 0x42475241};
    const uint32_t what = chance(24);
    Thing* p = what == 0 ? nullptr : picture(int(1 + chance(40)), int(1 + chance(30)), what == 1 ? 0x42475241 : kinds[chance(5)]);
    if (p) for (auto& b : p->data) b = uint8_t(chance(256));
    const Time at = timeFor(us), lasts = timeFor(us % 100000);
    reinterpret_cast<OnPicture>(d->back)(d->to, nullptr, what == 2 ? -5 : 0, what == 3 ? 2 : what == 4 ? 1 : 0, p, at, lasts);
    drop(p);
}
API int32_t VTDecompressionSessionDecodeFrame(Thing* d, Thing* s, uint32_t flags, void* ref, uint32_t* info) {
    note("decode" + number(flags) + number(ref != nullptr) + number(info != nullptr));
    if (fails()) return chance(2) ? -12903 : -3;
    for (uint32_t n = chance(8) == 0 ? chance(3) : 1; n > 0; --n) decoded(d, s->time.value);
    return 0;
}
API int32_t VTDecompressionSessionFinishDelayedFrames(Thing* d) {
    note("finish");
    if (chance(2)) decoded(d, 77);
    return 0;
}
API int32_t VTDecompressionSessionWaitForAsynchronousFrames(Thing* d) {
    note("wait");
    if (chance(3) == 0) decoded(d, 99);
    return 0;
}
API void VTDecompressionSessionInvalidate(Thing*) { note("end"); }

// ---- VideoToolbox, samples from pictures
using OnSample = void (*)(void*, void*, int32_t, uint32_t, Thing*);
API int32_t VTCompressionSessionCreate(void*, int32_t w, int32_t h, uint32_t codec, void* how, const void* source, void* memory, OnSample back, void* to, Thing** out) {
    note("encoder" + number(w) + number(h) + number(codec) + number(how != nullptr) + number(memory != nullptr) + name(source));
    if (fails()) return -1;
    *out = thing("encoder");
    (*out)->width = w;
    (*out)->height = h;
    (*out)->back = reinterpret_cast<void (*)()>(back);
    (*out)->to = to;
    (*out)->prefix = chance(6) == 0 ? 2 : 4;
    return 0;
}
API int32_t VTSessionSetProperty(void*, const void* key, const void* value) {
    note(name(key) + "=" + name(value));
    return 0;
}
API int32_t VTCompressionSessionPrepareToEncodeFrames(Thing*) { return fails() ? -1 : 0; }
API Thing* VTCompressionSessionGetPixelBufferPool(Thing* e) { return fails() ? nullptr : e; }
static void encoded(Thing* e) {
    auto [p, at] = e->late.front();
    e->late.erase(e->late.begin());
    const uint32_t what = chance(30);
    Thing* s = what == 0 ? nullptr : thing("coded");
    if (s) {
        s->time = timeFor(at.value);
        s->decoded = chance(2) ? Time{} : timeFor(at.value - 500);
        s->lasts = timeFor(33333);
        if (what != 1) {
            s->block = thing("data");
            for (uint32_t n = what == 2 ? 0 : 1 + chance(3); n > 0; --n) {   // parts with their lengths in front
                const uint32_t size = 1 + chance(20);
                for (int b = e->prefix - 1; b >= 0; --b) s->block->data.push_back(uint8_t(size >> (8 * b)));
                for (uint32_t i = 0; i < size; ++i) s->block->data.push_back(uint8_t(chance(256)));
            }
        }
        if (what != 3) {
            s->format = thing("format");
            s->format->prefix = e->prefix;
            s->format->step = chance(20) == 0;   // refuses to tell its sets
            s->format->sets = {{0x67, 1, 2, uint8_t(chance(9))}, {0x68, 3, uint8_t(chance(9))}};
            if (chance(4) == 0) s->format->sets.pop_back();
            else if (chance(4) == 0) s->format->sets.push_back({});
        }
        if (chance(3)) {
            s->list = thing("list");
            s->list->step = int(chance(4));
            if (chance(2)) s->list->items[kCMSampleAttachmentKey_NotSync] = chance(3) ? kCFBooleanTrue : kCFBooleanFalse;
        }
    }
    reinterpret_cast<OnSample>(e->back)(e->to, nullptr, what == 4 && chance(4) == 0 ? -7 : 0, what == 5 ? 2 : 0, s);
    drop(s);
    drop(p);
}
API int32_t VTCompressionSessionEncodeFrame(Thing* e, Thing* p, Time at, Time lasts, void* how, void* ref, uint32_t* info) {
    std::string s = "encode" + said(at) + said(lasts) + number(how || ref || info) + number(p->step) + p->say;
    for (int plane = 0; plane < 2; ++plane)
        for (int y = 0; y < (plane ? (p->height + 1) / 2 : p->height); ++y)
            s += sum(p->data.data() + (plane ? p->line[0] * p->height : 0) + y * p->line[plane], size_t(plane ? (p->width + 1) / 2 * 2 : p->width));
    note(s);
    if (fails()) return -1;
    ++p->count;
    e->late.push_back({p, at});
    while (!e->late.empty() && chance(3)) encoded(e);
    return 0;
}
API int32_t VTCompressionSessionCompleteFrames(Thing* e, Time until) {
    note("complete" + said(until));
    while (!e->late.empty()) encoded(e);
    return 0;
}
API void VTCompressionSessionInvalidate(Thing*) { note("end"); }

// ---- AudioToolbox
struct Sound {
    double rate;
    uint32_t kind, flags, packet, frames, frame, channels, bits, none;
};
struct Buffers {
    uint32_t count, pad, channels, bytes;
    void* data;
};
struct About {
    int64_t start;
    uint32_t frames, bytes;
};
static std::string said(const Sound& s) {
    return std::to_string(s.rate) + number(s.kind) + number(s.flags) + number(s.packet) + number(s.frames) + number(s.frame) + number(s.channels) + number(s.bits) + number(s.none);
}
API int32_t AudioFormatGetProperty(uint32_t what, uint32_t size, const void* cookie, uint32_t* room, Sound* out) {
    note("info" + number(what) + sum(cookie, size) + number(*room) + " " + said(*out));
    if (fails() || chance(4) == 0) return -1;
    out->rate = chance(2) ? 22050 : 48000;
    out->channels = chance(4);
    out->frames = 1024;
    return 0;
}
API int32_t AudioConverterNew(const Sound* from, const Sound* to, Thing** out) {
    note("converter " + said(*from) + " to " + said(*to));
    if (fails()) return -1;
    *out = thing("converter");
    (*out)->channels = int(from->channels);
    (*out)->coded = from->kind != 0x6c70636d;
    return 0;
}
API int32_t AudioConverterDispose(Thing* c) {
    drop(c);
    return 0;
}
API int32_t AudioConverterReset(Thing* c) {
    c->held.clear();
    note("reset");
    return 0;
}
API int32_t AudioConverterSetProperty(Thing*, uint32_t what, uint32_t size, const void* v) {
    note("set" + number(what) + sum(v, size));
    return 0;
}
API int32_t AudioConverterGetProperty(Thing* c, uint32_t what, uint32_t* size, uint32_t* out) {
    note("get" + number(what) + number(*size));
    if (fails()) return -1;
    if (what == 0x7072696d) out[0] = chance(3000), out[1] = 7;
    else out[0] = chance(3) ? 700u * uint32_t(c->channels) : 0;
    return 0;
}
API int32_t AudioConverterFillComplexBuffer(Thing* c, int32_t (*feed)(Thing*, uint32_t*, Buffers*, About**, void*), void* self, uint32_t* packets, Buffers* to, About* about) {
    note("fill" + number(*packets) + number(to->count) + number(to->channels) + number(to->bytes) + number(about != nullptr));
    if (fails()) return -9;
    if (c->coded) {
        uint32_t n = 1;
        Buffers in{};
        About* one = nullptr;
        const int32_t st = c->held.empty() ? feed(c, &n, &in, &one, self) : 0;
        if (st || (n == 0 && c->held.empty())) {
            *packets = 0;
            return st;
        }
        if (c->held.empty()) {
            note("packet" + number(n) + number(in.count) + number(in.channels) + sum(in.data, in.bytes) + number(one->start) + number(one->frames) + number(one->bytes));
            c->held.assign(size_t(chance(3) * 1024 + 1), static_cast<uint8_t*>(in.data)[0]);
        }
        const uint32_t frames = std::min<uint32_t>(*packets, uint32_t(c->held.size() - 1));
        auto* f = static_cast<float*>(to->data);
        for (uint32_t i = 0; i < frames * uint32_t(c->channels); ++i) f[i] = float(c->held[0]) + float(i) / 8;
        c->held.clear();
        *packets = frames;
        return chance(3) ? 0x7265656c : 0;
    }
    // An encoder: takes what it can get until it has 1024 frames.
    const size_t frame = size_t(c->channels) * 4, whole = 1024 * frame;
    while (c->held.size() < whole) {
        uint32_t n = 1 + chance(1500);
        Buffers in{};
        in.count = 1;
        const int32_t st = feed(c, &n, &in, nullptr, self);
        note("fed" + number(st) + number(n) + number(in.bytes) + sum(in.data, in.bytes));
        if (st || n == 0) {
            if (!st && !c->held.empty()) {   // the end: the rest goes with silence
                c->held.resize(whole);
                break;
            }
            *packets = 0;
            return st;
        }
        c->held.insert(c->held.end(), static_cast<uint8_t*>(in.data), static_cast<uint8_t*>(in.data) + in.bytes);
    }
    const uint32_t size = 20 + chance(100), start = chance(4) ? 0 : chance(9);
    auto* out = static_cast<uint8_t*>(to->data);
    for (uint32_t i = 0; i < size; ++i) out[start + i] = c->held[i * 7 % whole];
    c->held.erase(c->held.begin(), c->held.begin() + long(whole));
    to->bytes = start ? start + size : size;
    *about = {start, 0, chance(5) || start ? size : 0};
    *packets = 1;
    return 0;
}

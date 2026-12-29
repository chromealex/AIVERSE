// The codecs of Apple (engine/video/apple) against played frameworks (played_videotoolbox.cpp): what they are told about the stream, the samples
// that reach them, pictures and sound that come back, late ones too, and every call that may fail. The sums are those of the C++ that the
// Fledge code took the place of.
#include "engine/video/CodecConfig.h"
#include "engine/video/VideoCodecPlatform.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi::video;

extern "C" {
void played_start(uint32_t seed, int failAt, bool texts);
const char* played_notes();
uint64_t played_sum();
int played_living();
}

namespace nemi::video {   // VideoCodecPlatform.h has them only on Apple's systems
std::unique_ptr<VideoDecoder> appleVideoDecoder(const Track& track);
std::unique_ptr<AudioDecoder> appleAudioDecoder(const Track& track);
std::unique_ptr<VideoEncoder> appleVideoEncoder(Codec codec);
std::unique_ptr<AudioEncoder> appleAudioEncoder(Codec codec);
} // namespace nemi::video

namespace {

uint64_t g_sum;
uint32_t g_random;
bool g_say;

void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) g_sum = (g_sum ^ static_cast<const uint8_t*>(data)[i]) * 0x100000001b3ull;
}
void add(int64_t v) {
    if (g_say) std::printf(" %lld", static_cast<long long>(v));
    add(&v, sizeof v);
}
void step(const char* name) {
    if (g_say) std::printf("\n%s", name);
    add(name, std::strlen(name));
}
uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}

void add(const std::vector<VideoFrame>& frames) {
    for (const VideoFrame& f : frames) {
        step("frame");
        add(f.ptsUs); add(f.durationUs); add(int64_t(f.width)); add(int64_t(f.height));
        add(int64_t(f.yuv.colorSpace.range)); add(int64_t(f.yuv.colorSpace.matrix));
        add(f.yuv.y.data(), f.yuv.y.size()); add(f.yuv.u.data(), f.yuv.u.size());
    }
}
void add(const std::vector<EncodedSample>& samples) {
    for (const EncodedSample& s : samples) {
        step("encoded");
        add(s.ptsUs); add(s.dtsUs); add(s.durationUs); add(int64_t(s.sync)); add(int64_t(s.data.size())); add(s.data.data(), s.data.size());
    }
}

void decodePictures(bool hevc) {
    nemi::video::Track t;
    t.codec = hevc ? Codec::Hevc : Codec::H264;
    t.width = 64 + 2 * chance(40);
    t.height = 32 + 2 * chance(20);
    ParameterSets ps;
    ps.sps = {{0x67, 100, 0, 31, 0xac, 0xd9, 0x40, 0x50, 0x05, 0xbb, 0x01, 0x10}};
    ps.pps = {{0x68, 0xee, 0x3c, 0x80}};
    t.codecConfig = makeAvcC(ps);
    if (hevc) {
        t.codecConfig.assign(23, 0);
        t.codecConfig[0] = 1; t.codecConfig[21] = 3; t.codecConfig[22] = 3;
        for (const uint8_t kind : {uint8_t(32), uint8_t(33), uint8_t(34)}) {
            const uint8_t nal[] = {uint8_t(0x80 | kind), 0, 1, 0, 4, uint8_t(kind << 1), 1, 5, 6};
            t.codecConfig.insert(t.codecConfig.end(), nal, nal + sizeof nal);
        }
    }
    const auto d = appleVideoDecoder(t);
    step("open"); add(int64_t(d != nullptr));
    if (!d) return;
    for (int i = 0; i < 12; ++i) {
        std::vector<uint8_t> sample = {0, 0, 0, uint8_t(5 + chance(9)), uint8_t(hevc ? (chance(2) ? 0x26 : 0x02) : (chance(2) ? 0x65 : 0x41))};
        while (sample.size() < size_t(sample[3]) + 4) sample.push_back(uint8_t(chance(256)));
        if (chance(15) == 0) sample.pop_back();
        std::vector<VideoFrame> out;
        const bool ok = d->decode(sample, i * 16667 - 5000, 16667, out);
        step("decode"); add(int64_t(ok)); add(out);
        if (chance(9) == 0) d->reset();
    }
    std::vector<VideoFrame> out;
    d->flush(out);
    step("flush"); add(out);
}

void decodeSound() {
    nemi::video::Track t;
    t.codec = Codec::Aac;
    t.channels = 1;
    t.codecConfig = makeAudioSpecificConfig(2, 44100, int(chance(3)));
    const auto d = appleAudioDecoder(t);
    step("open"); add(int64_t(d != nullptr));
    if (!d) return;
    for (int i = 0; i < 12; ++i) {
        std::vector<uint8_t> sample(1 + chance(300));
        for (uint8_t& b : sample) b = uint8_t(chance(256));
        std::vector<AudioBlock> out;
        const bool ok = d->decode(sample, i * 23220, out);
        step("decode"); add(int64_t(ok));
        for (const AudioBlock& b : out) {
            step("block");
            add(b.ptsUs); add(int64_t(b.sampleRate)); add(int64_t(b.channels)); add(b.samples.data(), b.samples.size() * 4);
        }
        if (chance(9) == 0) d->reset();
    }
}

void encodePictures() {
    const auto e = appleVideoEncoder(Codec::H264);
    VideoEncoderConfig c;
    c.width = int(32 + 2 * chance(30)); c.height = int(16 + 2 * chance(20));
    c.fpsNum = int(chance(3)) * 30; c.fpsDen = int(chance(3)); c.bitrateKbps = int(chance(9000)); c.keyframeInterval = int(chance(90));
    const bool begun = e->begin(c);
    step("begin"); add(int64_t(begun));
    if (!begun) return;
    for (int i = 0; i < 12; ++i) {
        VideoFrame f;
        f.width = c.width + (chance(15) == 0 ? 2 : 0); f.height = c.height;
        f.ptsUs = i * 33333;
        if (chance(3)) {
            f.layout = PixelLayout::Nv12;
            f.yuv = YuvImage::allocate(f.width, f.height, YuvLayout::Nv12, {});
            for (uint8_t& b : f.yuv.y) b = uint8_t(chance(256));
            for (uint8_t& b : f.yuv.u) b = uint8_t(chance(256));
        } else {
            f.rgba.resize(size_t(f.width) * size_t(f.height));
            for (uint32_t& p : f.rgba) p = chance(1 << 24);
        }
        std::vector<EncodedSample> out;
        const bool ok = e->encode(f, out);
        step("encode"); add(int64_t(ok)); add(out);
    }
    std::vector<EncodedSample> out;
    const bool ok = e->finish(out);
    step("finish"); add(int64_t(ok)); add(out);
    const auto config = e->codecConfig();
    add(config.data(), config.size());
}

void encodeSound() {
    const auto e = appleAudioEncoder(Codec::Aac);
    const auto channels = uint16_t(1 + chance(2));
    const bool begun = e->begin(chance(2) ? 48000 : 44100, channels);
    step("begin"); add(int64_t(begun)); add(int64_t(e->primingFrames()));
    if (!begun) return;
    for (int i = 0; i < 12; ++i) {
        std::vector<float> in(chance(3000) * channels + (chance(9) == 0 ? 1 : 0));
        for (float& v : in) {
            v = (float(chance(1 << 16)) - 32768.f) / 30000.f;
            if (chance(20) == 0) v = (float(chance(2000)) + .5f) / 32767.f * (chance(2) ? 1.f : -1.f);
        }
        std::vector<EncodedSample> out;
        const bool ok = e->encode(in, out);
        step("encode"); add(int64_t(ok)); add(out);
        if (!ok && in.size() % channels == 0) return;   // nobody goes on after that
    }
    std::vector<EncodedSample> out;
    const bool ok = e->finish(out);
    step("finish"); add(int64_t(ok)); add(out);
    const auto config = e->codecConfig();
    add(config.data(), config.size());
}

} // namespace

int main(int argc, char** argv) {
    struct Part { const char* name; void (*run)(); uint64_t want; };
    const Part parts[] = {{"h264", [] { decodePictures(false); }, 0x706cc54d70ffce96}, {"hevc", [] { decodePictures(true); }, 0xa7d936277f8b0c73}, {"aac", decodeSound, 0xca16b529f81b4ab6},
                          {"to h264", encodePictures, 0x38ab8243be38b340}, {"to aac", encodeSound, 0x3e3659c0a076a995}};
    int bad = 0;
    const int only = argc > 1 ? std::atoi(argv[1]) : -1;
    g_say = argc > 1;
    for (const Part& part : parts) {
        uint64_t all = 0xcbf29ce484222325ull;
        for (int round = 0; round < 1000; ++round) {
            if (g_say && only != round) continue;
            g_sum = 0xcbf29ce484222325ull;
            g_random = uint32_t(round) * 7919u + 17u;
            played_start(uint32_t(round), round % 2 ? 1 + (round / 2) % 90 : 0, g_say);
            part.run();
            if (played_living()) std::printf("%s round %d: %d objects are left\n", part.name, round, played_living()), bad = 1;
            if (g_say) std::printf("\n%s", played_notes());
            all = (all ^ g_sum) * 0x100000001b3ull;
            all = (all ^ played_sum()) * 0x100000001b3ull;
            if (g_say) std::printf("\n%s round %d 0x%016llx\n", part.name, round, static_cast<unsigned long long>(all));
        }
        if (!g_say && all != part.want) std::printf("%s 0x%016llx\n", part.name, static_cast<unsigned long long>(all)), bad = 1;
    }
    return bad;
}

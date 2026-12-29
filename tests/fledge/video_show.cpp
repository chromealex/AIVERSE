// Colours, clock, plain sound, cameras and recording of a video: the sums are those of the C++ that these rules had before Fledge.
#include "engine/video/CameraCapture.h"
#include "engine/video/ClipRecorder.h"
#include "engine/video/VideoClock.h"
#include "engine/video/VideoCodec.h"
#include "engine/video/VideoColor.h"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using namespace nemi::video;

namespace {
struct Random {
    uint64_t seed;
    uint32_t operator()(uint32_t n) {
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(seed >> 33) % n;
    }
};

struct Sum {
    uint64_t h = 0xcbf29ce484222325ull, n = 0;
    void bytes(const void* p, size_t size) {
        for (size_t i = 0; i < size; ++i) h = (h ^ static_cast<const unsigned char*>(p)[i]) * 0x100000001b3ull;
        ++n;
    }
    void add(int64_t v) { bytes(&v, sizeof v); }
    template <class T> void list(const std::vector<T>& v) {
        add(int64_t(v.size()));
        if (!v.empty()) bytes(v.data(), v.size() * sizeof(T));
    }
};

std::vector<uint32_t> picture(Random& r, int w, int h, bool smooth) {
    std::vector<uint32_t> out(size_t(w) * size_t(h));
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            out[size_t(y) * size_t(w) + size_t(x)] = smooth ? uint32_t(x * 255 / w) | uint32_t(y * 255 / h) << 8 | uint32_t((x + y) & 255) << 16 | 0xff000000u
                                                            : r(1u << 30) * 5u + r(256);
    return out;
}

Sum colours() {
    Sum sum;
    Random r{1};
    for (int c = 0; c < 400; ++c) {
        const YuvColorSpace cs{r(2) ? YuvMatrix::Bt709 : YuvMatrix::Bt601, r(2) ? YuvRange::Limited : YuvRange::Full};
        const auto a = yuvToRgbCoefficients(cs);
        const auto b = rgbToYuvCoefficients(cs);
        sum.bytes(&a, sizeof a);
        sum.bytes(&b, sizeof b);
        const int w = 1 + int(r(70)), h = 1 + int(r(40));
        const auto rgba = picture(r, w, h, false);
        YuvImage yuv;
        yuv.colorSpace = cs;
        sum.add(rgbaToNv12(rgba, w, h, yuv));
        sum.list(yuv.y);
        sum.list(yuv.u);
        YuvImage other = YuvImage::allocate(w, h, r(2) ? YuvLayout::Nv12 : YuvLayout::I420, cs);
        for (auto* plane : {&other.y, &other.u, &other.v})
            for (auto& v : *plane) v = uint8_t(r(256));
        std::vector<uint32_t> out(rgba.size());
        sum.add(yuvToRgba(yuv, out));
        sum.list(out);
        sum.add(yuvToRgba(other, out));
        sum.list(out);
        sum.add(rgbaHalve(rgba, w, h, out));
        sum.list(out);
        const int ow = 1 + int(r(90)), oh = 1 + int(r(60));
        out.assign(size_t(ow) * size_t(oh), 0);
        rgbaNearest(rgba, w, h, out, ow, oh);
        sum.list(out);
        const uint32_t p = r(1u << 30) * 7u, q = r(1u << 30) * 11u;
        sum.add(halvePixel(p, q, ~p, ~q));
        const int y = int(r(256)), u = int(r(256)), v = int(r(256));
        sum.add(yuvToRgbaPixel(y, u, v, a));
        sum.add(rgbaToNv12(rgba, w + 1, h, yuv));
    }
    return sum;
}

Sum clock() {
    Sum sum;
    Random r{2};
    for (int c = 0; c < 300; ++c) {
        MediaClock t;
        VoiceClock voice;
        const int64_t length = r(8) ? int64_t(r(4000000)) : 0;
        t.setDuration(length);
        t.setLoop(r(2) != 0);
        float at = 0;
        for (int i = 0; i < 60; ++i) {
            switch (r(12)) {
                case 0: t.play(); break;
                case 1: t.pause(); break;
                case 2: t.seek(int64_t(r(6000000)) - 1000000); voice.seekPending = true; break;
                case 3: t.setRate(int32_t(r(20000)) - 1000); break;
                case 4: t.setLoop(r(2) != 0); break;
                case 5: t.setDuration(int64_t(r(4000000)) - 100); break;
                case 6: case 7: t.syncToAudio(int64_t(r(9000000)) - 1000); break;
                default: t.advance(int64_t(r(300000)) - 1000); break;
            }
            const int64_t dt = r(200000);
            if (r(3)) at = r(6) ? at + float(r(1000)) * 0.0004f : 0.0f;
            const bool leads = r(5) != 0;
            voice.hear(at, dt, length, leads);
            sum.add(t.position()); sum.add(t.duration()); sum.add(t.rate()); sum.add(t.loops());
            sum.add(t.playing()); sum.add(t.ended()); sum.add(t.looping());
            sum.add(voice.heardUs); sum.add(voice.loops); sum.add(voice.stallUs); sum.add(voice.seekPending);
            std::vector<int64_t> times(r(9));
            int64_t next = 0;
            for (auto& x : times) x = next += r(900);
            const FramePick p = pickFrame(times, r(5000));
            sum.add(p.index); sum.add(p.dropped); sum.add(p.starving);
        }
    }
    return sum;
}

Sum sound() {
    Sum sum;
    Random r{3};
    for (int c = 0; c < 300; ++c) {
        Track t;
        t.codec = c % 3 == 0 ? Codec::PcmF32LE : c % 3 == 1 ? Codec::PcmS16BE : Codec::PcmS16LE;
        t.channels = uint16_t(1 + r(2)); t.sampleRate = 48000;
        std::vector<uint8_t> raw(r(300));
        for (auto& x : raw) x = uint8_t(r(256));
        if (t.codec == Codec::PcmF32LE)
            for (size_t i = 3; i < raw.size(); i += 4) raw[i] = uint8_t(60 + r(4) + 128 * r(2));   // no NaN
        std::vector<AudioBlock> blocks;
        const auto d = createAudioDecoder(t);
        sum.add(d->decode(raw, c, blocks));
        sum.list(blocks[0].samples);
        std::vector<float> in(size_t(t.channels) * r(100));
        for (auto& x : in) x = (float(r(30001)) - 15000.0f) / 12000.0f;
        if (!in.empty()) in[0] = r(2) ? 1e30f * 1e30f : 0.5f / 32767.0f;
        const auto e = createAudioEncoder(Codec::PcmS16LE);
        std::vector<EncodedSample> out;
        sum.add(e->begin(44100, t.channels)); sum.add(e->encode(in, out)); sum.add(e->encode(in, out));
        for (const auto& s : out) { sum.list(s.data); sum.add(s.ptsUs); sum.add(s.durationUs); }
    }
    return sum;
}

Sum cameras() {
    Sum sum;
    Random r{4};
    const std::string_view names[] = {"nv12", "yuyv", "mjpeg", "rgba"};
    for (int c = 0; c < 2000; ++c) {
        std::vector<CameraMode> modes(r(8));
        for (auto& m : modes) {
            m.width = 160 * int(1 + r(12)); m.height = 120 * int(1 + r(9)); m.fps = int(r(5)) * 15;
            m.format = std::string(names[r(4)]);
        }
        const std::span<const std::string_view> liked(names, r(4));
        const int w = 160 * int(1 + r(12)), h = 120 * int(1 + r(9)), fps = int(r(3)) * 30;
        const CameraMode* m = chooseCameraMode(modes, w, h, fps, liked);
        sum.add(m ? m - modes.data() : -1);
    }
    for (int c = 0; c < 200; ++c) {
        VideoFrame f;
        f.width = 1 + int(r(60)); f.height = 1 + int(r(40));
        f.rgba = picture(r, f.width, f.height, r(2) != 0);
        VideoEncoderConfig config;
        config.width = f.width; config.height = f.height; config.quality = 1 + int(r(95));
        const auto e = createVideoEncoder(Codec::Mjpeg);
        std::vector<EncodedSample> out;
        sum.add(e->begin(config)); sum.add(e->encode(f, out));
        std::vector<uint8_t> jpeg = out[0].data;
        sum.list(jpeg);
        Track t;
        t.codec = Codec::Mjpeg;
        const auto d = createVideoDecoder(t);
        std::vector<VideoFrame> back;
        sum.add(d->decode(jpeg, 1, 2, back));
        sum.add(back[0].width); sum.add(back[0].height); sum.list(back[0].rgba);
        std::vector<uint8_t> bare;   // without its tables, as some cameras send it
        size_t i = 2;
        bare.assign(jpeg.begin(), jpeg.begin() + 2);
        while (jpeg[i + 1] != 0xda) {
            const size_t size = 2 + (size_t(jpeg[i + 2]) << 8 | jpeg[i + 3]);
            if (jpeg[i + 1] != 0xc4) bare.insert(bare.end(), jpeg.begin() + long(i), jpeg.begin() + long(i + size));
            i += size;
        }
        bare.insert(bare.end(), jpeg.begin() + long(i), jpeg.end());
        sum.list(mjpegWithHuffmanTables(bare));
        sum.list(mjpegWithHuffmanTables(jpeg));
        bare.resize(r(uint32_t(bare.size())));
        if (bare.size() > 4) bare[2 + r(uint32_t(bare.size() - 2))] = uint8_t(r(256));
        sum.list(mjpegWithHuffmanTables(bare));
        back.clear();
        jpeg.resize(jpeg.size() / 8);
        sum.add(d->decode(jpeg, 1, 2, back));
    }
    return sum;
}

Sum clips() {
    Sum sum;
    Random r{5};
    const auto folder = std::filesystem::temp_directory_path() / "nemi_fledge_video_show";
    std::filesystem::create_directories(folder);
    const auto file = [&](const std::string& path) {
        std::ifstream in(path, std::ios::binary);
        sum.list(std::vector<char>(std::istreambuf_iterator<char>(in), {}));
    };
    for (int c = 0; c < 500; ++c) {
        const int w = int(r(5000)), h = int(r(3000)), mw = int(r(2500)), mh = int(r(1500));
        int a = 0, b = 0, n = 0;
        clipSize(w, h, mw, mh, a, b, n);
        sum.add(a); sum.add(b); sum.add(n);
    }
    for (int c = 0; c < 60; ++c) {
        const bool replay = c % 2 != 0;
        ClipConfig config;
        config.path = (folder / "clip.mp4").string();
        config.fps = 5 + int(r(50));
        config.quality = 80;
        config.maxWidth = 20 + int(r(40)); config.maxHeight = 20 + int(r(40));
        config.sound = r(4) != 0;
        config.sampleRate = r(2) ? 48000 : 22050;
        config.channels = uint16_t(1 + r(2));
        config.maxQueuedFrames = 1 + r(3);
        config.maxSeconds = r(4) ? 0 : 1.5;
        config.replaySeconds = replay ? 0.2 + 0.1 * r(10) : 0;
        config.threaded = false;
        ClipRecorder clip;
        sum.add(clip.start(config));
        int64_t now = r(50000);
        const int width = 8 + int(r(50)), height = 8 + int(r(50));
        for (int i = 0; i < 80; ++i) {
            now += r(8) ? r(40000) : r(200000);
            sum.add(clip.frameDue(now));
            VideoFrame f;
            const bool other = !r(20);
            f.width = other ? width + 7 : width; f.height = other ? height + 3 : height;
            f.ptsUs = now;
            f.rgba = picture(r, f.width, f.height, true);
            sum.add(clip.pushFrame(std::move(f)));
            std::vector<float> heard(size_t(config.channels) * r(1500));
            for (auto& x : heard) x = float(r(2001)) * 0.001f - 1.0f;
            clip.pushSound(heard);
            if (r(3)) clip.pump();
            const ClipStatus s = clip.status();
            sum.add(int64_t(s.frames)); sum.add(int64_t(s.dropped)); sum.add(int64_t(s.missed)); sum.add(s.durationUs); sum.add(int64_t(s.bytes));
            if (replay && !r(25)) {
                sum.add(clip.saveReplay((folder / "replay.mp4").string()));
                clip.pump();
                const ReplayStatus q = clip.replayStatus();
                sum.add(q.ok); sum.add(int64_t(q.frames)); sum.add(q.durationUs); sum.add(int64_t(q.bytes));
                if (q.ok) file(q.path);
            }
        }
        ClipStatus s;
        sum.add(clip.stop(&s));
        sum.add(s.ok); sum.add(int64_t(s.frames)); sum.add(s.durationUs); sum.add(int64_t(s.bytes)); sum.add(s.width); sum.add(s.height);
        if (!replay) file(s.path);
    }
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    return sum;
}
} // namespace

int main(int argc, char**) {
    struct { const char* name; Sum (*run)(); uint64_t want; } const all[] = {
        {"colours", colours, 0xbf5e4d17becf21c9}, {"clock", clock, 0xec1c282c5e4dd531},
        {"sound", sound, 0x2b9b5c16259b3cde}, {"cameras", cameras, 0xd55f95e8747921a3}, {"clips", clips, 0xf8a24ed69dcac2e5},
    };
    int wrong = 0;
    for (const auto& part : all) {
        const Sum s = part.run();
        if (argc > 1 || s.h != part.want) std::printf("%s 0x%016llx %llu\n", part.name, static_cast<unsigned long long>(s.h), static_cast<unsigned long long>(s.n));
#if defined(__APPLE__)
        if (part.run == clips) continue;   // the encoder of the system, which gives other bytes each time
#endif
        if (s.h != part.want) ++wrong;
    }
    return argc > 1 ? 0 : wrong;
}

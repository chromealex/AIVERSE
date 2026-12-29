// The recording of clips (engine/video/ClipRecorder.h, engine/fledge/clip_recorder.fdg) with played encoders that are late, refuse, fail or give
// their pictures in another order: files, replays and states give the sum that the C++ of before gave.
#define createVideoEncoder playedVideoEncoder
#define createAudioEncoder playedAudioEncoder
#ifdef CLIP_RECORDER_APART
#include "engine/video/ClipRecorder.h"
#else
#include "engine/video/ClipRecorder.cpp"
#endif

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <random>

namespace {
using namespace nemi::video;

std::mt19937_64 numbers;
uint64_t sum = 1469598103934665603ull;
bool telling = false;

int below(int n) { return int(numbers() % uint64_t(n)); }
void add(int64_t x) { sum = (sum ^ uint64_t(x)) * 1099511628211ull; }
void add(const std::string& s) {
    add(int64_t(s.size()));
    for (const char c : s) add(c);
}

// How the encoders of a round behave.
struct Manner {
    bool system = false, late = false, configLate = false, swapped = false, refusesPictures = false, refusesSound = false, refusesPlain = false;
    int late_by = 0, soundFails = -1, pictureFails = -1, endFails = 0, soundLasts = 1024, priming = 0;
    Codec video = Codec::H264, audio = Codec::Aac;
} manner;

uint8_t mark(const void* p, size_t n) {
    uint32_t h = 7;
    for (size_t i = 0; i < n; i += 5) h = h * 31 + static_cast<const uint8_t*>(p)[i];
    return uint8_t(h);
}

struct Pictures : VideoEncoder {
    bool plain;
    int seen = 0, group = 1, us = 0;
    std::deque<EncodedSample> inside;
    explicit Pictures(bool p) : plain(p) {}
    std::string_view backend() const override { return plain ? "builtin" : "played"; }
    Codec codec() const override { return plain ? Codec::Mjpeg : manner.video; }
    bool begin(const VideoEncoderConfig& c) override {
        add(c.width); add(c.height); add(c.keyframeInterval); add(c.bitrateKbps);
        group = c.keyframeInterval;
        us = 1000000 / c.fpsNum;
        return plain ? !manner.refusesPlain : !manner.refusesPictures;
    }
    PixelLayout inputLayout() const override { return plain ? PixelLayout::Rgba8 : PixelLayout::Nv12; }
    size_t inFlight() const override { return !plain && manner.late ? inside.size() : 0; }
    void collect(std::vector<EncodedSample>& out) override {
        if (!plain && manner.late) give(out, seen < 0 ? 0 : manner.late_by, 2);
    }
    std::vector<uint8_t> codecConfig() const override {
        if (plain || (manner.configLate && seen >= 0 && seen < 3)) return {};
        return {1, 100, 0, 31, 0xff, 0xe1, 0, 4, 0x67, 100, 0, 31, 1, 0, 2, 0x68, 1};
    }
    void give(std::vector<EncodedSample>& out, int stay, int most) {
        while (int(inside.size()) > stay && most-- > 0) { out.push_back(std::move(inside.front())); inside.pop_front(); }
    }
    bool encode(const VideoFrame& f, std::vector<EncodedSample>& out) override {
        add(f.ptsUs); add(f.durationUs); add(f.width); add(f.height); add(int(f.layout));
        const uint8_t m = f.layout == PixelLayout::Rgba8 ? mark(f.rgba.data(), f.rgba.size() * 4) : mark(f.yuv.y.data(), f.yuv.y.size());
        if (!plain && seen == manner.pictureFails) return false;
        EncodedSample s;
        s.data.assign(size_t(1 + m % 7), m);
        s.dtsUs = f.ptsUs;
        s.ptsUs = f.ptsUs + (!plain && manner.swapped ? us * (1 + seen % 3) : 0);
        s.durationUs = f.durationUs;
        s.sync = plain || seen % group == 0;
        ++seen;
        inside.push_back(std::move(s));
        if (plain) give(out, 0, 9);
        else if (!manner.late) give(out, manner.late_by, 9);
        return true;
    }
    bool finish(std::vector<EncodedSample>& out) override {
        seen = -1;
        if (!plain && manner.endFails == 1) return false;
        if (plain || !manner.late) give(out, 0, 1000);
        return true;
    }
};

struct Sounds : AudioEncoder {
    bool plain, ended = false;
    int calls = 0;
    uint16_t channels = 2;
    uint32_t rate = 48000;
    std::vector<float> rest;
    int64_t at = 0;
    std::vector<EncodedSample> inside;
    explicit Sounds(bool p) : plain(p) {}
    std::string_view backend() const override { return plain ? "builtin" : "played"; }
    Codec codec() const override { return plain ? Codec::PcmS16LE : manner.audio; }
    bool begin(uint32_t r, uint16_t c) override { rate = r; channels = c; return plain || !manner.refusesSound; }
    std::vector<uint8_t> codecConfig() const override { return plain ? std::vector<uint8_t>{} : std::vector<uint8_t>{0x11, 0x90}; }
    uint32_t primingFrames() const override { return plain ? 0 : uint32_t(manner.priming); }
    size_t inFlight() const override { return !plain && manner.late ? inside.size() : 0; }
    void collect(std::vector<EncodedSample>& out) override {
        if (plain || !manner.late || inside.empty() || (!ended && int(inside.size()) <= manner.late_by)) return;
        out.push_back(std::move(inside.front()));
        inside.erase(inside.begin());
    }
    void cut(size_t frames) {
        while (rest.size() >= frames * channels && !rest.empty()) {
            const size_t n = std::min(rest.size(), frames * channels);
            EncodedSample s;
            if (plain) s.data.assign(n * 2, mark(rest.data(), n * 4));
            else s.data.assign(at % 11 == 10 ? 0 : 3, mark(rest.data(), n * 4));
            s.ptsUs = s.dtsUs = at * 21333;
            s.durationUs = int64_t(n / channels) * 1000000 / rate;
            rest.erase(rest.begin(), rest.begin() + ptrdiff_t(n));
            inside.push_back(std::move(s));
            ++at;
        }
    }
    void give(std::vector<EncodedSample>& out) {
        if (!plain && manner.late) return;
        for (auto& s : inside) out.push_back(std::move(s));
        inside.clear();
    }
    bool encode(std::span<const float> s, std::vector<EncodedSample>& out) override {
        add(int64_t(s.size())); add(mark(s.data(), s.size() * 4));
        if (!plain && calls++ == manner.soundFails) return false;
        rest.insert(rest.end(), s.begin(), s.end());
        if (plain) { if (!rest.empty()) cut(rest.size() / channels); } else cut(size_t(manner.soundLasts));
        give(out);
        return true;
    }
    bool finish(std::vector<EncodedSample>& out) override {
        ended = true;
        if (!plain && manner.endFails == 2) return false;
        if (!rest.empty()) cut(rest.size() / channels);
        give(out);
        return true;
    }
};

void state(const ClipRecorder& r) {
    const ClipStatus s = r.status();
    add(s.recording); add(s.finished); add(s.ok);
    add(std::filesystem::path(s.path).extension().string());
    add(s.videoBackend); add(s.audioBackend); add(s.error);
    add(int(s.videoCodec)); add(int(s.audioCodec)); add(s.width); add(s.height);
    add(int64_t(s.frames)); add(int64_t(s.dropped)); add(int64_t(s.missed)); add(s.durationUs); add(int64_t(s.bytes));
    const ReplayStatus p = r.replayStatus();
    add(int64_t(p.saved)); add(p.ok); add(int64_t(p.frames)); add(p.durationUs); add(int64_t(p.bytes)); add(p.error);
    add(std::filesystem::path(p.path).filename().string());
    if (telling) std::printf("  %d%d%d %s %s %dx%d frames %d lost %d missed %d us %lld bytes %d | saved %d ok %d %d %lld %d %s | %016llx\n", s.recording, s.finished, s.ok,
                             s.videoBackend.c_str(), s.error.c_str(), s.width, s.height, int(s.frames), int(s.dropped), int(s.missed), (long long)s.durationUs,
                             int(s.bytes), int(p.saved), p.ok, int(p.frames), (long long)p.durationUs, int(p.bytes), p.error.c_str(), (unsigned long long)sum);
}

void files(const std::filesystem::path& folder) {
    for (const char* name : {"clip.mp4", "clip.mov", "replay.mp4", "replay.mov"}) {
        std::ifstream f(folder / name, std::ios::binary);
        add(f.good());
        if (f.good()) add(std::string(std::istreambuf_iterator<char>(f), {}));
        f.close();
        std::error_code ec;
        std::filesystem::remove(folder / name, ec);
    }
}

void round(int number, const std::filesystem::path& folder) {
    numbers.seed(uint64_t(number));
    manner = {};
    manner.system = below(5) != 0;
    manner.late = below(3) == 0;
    manner.configLate = below(3) == 0;
    manner.swapped = below(4) == 0;
    manner.refusesPictures = below(8) == 0;
    manner.refusesSound = below(10) == 0;
    manner.refusesPlain = below(30) == 0;
    manner.late_by = below(4);
    if (!below(8)) manner.soundFails = below(12);
    if (!below(12)) manner.pictureFails = below(30);
    if (!below(8)) manner.endFails = 1 + below(2);
    manner.priming = below(2) ? 2112 : below(1500);
    if (!below(4)) manner.video = Codec::Hevc;
    ClipConfig c;
    c.path = (folder / "clip.bin").string();
    c.threaded = false;
    const int rates[] = {30, 60, 24, 0, 7};
    c.fps = rates[below(5)];
    c.maxWidth = 4 + below(40);
    c.maxHeight = 4 + below(40);
    c.sound = below(5) != 0;
    c.sampleRate = below(3) ? 48000 : 8000;
    c.channels = uint16_t(1 + below(3));
    c.maxQueuedFrames = size_t(below(4) + 1);
    if (!below(4)) c.maxSeconds = 0.5;
    if (!below(2)) c.replaySeconds = 0.05 + 0.1 * below(8);
    ClipRecorder r;
    std::string error;
    add(r.start(c, &error));
    add(error);
    state(r);
    int64_t us = below(3) ? 0 : below(200000);
    int w = 1 + below(60), h = 1 + below(60);
    const int steps = below(80);
    for (int i = 0; i < steps; ++i) {
        const int64_t step = below(9) ? 1000000 / 60 + below(4000) : below(300000);
        us += step;
        if (!below(40)) { w = 1 + below(60); h = 1 + below(60); }
        if (below(12)) {
            std::vector<float> sound(size_t(step * c.sampleRate / 1000000) * c.channels + size_t(below(20) ? 0 : 1));
            const float first = float(below(1000)) / 1000.f;
            for (size_t k = 0; k < sound.size(); ++k) sound[k] = first + float(k % 17) / 100.f;
            r.pushSound(sound);
        }
        const bool due = r.frameDue(us);
        add(due);
        if (due || !below(10)) {
            const uint8_t from = uint8_t(below(256));
            std::vector<uint8_t> rgba(size_t(w) * size_t(h) * 4);
            for (size_t k = 0; k < rgba.size(); ++k) rgba[k] = uint8_t(from + k * 7 + k / 50);
            if (below(6)) add(r.pushFrame(w, h, std::move(rgba), us));
            else {
                VideoFrame f;
                f.width = w; f.height = h; f.ptsUs = us;
                f.layout = PixelLayout::Nv12;
                std::vector<uint32_t> words(size_t(w) * size_t(h));
                std::memcpy(words.data(), rgba.data(), rgba.size());
                if (w % 2 == 0 && h % 2 == 0 && rgbaToNv12(words, w, h, f.yuv)) add(r.pushFrame(std::move(f)));
            }
        }
        if (!below(15)) add(r.saveReplay((folder / "replay.bin").string()));
        if (below(4)) r.pump();
        if (!below(5)) state(r);
    }
    ClipStatus last;
    add(r.stop(&last));
    for (int i = 0; i < 200 && !r.finished(); ++i) r.pump();
    add(r.finished());
    state(r);
    files(folder);
}
} // namespace

namespace nemi::video {
std::unique_ptr<VideoEncoder> playedVideoEncoder(Codec c, std::string*) {
    return std::make_unique<Pictures>(c == Codec::Mjpeg || !manner.system);
}
std::unique_ptr<AudioEncoder> playedAudioEncoder(Codec c, std::string*) {
    return std::make_unique<Sounds>(c == Codec::PcmS16LE || !manner.system);
}
} // namespace nemi::video

// clip_recorder [FIRST COUNT [x]]: the sum of each round, x: with every state.
int main(int argc, char** argv) {
    const int first = argc > 2 ? std::atoi(argv[1]) : 0, count = argc > 2 ? std::atoi(argv[2]) : 300;
    telling = argc > 3;
    const auto folder = std::filesystem::temp_directory_path() / ("nemi_clip_recorder_" + std::to_string(std::random_device{}()));
    std::filesystem::create_directories(folder);
    for (int i = first; i < first + count; ++i) {
        round(i, folder);
        if (argc > 2) std::printf("%d %016llx\n", i, (unsigned long long)sum);
    }
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    const uint64_t want = 0x01ad36f05c0a17f8ull;
    std::printf("%016llx\n", (unsigned long long)sum);
    return argc > 2 || sum == want ? 0 : 1;
}

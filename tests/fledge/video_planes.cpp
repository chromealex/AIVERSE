// Pictures of decoders and cameras put into frames, and parts of music played together: random ones, as the C++ code gave them
// (engine/video/VideoCodecPlatform.h, engine/audio/gen/ProceduralSound.cpp).
#include "engine/audio/gen/SoundProvider.h"
#include "engine/audio/gen/ProceduralSound.h"
#include "engine/video/VideoCodecPlatform.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numeric>
#include <random>

using namespace nemi;
using namespace nemi::video;

namespace {
uint64_t sum = 1469598103934665603ull;
void add(uint64_t x) { sum = (sum ^ x) * 1099511628211ull; }
int wrong = 0;
void check(const char* what, uint64_t want) {
    std::printf("%s 0x%016llx\n", what, static_cast<unsigned long long>(sum));
    if (want && sum != want) { std::printf("  differs from the C++ code: 0x%016llx\n", static_cast<unsigned long long>(want)); ++wrong; }
    sum = 1469598103934665603ull;
}
std::mt19937 g(11);
int R(int n) { return int(g() % uint32_t(n)); }
void add(const VideoFrame& f) {
    add(uint64_t(f.width)); add(uint64_t(f.height)); add(uint64_t(f.ptsUs));
    for (const uint8_t v : f.yuv.y) add(v);
    for (const uint8_t v : f.yuv.u) add(v);
}
std::vector<uint8_t> bytes(size_t n) {
    std::vector<uint8_t> b(n);
    for (auto& v : b) v = uint8_t(g());
    return b;
}
} // namespace

int main() {
    for (int k = 0; k < 400; ++k) {
        const int w = 1 + R(80), h = 1 + R(50), cw = (w + 1) / 2, ch = (h + 1) / 2;
        const size_t a = size_t(w + R(20)), b = size_t(2 * cw + R(20)), c = size_t(cw + R(9));
        const auto y = bytes(a * 2 * size_t(h)), uv = bytes(b * 2 * size_t(ch)), v = bytes(c * size_t(ch));
        add(nv12Frame(w, h, {}, y.data(), a, uv.data(), b, k));
        add(nv12Frame(w, h, {}, y.data(), a, uv.data(), b, k, true));
        add(p010Frame(w, h, {}, y.data(), a * 2, uv.data(), b * 2, k));
        add(i420Frame(w, h, {}, y.data(), a, uv.data(), c, v.data(), c, k));
        const size_t wide = size_t(4 * cw + R(10));
        const auto web = bytes(wide * size_t(h));
        add(yuyvFrame(w, h, {}, web.data(), wide, k));
    }
    check("frames", 0x6a856da70a5d11daull);
    // The sines and powers of music come from the C library, whose last bits differ between systems: the sum is that of glibc, and
    // everywhere the parts have the same lengths and, but for a thousandth, the same loudness.
    std::vector<double> loud;
    for (const char* text : {"calm piano", "tense chiptune battle", "happy orchestral waltz", "dark drums"}) {
        audio::gen::SoundRequest q;
        q.kind = audio::gen::SoundKind::Music; q.text = text; q.seed = uint32_t(R(1000)); q.bars = 4; q.sampleRate = 22050;
        const auto r = audio::gen::generateSound(q);
        add(r.ok); add(r.stems.size());
        for (const auto& s : r.stems) {
            loud.push_back(double(s.clip->pcm.size()));
            loud.push_back(std::sqrt(std::accumulate(s.clip->pcm.begin(), s.clip->pcm.end(), 0.0, [](double all, double v) { return all + v * v; }) / loud.back()));
            for (const int16_t v : s.clip->pcm) add(uint16_t(v));
        }
    }
#ifdef __GLIBC__
    check("music", 0x8c700406387f1f9full);
#endif
    const std::vector<double> want{
        588000.00, 1857.06, 588000.00, 3163.39, 588000.00, 1283.58, 588000.00, 1539.23, 407076.00, 1314.24, 407076.00, 4130.02,
        407076.00, 1460.30, 407076.00, 2833.37, 264600.00, 2141.12, 264600.00, 4367.62, 264600.00, 1996.64, 264600.00, 4176.45,
        529200.00, 4176.81, 529200.00, 6507.20, 529200.00, 2604.62};
    if (!std::ranges::equal(loud, want, [](double a, double b) { return std::abs(a - b) <= 0.001 * b; })) {
        std::printf("music differs from the C++ code:");
        for (const double v : loud) std::printf(" %.2f,", v);
        std::printf("\n");
        ++wrong;
    }
    return wrong != 0;
}

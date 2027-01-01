// The cameras of macOS and iOS (engine/video/apple/CameraApple.cpp) against a played AVFoundation (played_avfoundation.cpp): the list, the format
// that is chosen, everything that AVFoundation is told and in which order, pictures, and a refusal at every place. The sum is that of the Objective-C
// that the Fledge code took the place of, written out as messages.
#include "engine/video/CameraCapture.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi::video;

extern "C" {
void played_start(uint32_t seed, int failAt, bool say);
void played_picture();
uint64_t played_sum();
const char* played_notes();
int played_living();
}

namespace nemi::video {   // CameraCapture.cpp has them only on Apple's systems
std::vector<CameraDevice> appleCameraList();
std::unique_ptr<CameraStream> appleCameraOpen(std::string_view localId, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error);
} // namespace nemi::video

namespace {

uint64_t g_sum;
bool g_say;

void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) g_sum = (g_sum ^ static_cast<const uint8_t*>(data)[i]) * 0x100000001b3ull;
}
void add(int64_t v) {
    if (g_say) std::printf(" %lld", static_cast<long long>(v));
    add(&v, sizeof v);
}
void add(std::string_view s) {
    if (g_say) std::printf("\n%.*s", int(s.size()), s.data());
    add(s.data(), s.size());
}

void show(CameraFrameSink& sink, uint64_t& seen) {
    VideoFrame f;
    while (sink.take(f, seen, seen)) {
        add("frame");
        add(f.ptsUs); add(int64_t(f.width)); add(int64_t(f.height)); add(int64_t(f.layout)); add(int64_t(f.yuv.colorSpace.matrix)); add(int64_t(f.yuv.colorSpace.range));
        for (int y = 0; y < f.height; ++y) add(&f.yuv.y[size_t(y) * size_t(f.yuv.strideY)], size_t(f.width));
        for (int y = 0; y < (f.height + 1) / 2; ++y) add(&f.yuv.u[size_t(y) * size_t(f.yuv.strideC)], size_t((f.width + 1) / 2 * 2));
        if (g_say) std::printf(" %016llx", static_cast<unsigned long long>(g_sum));
    }
}

void run(uint32_t round) {
    for (const CameraDevice& d : appleCameraList()) {
        add(d.id); add(d.name); add(int64_t(d.facing));
        for (const CameraMode& m : d.modes) add(m.format), add(int64_t(m.width)), add(int64_t(m.height)), add(int64_t(m.fps));
    }
    CameraFrameSink sink;
    CameraConfig cfg;
    cfg.width = int(round % 3) * 640; cfg.height = int(round % 3) * 360; cfg.fps = int(round % 4) * 10;
    std::string error;
    uint64_t seen = 0;
    const auto camera = appleCameraOpen(round % 5 == 0 ? "" : round % 23 == 0 ? "gone" : "id-0", cfg, sink, &error);
    add(error);
    if (!camera) return;
    add(camera->backend()); add(int64_t(camera->width())); add(int64_t(camera->height())); add(int64_t(camera->fps()));
    for (int i = 0; i < 8; ++i) {
        played_picture();
        show(sink, seen);
    }
}

} // namespace

int main(int argc, char** argv) {
    int bad = 0;
    uint64_t all = 0xcbf29ce484222325ull;
    g_say = argc > 1;
    const uint32_t first = argc > 1 ? uint32_t(std::atoi(argv[1])) : 0;
    for (uint32_t round = first; round < (g_say ? first + 1 : 2000); ++round) {
        g_sum = 0xcbf29ce484222325ull;
        played_start(round, round % 2 ? 1 + int(round / 2) % 6 : 0, g_say);
        run(round);
        if (g_say) std::printf("\n%s", played_notes());
        const uint64_t told = played_sum();
        if (const int left = played_living()) std::printf("round %u: %d objects are left\n", round, left), bad = 1;
        all = ((all ^ g_sum) * 0x100000001b3ull ^ told) * 0x100000001b3ull;
    }
    if (g_say || all != 0x5ef9a966ecfd330b) std::printf("\n0x%016llx\n", static_cast<unsigned long long>(all)), bad = 1;
    return bad;
}

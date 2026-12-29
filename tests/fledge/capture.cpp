// Capture of motion from video over capture_*.fdg. The digests come from the C++ that it took the place of.
#include "engine/animation/capture/FaceCapture.h"
#include "engine/animation/capture/FootContacts.h"
#include "engine/animation/capture/Lifting.h"
#include "engine/animation/capture/PoseImage.h"
#include "engine/core/Hash.h"
#include <bit>
#include <cmath>
#include <cstdio>

using namespace nemi;
using namespace nemi::animation::capture;

namespace {

uint64_t state;
uint64_t sum;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
float part(int64_t low, int64_t high) { return float(pick(low, high)) / 1000.f; }
void add(float v) { sum = splitMix64(sum ^ std::bit_cast<uint32_t>(v + 0.f)); }
void add(render::float3 v) { add(v.x); add(v.y); add(v.z); }
void add(const CaptureTrack& t) {
    for (const auto& f : t.frames) for (size_t j = 0; j < kCaptureJointCount; ++j) { add(f.position[j]); add(f.confidence[j]); add(float(f.flags[j])); }
}

// Not those of the library, whose last bits are not the same everywhere.
float sine(float x) {
    x -= 6.2831853f * std::floor(x / 6.2831853f + .5f);
    const float y = 1.2732395f * x - .4052847f * x * std::fabs(x);
    return .225f * (y * std::fabs(y) - y) + y;
}
float cosine(float x) { return sine(x + 1.5707963f); }
float coarse(float x) { return std::floor(x * 1024.f + .5f) / 1024.f; }

// Someone who walks, seen with noise and gaps.
CaptureTrack walk(size_t frames, bool image) {
    static constexpr float still[26][3] = {{0, .95f, 0}, {0, 1.45f, 0}, {0, 1.62f, .02f}, {.1f, .95f, 0}, {.1f, .52f, .03f}, {.1f, .1f, 0}, {.1f, .02f, -.05f}, {.1f, .02f, .16f},
        {-.1f, .95f, 0}, {-.1f, .52f, .03f}, {-.1f, .1f, 0}, {-.1f, .02f, -.05f}, {-.1f, .02f, .16f}, {.19f, 1.45f, 0}, {.22f, 1.16f, -.03f}, {.24f, .92f, .04f}, {.25f, .84f, .06f},
        {-.19f, 1.45f, 0}, {-.22f, 1.16f, -.03f}, {-.24f, .92f, .04f}, {-.25f, .84f, .06f}, {0, 1.6f, .13f}, {.03f, 1.64f, .1f}, {-.03f, 1.64f, .1f}, {.08f, 1.62f, .02f}, {-.08f, 1.62f, .02f}};
    CaptureTrack t;
    t.fps = 30; t.space = image ? CaptureSpace::Image : CaptureSpace::World;
    t.imageWidth = 1280; t.imageHeight = 720;
    const float speed = part(0, 1500), yaw = part(-3000, 3000), noise = part(0, 15), step = part(600, 1400), tilt = part(-60, 60);
    const int64_t gaps = pick(5, 60);
    t.frames.resize(frames);
    for (size_t i = 0; i < frames; ++i) {
        auto& f = t.frames[i];
        f.time = float(i) / 30.f;
        const float phase = f.time * step * 6.2831853f;
        for (size_t j = 0; j < kCaptureJointCount; ++j) {
            float x = still[j][0], y = still[j][1], z = still[j][2];
            const bool right = (j >= 8 && j <= 12) || (j >= 17 && j <= 20), leg = j >= 3 && j <= 12, arm = j >= 13 && j <= 20;
            const float swing = sine(phase + (right ? 3.1415927f : 0.f));
            if (leg) { const float down = .95f - y; z += swing * down * .45f; y += std::max(0.f, cosine(phase + (right ? 3.1415927f : 0.f))) * down * .15f; }
            if (arm) z -= swing * (1.45f - y) * .4f;
            z += speed * f.time; y += tilt * z;
            render::float3 p{x * cosine(yaw) + z * sine(yaw), y, z * cosine(yaw) - x * sine(yaw)};
            p = p + render::float3{part(-1000, 1000) * noise, part(-1000, 1000) * noise, part(-1000, 1000) * noise};
            if (image) { const float d = 5.f - p.z; p = {640.f + p.x * 700.f / d, 360.f + (p.y - 1.f) * 700.f / d, once(2) ? p.z * 100.f : 0.f}; }
            if (once(150)) p = p + render::float3{part(-900, 900), part(-900, 900), 0};
            f.position[j] = {coarse(p.x), coarse(p.y), coarse(p.z)};
            f.confidence[j] = once(gaps) ? 0.f : part(300, 1000);
        }
    }
    return t;
}

void cleaning() {
    auto t = walk(size_t(pick(0, 90)), once(2));
    CleanupSettings s;
    s.causal = once(3); s.maxGapFrames = int(pick(0, 12)); s.normalizeBones = !once(4); s.rejectOutliers = !once(5); s.fillGaps = !once(5); s.windowSeconds = part(30, 300);
    const auto r = cleanTrack(t, s);
    add(t);
    for (const float v : {float(r.rejected), float(r.filled), float(r.missing), r.jitterBefore, r.jitterAfter}) add(v);
    for (const float v : r.boneLength) add(v);
}

void lifting() {
    auto t = walk(size_t(pick(1, 60)), true);
    LiftSettings s;
    s.useDepthHint = once(2); s.calibrateLimbs = !once(3); s.focalPixels = once(2) ? 700.f : 900.f; s.scaleWindow = int(pick(0, 12));
    if (once(4)) s.boneLength[4] = .5f;
    add(frameScale(t.frames[0], defaultBoneLengths(1.7f), .3f));
    const auto r = liftTrack(t, s);
    add(t);
    for (const float v : {r.focalPixels, r.meanDepth, float(r.yawMirrored)}) add(v);
}

void feet() {
    auto t = walk(size_t(pick(0, 90)), false);
    FootSettings s;
    s.alignGround = once(2); s.hipCentred = once(3); s.lock = !once(5); s.contacts.minFrames = int(pick(1, 5));
    if (once(3)) for (auto& f : t.frames) f.confidence[6] = f.confidence[7] = f.confidence[11] = f.confidence[12] = 0;
    const auto r = processFeet(t, s);
    add(t);
    for (const float v : {float(r.ground.ok), r.ground.normal.x, r.ground.normal.y, r.ground.normal.z, r.ground.height, float(r.ground.inliers), float(r.contactSegments), r.slideBefore, r.slideAfter,
                          r.penetrationAfter, float(r.lockReverted)}) add(v);
    for (int k = 0; k < 2; ++k) for (const auto v : r.contacts.side(k)) add(float(v));
}

void faces() {
    std::vector<std::vector<render::float3>> frames(size_t(pick(0, 60)));
    std::vector<float> times;
    for (size_t i = 0; i < frames.size(); ++i) {
        times.push_back(float(i) / 30.f);
        if (once(9)) continue;
        for (int k = 0; k < 68; ++k) frames[i].push_back({100.f + float(k * 37 % 50) + part(-3000, 3000), 100.f + float(k * 23 % 60) + part(-3000, 3000), 0});
    }
    auto t = faceFromLandmarks68(frames, times);
    for (int k = 0; k < 2; ++k) {
        for (const auto& f : t.frames) { add(f.time); add(f.confidence); for (const float v : f.value) add(v); }
        smoothFace(t, part(20, 120));
    }
    for (int k = 0; k < 4; ++k) for (const float v : sampleFace(t, part(-100, 2100))) add(v);
}

void pictures() {
    std::vector<uint32_t> px(size_t(pick(20, 90) * 64));
    for (auto& p : px) p = uint32_t(pick(0, 0xffffff)) | (once(2) ? 0xff000000u : 0u);
    ImageView img{px.data(), 64, int(px.size() / 64), int(pick(0, 3)) * 90, 0};
    TensorSpec s; s.width = 48; s.height = 64; s.bgr = once(2);
    CropBox box = fullFrameBox(img, s);
    if (once(2)) {
        std::vector<float3> p; std::vector<float> c;
        for (int k = 0; k < 9; ++k) { p.push_back({part(0, 64000), part(0, 64000), 0}); c.push_back(part(0, 1000)); }
        const auto b = boxFromKeypoints(p, c, .3f, 4, s);
        add(float(b.valid()));
        if (b.valid()) box = b;
    }
    for (const float v : {box.cx, box.cy, box.w, box.h}) add(v);
    std::vector<float> to(size_t(48 * 64 * 3));
    cropToTensor(img, box, s, to.data());
    for (const float v : to) add(v);
    add(sampleDisplay(img, part(-2000, 66000), part(-2000, 66000), 1));
    std::vector<float> maps(size_t(5 * 12 * 13));
    for (auto& v : maps) v = part(0, once(2) ? 1000 : 9);
    for (const auto& k : decodeHeatmaps(maps.data(), 5, 12, 13, s)) for (const float v : {k.u, k.v, k.score}) add(v);
    for (const auto& k : decodeSimcc(maps.data(), maps.data() + 200, 5, 40, 30, 2.f)) for (const float v : {k.u, k.v, k.score}) add(v);
}

} // namespace

int main() {
    const struct { const char* name; void (*run)(); uint64_t digest; } all[] = {
        {"cleaning", cleaning, 0xf4bfd3aa9dcceaa5},
        {"lifting", lifting, 0x5cf103c85bbad4b7},
        {"feet", feet, 0x5759e042f3ae70b3},
        {"faces", faces, 0x91f00cfe7cf5e47d},
        {"pictures", pictures, 0x1910972fff6eebd},
    };
    int failures = 0;
    for (const auto& part : all) {
        state = 20261229;
        sum = 0;
        for (int i = 0; i < 100; ++i) part.run();
        if (sum == part.digest) continue;
        std::printf("%s: 0x%llx\n", part.name, (unsigned long long)sum);
        ++failures;
    }
    return failures ? 1 : 0;
}

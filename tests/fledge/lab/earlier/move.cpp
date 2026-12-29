// Changes of whole poses over pose_change.fdg, pose_other.fdg, root_motion.fdg and work_shares.fdg.
#include "engine/animation/PoseInertialization.h"
#include "engine/animation/PhysicalPoseBlend.h"
#include "engine/animation/AnimationWorkPolicy.h"
#include "engine/animation/ModelPoseRetarget.h"
#include "libraries/include/nemilib/animation/AnimationMotionWarp.h"
#include "engine/core/Hash.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace nemi::platform { bool readContentFile(const std::string&, std::string&) { return false; } }
using namespace nemi;
using namespace nemi::lib::animation;
using render::float3;
using render::quat;

namespace {
uint64_t state;
bool argc_time = false;
std::vector<float> out;
std::chrono::steady_clock::time_point begin;
void ready() { begin = std::chrono::steady_clock::now(); }
int64_t pick(int64_t low, int64_t high) { state = splitMix64(state); return low + int64_t(state % uint64_t(high - low + 1)); }
bool once(int64_t in) { return pick(1, in) == 1; }
float part(int64_t low, int64_t high) { return float(pick(low, high)) / 1000.f; }
void add(float v) { out.push_back(v); }
void add(float3 v) { add(v.x); add(v.y); add(v.z); }
void add(quat q) { add(q.x); add(q.y); add(q.z); add(q.w); }
float3 spot(int far) { return {part(-far, far), part(-far, far), part(-far, far)}; }
quat turn() { return render::qnormalize({part(-1000, 1000), part(-1000, 1000), part(-1000, 1000), part(100, 1000)}); }
void add(const render::Pose& p) { for (const auto& n : p) { add(n.t); add(n.r); add(n.s); for (const float w : n.w) add(w); } }

render::Pose some(size_t n) {
    render::Pose p(n);
    for (auto& r : p) {
        r.t = spot(2000); r.r = once(3) ? quat{} : turn(); r.s = {part(500, 1500), 1, part(500, 1500)};
        if (once(4)) for (float& w : r.w) w = part(0, 1000);
    }
    return p;
}
void recovery() {
    const size_t n = size_t(pick(1, 60));
    const render::Pose a = some(n), b = some(n);
    std::vector<BonePoseVelocity> va, vb;
    const auto speeds = [&](std::vector<BonePoseVelocity>& v) {
        v.resize(n);
        for (auto& s : v) { s.translation = spot(3000); s.angular = spot(3000); s.scale = spot(200); for (float& m : s.morph) m = part(-500, 500); }
    };
    if (once(2)) speeds(va);
    if (once(2)) speeds(vb);
    PoseInertializer in;
    render::Pose p = b;
    ready();
    in.begin(a, b, part(100, 900), va, vb);
    for (int i = 0; i < 6; ++i) { in.apply(p); in.advance(0.05f); }
    add(p); add(float(in.active()));
}
void physical() {
    const size_t n = size_t(pick(1, 60));
    render::Pose a = some(n);
    render::Pose b = some(n);
    if (once(8)) b[size_t(pick(0, int64_t(n) - 1))].w[pick(0, 63)] = INFINITY;
    if (once(8)) b[size_t(pick(0, int64_t(n) - 1))].r = {0, 0, 0, 0};
    std::vector<float> w;
    if (once(2)) { w.resize(n); for (float& x : w) x = once(4) ? 0.f : part(0, once(100) ? 1100 : 1000); }
    const float all = once(4) ? 1.f : part(0, 1000);
    ready();
    add(float(blendPhysicalPose(a, b, w, all))); add(a);
}
render::Model body(int n, int wrong) {
    render::Model m;
    m.nodes.resize(size_t(n));
    for (int i = 0; i < n; ++i) {
        auto& b = m.nodes[size_t(i)];
        b.parent = i ? int(pick(std::max(0, i - 4), i - 1)) : -1;
        b.name = "n" + std::to_string(i);
        b.t = spot(1000); b.r = turn(); b.s = {part(800, 1200), 1, 1};
        if (once(3)) { b.mesh = int(m.meshes.size()); m.meshes.emplace_back(); m.meshes.back().primitives.resize(2); m.meshes.back().primitives[1].morphTargets = int(pick(1, 12)); }
        m.order.push_back(i);
    }
    if (wrong == 1) m.nodes[size_t(pick(0, n - 1))].parent = int(pick(-2, n));
    if (wrong == 2) m.nodes[size_t(pick(0, n - 1))].s.y = 0;
    if (wrong == 3) m.nodes[size_t(pick(0, n - 1))].t.y = NAN;
    return m;
}
void other() {
    const int n = int(pick(2, 60));
    const render::Model a = body(n, once(6) ? int(pick(1, 3)) : 0);
    render::Model b = a;
    if (once(6)) b = body(n, int(pick(0, 3)));
    for (auto& x : b.nodes) { x.t = x.t * 1.1f; x.r = render::qnormalize(x.r); }
    view::ModelPoseRetarget map;
    map.translationScale = once(20) ? -1.f : part(500, 1500);
    for (int i = 0; i < n; ++i) map.sourceNodeForVisual.push_back(once(6) ? -1 : i);
    if (once(8)) map.sourceNodeForVisual[size_t(pick(0, n - 1))] = int(pick(-2, n));
    if (once(2)) {
        map.sourceMorphForVisual.resize(size_t(n));
        for (int i = 0; i < n; ++i) {
            map.sourceMorphForVisual[size_t(i)].fill(-1);
            if (b.nodes[size_t(i)].mesh < 0 || map.sourceNodeForVisual[size_t(i)] < 0) continue;
            const int have = b.meshes[size_t(b.nodes[size_t(i)].mesh)].primitives[1].morphTargets;
            for (int k = 0; k < have; ++k) map.sourceMorphForVisual[size_t(i)][size_t(k)] = once(3) ? -1 : int(pick(0, have - (once(100) ? 0 : 1)));
        }
    }
    render::Pose p = some(size_t(n)), to;
    if (once(10)) p[size_t(pick(0, n - 1))].t.x = NAN;
    std::vector<render::mat4> world;
    const auto r = view::describeModelPoseRetarget(a, b, map, 1, 1);
    add(float(r.issue)); add(float(r.targetNode)); if (r.valid()) { add(float(r.mappedNodes)); add(float(r.unboundNodes)); }
    const auto plan = view::compileModelPoseRetarget(a, b, map, 1, 1);
    add(float(bool(plan)));
    if (!plan) { ready(); return; }
    view::retargetCompiledModelPose(a, b, 1, 1, p, *plan, to, world);
    ready();
    const bool ok = view::retargetCompiledModelPose(a, b, 1, 1, p, *plan, to, world);
    add(float(ok));
    if (argc_time) return;
    if (ok) { add(to); for (const auto& m : world) for (const float v : m.m) add(v); }
    world.clear();
    if (view::retargetModelPose(a, b, p, map, to, world)) for (const auto& m : world) for (const float v : m.m) add(std::round(v * 1000.f));
}
void marks() {
    std::vector<AnimationNotifyKey> keys(size_t(pick(0, 9)));
    const float all = part(200, 3000);
    for (auto& k : keys) { k.name = once(200) ? "" : "k"; k.time = once(100) ? 9.f : all * part(0, 999); }
    double from = double(part(-100, 90000));
    const bool loop = once(2);
    ready();
    for (int i = 0; i < 20; ++i) {
        const double to = from + double(part(1, 40)) * (i == 9 ? 300 : 1);
        const auto e = clipNotifies(keys, all, loop ? from : from / 30, loop ? to : to / 30, loop, i == 9 ? 40 : 4096);
        add(float(bool(e)));
        if (e) for (const auto& x : *e) { add(float(x.absoluteTime)); add(float(x.cycle)); add(float(x.keyIndex)); add(float(x.name.size())); }
        from = to;
    }
}
void roots() {
    render::Model m = body(12, 0);
    render::AnimClip c;
    c.duration = part(400, 2000);
    render::AnimChannel ch;
    ch.node = 0; ch.path = render::AnimChannel::Translation; ch.interp = render::AnimChannel::Linear; ch.comps = 3;
    for (int k = 0; k < 6; ++k) { ch.times.push_back(c.duration * float(k) / 5.f); const float3 t = spot(500); ch.values.insert(ch.values.end(), {t.x, t.y, t.z}); }
    c.channels.push_back(ch);
    ch.path = render::AnimChannel::Rotation; ch.comps = 4; ch.values.clear();
    for (int k = 0; k < 6; ++k) { const quat t = turn(); ch.values.insert(ch.values.end(), {t.x, t.y, t.z, t.w}); }
    c.channels.push_back(ch);
    m.clips.push_back(c);
    render::packClips(m);
    const double a = double(part(0, 9000)), b = double(part(0, 9000));
    const RootMotionTransform to{spot(3000), turn()};
    ready();
    for (const bool loop : {false, true}) { const auto d = extractClipRootDelta(m, m.clips[0], 3, a, b, loop); add(float(bool(d))); if (d) { add(d->position); add(d->rotation); } }
    const auto w = warpedRootDelta(m, m.clips[0], 3, std::min(a, b) / 6, std::max(a, b) / 6, to, {.2f, .8f});
    add(float(bool(w))); if (w) { add(w->position); add(w->rotation); }
}
void shares() {
    std::vector<uint32_t> cost(size_t(pick(0, 900)));
    for (auto& c : cost) c = uint32_t(pick(0, 200));
    const size_t n = size_t(pick(0, 40)), least = size_t(pick(0, 9));
    ready();
    for (const auto& s : partitionAnimationWork(cost, n, least)) { add(float(s.begin)); add(float(s.end)); add(float(s.estimatedCost)); }
}
struct Part { const char* name; void (*run)(); };
const Part parts[] = {{"recovery", recovery}, {"physical", physical}, {"other", other}, {"marks", marks}, {"roots", roots}, {"shares", shares}};
}
int main(int argc, char** argv) {
    const int64_t seed = std::atoll(argv[1]), runs = std::atoll(argv[2]);
    const bool time = argc > 3;
    argc_time = argc > 5;
    std::FILE* f = time ? nullptr : std::fopen((std::string(argv[0]) + ".out").c_str(), "wb");
    for (uint32_t k = 0; k < std::size(parts); ++k) {
        if (argc > 4 && std::atoi(argv[4]) != int(k)) continue;
        double best = 1e18;
        for (int rep = 0; rep < (time ? 7 : 1); ++rep) {
            state = uint64_t(seed) * 977 + k;
            double sum = 0;
            for (int64_t r = 0; r < runs; ++r) {
                out.clear();
                parts[k].run();
                sum += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - begin).count();
                if (f) { const uint32_t h[3] = {k, uint32_t(r), uint32_t(out.size())}; std::fwrite(h, 4, 3, f); std::fwrite(out.data(), 4, out.size(), f); }
            }
            best = std::min(best, sum / double(runs));
        }
        if (time) std::printf("%-9s %8.2f us\n", parts[k].name, best);
    }
    if (f) std::fclose(f);
}

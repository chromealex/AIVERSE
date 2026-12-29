// Guided ways, poses that take over smoothly, marks of clips, shares of work, figures that follow others and feet on the ground: motion_path.fdg,
// pose_change.fdg, root_motion.fdg, work_shares.fdg, figure_map.fdg and traversal.fdg. The digests come from the C++ that they took the place
// of. Whole sequences are checked by nemi_motion_director_*.
#include "engine/animation/AnimationPlayback.h"
#include "engine/animation/AnimationWorkPolicy.h"
#include "engine/animation/LocomotionPresentation.h"
#include "engine/animation/PoseInertialization.h"
#include "engine/animation/TraversalPresentation.h"
#include "engine/animation/director/MotionPath.h"
#include "engine/core/Hash.h"
#include "nemilib/animation/GenericRetarget.h"
#include <bit>
#include <cstdio>

using namespace nemi;
using namespace nemi::animation::director;
using namespace nemi::lib::animation;
using render::float3;
using render::quat;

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

void way() {
    MotionPath p;
    p.points.resize(size_t(pick(0, 9)));
    for (auto& v : p.points) {
        v = {1, 0, 1};
        if (once(8)) continue;
        v.x = part(-6000, 6000);
        v.y = part(-6000, 6000);
        v.z = part(-6000, 6000);
    }
    p.interpolation = once(3) ? PathInterpolation::Linear : PathInterpolation::CatmullRom;
    p.closed = once(3);
    std::string why;
    add(float(p.build(&why)));
    add(float(why.size()));
    add(p.length());
    for (const float v : p.arcTable()) add(v);
    for (int i = 0; i < 40; ++i) {
        const float d = part(-900, 20000), u = part(-900, 11000);
        add(p.positionAtDistance(d));
        add(p.tangentAtDistance(d));
        add(p.positionAtParameter(u));
        add(p.tangentAtParameter(u));
        add(p.parameterAtDistance(d));
    }
}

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
    in.begin(a, b, part(100, 900), va, vb);
    for (int i = 0; i < 6; ++i) { in.apply(p); in.advance(0.05f); }
    add(p); add(float(in.active()));
}
void marks() {
    std::vector<AnimationNotifyKey> keys(size_t(pick(0, 9)));
    const float all = part(200, 3000);
    for (auto& k : keys) { k.name = once(200) ? "" : "k"; k.time = once(100) ? 9.f : all * part(0, 999); }
    double from = double(part(-100, 90000));
    const bool loop = once(2);
    for (int i = 0; i < 20; ++i) {
        const double to = from + double(part(1, 40)) * (i == 9 ? 300 : 1);
        const auto e = clipNotifies(keys, all, loop ? from : from / 30, loop ? to : to / 30, loop, i == 9 ? 40 : 4096);
        add(float(bool(e)));
        if (e) for (const auto& x : *e) { add(float(x.absoluteTime)); add(float(x.cycle)); add(float(x.keyIndex)); add(float(x.name.size())); }
        from = to;
    }
}
void shares() {
    std::vector<uint32_t> cost(size_t(pick(0, 900)));
    for (auto& c : cost) c = uint32_t(pick(0, 200));
    const size_t n = size_t(pick(0, 40)), least = size_t(pick(0, 9));
    for (const auto& s : partitionAnimationWork(cost, n, least)) { add(float(s.begin)); add(float(s.end)); add(float(s.estimatedCost)); }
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
void generic() {
    const int n = int(pick(2, 50));
    render::Model a = body(n, 0), b = a;
    for (auto& x : b.nodes) { x.t = x.t * part(700, 1400); x.r = turn(); }
    if (once(10)) a.nodes[size_t(pick(0, n - 1))].s.x = 0;
    const auto map = GenericRetargetMap::compile(a, b);
    render::Pose p = some(size_t(n)), to;
    if (once(10)) p[size_t(pick(0, n - 1))].t.y = NAN;
    const RetargetOptions o{once(2), once(2), once(2)};
    try { map.apply(a, b, p, to, o); add(1); add(to); } catch (const std::exception&) { add(0); }
}
void ground() {
    render::Model m;
    const float3 at[] = {{0, 0, 0}, {0, 1, 0}, {.1f, 0, 0}, {0, -.45f, .03f}, {0, -.45f, -.03f}, {-.1f, 0, 0}, {0, -.45f, .03f}, {0, -.45f, -.03f}};
    const int up[] = {-1, 0, 1, 2, 3, 1, 5, 6};
    for (int i = 0; i < 8; ++i) { render::Node k; k.parent = up[i]; k.t = at[i]; m.nodes.push_back(k); m.order.push_back(i); }
    render::Pose p; render::bindPose(m, p);
    for (auto& n : p) n.r = render::qnormalize({part(-150, 150), part(-150, 150), part(-150, 150), 1});
    std::vector<render::mat4> world; render::worldMatrices(m, p, world);
    const LegChain legs[] = {{2, 3, 4}, {5, 6, 7}};
    RootMotionHost host; host.position = spot(3000); host.yaw = part(-3000, 3000);
    const float h[2] = {part(-300, 400), once(4) ? 0.f : part(-300, 400)};
    int k = 0;
    const auto r = adaptLegsToGround(m, p, world, 1, legs, host, [&](float, float) { return host.position.y + h[k++]; });
    add(r.pelvisOffset); add(r.footOffset[0]); add(r.footOffset[1]);
    for (const auto& w : world) for (const float v : w.m) add(v);
}
void walls() {
    TraversalPresentation t;
    for (int i = 0; i < 20; ++i) {
        t.update(TraversalPresentation::Move(pick(0, 2)), spot(9000), part(1, 40));
        add(t.wall); add(t.pull); add(t.phase); add(t.lift);
        for (const float v : t.body().m) add(v);
        render::Camera c; c.fovY = 1; t.applyCamera(c); add(c.fovY);
    }
}

} // namespace

int main() {
    const struct { const char* name; void (*run)(); uint64_t digest; } all[] = {
        {"way", way, 0x5b3175fe6bb9d8c8},
        {"recovery", recovery, 0x5a009ea7f2f08fc0},
        {"marks", marks, 0xe7030d5227ea713a},
        {"generic", generic, 0x8dce9105c28cb642},
        {"ground", ground, 0x7565caf409c253ac},
        {"walls", walls, 0x47949b02608589de},
        {"shares", shares, 0x7d521ee35ae1246e},
    };
    int failures = 0;
    for (const auto& part : all) {
        state = 20261229;
        sum = 0;
        for (int i = 0; i < 200; ++i) part.run();
        if (sum == part.digest) continue;
        std::printf("%s: 0x%llx\n", part.name, (unsigned long long)sum);
        ++failures;
    }
    return failures ? 1 : 0;
}

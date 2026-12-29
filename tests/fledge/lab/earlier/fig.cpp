// Figures over figure_map.fdg, lips.fdg and traversal.fdg.
#include "engine/animation/LocomotionPresentation.h"
#include "engine/animation/TraversalPresentation.h"
#include "nemilib/animation/HumanoidRetarget.h"
#include "nemilib/animation/LipSync.h"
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
    ready();
    try { map.apply(a, b, p, to, o); add(1); if (!argc_time) add(to); } catch (const std::exception&) { add(0); }
}
void humanoid() {
    static const char* names[] = {"root", "hips", "spine", "chest", "neck", "head", "la", "lb", "lh", "ra", "rb", "rh", "lu", "ll", "lf", "ru", "rl", "rf", "x1", "x2"};
    static const int up[] = {-1, 0, 1, 2, 3, 4, 3, 6, 7, 3, 9, 10, 1, 12, 13, 1, 15, 16, 7, 5};
    const auto make = [&] {
        render::Model m;
        for (int i = 0; i < 20; ++i) { render::Node k; k.name = names[i]; k.parent = up[i]; k.t = spot(500); k.r = turn(); m.nodes.push_back(k); m.order.push_back(i); }
        return m;
    };
    const render::Model a = make(), b = make();
    using B = HumanoidBone;
    const auto path = [&](const render::Model& m, int i) { return bonePath(m, i); };
    const auto roles = [&](const render::Model& m) {
        std::map<B, std::string> r;
        int i = 0;
        for (const B k : {B::Root, B::Hips, B::Spine, B::Chest, B::Neck, B::Head, B::LeftUpperArm, B::LeftLowerArm, B::LeftHand, B::RightUpperArm, B::RightLowerArm, B::RightHand, B::LeftUpperLeg,
                          B::LeftLowerLeg, B::LeftFoot, B::RightUpperLeg, B::RightLowerLeg, B::RightFoot}) { if (i == 1 || i == 5 || !once(8)) r[k] = path(m, i); ++i; }
        return r;
    };
    const auto map = HumanoidRetargeter::compile(HumanoidAvatar::compile(a, roles(a)), HumanoidAvatar::compile(b, roles(b)));
    add(map.heightScale());
    const render::Pose p = some(20);
    render::Pose to;
    ready();
    map.evaluate(p, to, true, true);
    if (!argc_time) add(to);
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
    ready();
    const auto r = adaptLegsToGround(m, p, world, 1, legs, host, [&](float, float) { return host.position.y + h[k++]; });
    add(r.pelvisOffset); add(r.footOffset[0]); add(r.footOffset[1]);
    if (!argc_time) for (const auto& w : world) for (const float v : w.m) add(v);
}
void talk() {
    std::vector<float> pcm(size_t(pick(0, 30000)));
    float loud = 0.1f, hiss = 0;
    for (size_t i = 0; i < pcm.size(); ++i) {
        if (i % 700 == 0) { loud = once(3) ? 0.f : part(0, 500); hiss = once(3) ? 1.f : 0.f; }
        pcm[i] = loud * (hiss > 0 ? part(-1000, 1000) : std::sin(float(i) * 0.08f));
    }
    std::string line;
    const int n = int(pick(0, 60));
    for (int i = 0; i < n; ++i) line += "abcdefghijklmnopqrstuvwxyzTHOOSH ,.!?"[pick(0, 36)];
    ready();
    const auto a = analyseSpeech(pcm, 22050), b = visemesFromText(line, part(300, 5000));
    for (const auto* l : {&a, &b}) {
        add(float(l->size())); for (const auto& q : *l) { add(float(q.time)); add(float(q.weight)); add(float(q.viseme)); }
        if (!l->empty()) for (int i = 0; i < 20; ++i) for (const float v : sampleVisemes(*l, part(1, 3000))) add(v);
    }
}
void walls() {
    TraversalPresentation t;
    ready();
    for (int i = 0; i < 20; ++i) {
        t.update(TraversalPresentation::Move(pick(0, 2)), spot(9000), part(1, 40));
        add(t.wall); add(t.pull); add(t.phase); add(t.lift);
        for (const float v : t.body().m) add(v);
        render::Camera c; c.fovY = 1; t.applyCamera(c); add(c.fovY);
    }
}
struct Part { const char* name; void (*run)(); };
const Part parts[] = {{"generic", generic}, {"humanoid", humanoid}, {"ground", ground}, {"talk", talk}, {"walls", walls}};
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

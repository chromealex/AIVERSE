// Guided motion over motion_path.fdg and motion_director.fdg.
#include "engine/animation/director/StubMotionProvider.h"
#include "engine/core/Hash.h"
#include "engine/render/ProceduralHumanoid.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
namespace nemi::platform { bool readContentFile(const std::string&, std::string&) { return false; } }
using namespace nemi;
using namespace nemi::animation::director;

namespace {
uint64_t state;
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

MotionPath way() {
    MotionPath p;
    p.points.resize(size_t(pick(0, 9)));
    for (auto& v : p.points) v = once(8) ? float3{1, 0, 1} : spot(6000);
    p.interpolation = once(3) ? PathInterpolation::Linear : PathInterpolation::CatmullRom;
    p.closed = once(3);
    return p;
}
void ways() {
    MotionPath p = way();
    ready();
    std::string why;
    add(float(p.build(&why))); add(float(why.size())); add(p.length());
    for (const float v : p.arcTable()) add(v);
    for (int i = 0; i < 40; ++i) {
        const float d = part(-900, 20000), u = part(-900, 11000);
        add(p.positionAtDistance(d)); add(p.tangentAtDistance(d)); add(p.positionAtParameter(u)); add(p.tangentAtParameter(u)); add(p.parameterAtDistance(d));
    }
}

const render::Model& body() {
    static const render::Model m = [] {
        render::humanoid::HumanoidBones b;
        render::Model r = render::humanoid::makeHumanoidSkeleton(&b);
        for (int c = 0; c < 3; ++c) {
            render::AnimClip clip;
            clip.name = "clip" + std::to_string(c); clip.duration = part(400, 2500); clip.rootSpeed = c == 1 ? 1.4f : 0.f;
            for (size_t n = 0; n < r.nodes.size(); ++n) {
                if (once(4)) continue;
                render::AnimChannel ch;
                ch.node = int(n); ch.path = n % 9 ? render::AnimChannel::Rotation : render::AnimChannel::Translation; ch.interp = render::AnimChannel::Linear;
                ch.comps = n % 9 ? 4 : 3;
                const int keys = int(pick(2, 20));
                quat q = r.nodes[n].r;
                for (int k = 0; k < keys; ++k) {
                    ch.times.push_back(clip.duration * float(k) / float(keys - 1));
                    if (n % 9) { q = render::qnormalize({q.x + part(-60, 60), q.y + part(-60, 60), q.z + part(-60, 60), q.w}); ch.values.insert(ch.values.end(), {q.x, q.y, q.z, q.w}); }
                    else { const float3 t = r.nodes[n].t + spot(40); ch.values.insert(ch.values.end(), {t.x, t.y, t.z}); }
                }
                clip.channels.push_back(ch);
            }
            r.clips.push_back(clip);
        }
        render::packClips(r);
        return r;
    }();
    return m;
}

MotionSequence sequence() {
    const render::Model& m = body();
    MotionSequence s;
    s.name = "s"; s.duration = part(200, 4000); s.fps = once(3) ? 24.f : 30.f;
    if (!once(4)) {
        s.root.enabled = true; s.root.path = way(); s.root.path.build();
        s.root.facing = FacingMode(pick(0, 2)); s.root.yawOffset = once(2) ? 0.f : part(-3000, 3000); s.root.fixedYaw = part(-3000, 3000); s.root.lookAt = spot(5000);
        float t = part(0, 500), d = 0;
        for (int i = int(pick(0, 5)); i > 0; --i) { s.root.timing.push_back({t, d}); t += part(100, 900); d += part(0, 4000); }
    }
    const auto node = [&] { return m.nodes[size_t(pick(0, int64_t(m.nodes.size()) - 1))].name; };
    for (int i = int(pick(0, 5)); i > 0; --i) {
        EffectorTrack e;
        e.id = "e" + std::to_string(i); e.bone = node(); e.space = once(2) ? EffectorSpace::Root : EffectorSpace::World; e.fade = once(4) ? 0.f : part(50, 600);
        float t = float(pick(0, 20)) / s.fps;
        for (int k = int(pick(0, 5)); k > 0; --k) {
            EffectorKey key;
            key.time = t; key.position = spot(1500); if (once(2)) key.rotation = turn();
            key.weight = once(3) ? part(0, 1000) : 1.f; key.contact = once(4);
            e.keys.push_back(key); t += float(pick(1, 20)) / s.fps;
        }
        s.effectors.push_back(e);
    }
    float t = float(pick(0, 10)) / s.fps;
    for (int i = int(pick(0, 4)); i > 0; --i) {
        KeyPose k;
        k.id = "k" + std::to_string(i); k.time = t; k.hold = once(2) ? 0.f : part(0, 400); t += k.hold + float(pick(1, 30)) / s.fps;
        if (once(2)) { k.sourceClip = "clip" + std::to_string(pick(0, 2)); k.sourceTime = part(0, 2000); }
        for (int b = int(pick(0, 6)); b > 0; --b) { KeyPoseBone kb; kb.bone = node(); kb.rotation = turn(); if (once(3)) kb.translation = spot(400); k.bones.push_back(kb); }
        s.keyPoses.push_back(k);
    }
    for (int i = int(pick(0, 3)); i > 0; --i) s.clips.push_back({"clip" + std::to_string(pick(0, 2)), part(0, 800), part(-500, 900), part(300, 1800), part(-100, 1000), once(2)});
    return s;
}

void moments() {
    const MotionSequence s = sequence();
    ready();
    for (int i = 0; i < 20; ++i) {
        const float t = part(-300, 4500);
        const RootSample r = sampleRoot(s, t);
        add(r.position); add(r.yaw); add(r.distance); add(r.tangent); add(rootDistanceAt(s.root, s.duration, t));
        for (const auto& e : s.effectors) {
            const EffectorSample g = sampleEffector(e, t);
            add(float(g.active)); add(g.position); add(g.rotation.value_or(quat{})); add(float(g.rotation.has_value())); add(g.weight); add(float(g.contact));
        }
        const KeyPoseBlend b = keyPoseBlendAt(s, t);
        add(b.a ? float(b.a - s.keyPoses.data()) : -1.f); add(b.b ? float(b.b - s.keyPoses.data()) : -1.f); add(b.alpha);
    }
}

void motions() {
    const MotionSequence s = sequence();
    MotionRequest q; q.sequence = &s; q.skeleton = &body();
    ready();
    const MotionResult r = StubMotionProvider::generate(q);
    add(float(r.ok)); add(r.maxEffectorError); add(r.maxKeyPoseError); add(r.maxRootError);
    for (const auto& c : r.constraints) { add(float(c.kind.size())); add(float(c.id[1])); add(c.time); add(c.error); add(float(c.met)); }
    for (const auto& c : r.clip.channels) { add(float(c.node)); add(float(c.path)); for (const float v : c.times) add(v); for (const float v : c.values) add(v); }
}
}

int main(int argc, char** argv) {
    const uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const int runs = std::atoi(argv[2]);
    state = 5; body();
    const struct { const char* name; void (*run)(); } all[] = {{"ways", ways}, {"moments", moments}, {"motions", motions}};
    std::FILE* f = argc > 3 ? nullptr : std::fopen((std::string(argv[0]) + ".out").c_str(), "wb");
    for (int p = 0; p < 3; ++p) {
        if (argc > 4 && std::atoi(argv[4]) != p) continue;
        double us = 0;
        for (int i = 0; i < runs; ++i) {
            state = splitMix64(seed * 1000003 + uint64_t(i)); out.clear();
            all[p].run();
            us += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - begin).count();
            if (f) { const uint32_t head[3] = {uint32_t(p), uint32_t(i), uint32_t(out.size())}; std::fwrite(head, 4, 3, f); std::fwrite(out.data(), 4, out.size(), f); }
        }
        if (argc > 3) std::printf("%s %.1f us\n", all[p].name, us / runs);
    }
    if (f) std::fclose(f);
}

// Poses, what an animator plays and the motions by rule (engine/render/Animation.h). The recorded results are those of the C++ that the
// Fledge code took the place of: they must not change with the platform. What needs a sine is not in the recorded number.
#include "engine/render/Animation.h"
#include "model_digest.h"
#include <chrono>
#include <cstdlib>
using namespace modeldigest;

static void add(const Pose& pose, uint32_t& to) {
    for (const NodePose& p : pose) {
        add(p.t, to); add(p.s, to);
        for (float v : {p.r.x, p.r.y, p.r.z, p.r.w}) add(v, to);
        for (float v : p.w) add(v, to);
    }
}

static void add(const mat4& m, uint32_t& to) {
    for (float v : m.m) add(v, to);
}

static quat turn() { return qnormalize(quat{unit(), unit(), unit(), unit()}); }

static AnimChannel channel(int nodes, bool faults) {
    AnimChannel c;
    c.node = faults && !below(20) ? below(3) * nodes - 1 : below(nodes);
    c.path = AnimChannel::Path(below(4));
    c.interp = AnimChannel::Interp(below(3));
    c.comps = uint8_t(c.path == AnimChannel::Rotation ? 4 : c.path == AnimChannel::Weights ? 1 + below(faults ? 80 : 8) : 3);
    const int keys = faults && !below(20) ? 0 : 1 + below(12);
    float t = float(below(3)) * .1f;
    for (int k = 0; k < keys; ++k) {
        c.times.push_back(t);
        t += float(below(6)) * .05f;
        for (int part = 0; part < (c.interp == AnimChannel::CubicSpline ? 3 : 1); ++part) {
            if (c.path == AnimChannel::Rotation) {
                const quat q = turn();
                c.values.insert(c.values.end(), {q.x, q.y, q.z, q.w});
            } else {
                for (int i = 0; i < c.comps; ++i) c.values.push_back(faults && !below(30) ? 0 : unit());
            }
        }
    }
    return c;
}

static Model random(int nodes, int clips, int channels, bool faults) {
    Model m;
    for (int i = 0; i < nodes; ++i) {
        Node n;
        n.parent = i ? below(4) ? i - 1 - below(std::min(i, 3)) : below(i) : -1;
        n.t = {unit(), unit(), unit()};
        n.r = turn();
        n.s = below(3) ? float3{1, 1, 1} : float3{1 + unit() * .5f, 1 + unit() * .5f, 1};
        for (float& w : n.weights) w = unit();
        m.nodes.push_back(n);
    }
    for (int i = 0; i < clips; ++i) {
        AnimClip c;
        for (int k = 0; k < channels; ++k) c.channels.push_back(channel(nodes, faults));
        for (const auto& k : c.channels) if (!k.times.empty()) c.duration = std::max(c.duration, k.times.back());
        if (faults && !below(8)) c.duration = 0;
        m.clips.push_back(c);
    }
    Skin skin;
    for (int i = 0; i < std::min(nodes, 20); ++i) {
        skin.joints.push_back(faults && !below(30) ? -1 : below(nodes));
        skin.inverseBind.push_back(mat4::trs({unit(), unit(), unit()}, turn(), {1, 1, 1}));
    }
    m.skins.push_back(skin);
    m.meshes.emplace_back();
    m.nodes[0].skin = m.nodes[0].mesh = 0;
    m.finalize();
    return m;
}

static ProcAnim rule(int nodes) {
    ProcAnim a;
    a.node = below(5) ? below(nodes + 1) : -1;
    a.channel = ProcAnim::Channel(below(3));
    a.axis = normalize(float3{unit(), unit(), unit()});
    a.amp = unit();
    a.wave = ProcAnim::Wave(below(6));
    a.freq = 1 + unit();
    a.by = ProcAnim::Driver(below(2));
    a.phase = unit();
    a.randomPhase = below(2);
    a.spin = below(3) ? 0 : unit();
    a.on = below(3) ? -1 : below(4);
    a.attack = float(below(3)) * .04f;
    a.when = below(3) ? 0 : uint32_t(below(1024));
    a.fade = float(below(3)) * .2f;
    a.special = ProcAnim::Special(below(8));
    a.limit = float(1 + below(3));
    a.turnSpeed = float(below(4)) * 2;
    a.scaleBySpeed = !below(3);
    a.speedRef = float(below(4));
    a.wheel = below(6) - 1;
    return a;
}

static void once(bool faults) {
    const Model m = random(1 + below(40), 1 + below(5), below(30), faults);
    const int nodes = int(m.nodes.size()), clips = int(m.clips.size());
    Pose pose;
    std::vector<mat4> world;
    bindPose(m, pose);
    const auto mask = subtreeMask(m, below(nodes));
    for (int i = 0; i < 4; ++i) {
        const AnimClip copy = m.clips[size_t(below(clips))]; // played without PackedLink
        const AnimClip& clip = below(2) ? copy : m.clips[size_t(below(clips))];
        const float t = unit() * 2, w = below(3) ? float(below(6)) * .25f : 1;
        if (below(3)) sampleClip(clip, t, pose, w, below(3) ? nullptr : &mask);
        else sampleClipAdditive(clip, t, pose, w);
    }
    add(pose, hash);
    worldMatrices(m, pose, world);
    for (const mat4& x : world) { add(x, hash); const quat q = rotationOf(x); for (float v : {q.x, q.y, q.z, q.w}) add(v, hash); }

    for (int i = 0; i < 3; ++i) {
        const int c = below(nodes), b = m.nodes[size_t(c)].parent, a = b < 0 ? -1 : m.nodes[size_t(b)].parent;
        const float far = below(3) ? 1.f : 0.f;
        const float3 target = a >= 0 ? float3{world[size_t(a)].at(0, 3), world[size_t(a)].at(1, 3), world[size_t(a)].at(2, 3)} : float3{};
        solveTwoBoneIK(m, pose, world, a, b, c, target + float3{unit(), unit(), unit()} * far, {unit(), unit(), unit()}, .5f + unit());
    }
    add(pose, loose);
    for (const mat4& x : world) add(x, loose);

    Animator play;
    play.setModel(&m);
    for (int i = 0; i < 30; ++i) {
        const int layer = below(4) ? below(3) : below(6) - 1;
        switch (below(9)) {
            case 0: case 1: case 2: {
                Animator::Play p;
                p.loop = below(3); p.speed = 1 + unit(); p.fade = float(below(4)) * .15f; p.restart = !below(3);
                p.startTime = below(3) ? 0 : unit() * 3;
                play.play(layer, below(clips + 2) - 1, p);
                break;
            }
            case 3: play.stop(layer, float(below(3)) * .2f); break;
            case 4: play.setMask(layer, below(nodes + 1) - 1); break;
            case 5: play.setBlend(layer, below(clips + 2) - 1, unit() + .5f); break;
            case 6: play.setAdditive(below(3), below(clips + 2) - 1, unit() + .5f, float(below(3)) * .3f); break;
            case 7: add(int64_t(play.seek(layer, unit() * 3))); break;
            default: play.setSpeed(layer, unit() * 2);
        }
        play.update(float(below(5)) * .07f);
        play.evaluate(pose);
        add(pose, hash);
        const auto s = play.baseSample();
        add(int64_t(s.clipA * 100 + s.clipB)); add(s.timeA); add(s.timeB); add(s.w); add(int64_t(s.loopA * 2 + s.loopB));
        for (int l = -1; l < 4; ++l) { add(int64_t(play.clip(l) * 2 + play.finished(l))); add(play.time(l)); }
    }

    Model baked = m;
    if (prepareAnimationBake(baked, 30, below(4) ? 2048 : 40)) {
        for (float v : baked.baked.pending) add(v);
        for (int i = 0; i < 5; ++i) add(int64_t(bakedRow(baked, below(clips + 1) - 1, std::fabs(unit()) * 3, below(2))));
    }

    std::vector<ProcAnim> rules;
    for (int i = below(12); i > 0; --i) rules.push_back(rule(nodes));
    std::vector<ProcRuntime> kept;
    mat4 object;
    bindPose(m, pose);
    ProcInputs in;
    const float lifts[4] = {unit(), unit(), unit(), unit()};
    for (int i = 0; i < 10; ++i) {
        in.dt = float(below(4)) * .05f; in.time += in.dt; in.speed = 2 + unit() * 2; in.distance += in.speed * in.dt;
        in.turnRate = unit(); in.aimYaw = unit() * 9; in.aimPitch = unit(); in.steer = unit(); in.hasTarget = below(3);
        in.wheelLift = below(3) ? lifts : nullptr; in.wheelCount = 4;
        in.groundNormal = normalize(float3{unit() * .5f, 1, unit() * .5f}); in.phase = unit(); in.state = 1u << unsigned(below(10));
        for (float& age : in.eventAge) age = below(3) ? std::fabs(unit()) * 2 : 1e9f;
        applyProcedural(rules, in, kept, pose, object);
        for (const ProcRuntime& r : kept) { add(r.weight); add(r.aim); add(r.align); }
        add(pose, loose);
        add(object, loose);
    }
}

template <class F> static void time(const char* name, int times, F&& f) {
    double best = 1e9;
    for (int round = 0; round < 7; ++round) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / times);
    }
    std::printf("%-10s %9.0f ns\n", name, best);
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) {
        // As in files: 60 joints, three channels each, a key every 30th of a second.
        Model m = random(60, 3, 0, false);
        for (AnimClip& clip : m.clips) {
            for (int i = 0; i < 180; ++i) {
                AnimChannel c;
                c.node = i / 3; c.path = AnimChannel::Path(i % 3); c.comps = c.path == AnimChannel::Rotation ? 4 : 3;
                for (int k = 0; k <= 45; ++k) {
                    c.times.push_back(float(k) / 30);
                    const quat q = turn();
                    if (c.path == AnimChannel::Rotation) c.values.insert(c.values.end(), {q.x, q.y, q.z, q.w});
                    else c.values.insert(c.values.end(), {unit(), unit(), unit()});
                }
                clip.channels.push_back(c);
            }
            clip.duration = 1.5f;
        }
        m.finalize();
        const AnimClip loose = m.clips[1];
        Pose pose;
        std::vector<mat4> world;
        bindPose(m, pose);
        time("sample", 2000, [&](int i) { sampleClip(m.clips[0], float(i % 100) * .01f, pose, .5f); });
        time("unpacked", 2000, [&](int i) { sampleClip(loose, float(i % 100) * .01f, pose, .5f); });
        time("add", 2000, [&](int i) { sampleClipAdditive(m.clips[0], float(i % 100) * .01f, pose, .5f); bindPose(m, pose); });
        time("world", 2000, [&](int) { worldMatrices(m, pose, world); });
        time("reach", 2000, [&](int i) { const int c = 40 + i % 15, b = m.nodes[size_t(c)].parent; solveTwoBoneIK(m, pose, world, m.nodes[size_t(b)].parent, b, c, {float(i % 7), 1, 0}, {0, 0, 1}, 1); });
        Animator a;
        a.setModel(&m);
        a.play(0, 0, {}); a.play(1, 1, {}); a.setMask(1, 20); a.setAdditive(0, 2, .5f);
        time("update", 20000, [&](int) { a.update(.0001f); });
        time("evaluate", 1000, [&](int) { a.evaluate(pose); });
        std::vector<ProcAnim> rules;
        for (int i = 0; i < 8; ++i) rules.push_back(rule(60));
        std::vector<ProcRuntime> kept;
        ProcInputs in;
        mat4 object;
        time("rules", 5000, [&](int i) { in.time = float(i) * .01f; in.dt = .01f; bindPose(m, pose); object = {}; applyProcedural(rules, in, kept, pose, object); });
        time("bake", 1, [&](int) { Model b = m; prepareAnimationBake(b); });
        return 0;
    }
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 300;
    if (argc > 2) state = uint64_t(std::atoll(argv[2]));
    for (int i = 0; i < rounds; ++i) once(i % 2);
    std::printf("%08x %08x\n", hash, loose);
    return argc > 1 || hash == 0x0c56cc7du ? 0 : 1;
}

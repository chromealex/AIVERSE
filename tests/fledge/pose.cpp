// Poses, what an animator plays and the motions by rule (engine/render/Animation.h). The recorded results are those of the C++ that the
// Fledge code took the place of: they must not change with the platform. What needs a sine is not in the recorded number.
#include "random_model.h"
#include <chrono>
#include <cstdlib>
using namespace modeldigest;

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
    const int bones = 1 + below(40), movements = 1 + below(5);
    const Model m = random(bones, movements, below(30), faults);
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
        const float3 beside{unit(), unit(), unit()}, pole{unit(), unit(), unit()};
        solveTwoBoneIK(m, pose, world, a, b, c, target + beside * far, pole, .5f + unit());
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
            case 5: {
                const int clip = below(clips + 2) - 1;
                play.setBlend(layer, clip, unit() + .5f);
                break;
            }
            case 6: {
                const int on = below(3), clip = below(clips + 2) - 1;
                const float part = unit() + .5f;
                play.setAdditive(on, clip, part, float(below(3)) * .3f);
                break;
            }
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
        for (int i = 0; i < 5; ++i) {
            const int clip = below(clips + 1) - 1;
            const float time = std::fabs(unit()) * 3;
            add(int64_t(bakedRow(baked, clip, time, below(2))));
        }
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
    return argc > 1 || hash == 0x929c024eu ? 0 : 1;
}

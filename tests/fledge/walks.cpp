// Walks from captured motions, walks made by rule, what they are worth, and feet that stay where they stand (engine/render/BvhWalkCycle.h,
// BvhWalkRetarget.h, WalkCycleGenerator.h, WalkLoopQuality.h). The recorded results are those of the C++ before.
#include "engine/render/BvhWalkCycle.h"
#include "engine/render/ProceduralHumanoid.h"
#include "engine/render/WalkCycleGenerator.h"
#include "engine/render/WalkLoopQuality.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float unit() { return float(below(2001)) / 1000 - 1; }
static float3 point(float size) {
    const float x = unit() * size, y = unit() * size, z = unit() * size;
    return {x, y, z};
}
static float between(float a, float b) { return a + (b - a) * float(below(1001)) / 1000; }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(float v) {
    if (dump) std::fprintf(dump, "%.9g\n", double(v));
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(int v) { add(float(v)); }
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static void add(const std::string& s) {
    for (char c : s) add(int(c));
}
static void add(const std::vector<float>& list) {
    add(int(list.size()));
    for (float v : list) add(v);
}
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static void add(const AnimClip& c) {
    add(c.name), add(c.duration), add(int(c.channels.size()));
    for (const AnimChannel& a : c.channels) add(a.node), add(int(a.path)), add(int(a.comps)), add(a.times), add(a.values);
}
static void add(const BvhWalkCycle& c) {
    add(c.clip);
    for (float v : {c.strideLength, c.speed, c.loopMismatch, c.trunkLeanCorrection, c.gazeCorrection, c.gazePitchMin, c.gazePitchMax, c.keyTime}) add(v);
    for (int v : {c.firstFrame, c.lastFrame, c.mappedBones, c.cycles, c.seamBlendKeys, c.toeNode[0], c.toeNode[1]}) add(v);
    for (int i = 0; i < 2; ++i) add(c.stance[size_t(i)]), add(c.toeStance[size_t(i)]), add(c.toeLocal[size_t(i)]);
    add(c.maxStanceSlide);
}

struct Joint {
    const char* name;
    int up;
    float3 at;
};
static const std::vector<Joint> kJoints = {
    {"Hips", -1, {0, 0, 0}},        {"LeftUpLeg", 0, {9, -5, 0}},   {"LeftLeg", 1, {0, -40, 0}},      {"LeftFoot", 2, {0, -40, 0}},
    {"LeftToeBase", 3, {0, -4, 12}}, {"RightUpLeg", 0, {-9, -5, 0}}, {"RightLeg", 5, {0, -40, 0}},     {"RightFoot", 6, {0, -40, 0}},
    {"RightToeBase", 7, {0, -4, 12}}, {"LowerBack", 0, {0, 8, 0}},   {"Spine1", 9, {0, 30, 0}},        {"Neck", 10, {0, 14, 0}},
    {"Head", 11, {0, 9, 0}},        {"LeftArm", 10, {14, 10, 0}},   {"LeftForeArm", 13, {26, 0, 0}},  {"LeftHand", 14, {24, 0, 0}},
    {"RightArm", 10, {-14, 10, 0}}, {"RightForeArm", 16, {-26, 0, 0}}, {"RightHand", 17, {-24, 0, 0}}};

struct Actor {
    float period = 1, speed = 110, heading = 90, shake = 0, bones = 0;
    int frames = 200;
    float step = 1 / 60.f;
};

static std::string capture(const Actor& a) {
    std::string s = "HIERARCHY\n";
    char line[256];
    const char* orders[] = {"Zrotation Yrotation Xrotation", "Xrotation Yrotation Zrotation", "Yrotation Zrotation Xrotation"};
    std::vector<int> open;
    std::vector<int> order;
    for (size_t j = 0; j < kJoints.size(); ++j) {
        while (!open.empty() && open.back() != kJoints[j].up) {
            const int last = open.back();
            bool leaf = true;
            for (size_t k = 0; k < j; ++k) leaf = leaf && kJoints[k].up != last;
            if (leaf) s += "End Site\n{\nOFFSET 0 0 3\n}\n";
            s += "}\n", open.pop_back();
        }
        const float3 off = kJoints[j].at + point(a.bones);
        order.push_back(int(below(3)));
        std::snprintf(line, sizeof line, "%s %s\n{\n\tOFFSET %.5f %.5f %.5f\n\tCHANNELS %d %s%s\n", j ? "JOINT" : "ROOT", kJoints[j].name, double(off.x), double(off.y),
                      double(off.z), j ? 3 : 6, j ? "" : "Xposition Yposition Zposition ", orders[order.back()]);
        s += line;
        open.push_back(int(j));
    }
    s += "End Site\n{\nOFFSET 1 0 0\n}\n";
    for (size_t i = 0; i < open.size(); ++i) s += "}\n";
    std::snprintf(line, sizeof line, "MOTION\nFrames: %d\nFrame Time: %.7f\n", a.frames, double(a.step));
    s += line;
    const float head = a.heading * 0.0174532925f;
    for (int f = 0; f < a.frames; ++f) {
        const float t = float(f - 1) * a.step, w = 6.28318530718f / a.period, sw = std::sin(w * t);
        const bool rest = f == 0;
        std::vector<float3> turn(kJoints.size());
        float3 at{};
        if (!rest) {
            at = {a.speed * t * std::sin(head), 84 + 1.5f * std::cos(2 * w * t), a.speed * t * std::cos(head)};
            turn[0].y = a.heading;
            turn[1].x = -22 * sw, turn[5].x = 22 * sw;
            turn[2].x = 12 + 12 * std::max(0.f, std::sin(w * t + 1.2f)), turn[6].x = 12 + 12 * std::max(0.f, -std::sin(w * t + 1.2f));
            turn[3].x = 9 * sw, turn[7].x = -9 * sw;
            turn[13].z = -78, turn[14].y = -12, turn[16].z = 78, turn[17].y = 12;
            for (float3& r : turn) r = r + point(a.shake);
        }
        std::snprintf(line, sizeof line, "%.5f %.5f %.5f", double(at.x), double(at.y), double(at.z));
        s += line;
        for (size_t j = 0; j < turn.size(); ++j) {
            const float3 r = turn[j];
            const float3 v = order[j] == 0 ? float3{r.z, r.y, r.x} : order[j] == 1 ? r : float3{r.y, r.z, r.x};
            std::snprintf(line, sizeof line, " %.5f %.5f %.5f", double(v.x), double(v.y), double(v.z));
            s += line;
        }
        s += "\n";
    }
    return s;
}

struct Rig {
    Model model;
    humanoid::HumanoidBones b;
};
static Rig rig(float loose, bool scaled) {
    Rig r;
    r.model = humanoid::makeHumanoidSkeleton(&r.b);
    for (auto& n : r.model.nodes) {
        n.t = n.t + point(loose * 0.05f);
        const quat q{unit() * loose * 0.1f, unit() * loose * 0.1f, unit() * loose * 0.1f, 1};
        n.r = qnormalize(n.r * q);
    }
    if (scaled) r.model.nodes[size_t(r.b.root)].s = {between(0.5f, 2), between(0.5f, 2), between(0.5f, 2)};
    r.model.finalize();
    r.model.boundsMin = {-1, below(2) ? 0.f : -0.02f, -1}, r.model.boundsMax = {1, 2, 1};
    return r;
}

static std::vector<BvhRetargetBone> bones(const Rig& r) {
    const auto& b = r.b;
    std::vector<BvhRetargetBone> out;
    const auto one = [&](const std::string& from, int to, const std::string& aim = "", int aimTo = -1) {
        BvhRetargetBone n;
        n.source = from, n.target = to, n.sourceAim = aim, n.targetAim = aimTo;
        if (below(12)) out.push_back(n);
    };
    BvhRetargetBone hips;
    hips.source = "Hips", hips.target = b.hips, hips.sourceAim = "Spine1", hips.targetAim = b.upperChest;
    if (below(4)) hips.sourceSideL = "LeftUpLeg", hips.sourceSideR = "RightUpLeg", hips.targetSideL = b.thigh[0], hips.targetSideR = b.thigh[1];
    out.push_back(hips);
    one("LowerBack", b.spine, "Spine1", b.upperChest), one("Spine1", b.upperChest, "Neck", b.neck), one("Neck", b.neck, "Head", b.head), one("Head", b.head);
    for (size_t s = 0; s < 2; ++s) {
        const std::string p = s ? "Right" : "Left";
        one(p + "UpLeg", b.thigh[s], p + "Leg", b.shin[s]), one(p + "Leg", b.shin[s], p + "Foot", b.foot[s]), one(p + "Foot", b.foot[s], p + "ToeBase", b.toe[s]);
        one(p + "Arm", b.upperArm[s], p + "ForeArm", b.foreArm[s]), one(p + "ForeArm", b.foreArm[s], p + "Hand", b.hand[s]);
    }
    return out;
}

template <class F> static void run(int& refused, F&& f) {
    try {
        f();
    } catch (const std::invalid_argument& e) {
        ++refused;
        add(std::string(e.what()).substr(0, 23)); // after "BVH: unterminated joint" the C++ named another word
    }
}

static bool failed = false;
static void expect(const char* name, uint32_t got, uint32_t want) {
    std::printf("%s %08x\n", name, got);
    if (got != want) std::printf("  expected %08x\n", want), failed = true;
}

template <class F> static void timed(const char* name, int times, F&& f) {
    double best = 1e30;
    for (int r = 0; r < 5; ++r) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / times);
    }
    std::printf("  %s: %.2f us\n", name, best);
}

int main() {
    if (const char* to = std::getenv("NEMI_DUMP")) dump = std::fopen(to, "w");
    // Files, whole and spoiled.
    int refused = 0;
    for (int i = 0; i < 60; ++i) {
        Actor a;
        a.frames = 2 + int(below(4)), a.shake = 40, a.bones = 3;
        std::string text = capture(a);
        if (i % 3) {
            const size_t at = below(uint32_t(text.size()));
            if (below(2)) text.resize(at);
            else text[at] = "{}\n aO"[below(6)];
        }
        run(refused, [&] {
            const BvhMotion m = parseBvhMotion(text);
            add(m.frameTime);
            for (const auto& j : m.joints) {
                add(j.name), add(j.parent), add(j.offset), add(int(j.firstChannel));
                for (const auto& c : j.channels) add(c);
            }
            for (const auto& f : m.frames) add(f);
        });
    }
    const uint32_t files = taken("files");
    std::printf("files refused %d\n", refused), refused = 0;

    // Whole motions.
    for (int i = 0; i < 24; ++i) {
        Rig r = rig(i % 4 ? 1 : 0, i % 3 == 2);
        Actor a;
        a.shake = i % 2 ? 3.f : 0.f, a.frames = 2 + int(below(60)), a.bones = 2, a.heading = between(-180, 180);
        const BvhMotion m = parseBvhMotion(capture(a));
        std::map<std::string, int> map{{"Hips", r.b.hips}};
        const auto one = [&](const char* name, int node) { if (below(16)) map[name] = node; };
        for (size_t s = 0; s < 2; ++s) {
            const std::string p = s ? "Right" : "Left";
            one((p + "UpLeg").c_str(), r.b.thigh[s]), one((p + "Leg").c_str(), r.b.shin[s]), one((p + "Foot").c_str(), r.b.foot[s]);
            one((p + "Arm").c_str(), r.b.upperArm[s]), one((p + "ForeArm").c_str(), r.b.foreArm[s]);
        }
        one("Neck", r.b.neck), one("Head", r.b.head);
        run(refused, [&] { add(retargetBvhMotion(m, r.model, r.b.root, map)); });
    }
    const uint32_t motions = taken("motions");
    std::printf("motions refused %d\n", refused), refused = 0;

    // Walks that repeat, and what they are worth.
    std::vector<BvhWalkCycle> walks;
    std::vector<Rig> rigs;
    for (int i = 0; i < 36; ++i) {
        Rig r = rig(i % 4 ? 1 : 0, i % 5 == 4);
        Actor a;
        a.period = between(0.8f, 1.5f), a.speed = between(60, 160), a.heading = between(-180, 180), a.shake = i % 3 ? between(0, 2) : 0, a.bones = i % 2 ? 2.f : 0.f;
        a.step = i % 2 ? 1 / 60.f : 1 / 30.f, a.frames = int(between(2, 5) / a.step);
        const BvhMotion m = parseBvhMotion(capture(a));
        const auto map = bones(r);
        std::array<BvhWalkLeg, 2> legs;
        const bool ball = below(2);
        for (size_t s = 0; s < 2; ++s) {
            const std::string p = s ? "Right" : "Left";
            legs[s] = {r.b.thigh[s], r.b.shin[s], r.b.foot[s], ball ? r.b.toe[s] : -1, p + "Foot", below(4) ? p + "ToeBase" : ""};
        }
        BvhWalkCycleOptions o;
        o.cycles = 1 + int(below(3)), o.lockStanceFeet = below(6), o.lockToes = below(4), o.groundHeels = below(3);
        o.loopBlendSeconds = below(4) ? 0.25f : 0, o.lockFullAt = below(3) ? 0.5f : 1;
        if (below(2)) o.trunkBase = r.b.spine, o.trunkTop = r.b.upperChest;
        if (below(2)) o.neckBase = r.b.neck, o.head = r.b.head;
        if (below(2)) o.meanRelative = {r.b.upperArm[0], r.b.upperArm[1]};
        run(refused, [&] {
            walks.push_back(retargetBvhWalkCycle(m, r.model, r.b.root, r.b.hips, map, legs, o));
            rigs.push_back(r);
            add(walks.back());
        });
    }
    const uint32_t loops = taken("loops");
    std::printf("loops refused %d\n", refused), refused = 0;

    std::vector<std::array<BvhWalkLeg, 2>> feet;
    for (size_t i = 0; i < walks.size(); ++i) {
        const auto& b = rigs[i].b;
        feet.push_back({BvhWalkLeg{b.thigh[0], b.shin[0], b.foot[0], below(2) ? b.toe[0] : -1, "", ""}, BvhWalkLeg{b.thigh[1], b.shin[1], b.foot[1], below(2) ? b.toe[1] : -1, "", ""}});
        WalkLoopQualityOptions o;
        if (below(2)) o.toeNode = walks[i].toeNode, o.toeLocal = walks[i].toeLocal;
        if (!below(4)) o.contactHeight = 0.02f, o.floorY = 0.01f;
        const auto stance = below(4) ? walks[i].stance : std::array<std::vector<float>, 2>{};
        const WalkLoopQuality q = measureWalkLoop(rigs[i].model, walks[i].clip, feet[i], stance, walks[i].keyTime, o);
        for (int v : {q.keys, q.seamJumpNode, q.seamRatioNode, q.seamAngularNode, q.legs[0].plants, q.legs[1].plants}) add(v);
        add(q.stride);
        for (float v : {q.keyTime, q.seamGap, q.seamJump, q.seamRatio, q.seamAngularJump, q.seamAngularRatio}) add(v);
        for (const auto& l : q.legs)
            for (float v : {l.plantedFraction, l.plantedSpeedMean, l.plantedSpeedMax, l.plantedDrift, l.skateDistance, l.skateHeel, l.skateToe, l.penetration, l.penetrationHeel,
                            l.penetrationToe, l.swingClearance, l.skateSpeedMax})
                add(v);
    }
    const uint32_t worth = taken("worth");

    // Played along a curve, with the feet held.
    for (size_t i = 0; i < walks.size(); ++i) {
        const auto& c = walks[i];
        BvhWalkStanceLock lock;
        const float turn = between(-2, 2);
        for (int f = 0; f < 60; ++f) {
            const float t = float(f) / 30;
            Pose p;
            bindPose(rigs[i].model, p);
            sampleClip(c.clip, std::fmod(t, c.clip.duration), p);
            const mat4 place = mat4::translate({std::sin(turn * t), 0, t}) * mat4::rotateY(turn * t);
            const std::array<float, 2> sure{bvhWalkStanceAt(c, 0, t), bvhWalkStanceAt(c, 1, t - 3)};
            add(sure[0]), add(sure[1]), add(lock.apply(rigs[i].model, p, place, feet[i], sure));
            for (int n : {feet[i][0].hip, feet[i][0].knee, feet[i][0].ankle, feet[i][1].ankle}) {
                const quat q = p[size_t(n)].r;
                add(q.x), add(q.y), add(q.z), add(q.w);
            }
        }
    }
    const uint32_t held = taken("held");

    // Walks by rule.
    for (int i = 0; i < 40; ++i) {
        Rig r = rig(i % 4 ? 1 : 0, i % 3 == 2);
        const auto& b = r.b;
        if (below(2)) r.model.nodes[size_t(b.upperArm[0])].r = quat::axisAngle({0, 0, 1}, between(0, 1.6f)), r.model.nodes[size_t(b.upperArm[1])].r = quat::axisAngle({0, 0, 1}, between(-1.6f, 0));
        add(int(classifyWalkArmRestPose(r.model, b.upperArm[0], b.foreArm[0]))), add(int(classifyWalkArmRestPose(r.model, b.upperArm[1], b.foreArm[1])));
        const auto maybe = [&](int n) { return below(6) ? n : -1; };
        WalkRig w{b.root, b.thigh[0], b.shin[0], b.foot[0], b.thigh[1], b.shin[1], b.foot[1], b.upperArm[0], b.upperArm[1]};
        w.leftElbow = maybe(b.foreArm[0]), w.rightElbow = maybe(b.foreArm[1]), w.neck = maybe(b.neck), w.head = maybe(b.head), w.torso = maybe(b.upperChest);
        if (!below(12)) w.leftKnee = w.rightKnee;
        WalkCycleSettings s;
        s.duration = between(0.5f, 2), s.hipSwing = between(0, 1.25f), s.kneeLift = between(0, 1.5f), s.armSwing = between(0, 1), s.rootBob = between(0, 0.05f);
        s.rootSpeed = below(3) ? between(0, 3) : 0, s.samples = 5 + int(below(60));
        run(refused, [&] { add(generateWalkCycle(r.model, w, s)); });
    }
    const uint32_t rules = taken("rules");
    std::printf("rules refused %d\n", refused);

    if (std::getenv("NEMI_TIME")) {
        state = 5;
        Rig r = rig(0, false);
        Actor a;
        a.frames = 600, a.step = 1 / 120.f, a.shake = 1;
        const std::string text = capture(a);
        const BvhMotion m = parseBvhMotion(text);
        const auto map = bones(r);
        const auto& b = r.b;
        const std::array<BvhWalkLeg, 2> legs{BvhWalkLeg{b.thigh[0], b.shin[0], b.foot[0], b.toe[0], "LeftFoot", "LeftToeBase"},
                                             BvhWalkLeg{b.thigh[1], b.shin[1], b.foot[1], b.toe[1], "RightFoot", "RightToeBase"}};
        const BvhWalkCycle c = retargetBvhWalkCycle(m, r.model, b.root, b.hips, map, legs);
        const std::map<std::string, int> names{{"Hips", b.hips}, {"LeftUpLeg", b.thigh[0]}, {"LeftLeg", b.shin[0]}, {"LeftFoot", b.foot[0]}, {"RightFoot", b.foot[1]}};
        const WalkRig w{b.root, b.thigh[0], b.shin[0], b.foot[0], b.thigh[1], b.shin[1], b.foot[1], b.upperArm[0], b.upperArm[1], b.foreArm[0], b.foreArm[1], b.neck, b.head, b.upperChest};
        timed("file of 600 frames", 1, [&] { (void)parseBvhMotion(text); });
        timed("walk that repeats", 1, [&] { (void)retargetBvhWalkCycle(m, r.model, b.root, b.hips, map, legs); });
        timed("whole motion", 1, [&] { (void)retargetBvhMotion(m, r.model, b.root, names); });
        timed("walk by rule", 4, [&] { (void)generateWalkCycle(r.model, w); });
        timed("what it is worth", 1, [&] { (void)measureWalkLoop(r.model, c.clip, legs, c.stance, c.keyTime); });
        Pose p;
        bindPose(r.model, p);
        sampleClip(c.clip, 0.3f, p);
        BvhWalkStanceLock lock;
        (void)lock.apply(r.model, p, mat4{}, legs, {1, 1});
        const mat4 near = mat4::translate({0.03f, 0, 0});
        timed("feet held", 1000, [&] { Pose q = p; (void)lock.apply(r.model, q, near, legs, {1, 1}); });
        float sum = 0, t = 0;
        timed("one weight", 100000, [&] { t += 0.01f; sum += bvhWalkStanceAt(c, 0, t); });
        if (sum == 7) std::puts("");
    }
    expect("files", files, 0xc0cbbbc8);
    expect("motions", motions, 0x1bfb31f2);
    expect("loops", loops, 0x905fd961);
    expect("worth", worth, 0x972857d3);
    expect("held", held, 0xae459d83);
    expect("rules", rules, 0x91cbe86b);
    return failed;
}

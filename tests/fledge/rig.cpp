// Rigs (engine/render/AnimationRig.h): what their settings say, how they move the bones, what feet and capsules touch, how legs walk. The
// recorded results are those of the C++ that the Fledge code took the place of; what needs a sine is not in the recorded number.
#include "engine/render/AnimationRig.h"
#include "engine/render/FullBodyIK.h"
#include "engine/render/SurfaceLocomotion.h"
#include "random_model.h"
#include <chrono>
#include <cstdlib>
using namespace modeldigest;

static std::string quoted(const std::string& s) { return "\"" + s + "\""; }
static std::string bone(int i) { return quoted("b" + std::to_string(i)); }
static float in(float low, float high) { return low + (unit() + 1) * .5f * (high - low); }
static bool rare = false; // whether the settings may have faults
static bool fault(int n = 40) { return rare && !below(n); }

static std::string three(float size) {
    if (fault()) return below(2) ? "[1,2]" : "{\"x\":1}";
    return joined({"[", number(unit() * size), ",", number(unit() * size), ",", number(unit() * size), "]"});
}

// The members of one object. `some` leaves a member out half of the time.
struct Object {
    std::string text;
    void add(const char* key, const std::string& value) { text += (text.empty() ? "" : ",") + quoted(key) + ":" + value; }
    void some(const char* key, const std::string& value) { if (below(2)) add(key, value); }
    void number(const char* key, float low, float high) {
        some(key, fault() ? below(2) ? "-1" : below(2) ? "\"a\"" : "1e30" : modeldigest::number(in(low, high)));
    }
    std::string done() const { return "{" + text + "}"; }
};

template <class F> static std::string list(int n, F&& f) {
    std::string out = "[";
    for (int i = 0; i < n; ++i) out += (i ? "," : "") + f(i);
    return out + "]";
}

static std::string scalar() { return quoted(fault() ? "nothing" : "w" + std::to_string(below(4))); }
static std::string vector() { return quoted(fault() ? "nothing" : "v" + std::to_string(below(6))); }
static int any(const Model& m) { return fault() ? 1000 : below(int(m.nodes.size())); }

static int childOf(const Model& m, int parent) {
    for (size_t i = 0; i < m.nodes.size(); ++i) if (m.nodes[i].parent == parent) return int(i);
    return below(int(m.nodes.size()));
}

static std::string things() {
    return list(below(4), [](int) {
        Object o;
        const int kind = below(3);
        o.add("kind", quoted(fault() ? "cone" : kind == 0 ? "plane" : kind == 1 ? "sphere" : "box"));
        o.some("point", three(1.5f));
        o.some("positionParameter", vector());
        o.some("normal", fault() ? "[0,0,0]" : below(2) ? "[0,1,0]" : three(1));
        o.some("extent", joined({"[", number(in(.1f, 1)), ",", number(in(.1f, 1)), ",", number(in(.1f, 1)), "]"}));
        o.number("radius", .1f, 1);
        return o.done();
    });
}

static std::string contacts(const Model& m) {
    Object o;
    o.some("up", fault() ? "[0,0,0]" : joined({"[", number(unit() * .2f), ",1,", number(unit() * .2f), "]"}));
    o.number("rootAdjust", 0, 1);
    o.number("collisionWeight", 1, 60);
    o.number("maxCorrection", .01f, .3f);
    o.number("maxSlope", 5, 85);
    o.some("world", below(3) ? "true" : "false");
    const int feet = below(4), masses = below(4);
    std::vector<int> used;
    o.some("feet", fault() ? "3" : list(feet, [&](int) {
        Object f;
        int b = any(m);
        for (int k = 0; k < 20 && !fault(400) && std::find(used.begin(), used.end(), b) != used.end(); ++k) b = below(int(m.nodes.size()));
        used.push_back(b);
        f.add("bone", bone(b));
        f.some("offset", three(.2f));
        f.some("up", below(2) ? "[0,1,0]" : three(1));
        f.some("plantParameter", scalar());
        f.number("radius", .02f, .3f); f.number("probeUp", .1f, 1); f.number("probeDown", .1f, 2); f.number("releaseDistance", .1f, 1);
        f.number("weight", 1, 40); f.number("align", 0, 1);
        return f.done();
    }));
    o.some("capsules", list(below(5), [&](int) {
        Object c;
        const int b = any(m);
        c.add("bone", bone(b));
        const int end = childOf(m, b);
        if (end < int(m.nodes.size()) && m.nodes[size_t(end)].parent == b) c.some("end", bone(end));
        c.some("offset", three(.2f));
        c.number("radius", .02f, .4f);
        c.some("samples", std::to_string(1 + below(fault() ? 12 : 8)));
        return c.done();
    }));
    o.some("obstacles", things());
    if (feet && below(2) && o.text.find("feet") != std::string::npos) {
        Object b;
        b.add("strength", masses ? number(in(0, 1)) : "0");
        b.number("margin", 0, .2f);
        b.add("masses", list(masses, [&](int) {
            Object x;
            x.add("bone", bone(any(m)));
            x.number("mass", .1f, 20);
            x.some("offset", three(.3f));
            return x.done();
        }));
        o.add("balance", b.done());
    }
    return o.done();
}

static void bodyParts(const Model& m, Object& o) {
    o.some("iterations", std::to_string(1 + below(fault() ? 100 : 40)));
    o.number("tolerance", .0001f, .05f);
    o.number("damping", .01f, 1);
    o.number("rootPull", 0, 1);
    const bool touching = below(2);
    if (touching) o.add("contacts", contacts(m));
    std::vector<int> used;
    o.add("effectors", list(1 + below(3), [&](int) {
        Object e;
        int b = any(m);
        for (int k = 0; k < 20 && !fault(400) && std::find(used.begin(), used.end(), b) != used.end(); ++k) b = below(int(m.nodes.size()));
        used.push_back(b);
        e.add("bone", bone(b));
        e.add("target", vector());
        if (below(2)) { e.add("rotation", vector()); e.number("rotationWeight", 0, 1); }
        e.some("weightParameter", scalar());
        e.number("weight", 0, 1);
        return e.done();
    }));
    if (below(2)) o.add("joints", fault() ? "7" : list(1, [&](int) {
        Object j;
        j.add("bone", bone(fault() ? any(m) : 0));
        j.number("stiffness", 0, 1);
        if (below(2)) {
            j.add("min", joined({"[", number(in(-2, 0)), ",", number(in(-2, 0)), ",", number(in(-2, 0)), "]"}));
            j.some("max", joined({"[", number(in(0, 2)), ",", number(in(0, 2)), ",", number(in(0, 2)), "]"}));
        }
        j.some("preferred", three(.5f));
        return j.done();
    }));
}

static void walkParts(const Model& m, int legs, Object& o) {
    o.add("velocity", vector());
    o.some("adhesion", scalar()); o.some("resetParameter", scalar()); o.some("clearanceScaleParameter", scalar());
    if (!below(3)) o.add("bodyTiltParameter", vector());
    o.number("clearance", .3f, .8f); o.number("probe", .3f, 2); o.number("stepDistance", .05f, .4f); o.number("stepDuration", .05f, .4f);
    o.number("stepHeight", .05f, .4f); o.number("turnSpeed", 1, 10); o.number("maxSpeed", .1f, 4); o.number("bodyRadius", .05f, .25f);
    o.add("minSupport", std::to_string(fault() ? 9 : 1 + below(legs - 1)));
    if (fault(10)) o.add("maxSwing", std::to_string(below(4)));
    o.some("followSurface", below(2) ? "true" : "false");
    o.add("legs", list(legs, [&](int i) {
        Object l;
        l.add("hip", bone(1 + i * 3)); l.add("knee", bone(2 + i * 3)); l.add("foot", bone(fault() ? any(m) : 3 + i * 3));
        if (!below(4)) l.add("home", three(1));
        if (!below(4)) l.add("pole", three(1));
        if (!below(5)) l.add("enabledParameter", scalar());
        return l.done();
    }));
    o.some("world", below(3) ? "true" : "false");
    o.some("obstacles", below(2) ? things() : "[{\"kind\":\"plane\"}]");
    if (below(2)) o.add("capsules", list(1 + below(2), [&](int i) {
        Object c;
        c.add("bone", bone(1 + i * 3)); c.add("end", bone(2 + i * 3)); c.number("radius", .02f, .1f);
        return c.done();
    }));
    if (below(2)) o.add("collisionIterations", std::to_string(1 + below(fault() ? 90 : 20)));
}

static std::string unitOf(const Model& m, int legs) {
    Object o;
    int b = any(m);
    static const char* const ops[] = {"transform", "copy", "aim", "twoBoneIK", "limit", "angularLimit"};
    const int kind = legs ? below(3) ? 7 : below(8) : below(8);
    if (kind == 6 || kind == 7) b = kind == 7 || below(3) ? 0 : b;
    if (kind == 7 && !legs) return unitOf(m, legs);
    if (kind == 3 && b < int(m.nodes.size())) {
        const int knee = childOf(m, b), end = childOf(m, knee);
        o.add("knee", bone(knee)); o.add("end", bone(end)); o.add("target", vector()); o.add("pole", vector());
        if (!rare && (m.nodes[size_t(knee)].parent != b || m.nodes[size_t(end)].parent != knee)) return unitOf(m, legs);
    }
    if (!fault(100)) o.add("bone", bone(b));
    o.add("op", quoted(fault() ? "bend" : kind == 6 ? "fullBodyIK" : kind == 7 ? "surfaceLocomotion" : ops[kind]));
    if (kind == 1) o.add("source", bone(any(m)));
    if (kind == 2) { o.add("target", vector()); o.some("axis", fault() ? "[0,0,0]" : three(1)); }
    if (kind == 4 || kind == 5) { o.some("min", "[-0.5,-0.4,-0.3]"); o.some("max", fault() ? "[-1,0,0]" : "[0.4,0.5,0.2]"); }
    if (kind == 6) bodyParts(m, o);
    if (kind == 7) walkParts(m, legs, o);
    o.some("space", quoted(fault() ? "world" : below(2) ? "local" : "model"));
    o.some("additive", below(2) ? "true" : "false");
    if (kind != 6) o.number("weight", 0, 1);
    if (!below(3)) o.add("weightParameter", scalar());
    if (kind < 6) {
        if (!below(3)) o.add("translationParameter", fault() ? "5" : vector());
        if (!below(3)) o.add("rotationParameter", vector());
        if (!below(3)) o.add("scaleParameter", vector());
        o.some("translation", three(1)); o.some("rotation", three(2)); o.some("scale", three(1));
    }
    return o.done();
}

static void name(Model& m) {
    for (size_t i = 0; i < m.nodes.size(); ++i) m.nodes[i].name = "b" + std::to_string(i);
}

// A body with legs of two bones.
static Model walker(int legs) {
    Model m;
    m.nodes.resize(size_t(1 + legs * 3));
    m.nodes[0].t = {0, .5f, 0};
    for (int i = 0; i < legs; ++i) {
        const float x = i % 2 ? 1.f : -1.f, z = (float(i / 2) + .5f) / float((legs + 1) / 2) * 2 - 1;
        Node *hip = &m.nodes[size_t(1 + i * 3)], *knee = hip + 1, *foot = hip + 2;
        hip->parent = 0; knee->parent = 1 + i * 3; foot->parent = 2 + i * 3;
        hip->t = {x * .25f, 0, z * .3f}; knee->t = {x * .35f, -.1f, z * .1f}; foot->t = {x * .2f, -.4f, 0};
    }
    name(m);
    m.finalize();
    return m;
}

static void add(const AnimationContactReport& r) {
    add(int64_t(r.supports * 1000 + r.collisions)); add(int64_t(r.supported * 2 + r.stable));
    add(r.penetration, loose); add(r.balanceError, loose); add(r.supportError, loose);
    loose = (loose ^ uint32_t(r.supports * 1000 + r.collisions)) * 16777619u;
}

static void add(const SurfaceLocomotionReport& r) {
    add(r.position, loose); add(r.normal, loose); add(r.footError, loose); add(r.penetration, loose);
    loose = (loose ^ uint32_t(r.supports * 1000 + r.stepping * 4 + r.active * 2 + r.attached)) * 16777619u;
}

// A floor of the host that moves, and a ball on it.
struct Ground {
    mat4 floor, ball;
    bool there = true;
    void hand(AnimationEnvironment& to) {
        if (below(6)) to.raycast = [this](float3 a, float3 b, IKHit& h) {
            if (!there || !ikRayBox(a, b, {-3, -.5f, -3}, {3, 0, 3}, floor, h)) return false;
            h.surface = 42;
            return true;
        };
        if (below(6)) to.sphereContact = [this](float3 c, float r, IKHit& h) {
            if (there && ikSphereOBB(c, r, {-3, -.5f, -3}, {3, 0, 3}, floor, h)) { h.surface = 42; return true; }
            if (!ikSphereSphere(c, r, {ball.at(0, 3), ball.at(1, 3), ball.at(2, 3)}, .4f, h)) return false;
            h.surface = 7;
            return true;
        };
        if (below(4)) to.surfaceTransform = [this](uint64_t id, mat4& frame) {
            frame = id == 42 ? floor : ball;
            return there || id != 42;
        };
    }
};

static int refused = 0;

static void once(bool faults) {
    rare = faults;
    const int legs = below(3) ? 0 : 3 + below(6);
    Model m = legs ? walker(legs) : random(1 + below(24), 1, 0, false);
    name(m);
    m.finalize();
    AnimationParameters p;
    for (int i = 0; i < 4; ++i) p.values["w" + std::to_string(i)] = below(4) ? std::fabs(unit()) : 1;
    for (int i = 0; i < 6; ++i) p.vectors["v" + std::to_string(i)] = {unit(), unit(), unit()};
    const std::string settings = list(1 + below(4), [&](int) { return unitOf(m, legs); });
    std::shared_ptr<const AnimationRig> rig;
    try {
        rig = AnimationRig::compile(m, nemi::Json::parse(settings), p);
    } catch (const std::exception& e) {
        add(std::string(e.what()));
        ++refused;
        return;
    }
    for (const auto& u : rig->units()) {
        add(int64_t(u.kind)); add(u.weight);
        for (const auto& s : {u.weightParameter, u.translation, u.rotation, u.scale, u.target, u.pole}) add(s);
    }
    Ground ground;
    auto environment = std::make_shared<AnimationEnvironment>();
    ground.hand(*environment);
    if (below(4)) p.environment = environment;
    AnimationRigState state;
    Pose pose;
    std::vector<mat4> world;
    for (int frame = 0; frame < 8; ++frame) {
        ground.floor = mat4::translate({float(frame) * .02f, float(frame) * .005f, 0}) * mat4::rotateY(float(frame) * .01f);
        ground.ball = mat4::translate({unit(), .3f, unit()});
        ground.there = below(12);
        environment->modelToWorld = below(2) ? mat4{} : mat4::translate({unit() * .1f, 0, unit() * .1f});
        if (below(2)) {
            const float3 to{unit() * 2, unit(), unit() * 2};
            p.vectors["v" + std::to_string(below(6))] = to;
        }
        if (!below(3)) {
            const float to = below(20) ? unit() * 1.5f : INFINITY;
            p.values["w" + std::to_string(below(4))] = to;
        }
        if (!below(30)) p.vectors["v0"].x = NAN;
        bindPose(m, pose);
        for (int i = 0; i < 3; ++i) {
            const quat to = turn();
            pose[size_t(below(int(pose.size())))].r = to;
        }
        state.pendingTime = float(below(4)) * .03f;
        rig->execute(m, p, pose, world, &state);
        modeldigest::add(pose, loose);
        for (const auto& s : state.contacts) {
            if (s.active) add(s.report);
            for (const auto& f : s.feet) { add(f.anchor, loose); add(f.normal, loose); loose = (loose ^ uint32_t(f.surface * 2 + f.planted)) * 16777619u; }
        }
        worldMatrices(m, pose, world);
        for (size_t i = 0; i < rig->units().size(); ++i) {
            const auto& u = rig->units()[i];
            if (u.fullBody && u.fullBody->contacts()) add(u.fullBody->contacts()->report(m, p, pose, world, state.contacts[i]));
            add(state.locomotion[i].report);
            for (const auto& l : state.locomotion[i].legs) {
                add(l.anchor, loose); add(l.normal, loose); add(l.target, loose); add(l.elapsed, loose);
                loose = (loose ^ uint32_t(l.surface * 4 + l.planted * 2 + l.swing)) * 16777619u;
            }
        }
    }
}

static void shapes() {
    const float3 a{unit(), unit(), unit()}, b{unit() * 2, unit() * 2, unit() * 2}, low{-in(0, 1), -in(0, 1), -in(0, 1)}, high{in(0, 1), in(0, 1), in(0, 1)};
    const float3 at{unit(), unit(), unit()};
    const mat4 place = mat4::trs(at, below(4) ? turn() : quat{}, {1, 1, 1});
    const float r = in(0, .8f);
    IKHit h;
    const auto put = [&](bool found) { add(int64_t(found)); add(h.point); add(h.normal); add(h.depth); h = {}; };
    put(ikRayBox(a, b, low, high, place, h));
    put(ikSphereOBB(a, r, low, high, place, h));
    put(ikSphereBox(below(4) ? a : float3{}, r, low, high, h));
    put(ikSpherePlane(a, r, b, normalize(float3{unit(), 1.5f, unit()}), h));
    put(ikSphereSphere(a, r, below(9) ? b * .5f : a, r, h));
}

template <class F> static void time(const char* name, int times, F&& f) {
    double best = 1e9;
    for (int round = 0; round < 7; ++round) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / times);
    }
    std::printf("%-12s %9.0f ns\n", name, best);
}

static void speeds() {
    const Model spider = walker(8);
    Model body = random(60, 1, 0, false);
    name(body);
    body.finalize();
    AnimationParameters p;
    p.values["w0"] = 1;
    p.vectors["v0"] = {0, 0, .3f};
    p.vectors["v1"] = {.4f, 1, .2f};
    Pose pose;
    std::vector<mat4> world;
    const auto measure = [&](const char* title, const Model& m, const std::string& units, int times) {
        const auto rig = AnimationRig::compile(m, nemi::Json::parse(units), p);
        AnimationRigState state;
        time(title, times, [&](int) { bindPose(m, pose); state.pendingTime = .016f; rig->execute(m, p, pose, world, &state); });
    };
    const std::string floor = R"("obstacles":[{"kind":"plane"},{"kind":"box","point":[0,0,2]}])";
    std::string legs = list(8, [](int i) { return "{\"hip\":" + bone(1 + i * 3) + ",\"knee\":" + bone(2 + i * 3) + ",\"foot\":" + bone(3 + i * 3) + "}"; });
    const std::string walk = R"({"op":"surfaceLocomotion","bone":"b0","velocity":"v0","minSupport":5,"maxSwing":2,"stepDistance":0.18,)" + floor + ",\"legs\":" + legs;
    measure("walk", spider, "[" + walk + "}]", 400);
    measure("walk+body", spider, "[" + walk + R"(,"collisionIterations":8,"capsules":[{"bone":"b1","end":"b2","radius":0.03},{"bone":"b4","end":"b5","radius":0.03}]}])", 60);
    measure("body", body, R"([{"op":"fullBodyIK","bone":"b0","effectors":[{"bone":"b50","target":"v1"},{"bone":"b40","target":"v0"}]}])", 200);
    measure("body+touch", body, R"([{"op":"fullBodyIK","bone":"b0","contacts":{"feet":[{"bone":"b30"},{"bone":"b41"}],"capsules":[{"bone":"b20"},{"bone":"b10"}],)" +
            floor + R"(},"effectors":[{"bone":"b50","target":"v1"}]}])", 100);
    const std::string moves = list(12, [](int i) {
        const char* const kinds[] = {R"("op":"transform","rotation":[0.1,0.2,0.3])", R"("op":"aim","target":"v1")", R"("op":"copy","source":"b3","space":"model")", R"("op":"limit","min":[-1,-1,-1])"};
        return "{\"bone\":" + bone(i * 4) + "," + kinds[i % 4] + "}";
    });
    measure("12 moves", body, moves, 2000);
    const std::string one = "[" + walk + "}]";
    const nemi::Json json = nemi::Json::parse(one);
    time("compile", 200, [&](int) { AnimationRig::compile(spider, json, p); });
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) { speeds(); return 0; }
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 1500;
    if (argc > 2) state = uint64_t(std::atoll(argv[2]));
    for (int i = 0; i < rounds; ++i) { shapes(); once(i % 2); }
    std::printf("%08x %08x, %d of %d refused\n", hash, loose, refused, rounds);
    return argc > 1 || hash == 0x274f4366u ? 0 : 1;
}

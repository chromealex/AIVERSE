// Controllers with layers of states (engine/render/AnimationController.h): what their settings say, how they go from state to state, and their
// poses. The recorded results are those of the C++ that the Fledge code took the place of; what needs a sine is not in the recorded number.
#include "engine/render/AnimationController.h"
#include "engine/render/AnimationGraph.h"
#include "random_model.h"
#include "random_settings.h"
#include <cstdlib>
using namespace modeldigest;

static std::string scalar() { return quoted(fault() ? "nothing" : "p" + std::to_string(below(8))); }
static std::string stateName(int states) { return quoted(fault() ? "nowhere" : "s" + std::to_string(below(states))); }

static std::string motion(int clips, int depth) {
    if (!below(12)) return "null";
    if (fault()) return below(2) ? "3" : "{}";
    Object o;
    if (depth > 3 || below(3)) {
        o.add("clip", quoted("c" + std::to_string(fault() ? 99 : below(clips))));
        o.some("loop", truth());
        return o.done();
    }
    static const char* const kinds[] = {"1d", "simple2d", "freeform2d", "cartesian2d", "direct"};
    Object t;
    const int kind = below(5);
    if (kind || below(2)) t.add("type", quoted(fault() ? "3d" : kinds[kind]));
    t.some("parameter", scalar());
    t.some("parameterY", scalar());
    t.some("normalize", truth());
    t.add("children", list(below(12) ? 1 + below(5) : 0, [&](int) {
        Object c;
        c.some("motion", motion(clips, depth + 1));
        c.number("threshold", -1, 1);
        if (below(8)) c.add("position", joined({"[", std::to_string(below(3) - 1), ",", modeldigest::number(unit()), "]"}));
        c.number("timeScale", .2f, 2);
        c.number("cycleOffset", 0, 1);
        c.some("directParameter", scalar());
        return c.done();
    }));
    o.add("tree", t.done());
    return o.done();
}

static std::string way(int states) {
    Object o;
    if (below(6)) o.add("to", stateName(states)); else o.add("exit", "true");
    o.some("hasExitTime", truth());
    o.number("exitTime", 0, 1.5f);
    if (below(4)) o.number("duration", 0, .8f);
    o.some("fixedDuration", truth());
    o.number("offset", 0, 1);
    o.some("canTransitionToSelf", truth());
    static const char* const breaks[] = {"none", "source", "destination", "sourceThenDestination", "destinationThenSource"};
    o.some("interruption", quoted(fault() ? "always" : breaks[below(5)]));
    o.some("conditions", fault() ? "{}" : list(below(3), [&](int) {
        static const char* const tests[] = {"if", "ifNot", "greater", "less", "equals", "notEqual"};
        Object c;
        c.add("parameter", fault() ? "\"\"" : scalar());
        c.some("mode", quoted(fault() ? "near" : tests[below(6)]));
        c.number("threshold", -1, 1);
        return c.done();
    }));
    return o.done();
}

static std::string layer(const Model& m, int number) {
    Object o;
    const int states = 1 + below(5), clips = int(m.clips.size());
    o.add("name", quoted("layer" + std::to_string(number)));
    o.number("weight", 0, 1);
    if (!below(3)) o.add("weightParameter", scalar());
    if (below(2)) o.add("blending", quoted(fault() ? "mixed" : below(3) ? "additive" : "override"));
    if (!below(3)) {
        Object mask;
        for (int i = below(6); i > 0; --i) {
            const std::string name = "n" + std::to_string(below(int(m.nodes.size()) + 2));
            if (mask.text.find(quoted(name)) == std::string::npos) mask.add(name, modeldigest::number(in(-.2f, 1.2f)));
        }
        o.add("mask", mask.done());
        o.number("maskDefault", 0, 1);
    }
    o.add("states", list(fault() ? 0 : states, [&](int i) {
        Object s;
        s.add("name", quoted("s" + std::to_string(fault() ? 0 : i)));
        s.some("motion", motion(clips, 0));
        s.number("speed", -1, 3);
        s.number("cycleOffset", 0, 1);
        if (!below(4)) s.add("speedParameter", scalar());
        if (!below(6)) s.add("timeParameter", scalar());
        if (!below(6)) s.add("cycleOffsetParameter", scalar());
        s.some("transitions", list(below(4), [&](int) { return way(states); }));
        return s.done();
    }));
    if (!below(3)) o.add("anyState", list(1 + below(2), [&](int) { return way(states); }));
    if (!below(3)) o.add("default", stateName(states));
    return o.done();
}

static std::string settings(const Model& m) {
    Object o;
    o.some("triggers", list(below(4), [](int) { return fault() ? std::string("4") : scalar(); }));
    if (!below(3)) {
        Object inputs;
        for (int i = below(3); i > 0; --i) {
            Object one;
            one.add("from", scalar());
            one.number("scale", -2, 2); one.number("offset", -1, 1); one.number("min", -1, 0); one.number("max", 0, 1);
            const std::string name = "p" + std::to_string(fault() ? 77 : below(8));
            if (inputs.text.find(quoted(name)) == std::string::npos) inputs.add(name, one.done());
        }
        o.add("inputs", inputs.done());
    }
    o.add("layers", fault() ? "[]" : list(1 + below(3), [&](int i) { return layer(m, i); }));
    return o.done();
}

static void name(Model& m) {
    for (size_t i = 0; i < m.nodes.size(); ++i) m.nodes[i].name = "n" + std::to_string(i);
    for (size_t i = 0; i < m.clips.size(); ++i) m.clips[i].name = "c" + std::to_string(i);
}

static int refused = 0, changes = 0;

static void once(bool faults) {
    rare = faults;
    const int nodes = 1 + below(16), clips = 1 + below(4);
    Model m = random(nodes, clips, below(12), false);
    name(m);
    AnimationParameters p;
    for (int i = 0; i < 8; ++i) p.values["p" + std::to_string(i)] = below(3) ? unit() : float(below(3));
    std::shared_ptr<const AnimationController> controller;
    try {
        controller = AnimationController::compile(m, nemi::Json::parse(settings(m)), p);
    } catch (const std::exception& e) {
        add(std::string(e.what()));
        ++refused;
        return;
    }
    ControllerPlayback play;
    AnimationControllerPlayer::reset(play, controller);
    Pose pose;
    for (int frame = 0; frame < 24; ++frame) {
        if (below(2)) {
            const float to = below(30) ? below(2) ? unit() : float(below(3)) : INFINITY;
            p.values["p" + std::to_string(below(8))] = to;
        }
        AnimationControllerPlayer::update(play, float(below(6)) * .06f, p);
        if (below(3)) AnimationControllerPlayer::evaluate(play, pose, p);
        else continue;
        modeldigest::add(pose, loose);
        for (size_t i = 0; i < 3; ++i) {
            const float fade = play.transition(i);
            changes += fade >= 0;
            for (float v : {play.normalizedTime(i), fade}) add(v, loose);
            for (char c : play.state(i)) loose = (loose ^ uint32_t(c)) * 16777619u;
        }
        for (const auto& [key, v] : p.values) loose = (loose ^ uint32_t(play.triggerLatched(key))) * 16777619u, add(v, loose);
    }
}

static void speeds() {
    Model m = random(60, 5, 0, false);
    for (AnimClip& clip : m.clips) {
        for (int i = 0; i < 120; ++i) {
            AnimChannel c;
            c.node = i / 2; c.path = AnimChannel::Path(i % 2); c.comps = c.path == AnimChannel::Rotation ? 4 : 3;
            for (int k = 0; k <= 30; ++k) {
                c.times.push_back(float(k) / 30);
                const quat q = turn();
                if (c.path == AnimChannel::Rotation) c.values.insert(c.values.end(), {q.x, q.y, q.z, q.w});
                else c.values.insert(c.values.end(), {unit(), unit(), unit()});
            }
            clip.channels.push_back(c);
        }
        clip.duration = 1;
    }
    name(m);
    m.finalize();
    AnimationParameters p;
    p.values = {{"x", .3f}, {"y", .4f}, {"go", 0}};
    const std::string children = list(5, [](int i) {
        const char* const at[] = {"[0,0]", "[0,1]", "[1,0]", "[0,-1]", "[-1,0]"};
        return "{\"motion\":{\"clip\":\"c" + std::to_string(i) + "\"},\"position\":" + at[i] + ",\"threshold\":" + std::to_string(i) + "}";
    });
    const std::string walk = R"({"name":"walk","motion":{"tree":{"type":"freeform2d","parameter":"x","parameterY":"y","children":)" + children + R"(}},"transitions":[{"to":"run","duration":0.3,"conditions":[{"parameter":"go"}]}]})";
    const std::string text = R"({"layers":[{"name":"a","states":[)" + walk + R"(,{"name":"run","motion":{"clip":"c1"}}]},{"name":"b","blending":"additive","weight":0.5,"states":[{"name":"breathe","motion":{"clip":"c2"}}]}]})";
    const nemi::Json json = nemi::Json::parse(text);
    const auto controller = AnimationController::compile(m, json, p);
    ControllerPlayback play;
    AnimationControllerPlayer::reset(play, controller);
    Pose pose;
    time("update", 20000, [&](int) { AnimationControllerPlayer::update(play, .016f, p); });
    time("evaluate", 1000, [&](int) { AnimationControllerPlayer::evaluate(play, pose, p); });
    time("compile", 1000, [&](int) { AnimationController::compile(m, json, p); });
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) { speeds(); return 0; }
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 1500;
    if (argc > 2) state = uint64_t(std::atoll(argv[2]));
    for (int i = 0; i < rounds; ++i) once(i % 2);
    std::printf("%08x %08x, %d of %d refused, %d in a change\n", hash, loose, refused, rounds, changes);
    return argc > 1 || hash == 0xa1baa3a7u ? 0 : 1;
}

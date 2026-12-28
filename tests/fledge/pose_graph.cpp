// Graphs of poses (engine/render/AnimationGraph.h): what their settings say, how their clips go on and tell, how they go from state to state,
// and their poses. The recorded results are those of the C++ that the Fledge code took the place of; poses are not in the recorded number,
// because turns need a sine.
#include "engine/render/AnimationGraph.h"
#include "engine/render/AnimationController.h"
#include "random_model.h"
#include "random_settings.h"
#include <cstdlib>
using namespace modeldigest;
using nemi::Json;

static std::string scalar() { return quoted(fault() ? "nothing" : "p" + std::to_string(below(6))); }
static std::string vector() { return quoted(fault() ? "nothing" : "v" + std::to_string(below(3))); }
static std::string bone(const Model& m) { return quoted("b" + std::to_string(fault() ? 99 : below(int(m.nodes.size())))); }

static AnimationOperations operations() {
    AnimationOperations all;
    auto shift = std::make_shared<AnimationOperation>();
    shift->stateFloats = 2;
    shift->validate = [](const Model&, const Json& config) { if (config.getStr("name") == "wrong") throw std::runtime_error("no such shift"); };
    shift->update = [](const Json&, const AnimationParameters&, float dt, std::span<float> own) noexcept { own[0] += dt; own[1] += 1; };
    shift->evaluate = [](const Model&, const Json&, const AnimationParameters&, std::span<const float> own, Pose& p) noexcept {
        p[0].t.x += own[0]; p[0].w[1] += own[1];
    };
    all["shift"] = shift;
    auto large = std::make_shared<AnimationOperation>(*shift);
    large->stateFloats = 300;
    all["large"] = large;
    return all;
}

static AnimationTraits traits() {
    AnimationTraits all;
    auto sway = std::make_shared<AnimationTrait>();
    sway->stateFloats = 1;
    sway->validate = [](const Model&, const Json& config) { if (config.getStr("name") == "wrong") throw std::runtime_error("no such sway"); };
    sway->preUpdate = [](const Json&, AnimationParameters& p, float dt, std::span<float> own) { own[0] += dt; p.set("p5", own[0]); return own[0] < 1.4f; };
    sway->postEvaluate = [](const Json&, const AnimationParameters&, std::span<const float> own, Pose& p) {
        p[0].t.y += own[0];
        if (own[0] > 1.2f) p.back().w[2] = INFINITY;
        return true;
    };
    all["sway"] = sway;
    auto turn = std::make_shared<AnimationTrait>();
    turn->preEvaluate = [](const Json&, const AnimationParameters& p, std::span<const float>, Pose& pose) { pose[0].t.z += 1; return p.values.at("p4") < 1.9f; };
    turn->postUpdate = [](const Json&, AnimationParameters&, float, std::span<float>) { return true; };
    all["turn"] = turn;
    all["none"] = nullptr;
    return all;
}

struct Kinds { std::string id; int kind; bool loop; };

static std::string node(const Model& m, std::vector<Kinds>& before, int depth) {
    static const char* const names[] = {"bind", "clip", "blend", "additive", "twoBoneIK", "stack", "rig", "native", "subgraph", "motionMatching", "controller"};
    Object o;
    const int count = int(before.size()), clips = int(m.clips.size());
    int kind = count < 2 || !below(3) ? 1 : below(3) ? below(8) : below(11);
    if (kind == 8 && depth > 2 && !fault()) kind = 1;
    const std::string id = fault() ? "n0" : "n" + std::to_string(count);
    const auto earlier = [&] { return quoted(fault() ? "later" : before[size_t(below(count))].id); };
    bool loop = true;
    o.add("id", quoted(id));
    o.add("kind", quoted(fault() ? "mix" : names[kind]));
    if (kind == 1) {
        o.add("clip", quoted("c" + std::to_string(fault() ? 99 : below(clips))));
        o.number("speed", 0, 3);
        if (!below(4)) { loop = below(2); o.add("loop", loop ? "true" : "false"); }
        if (below(2)) o.add("notifies", fault() ? "{}" : list(below(4), [&](int i) {
            Object n;
            n.add("name", fault() ? "\"\"" : quoted("t" + std::to_string(i)));
            n.add("time", fault() ? "9" : number(float(below(5)) * .05f));
            return n.done();
        }));
    }
    if (kind == 2 || kind == 3) {
        std::string a = earlier(), b = earlier();
        if (kind == 2 && below(2)) {
            std::vector<std::string> round;
            for (const Kinds& k : before) if (k.kind == 1 && k.loop) round.push_back(quoted(k.id));
            if (round.size() > 1) { a = round[round.size() - 1]; b = round[round.size() - 2]; if (below(2)) std::swap(a, b); o.add("sync", "true"); }
        } else if (fault()) o.add("sync", "true");
        o.add("a", a); o.add("b", b);
    }
    if (kind >= 4 && kind <= 7) o.add("input", earlier());
    if (kind == 4) {
        int foot = below(int(m.nodes.size()));
        for (int i = 0; i < 20 && (m.nodes[size_t(foot)].parent < 0 || m.nodes[size_t(m.nodes[size_t(foot)].parent)].parent < 0); ++i) foot = below(int(m.nodes.size()));
        const int knee = std::max(0, m.nodes[size_t(foot)].parent), hip = std::max(0, m.nodes[size_t(knee)].parent);
        o.add("hip", quoted("b" + std::to_string(hip))); o.add("knee", quoted("b" + std::to_string(knee))); o.add("foot", fault() ? bone(m) : quoted("b" + std::to_string(foot)));
        o.add("target", vector()); o.add("pole", vector());
    }
    const auto units = [&] { return list(1 + below(2), [&](int) { return joined({"{\"op\":\"transform\",\"bone\":", bone(m), ",\"translationParameter\":", vector(), ",\"weightParameter\":", scalar(), "}"}); }); };
    if (kind == 6) o.add("units", units());
    if (kind == 7) { o.add("operation", quoted(fault() ? below(2) ? "large" : "nothing" : "shift")); if (fault()) o.add("config", "{\"name\":\"wrong\"}"); }
    if (kind == 8) {
        o.add("graph", quoted(fault() ? "nowhere" : "g" + std::to_string(fault() ? 0 : depth)));
        o.some("bindings", joined({"{", scalar(), ":", scalar(), "}"}));
    }
    if (kind == 9) o.add("database", joined({"{\"root\":\"b0\",\"bones\":[", bone(m), "],\"trajectory\":[{\"parameter\":", vector(), "}],\"clips\":[\"c0\"]}"}));
    if (kind == 10) o.add("controller", "{\"layers\":[{\"name\":\"l\",\"states\":[{\"name\":\"s\",\"motion\":{\"clip\":\"c0\"}}]}]" + std::string(fault() ? ",\"triggers\":[4]" : "") + "}");
    if (kind == 5 || fault()) o.add("traits", list(fault() ? 17 : below(4), [&](int) {
        if (!below(3)) return "{\"kind\":\"rig\",\"units\":" + units() + "}";
        return joined({"{\"trait\":", quoted(fault() ? below(2) ? "none" : "nothing" : below(2) ? "sway" : "turn"), fault() ? ",\"config\":{\"name\":\"wrong\"}}" : "}"});
    }));
    o.number("weight", 0, 1);
    o.some("parameter", scalar());
    if (!below(3)) o.add("mask", bone(m));
    before.push_back({id, kind, loop});
    return o.done();
}

static std::string settings(const Model& m, int depth) {
    Object o;
    if (!fault(300)) {
        Object p;
        for (int i = 0; i < 6; ++i) p.add("p" + std::to_string(i), fault(400) ? "\"a\"" : below(8) ? number(in(-.2f, 1.2f)) : truth());
        for (int i = 0; i < 3; ++i) p.add("v" + std::to_string(i), fault(400) ? "[1,2]" : joined({"[", number(unit()), ",", number(unit()), ",", number(unit()), "]"}));
        o.add("parameters", p.done());
    }
    const int count = 1 + below(depth ? 5 : 12), states = 1 + below(4);
    std::vector<Kinds> nodes;
    o.add("nodes", fault(300) ? "[]" : list(count, [&](int) { return node(m, nodes, depth); }));
    const auto output = [&] { return quoted(fault(200) ? "nothing" : "n" + std::to_string(count - 1 - below(std::min(count, 3)))); };
    if (states == 1) { o.add("output", output()); return o.done(); }
    const auto name = [&] { return quoted("s" + std::to_string(fault(200) ? 9 : below(states))); };
    o.add("states", list(states, [&](int i) {
        Object s;
        s.add("id", quoted("s" + std::to_string(fault(200) ? 0 : i)));
        s.add("output", output());
        s.some("transitions", fault(200) ? "7" : list(below(4), [&](int) {
            static const char* const tests[] = {"eq", "ne", "gt", "ge", "lt", "le"};
            Object t;
            t.add("to", name());
            t.number("fade", 0, .5f); t.number("after", 0, .6f);
            t.add("when", fault(200) ? "{\"a\":1}" : below(9) ? list(1 + below(2), [&](int) {
                Object c;
                c.add("parameter", fault(200) ? "\"\"" : scalar());
                c.some("op", quoted(fault(200) ? "is" : tests[below(6)]));
                c.number("value", 0, 1);
                return c.done();
            }) : "{}");
            return t.done();
        }));
        return s.done();
    }));
    o.some("initial", name());
    return o.done();
}

static int refused = 0, told = 0, changes = 0;

static void add(const AnimationGraphInstance& play) {
    add(play.state());
    add(play.stateTime());
    add(play.error());
    for (const auto& n : play.notifies()) { add(n.node); add(n.name); add(n.framePhase); add(n.cycle); ++told; }
}

static void again(AnimationGraphInstance& play) { // clocks that a host keeps
    const auto clocks = play.snapshotPreviewClocks();
    add(int64_t(clocks.has_value()));
    if (clocks) {
        for (const auto& c : clocks->clips) { add(float(c.clock)); add(float(c.duration)); add(c.nodeId); }
        add(int64_t(play.restorePreviewClocks(*clocks)));
    }
    const auto old = play.snapshotPlayback();
    for (const auto& c : old.clips) { add(c.node); add(c.phase); }
    if (below(2)) add(int64_t(play.restorePlayback(old)));
    const std::string id = "n" + std::to_string(below(4));
    add(int64_t(play.seekClipNode(id, in(0, 7))));
    if (const auto time = play.clipTime(id)) add(*time);
}

static void once(bool faults) {
    rare = faults;
    const int bones = 3 + below(12), clips = 1 + below(4);
    Model m = random(bones, clips, below(10), false);
    for (size_t i = 0; i < m.nodes.size(); ++i) m.nodes[i].name = "b" + std::to_string(i);
    for (size_t i = 0; i < m.clips.size(); ++i) {
        m.clips[i].name = "c" + std::to_string(i);
        m.clips[i].duration = fault() ? 0 : std::max(m.clips[i].duration, .25f);
        if (below(3)) std::erase_if(m.clips[i].channels, [](const AnimChannel& c) { return c.path == AnimChannel::Weights; });
    }
    m.finalize();
    AnimationGraphs others;
    if (below(2)) others["g0"] = Json::parse(settings(m, 1));
    others["g1"] = Json::parse(settings(m, 2));
    std::string text = settings(m, 0);
    if (others.size() < 2 || below(2)) text = text.substr(0, text.size() - 1) + ",\"graphs\":" + (fault() ? "3" : joined({"{\"g0\":", settings(m, 1), ",\"g2\":", settings(m, 3), "}"})) + "}";
    std::shared_ptr<const AnimationGraph> made;
    try {
        made = AnimationGraph::compile(m, Json::parse(text), operations(), traits(), others);
    } catch (const std::exception& e) {
        add(std::string(e.what()));
        ++refused;
        return;
    }
    add(int64_t(made->hasContacts() * 2 + made->morphFree())); add(int64_t(made->initial()));
    for (const auto& s : made->states()) { add(s.id); add(int64_t(s.transitions.size())); for (int i : s.program) add(int64_t(i)); }
    for (const auto& n : made->nodes()) {
        add(n.id); add(int64_t(n.kind)); add(int64_t(n.traits.size())); add(int64_t(n.mask.size())); add(n.weight); add(n.speed);
        for (int i : {n.a, n.b, n.clip, n.hip, n.knee, n.foot}) add(int64_t(i));
        for (const auto& [to, from] : n.bindings) { add(to); add(from); }
    }
    AnimationGraphInstance play;
    play.reset(made);
    Pose pose;
    std::string before = play.state();
    for (int frame = 0; frame < 24; ++frame) {
        if (below(2)) {
            const float to = below(40) ? unit() : INFINITY;
            play.parameters().values["p" + std::to_string(below(6))] = to;
        }
        if (!below(6)) {
            const float3 to{unit(), unit(), below(40) ? unit() : INFINITY};
            play.parameters().vectors["v" + std::to_string(below(3))] = to;
        }
        play.update(below(30) ? float(below(6)) * .04f : float(below(5)));
        add(play);
        changes += play.state() != before;
        before = play.state();
        if (!below(8)) again(play);
        if (!below(3)) continue;
        play.evaluate(pose);
        modeldigest::add(pose, loose);
        add(play.error());
    }
}

static void speeds() {
    Model m = random(60, 4, 0, false);
    for (size_t i = 0; i < m.nodes.size(); ++i) m.nodes[i].name = "b" + std::to_string(i);
    for (size_t n = 0; n < m.clips.size(); ++n) {
        AnimClip& clip = m.clips[n];
        clip.name = "c" + std::to_string(n);
        clip.duration = 1;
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
    }
    m.finalize();
    const Json json = Json::parse(R"({"parameters":{"speed":0.4,"lean":0.3,"go":0},"nodes":[
        {"id":"walk","kind":"clip","clip":"c0","notifies":[{"time":0.1,"name":"left"},{"time":0.6,"name":"right"}]},{"id":"run","kind":"clip","clip":"c1"},
        {"id":"move","kind":"blend","a":"walk","b":"run","sync":true,"parameter":"speed"},{"id":"breathe","kind":"clip","clip":"c2"},
        {"id":"all","kind":"additive","a":"move","b":"breathe","parameter":"lean"},{"id":"top","kind":"blend","a":"all","b":"breathe","mask":"b9","weight":0.5}],
        "states":[{"id":"move","output":"top","transitions":[{"to":"rest","when":[{"parameter":"go"}]}]},{"id":"rest","output":"breathe"}]})");
    const auto made = AnimationGraph::compile(m, json);
    AnimationGraphInstance play;
    play.reset(made);
    Pose pose;
    modeldigest::time("update", 20000, [&](int) { play.update(.016f); });
    modeldigest::time("evaluate", 1000, [&](int) { play.evaluate(pose); });
    modeldigest::time("compile", 1000, [&](int) { AnimationGraph::compile(m, json); });
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) { speeds(); return 0; }
    truths = false;
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 1500;
    if (argc > 2) state = uint64_t(std::atoll(argv[2]));
    for (int i = 0; i < rounds; ++i) once(i % 2);
    std::printf("%08x %08x, %d of %d refused, %d told, %d changes\n", hash, loose, refused, rounds, told, changes);
    return argc > 1 || hash == 0xb186e3c2u ? 0 : 1;
}

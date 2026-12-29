// Scenes of a story (engine/fledge/story_scenes.fdg) against the digests of the C++ code they came from: random stories, some of them wrong, and what happens
// in them tick by tick with random commands.
#include <nemilib/mechanics/NarrativeScenePersistence.h>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <random>
#include <string>
using namespace nemi;
using namespace nemi::lib::mechanics;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { const uint64_t n = uint64_t(b) - uint64_t(a) + 1; return b < a || !n ? a : a + int64_t(rng() % n); }
static int faults = 3;   // of 1000
static bool wrong() { return in(0, 999) < faults; }
static bool chance(int p) { return in(0, 99) < p; }
static std::map<std::string, uint64_t> sums;
static void add(const char* name, uint64_t v) { sums[name] = (sums[name] ^ v) * 1099511628211ull; sums[name] ^= sums[name] >> 31; }
static void add(const char* name, const std::string& s) { Hasher h; h.str(s); add(name, h.value()); }

struct Maker {
    NarrativeWorld w;
    int facts, people, flags, chapters, scenes, nodes, later;
    std::map<int64_t, int> choices;   // of a node, 0: a line
    std::string key() { return wrong() ? "" : "k" + std::to_string(in(1, 99)); }
    int64_t id(int n) { return wrong() ? in(-1, 30) : in(1, std::max(n, 1)); }
    std::vector<SceneCue> cues() {
        std::vector<SceneCue> out;
        for (int i = chance(3) ? int(in(0, 33)) : int(in(0, 2)); i > 0; --i) { SceneCue c; c.id = wrong() ? 0 : in(1, 50); c.delay = uint32_t(wrong() ? 10000001 : in(0, 90)); out.push_back(c); }
        return out;
    }
    SceneCondition condition(int depth) {
        SceneCondition c;
        c.op = SceneCompare(in(0, wrong() ? 8 : 6)); c.value = in(-6, 6); c.value2 = c.value + in(wrong() ? -3 : 0, 6);
        int kind = int(in(depth > 0 ? 0 : 3, wrong() ? 11 : 10));
        c.kind = SceneConditionKind(kind);
        if (kind <= 2) { for (int i = kind == 2 ? 1 : int(in(wrong() ? 0 : 1, 3)); i > 0; --i) c.children.push_back(condition(depth - 1)); if (wrong()) c.children.clear(); return c; }
        if (wrong()) c.children.push_back(condition(0));
        if (kind == 3 || kind == 5) c.subject = id(facts);
        if (kind == 3 && w.facts.contains(c.subject) && !wrong()) { const auto& f = w.facts.at(c.subject); if (f.type != SceneFactType::Int) { c.op = SceneCompare(in(0, 1)); c.value = in(f.minimum, f.maximum); } }
        if (kind == 4) { c.character = id(people); c.meter = SocialMeter(in(0, wrong() ? 3 : 2)); c.value *= 9; c.value2 *= 9; if (c.value2 < c.value) c.value2 = c.value; }
        if (kind == 5) c.character = chance(30) ? 0 : id(people);
        if (kind == 6) c.subject = id(flags);
        if (kind == 7) { c.subject = id(nodes); if (!wrong()) { c.value = in(0, 3); c.value2 = c.value + in(0, 3); } }
        if (kind == 10) {
            c.subject = id(nodes); auto it = choices.find(c.subject);
            if (it != choices.end() && it->second) { c.value = id(it->second); c.op = SceneCompare::Eq; }
            else if (!wrong()) { c = {}; c.kind = SceneConditionKind::Chapter; c.op = SceneCompare::Ge; c.value = in(0, 3); }
        }
        return c;
    }
    std::vector<SceneCondition> conditions() {
        std::vector<SceneCondition> out;
        for (int i = chance(60) ? 0 : int(in(1, 3)); i > 0; --i) out.push_back(condition(3));
        if (faults && chance(1) && chance(20)) { SceneCondition c = condition(0); for (int i = int(in(14, 17)); i > 0; --i) { SceneCondition o; o.children.push_back(c); c = o; } out.push_back(c); }
        if (faults && chance(1) && chance(20)) { SceneCondition o; o.kind = SceneConditionKind::Any; for (int i = int(in(250, 258)); i > 0; --i) o.children.push_back(condition(0)); out.push_back(o); }
        return out;
    }
    std::vector<SceneEffect> effects() {
        std::vector<SceneEffect> out;
        for (int i = chance(40) ? 0 : int(in(1, 4)); i > 0; --i) {
            SceneEffect e; const int kind = int(in(0, wrong() ? 10 : 9)); e.kind = SceneEffectKind(kind); e.value = in(-5, 5);
            if (kind <= 1 || kind == 4 || kind == 5) e.subject = id(facts);
            if (kind <= 1 && w.facts.contains(e.subject) && !wrong()) {
                const auto& f = w.facts.at(e.subject);
                if (kind == 0) e.value = in(std::max<int64_t>(f.minimum, -1000), std::min<int64_t>(f.maximum, 1000));
                else if (f.type != SceneFactType::Int) { e.kind = SceneEffectKind::SetFact; e.value = in(f.minimum, f.maximum); }
                else if (chance(5)) e.value = chance(50) ? INT64_MAX : INT64_MIN;
            }
            if (kind == 2 || kind == 3) { e.character = id(people); e.meter = SocialMeter(in(0, wrong() ? 3 : 2)); if (kind == 3) e.value *= 11; if (kind == 3 && wrong()) e.value = 2000000001; }
            if (kind == 4 || kind == 5) { if (!wrong()) { for (int64_t k = in(1, 3), at = in(0, 1); k > 0 && at <= people; --k, ++at) e.characters.push_back(at); if (e.characters.empty()) e.characters.push_back(0); } if (wrong()) e.characters.push_back(0); }
            if (kind == 6) e.subject = id(flags);
            if (kind == 7) e.subject = id(chapters);
            if (kind >= 8) e.subject = id(later);
            if (kind == 8) { e.delay = uint32_t(wrong() ? 0 : in(1, 6)); e.byScene = chance(30); if (e.byScene) e.delay = uint32_t(in(1, 2)); }
            out.push_back(std::move(e));
        }
        return out;
    }
    NarrativeWorld make() {
        facts = int(in(1, 5)); people = int(in(1, 4)); flags = int(in(1, 4)); chapters = int(in(1, 3)); scenes = int(in(1, 3)); nodes = int(in(1, 9)); later = int(in(1, 4));
        const auto put = [](auto& map, auto v) { const int64_t at = wrong() ? v.id + 1 : v.id; map[at] = std::move(v); };
        for (int i = 1; i <= facts; ++i) {
            SceneFactDef f; f.id = i; f.type = SceneFactType(in(0, wrong() ? 3 : 2)); f.minimum = in(-9, 0); f.maximum = in(wrong() ? -3 : 1, 9); f.persistent = chance(50);
            if (chance(10)) { f.minimum = INT64_MIN; f.maximum = INT64_MAX; }
            if (f.type == SceneFactType::Bool) { f.minimum = 0; f.maximum = wrong() ? 2 : 1; }
            if (f.type == SceneFactType::Enum) { const int64_t size = chance(3) ? in(255, 257) : in(1, 4); for (int64_t k = 0; k < size; ++k) f.values.push_back(wrong() ? "" : "a name of value " + std::to_string(wrong() ? 0 : k)); f.minimum = 0; f.maximum = int64_t(f.values.size()) - (wrong() ? 0 : 1); }
            f.initial = wrong() ? 77 : in(std::max<int64_t>(f.minimum, -100), std::min<int64_t>(std::max(f.maximum, f.minimum), 100));
            put(w.facts, std::move(f));
        }
        for (int i = 1; i <= people; ++i) { SceneCharacter c; c.id = i; c.nameKey = key(); for (auto& m : c.meters) { m.minimum = in(-60, -10); m.maximum = in(20, 60); m.initial = in(-10, wrong() ? 90 : 20); } put(w.characters, std::move(c)); }
        for (int i = 1; i <= flags; ++i) { SceneFlagDef f; f.id = i; f.persistent = chance(50); put(w.flags, f); }
        for (int i = 1; i <= chapters; ++i) { SceneChapter c; c.id = i; c.act = wrong() ? 0 : in(1, 5); c.titleKey = key(); put(w.chapters, std::move(c)); }
        w.initialChapter = chance(30) ? 0 : id(chapters);
        for (int i = 1; i <= nodes; ++i) choices[i] = chance(50) ? int(in(1, 4)) : 0;
        for (int i = 1; i <= nodes; ++i) {
            SceneNode n; n.id = i; n.speaker = chance(30) ? 0 : id(people); n.textKey = key(); n.linear = !choices[i]; n.autoTicks = uint32_t(chance(50) ? 0 : wrong() ? 10000001 : in(1, 4));
            for (int k = 1; k <= people; ++k) if (chance(40)) n.participants.push_back(wrong() ? in(-1, 9) : k);
            n.cues = cues(); n.onEnter = effects();
            const auto next = [&] { return chance(30) ? 0 : id(nodes); };
            if (n.linear) n.next = next(); else if (wrong()) n.next = 1;
            for (int k = 1; k <= choices[i]; ++k) { SceneChoice c; c.id = wrong() ? in(0, 3) : k; c.next = next(); c.textKey = key(); c.once = chance(30); c.conditions = conditions(); c.effects = effects(); c.cues = cues(); n.choices.push_back(std::move(c)); }
            if (chance(30)) std::reverse(n.choices.begin(), n.choices.end());
            put(w.nodes, std::move(n));
        }
        for (int i = 1; i <= scenes; ++i) { NarrativeSceneDef s; s.id = i; s.entry = id(nodes); s.chapter = chance(40) ? 0 : id(chapters); put(w.scenes, std::move(s)); }
        for (int i = 1; i <= later; ++i) { SceneConsequence c; c.id = i; c.conditions = conditions(); c.effects = effects(); c.cues = cues(); put(w.consequences, std::move(c)); }
        for (int i = int(in(0, 7)); i > 0; --i) {
            SceneBark b; b.id = i; b.trigger = wrong() ? 0 : in(1, 3); b.speaker = chance(20) ? 0 : id(people); b.priority = wrong() ? 1000001 : in(-1, 1); b.cooldown = wrong() ? -2 : in(-1, 9); b.textKey = key(); b.once = chance(20);
            b.conditions = conditions(); b.cues = cues(); put(w.barks, std::move(b));
        }
        if (wrong()) w.nodes.clear();
        return w;
    }
};

static NarrativeConfig limits() {
    NarrativeConfig c; c.autoAdvanceTicks = uint32_t(in(1, 6)); c.skipLinesPerTick = uint32_t(in(1, 4)); c.backlogLimit = uint32_t(in(1, 12)); c.barkCooldownTicks = uint32_t(in(0, 9)); c.speakerCooldownTicks = uint32_t(in(0, 5));
    c.maxPending = uint32_t(in(1, 6)); c.maxBarkRequests = 4;
    if (chance(2)) c.autoAdvanceTicks = chance(50) ? 0 : 10000001; if (chance(2)) c.skipLinesPerTick = 65; if (chance(2)) c.backlogLimit = 0; if (chance(2)) c.speakerCooldownTicks = 10000001; if (chance(2)) c.maxPending = 0; if (chance(2)) c.maxBarkRequests = 0;
    if (chance(2)) c.meter.initial = 101;
    return c;
}

static void play(const NarrativeWorld& w, const NarrativeConfig& c) {
    std::map<int64_t, int64_t> others; if (chance(20)) others[in(1, 5)] = in(-2, 2);
    auto begun = beginNarrative(w, c, others);
    add("begin", begun ? narrativeHash(*begun) : 1);
    if (!begun) return;
    NarrativeState s = *begun; uint32_t tick = chance(3) ? UINT32_MAX - 30 : 0; uint64_t command = 0;
    const auto spoil = [&](NarrativeState& t) {
        switch (in(0, 13)) {
        case 0: t.facts[in(1, 9)] = in(-20, 20); break; case 1: t.meters[{in(0, 5), in(0, 3)}] = in(-90, 90); break; case 2: t.knowledge[{in(-1, 5), in(0, 6)}] = uint32_t(in(0, 99)); break;
        case 3: t.flags[in(0, 6)] = uint32_t(in(0, 99)); break; case 4: t.taken[{in(0, 11), in(0, 5)}] = uint32_t(in(0, 99)); break; case 5: t.visits[in(0, 11)] = in(0, 3); break;
        case 6: t.read[in(0, 11)] = in(0, 3); break; case 7: t.pending.push_back({in(0, 6), chance(50), in(0, 40), t.nextSeq++, 0}); break; case 8: t.backlog.push_back({in(0, 11), 0, 0, 0, 0}); break;
        case 9: t.barks.lastBark[in(0, 9)] = uint32_t(in(0, 99)); break; case 10: t.chapter = in(0, 5); break; case 11: t.scene = in(0, 5); break; case 12: t.node = in(0, 11); break; default: t.inScene = !t.inScene;
        }
    };
    for (int k = 0; k < 40; ++k) {
        tick += uint32_t(chance(3) ? 0 : in(1, 2));
        NarrativeInput input;
        for (int i = int(in(0, 2)); i > 0; --i) {
            NarrativeCommand o; o.id = ++command; if (chance(4)) o.id = uint64_t(in(0, int64_t(command)));
            const auto n = w.nodes.find(s.node); o.kind = !s.inScene ? NarrativeCommandKind::StartScene : chance(12) ? NarrativeCommandKind(in(3, chance(5) ? 5 : 4)) : n != w.nodes.end() && n->second.linear ? NarrativeCommandKind::Advance : NarrativeCommandKind::Choose;
            if (chance(4)) o.kind = NarrativeCommandKind(in(0, 4));
            o.value = o.kind >= NarrativeCommandKind::SetAuto ? in(0, chance(5) ? 2 : 1) : in(1, 4); input.commands.push_back(o);
        }
        if (chance(30)) std::reverse(input.commands.begin(), input.commands.end());
        for (int i = chance(50) ? int(in(1, 3)) : 0; i > 0; --i) { BarkRequest b; b.id = chance(3) ? 1 : i; b.trigger = in(chance(3) ? 0 : 1, 3); for (int64_t p = 0; p < 4; ++p) if (chance(20)) b.speakers.push_back(p); input.barks.push_back(std::move(b)); }
        const auto r = stepNarrative(w, c, s, tick, input);
        add("steps", r ? narrativeHash(*r) : 1); add("states", narrativeHash(s));
        for (int64_t id : sceneChoices(w, s)) add("asked", uint64_t(id));
        const auto at = autoAdvanceTick(w, c, s); add("asked", at ? *at : 1); add("asked", canSkipLine(w, s));
        const auto n = w.nodes.find(s.node); if (n != w.nodes.end()) for (const auto& o : n->second.choices) { add("asked", sceneChoiceAllowed(w, s, o)); for (const auto& q : o.conditions) add("asked", sceneCondition(w, s, q)); }
        auto bad = s; if (chance(70)) spoil(bad); if (chance(30)) spoil(bad); add("restored", narrativeStateError(w, c, bad));
        if (chance(20)) { const auto e = stepNarrative(w, c, bad, tick + 1, input); add("restored", e ? narrativeHash(*e) : 1); add("restored", narrativeHash(bad)); }
    }
}

int main(int argc, char** argv) {
    const bool print = argc > 1;
    int wrongs = 0;
    rng.seed(argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 20261229);
    for (int c = argc > 3 ? std::atoi(argv[3]) : 1500; c > 0; --c) {
        faults = c % 3 == 0 ? 6 : 0;
        Maker m; const auto w = m.make(); const auto e = narrativeWorldError(w); add("definitions", e);
        if (print && argc > 4) std::printf("%s\n", e.c_str());
        const auto l = limits(); add("limits", narrativeConfigError(l)); play(w, l);
    }
    const auto check = [&](const char* name, uint64_t was) {
        const uint64_t is = sums[name];
        if (print) std::printf("%s %016llx\n", name, (unsigned long long)is);
        else if (is != was) { std::printf("story_scenes: %s is %016llx\n", name, (unsigned long long)is); ++wrongs; }
    };
    check("definitions", 0xf63b45efd02d3506);
    check("limits", 0x24867cbc7ff7fa96);
    check("begin", 0x9916f6681b105be6);
    check("steps", 0xf16f0050e6768014);
    check("states", 0xd74c340e579405b2);
    check("asked", 0x3605fed0ac7b0373);
    check("restored", 0x24ffdd81ea47c4a1);
    if (!print && !wrongs) std::printf("story_scenes ok\n");
    return wrongs ? 1 : 0;
}

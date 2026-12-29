#include "nemilib/BehaviorAdmission.h"
#include "nemilib/BehaviorCapture.h"
#include "nemilib/BehaviorContext.h"
#include "nemilib/BehaviorCounterfactual.h"
#include "nemilib/BehaviorCulture.h"
#include "nemilib/BehaviorDialogue.h"
#include "nemilib/BehaviorEmergentStory.h"
#include "nemilib/BehaviorEvolution.h"
#include "nemilib/BehaviorIntelligence.h"
#include "nemilib/BehaviorLearning.h"
#include "nemilib/BehaviorOrganization.h"
#include "engine/core/Random.h"
#ifndef OLD
extern "C" void nemi_fdg_on_error(void (*)(void*, const char*), void*);
#endif
#include <chrono>
#include <cstdio>
#include <string>
using namespace nemi; using namespace nemi::lib;
struct T{double ns=0;long n=0;}; std::map<std::string,T> times;
template<class F>auto timed(const char*k,F f){auto t=std::chrono::steady_clock::now();auto r=f();times[k].ns+=std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t).count();times[k].n++;return r;}
namespace {
uint64_t sum = 0;
// A digest of all that a call says.
struct H {
    uint64_t v = 1469598103934665603ull;
    template <class T> requires std::is_arithmetic_v<T> || std::is_enum_v<T> void a(T x) { v = (v ^ uint64_t(int64_t(x))) * 1099511628211ull; v ^= v >> 29; }
    template <class T> void a(const std::vector<T>& x) { a(x.size()); for (auto& e : x) a(e); }
    template <class T, size_t N> void a(const std::array<T, N>& x) { for (auto& e : x) a(e); }
    template <class T> void a(const std::optional<T>& x) { a(x.has_value()); if (x) a(*x); }
    template <class K, class V> void a(const std::map<K, V>& x) { a(x.size()); for (auto& [k, e] : x) { a(k); a(e); } }
    template <class... T> void all(const T&... x) { (a(x), ...); }
    void a(const AiEpisode& e) { all(e.id, e.subject, e.source, e.occurredAt, e.learnedAt, e.topic, e.importance, e.confidence, e.origin); }
    void a(const AiMemory& m) { all(m.revision, m.lastEvent, m.lastTick, m.episodes); }
    void a(const AiMemoryRecall& r) { all(r.episode, r.effectiveConfidence); }
    void a(const AiPersonality& p) { all(p.traits, p.recoveryPerTick, p.revision, p.lastEvent, p.lastTick, p.affect); }
    void a(const AiMotivationChoice& c) { all(c.valid, c.goal, c.score); }
    void a(const AiMotivationGoal& g) { all(g.id, g.baseUtility); }
    void a(const AiGroupAssignment& d) { all(d.task, d.member); }
    void a(const AiGroupProposal& p) { all(p.status, p.leader, p.assignments, p.inspectedEdges); }
    void a(const AiGroupPlan& p) { all(p.revision, p.publishedAt, p.expiresAt, p.goal, p.leader, p.assignments, p.active); }
    void a(const AiDirectorState& s) { all(s.lastTick, s.lastCueTick, s.difficulty, s.initialized, s.issuedCue); }
    void a(const AiDirectorDecision& d) { all(d.difficulty, d.cue); }
    void a(const DifficultyAdvice& d) { all(d.target, d.offset, d.cue, d.hint, d.resource, d.offerEasy, d.calibrated); }
    void a(const AiLearnedAction& x) { all(x.id, x.weights); }
    void a(const AiFrozenPolicy& p) { all(p.version, p.actions); }
    void a(const AiExperienceValue& x) { all(x.context, x.action, x.visits, x.rewardMilli, x.lastReceipt); }
    void a(const AiOnlineLearning& s) { all(s.revision, s.lastReceipt, s.pending.receipt, s.pending.acceptedTick, s.pending.context, s.pending.action, s.pending.active, s.values); }
    void a(const AiStrategyGenome& g) { all(g.id, g.genes, g.samples, g.fitnessSum); }
    void a(const AiEvolutionState& s) { all(s.revision, s.lastReceipt, s.generation, s.lastTick, s.population, s.hasPrevious, s.previousBestMilli, s.previousMeanMilli); }
    void a(const AiCulturalNorm& n) { all(n.id, n.strength, n.adopted); }
    void a(const AiCulture& c) { all(c.revision, c.lastReceipt, c.lastTick, c.generation, c.norms); }
    void a(const AiCulturalLearner& l) { all(l.revision, l.lastReceipt, l.generation, l.lastTick, l.preferences); }
    void a(const AiOffice& o) { all(o.id, o.parent, o.permissions, o.delegable, o.occupant, o.filled); }
    void a(const AiOfficeDelegation& d) { all(d.from, d.to, d.permissions, d.expiresAt); }
    void a(const AiOrganization& o) { all(o.revision, o.lastTick, o.offices, o.delegations); }
    void a(const AiOfficeProposal& p) { all(p.status, p.office, p.member); }
    void a(const AiIntelEvidence& e) { all(e.receipt, e.claim, e.root, e.source, e.observedTick, e.receivedTick, e.confidence, e.credibility, e.topic, e.polarity); }
    void a(const AiIntelState& s) { all(s.revision, s.lastReceipt, s.lastTick, s.evidence); }
    void a(const AiIntelAssessment& x) { all(x.status, x.supports, x.contradicts, x.unknown, x.independentRoots, x.work); }
    void a(const AiDialogueChoice& c) { all(c.status, c.choice, c.disclosedTopics, c.score, c.work); }
    void a(const AiStoryEvent& e) { all(e.id, e.subject, e.object, e.tick, e.kind, e.intensity); }
    void a(const AiStoryAttempt& x) { all(x.rule, x.tick, x.event); }
    void a(const AiStoryHistory& h) { all(h.revision, h.lastEvent, h.lastTick, h.events, h.attempts); }
    void a(const AiStoryOpportunity& o) { all(o.status, o.rule, o.work, o.event, o.subject, o.object, o.targetId, o.target, o.score); }
    void a(const AiResponseChance& c) { all(c.response, c.permille); }
    void a(const AiResponseForecast& f) { all(f.valid, f.unknownPermille, f.samples, f.responses); }
    void a(const AiForecastRank& r) { all(r.action, r.expectedMilli, r.worstUtility, r.riskAdjustedMilli, r.downsidePermille); }
    void a(const AiForecastResult& r) { all(r.status, r.ranked, r.work); }
    void a(const AiReflectionDecision& d) { all(d.receipt, d.context, d.model, d.tick, d.chosen, d.alternative); }
    void a(const AiReflectionOutcome& o) { all(o.decision, o.tick, o.actualMilli); }
    void a(const AiReflectionState& s) { all(s.revision, s.lastReceipt, s.lastTick, s.pending, s.history); }
    void a(const AiReflectionSummary& s) { all(s.action, s.samples, s.comparisons, s.meanActualMilli, s.meanForecastErrorMilli, s.meanAbsForecastErrorMilli, s.meanModeledRiskRegretMilli); }
    void a(const AiBlackboardValue& x) { all(x.value, x.expiresAt); }
    void a(const AiBlackboard& b) { all(b.revision, b.values); }
    void a(const AiRankedCandidate& c) { all(c.id, c.score); }
    void a(const AiQueryResult& r) { all(r.status, r.ranked); }
    void a(const AiInfluenceResult& r) { all(r.status, r.values); }
};
// Numbers from a to b; now and then one that is wrong or at the edge.
struct Dice {
    Random r;
    int wrong = 0; // one of so many is off
    int operator()(int a, int b) { return a + int(r.below(uint32_t(b - a + 1))); }
    int odd(int a, int b) {
        if (wrong && (*this)(0, wrong) == 0) { const int far[] = {0, -1, a - 1, b + 1, 70000}; return far[(*this)(0, 4)]; }
        return (*this)(a, b);
    }
    bool chance(int n) { return (*this)(0, n) == 0; }
    uint64_t word() { return uint64_t(r.below(1u << 31)) << 33 ^ uint64_t(r.below(1u << 31)) << 11 ^ r.below(1u << 31); }
};
AiMemory memoryOf(Dice& d, H& h, int subjects, int topics, int events) {
    AiMemory m;
    m.config = {uint32_t(d.odd(1, 40)), uint32_t(d.odd(1, 40)), uint16_t(d(0, 3) ? d.odd(1, 200) : 0)};
    uint64_t now = 0, id = 0;
    for (int i = 0; i < events; ++i) {
        now += uint64_t(d(0, 9));
        AiEpisode e;
        id += uint64_t(d(1, 4));
        e.id = d.chance(40) ? 0 : id;
        e.subject = uint64_t(d(0, subjects));
        e.source = uint64_t(d(0, 3));
        e.learnedAt = d.chance(40) ? now + 1 : now;
        e.occurredAt = now - std::min<uint64_t>(now, uint64_t(d(0, 5)));
        e.topic = uint32_t(d.odd(1, topics));
        e.importance = uint16_t(d.odd(0, 1000));
        e.confidence = uint16_t(d.odd(1, 1000));
        e.origin = AiEpisodeOrigin(d(0, 20) ? d(0, 2) : 3);
        const uint64_t revision = d.chance(40) ? 77 : m.revision;
        h.a(timed("remember", [&] { return rememberAiEpisode(m, revision, e, now); }));
        h.a(m);
    }
    return m;
}
AiPersonality personOf(Dice& d) {
    AiPersonality p;
    for (auto& t : p.traits) t = uint16_t(d(0, 1000));
    p.recoveryPerTick = uint16_t(d(0, 60));
    if (d.wrong && d.chance(d.wrong)) p.traits[2] = 1001;
    return p;
}
void memory(int c) {
    Dice d{Random(c, 1), c % 3 ? 0 : 60};
    H h;
    AiMemory m = memoryOf(d, h, 4, 5, c % 5 ? 60 : 200);
    h.a(validAiMemory(m));
    for (int i = 0; i < 12; ++i) {
        const uint64_t now = m.lastTick + uint64_t(d(-1, 60)), subject = uint64_t(d(0, 4));
        const uint32_t topic = uint32_t(d(0, 5));
        const size_t top = size_t(d(0, 9) ? d(1, 64) : 65 * d(0, 1));
        h.a(timed("recall", [&] { return recallAiEpisodes(m, now, subject, topic, top); }));
        std::vector<AiResponseTopic> topics;
        for (int t = 1; t <= 5; ++t) if (d(0, 2)) topics.push_back({uint32_t(t), uint32_t(d.chance(30) ? 1 : 20 - t * (t % 2 ? 1 : 3))});
        const uint32_t unknown = uint32_t(d(0, 20) ? d(1, 2000) : 0);
        const bool reports = d(0, 1);
        h.a(timed("expect", [&] { return estimateAiResponses(m, subject, topics, now, unknown, reports); }));
        for (const auto& e : m.episodes) h.all(aiMemoryConfidence(e, m.config, now), aiMemoryRetention(e, m.config, now), validAiEpisode(e));
    }
    if (!m.episodes.empty()) { auto x = m; x.episodes.back().id = 1; h.a(validAiMemory(x)); x = m; x.lastTick = 0; h.a(validAiMemory(x)); x = m; x.config.capacity = 1; h.a(validAiMemory(x)); x = m; x.revision = 0; h.a(validAiMemory(x)); }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void character(int c) {
    Dice d{Random(c, 2), c % 3 ? 0 : 200};
    H h;
    AiMemory m = memoryOf(d, h, 3, 4, 40);
    AiPersonality p = personOf(d);
    uint64_t now = 0, id = 0;
    for (int i = 0; i < 40; ++i) {
        now += uint64_t(d(-1, 12)) & 15;
        AiAffectEvent e;
        e.id = d.chance(30) ? id : ++id;
        for (auto& v : e.impulse) v = int16_t(d.odd(-1000, 1000));
        e.confidence = uint16_t(d.odd(1, 1000));
        const uint64_t revision = d.chance(30) ? 5 : p.revision;
        h.a(timed("feel", [&] { return applyAiAffect(p, revision, e, now); }));
        h.all(p, validAiPersonality(p), aiAffectAt(p, now + uint64_t(d(0, 40))), aiAffectAt(p, now - 1));
        std::vector<AiMotivationGoal> goals;
        for (int g = 1, many = c % 7 ? d(0, 8) : d(60, 130); g <= many; ++g) {
            AiMotivationGoal x;
            x.id = uint32_t(d.wrong && d.chance(d.wrong * 4) ? 1 : g * 2);
            x.baseUtility = d(0, 900) ? d(-900, 900) : 1000001;
            for (auto& v : x.traitWeights) v = int16_t(d(-1000, 1000));
            for (auto& v : x.affectWeights) v = int16_t(d(-1000, 1000));
            x.memorySubject = uint64_t(d(0, 3));
            x.memoryTopic = uint32_t(d(0, 4));
            x.memoryWeight = int16_t(x.memoryTopic ? d(-1000, 1000) : d.chance(500));
            x.eligible = d(0, 4);
            goals.push_back(x);
        }
        const AiMemory* with = d(0, 2) ? &m : nullptr;
        const uint64_t at = std::max(now, m.lastTick) + uint64_t(d(0, 9)) - uint64_t(d.chance(30));
        const size_t work = size_t(d(0, 20) ? 65536 : d(0, 400));
        h.a(timed(goals.size() > 20 ? "motive large" : "motive", [&] { return chooseAiMotivation(p, with, goals, at, work); }));
        AiStrategyGenes genes;
        for (auto& v : genes) v = int16_t(d.odd(-1000, 1000));
        std::vector<AiEvolutionGoalMapping> map;
        for (size_t g = 0; g < goals.size(); ++g) if (d(0, 1)) map.push_back({goals[g].id + uint32_t(d.chance(200)), uint8_t(d(0, 300) ? d(0, 7) : 8), int16_t(d(-1000, 1000))});
        h.a(timed("sway", [&] { return applyAiEvolutionGenes(genes, goals, map); }));
        // Dialogues.
        AiDialogueContext x{uint64_t(d.odd(1, 9) & 255), 1, uint64_t(d(1, 3)), d.word() | d.word(), d.word() | d.word(), uint16_t(d(0, 1000)), uint16_t(d(0, 1000)), uint16_t(d(0, 1000))};
        std::vector<AiDialogueOption> lines;
        for (int g = 1, many = d(0, 9); g <= many; ++g) {
            AiDialogueOption o;
            o.choice = uint64_t(d.chance(300) ? 1 : g * 3);
            o.requiredTopics = d(0, 1) ? 0 : 1ull << d(0, 63);
            o.disclosedTopics = d(0, 1) ? 0 : 1ull << d(0, 63);
            o.memoryTopic = uint32_t(d(0, 4));
            o.minimumTrust = uint16_t(d(0, 500));
            o.minimumConfidence = uint16_t(o.memoryTopic ? d(0, 300) : d.chance(300));
            o.priority = d(0, 900) ? d(-500, 500) : -1000001;
            o.trustWeight = int16_t(d(-1000, 1000));
            o.affinityWeight = int16_t(d(-1000, 1000));
            o.fearWeight = int16_t(d(-1000, 1000));
            o.memoryWeight = int16_t(o.memoryTopic ? d(-1000, 1000) : 0);
            for (auto& v : o.traitWeights) v = int16_t(d(-1000, 1000));
            for (auto& v : o.affectWeights) v = int16_t(d(-1000, 1000));
            o.eligible = d(0, 6);
            o.allowReportedMemory = d(0, 1);
            lines.push_back(o);
        }
        const AiPersonality* who = d(0, 3) ? &p : nullptr;
        const uint32_t budget = uint32_t(d(0, 12) ? 100000 : d(0, 200));
        h.a(timed("dialogue", [&] { return chooseAiDialogue(x, who, with, lines, at, budget); }));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void groups(int c) {
    Dice d{Random(c, 3), c % 3 ? 0 : 400};
    H h;
    AiGroupPlan plan;
    uint64_t now = 0;
    for (int i = 0; i < 20; ++i) {
        std::vector<AiGroupMember> members;
        std::vector<AiGroupRole> roles;
        const int many = d(0, 9) ? d(1, 9) : d(0, 33), jobs = std::min(d(0, 6), d(0, 19) ? many : 17);
        for (int k = 0; k < many; ++k) {
            AiGroupMember m;
            m.id = uint64_t(k) * 5 + uint64_t(d(0, 4)) + (d.wrong && d.chance(300) ? 0 : 1);
            if (k % 7 == 6) m.id |= 1ull << 63;
            else if (k > 6) m.id |= 1ull << 63;
            m.leadership = int16_t(d.odd(-1000, 1000));
            m.leaderEligible = d(0, 3);
            for (int r = 0; r < jobs && r < 16; ++r) m.eligibleRoles |= uint32_t(d(0, 9) < 6) << r;
            if (d.chance(400)) m.eligibleRoles |= 1u << 20;
            for (int r = 0; r < 16; ++r) m.suitability[size_t(r)] = int16_t(d(-9, 9) * 100);
            members.push_back(m);
        }
        for (int r = 0; r < jobs; ++r) roles.push_back({uint64_t(r * 2 + (d.chance(200) ? 0 : 1)), int16_t(d.odd(-3, 3))});
        const auto old = d(0, 1) && many ? std::optional<uint64_t>(members[size_t(d(0, many - 1))].id) : std::nullopt;
        const uint16_t margin = uint16_t(d(0, 300) ? d(0, 1200) : 2001);
        const uint32_t budget = uint32_t(d(0, 9) ? 65536 : d(0, 60));
        const auto got = timed(many > 9 ? "team large" : "team", [&] { return proposeAiGroup(members, roles, old, margin, budget); });
        h.a(got);
        now += uint64_t(d(0, 9));
        const uint64_t revision = plan.revision + uint64_t(d.chance(20)), goal = uint64_t(d(0, 20)), ttl = d.chance(20) ? ~0ull : uint64_t(d(0, 30));
        if (d(0, 3)) h.a(timed("publish", [&] { return publishAiGroup(plan, revision, goal, now - uint64_t(d.chance(9)), ttl, got); }));
        else h.a(clearAiGroup(plan, revision, now));
        h.all(plan, validAiGroupPlan(plan), currentAiGroup(plan, now + 5), currentAiGroup(plan, now + 25));
        auto x = plan;
        if (d(0, 1)) x.active = !x.active;
        else if (x.assignments.size() > 1) x.assignments[1].member = x.assignments[0].member;
        h.a(validAiGroupPlan(x));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void difficulty(int c) {
    Dice d{Random(c, 4), c % 3 ? 0 : 60};
    H h;
    AiDirectorConfig k;
    if (c % 2) { k.minimum = d.odd(0, 400); k.maximum = d.odd(600, 1000); k.target = d.odd(0, 1000); k.deadband = d.odd(0, 200); k.slew = d.odd(1, 200); k.restAt = d.odd(500, 1000); k.challengeAt = d.odd(0, 499); k.interval = uint32_t(d.odd(1, 20)); k.cooldown = uint32_t(d.odd(1, 90)); }
    h.a(validDirectorConfig(k));
    AiDirectorState s, s2;
    DifficultyPolicy p;
    p.mode = DifficultyMode(c % 10);
    if (d(0, 2)) { p.ease = d.odd(0, 500); p.harden = d.odd(0, 500); p.step = d.odd(1, 300); p.minGames = d.odd(1, 40); p.powerShare = d.odd(0, 1000); const int a = d(0, 40), b = d(0, 30); p.weights = {100 - a - b, a, b - b / 2, b / 2 - b / 4, b / 4}; }
    h.a(validDifficultyPolicy(p));
    uint32_t tick = 0;
    for (int i = 0; i < 60; ++i) {
        tick += uint32_t(d(0, 14));
        const AiDirectorSample x{d.odd(0, 1000), d.odd(0, 1000)};
        h.all(timed("director", [&] { return stepAiDirector(k, s, x, tick); }), s, validDirectorState(s));
        DifficultyObservation o;
        o.levelPercent = d.odd(0, 300); o.powerPercent = d.odd(0, 300); o.ratingGap = d(-1500, 1500); o.performance = d.odd(0, 1000); o.pressure = d.odd(0, 1000);
        o.games = d(0, 60); o.wins = d(0, o.games) + d.chance(100); o.failures = d(0, 13); o.excluded = d.chance(20); o.ranked = d.chance(20);
        const int loss = d.odd(0, 1000);
        h.all(timed("difficulty", [&] { return adviseDifficulty(p, s2, o, loss, tick); }), s2);
        DifficultyPower w;
        for (auto& m : w.metrics) m = {d.odd(0, 5000), d.odd(1, 3000)};
        h.a(difficultyPowerPercent(w));
    }
    s.issuedCue = !s.issuedCue; h.a(validDirectorState(s)); s = {}; s.lastTick = 1; h.a(validDirectorState(s));
    sum = (sum ^ h.v) * 1099511628211ull;
}
AiFeatures situation(Dice& d) { AiFeatures f; for (auto& v : f) v = d.wrong && d.chance(300) ? 1001 : d(-3, 3) * 333 + d(-1, 1); return f; }
void learning(int c) {
    Dice d{Random(c, 5), c % 3 ? 0 : 60};
    H h;
    AiFrozenPolicy p;
    for (int i = 1, n = d(1, c % 4 ? 6 : 32); i <= n; ++i) { AiLearnedAction a; a.id = uint32_t(i * 2 - d.chance(200) * 2); for (auto& w : a.weights) w = d(0, 2) ? d(-1000, 1000) * (c % 5 ? 1 : 1000) : 0; p.actions.push_back(a); }
    if (d.chance(20)) p.version = 2;
    h.a(validFrozenPolicy(p));
    std::vector<AiTrainingSample> rows;
    AiTrainingCapture cap;
    cap.capacity = uint32_t(d.odd(1, 60));
    for (auto& a : p.actions) cap.labels.push_back(a.id);
    uint64_t id = 0;
    for (int i = 0, n = c % 6 ? 40 : 300; i < n; ++i) {
        AiTrainingSample s;
        id += uint64_t(d(1, 3));
        s.id = d.chance(30) ? id - uint64_t(d(0, 3)) : id;
        s.features = situation(d);
        s.demonstrated = p.actions[size_t(d(0, int(p.actions.size()) - 1))].id;
        if (d.wrong && d.chance(900)) s.demonstrated = 999;
        h.all(timed("example", [&] { return recordAiSample(cap, s); }), cap.samples.size());
        if (d(0, 9) == 0 && !cap.samples.empty()) h.a(recordAiSample(cap, cap.samples[size_t(d(0, int(cap.samples.size()) - 1))]));
        s.id = id * 7919 % 100003;
        rows.push_back(s);
        const int no = d(0, 9);
        h.a(timed("policy", [&] { return chooseLearnedAction(p, s.features, [&](uint32_t a) { return int(a / 2 % 7) != no; }); }));
    }
    h.a(validAiCapture(cap));
    const uint32_t epochs = uint32_t(d.odd(1, 5));
    const int rate = d.odd(1, 100);
    h.a(timed(c % 6 ? "imitate" : "imitate large", [&] { return trainAiImitation(p, rows, epochs, rate); }));
    AiOnlineLearning s;
    s.config = {uint16_t(d.odd(1, 20)), uint16_t(d.odd(1, 1000)), uint16_t(d(0, 1000)), uint32_t(d.odd(3, 40))};
    if (c % 5 == 0) s.config.capacity = 128;
    uint32_t tick = 0;
    uint64_t receipt = 0;
    for (int i = 0; i < (c % 5 ? 100 : 400); ++i) {
        tick += uint32_t(d(0, 6));
        const auto f = situation(d);
        const int no = d(0, 9);
        const auto a = timed("online choice", [&] { return chooseOnlineLearnedAction(p, s, f, [&](uint32_t x) { return int(x / 2 % 7) != no; }); });
        h.a(a);
        const uint64_t revision = s.revision + uint64_t(d.chance(40));
        h.a(timed("begin trial", [&] { return beginAiLearningTrial(s, revision, d.chance(40) ? receipt : receipt + 1, tick, a.value_or(uint32_t(d(0, 3))), f); }));
        receipt = s.lastReceipt;
        h.a(aiLearningContext(f));
        tick += uint32_t(d(0, 12));
        const int reward = d.odd(-1000, 1000);
        if (d(0, 5)) h.a(timed("finish trial", [&] { return finishAiLearningTrial(s, s.revision, receipt, tick, reward); }));
        else h.a(expireAiLearningTrial(s, s.revision, tick + uint32_t(d(0, 30))));
        h.a(s);
        if (i % 20 == 0) { h.a(validAiOnlineLearning(s)); auto x = s; if (x.values.size() > 1) { if (d(0, 1)) std::swap(x.values[0], x.values[1]); else x.values[0].rewardMilli = -1001; } h.a(validAiOnlineLearning(x)); }
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void strategies(int c) {
    Dice d{Random(c, 6), c % 3 ? 0 : 60};
    H h;
    AiEvolutionState s;
    const int many = d(2, c % 4 ? 8 : 32);
    s.config.eliteCount = uint16_t(d.odd(1, std::max(1, many / 3)));
    s.config.parentCount = uint16_t(d.odd(many / 2 + 1, many));
    s.config.mutationPermille = uint16_t(d.odd(0, 1000));
    s.config.mutationAmplitude = uint16_t(d.odd(0, 1000));
    s.config.trialsPerGenome = uint32_t(d(1, 3));
    s.config.seed = d.word();
    for (int i = 0; i < many; ++i) { AiStrategyGenome g; g.id = uint32_t(i + 1); for (auto& v : g.genes) v = int16_t(d(-1000, 1000)); s.population.push_back(g); }
    h.a(validAiEvolution(s));
    uint32_t now = 0;
    uint64_t receipt = 0;
    for (int i = 0; i < 400; ++i) {
        now += uint32_t(d(0, 2));
        AiEvolutionFitness f{++receipt, s.generation + uint32_t(d.chance(60)), uint32_t(i % many + 1 + 40 * d.chance(60)), int16_t(d.odd(-1000, 1000))};
        const uint64_t revision = s.revision + uint64_t(d.chance(60));
        h.a(timed("fitness", [&] { return recordAiEvolutionFitness(s, revision, f, now); }));
        const bool ready = aiEvolutionReady(s);
        h.a(ready);
        const uint32_t budget = d.chance(30) ? 4095 : 4096;
        if (ready) h.a(timed("generation", [&] { return advanceAiEvolution(s, s.revision, now, budget); }));
        if (i % 10 == 0 || ready) h.a(s);
    }
    auto x = s; x.population[0].samples = 9; h.a(validAiEvolution(x)); x = s; x.hasPrevious = !x.hasPrevious; h.a(validAiEvolution(x));
    sum = (sum ^ h.v) * 1099511628211ull;
}
AiCulture cultureOf(Dice& d, int many) {
    AiCulture c;
    c.config = {uint16_t(d.odd(0, 1000)), uint16_t(d.odd(0, 1000)), uint16_t(d.odd(0, 1000)), uint16_t(d.odd(500, 1000)), uint16_t(d.odd(0, 499))};
    for (int i = 1; i <= many; ++i) { AiCulturalNorm n{uint32_t(i * 2), uint16_t(d(0, 1000)), false}; n.adopted = n.strength >= c.config.adoptAt || (n.strength > c.config.retireAt && d(0, 1)); if (d.wrong && d.chance(200)) n.adopted = !n.adopted; c.norms.push_back(n); }
    return c;
}
void customs(int c) {
    Dice d{Random(c, 7), c % 3 ? 0 : 60};
    H h;
    const int many = c % 5 ? d(1, 8) : 64;
    AiCulture a = cultureOf(d, many), b = cultureOf(d, many);
    AiCulturalLearner l;
    h.all(validAiCulture(a), validAiCulture(b), validAiCultureConfig(a.config));
    uint32_t now = 0;
    uint64_t receipt = 0;
    for (int i = 0; i < 60; ++i) {
        now += uint32_t(d(0, 3));
        std::vector<AiCultureOutcome> list;
        const uint64_t start = receipt;
        for (int k = d(0, 5); k > 0; --k) list.push_back({receipt += uint64_t(d(0, 30) != 0), uint32_t(d(1, many) * 2 + d.chance(100)), int16_t(d.odd(-1000, 1000)), uint16_t(d.odd(1, 1000))});
        AiCulture& to = i % 2 ? a : b;
        if (!list.empty() && start < to.lastReceipt) for (auto& o : list) o.receipt += to.lastReceipt - start;
        const uint64_t revision = to.revision + uint64_t(d.chance(30));
        h.a(timed("customs", [&] { return applyAiCultureOutcomes(to, revision, list, now); }));
        std::vector<uint32_t> some;
        for (int k = 1; k <= many; ++k) if (d(0, 2)) some.push_back(uint32_t(k * 2 + d.chance(400)));
        const uint16_t trust = uint16_t(d.odd(1, 1000));
        h.a(timed("exchange", [&] { return exchangeAiCulture(to, to.revision, i % 2 ? b : a, to.lastReceipt + 1, some, trust, now); }));
        h.a(exchangeAiCulture(to, to.revision, to, to.lastReceipt + 1, some, trust, now));
        if (d.chance(5)) h.a(advanceAiCultureGeneration(to, to.revision, to.lastReceipt + uint64_t(d(0, 3) != 0), now));
        const uint32_t generation = uint32_t(d(0, 5) ? i / 9 + 1 : d(0, 3));
        h.a(timed("teach", [&] { return teachAiCulture(l, l.revision, to, l.lastReceipt + 1, generation, some, now); }));
        h.all(a, b, l, validAiCulturalLearner(l), validAiCulture(a), aiCulturalUtility(l, uint32_t(d(1, many) * 2), int16_t(d.odd(-1000, 1000))));
    }
    for (auto& n : a.norms) { updateAiCultureNorm(n, a.config, 700, 300); h.all(n, validAiCulturalNorm(n, a.config)); }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void offices(int c) {
    Dice d{Random(c, 8), c % 3 ? 0 : 300};
    H h;
    AiOrganization o;
    const int many = c % 5 ? d(1, 9) : d(30, 65);
    for (int i = 0; i < many; ++i) {
        AiOffice x;
        x.id = uint32_t(i * 3 + 1);
        if (i) { const auto& up = o.offices[size_t(d(0, i - 1))]; x.parent = up.id; x.permissions = up.permissions & (d.word() | d.word()); if (d.chance(400)) x.permissions = ~0ull; }
        else x.permissions = d.word() | d.word();
        x.delegable = x.permissions & d.word();
        if (d(0, 5)) { x.filled = true; x.occupant = uint64_t(d.chance(300) ? 5 : 100 + i); }
        o.offices.push_back(x);
    }
    h.a(timed("valid offices", [&] { return validAiOrganization(o); }));
    uint64_t now = 0;
    for (int i = 0; i < 80; ++i) {
        now += uint64_t(d(0, 4));
        const uint32_t id = uint32_t(d(0, many - 1) * 3 + 1 + d.chance(90));
        const auto* office = findAiOffice(o, id);
        const uint64_t revision = o.revision + uint64_t(d.chance(50));
        if (d.chance(9)) { const auto who = d(0, 4) ? std::optional<uint64_t>(uint64_t(100 + d(0, many + 5))) : std::nullopt; h.a(timed("appoint", [&] { return appointAiOffice(o, revision, id, who, now); })); }
        else if (office && office->parent && d(0, 4)) {
            const auto* up = findAiOffice(o, office->parent);
            const uint64_t what = up ? up->delegable & ~office->permissions & d.word() : 1;
            const uint64_t ttl = uint64_t(d(0, 60));
            h.a(timed("lend", [&] { return delegateAiOffice(o, revision, office->parent, id, what, now, ttl); }));
        } else if (!o.delegations.empty()) { const auto l = o.delegations[size_t(d(0, int(o.delegations.size()) - 1))]; h.a(revokeAiOfficeDelegation(o, revision, l.from, l.to + uint32_t(d.chance(9)), now)); }
        h.all(o, timed("rights", [&] { return aiOfficeAuthority(o, id, now + 10); }), aiOfficeAuthority(o, id, now - 1));
        std::vector<AiOfficeCandidate> could;
        for (int k = 0, n = d(0, 9); k < n; ++k) could.push_back({uint64_t(98 + k * 3 - (d.chance(300) ? 3 : 0)), int16_t(d.odd(-1000, 1000)), d(0, 5) != 0});
        const uint16_t margin = uint16_t(d.odd(0, 900));
        const uint32_t budget = uint32_t(d(0, 9) ? 131072 : d(0, 500));
        h.a(timed("candidate", [&] { return proposeAiOffice(o, id, could, margin, budget); }));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void rumours(int c) {
    Dice d{Random(c, 9), c % 3 ? 0 : 200};
    H h;
    AiIntelState s;
    s.config = {uint16_t(d.odd(1, c % 4 ? 12 : 64)), uint16_t(d.odd(0, 100)), uint16_t(d.odd(1, 1000)), uint32_t(d.odd(1, 40))};
    uint32_t now = 0;
    uint64_t receipt = 0;
    for (int i = 0; i < 200; ++i) {
        now += uint32_t(d(0, 5));
        AiIntelEvidence e;
        e.receipt = ++receipt;
        e.claim = uint64_t(d.odd(1, 5) & 255);
        e.root = uint64_t(d(1, c % 4 ? 12 : 40));
        e.source = uint64_t(d(0, 60) ? 3 : 0);
        e.receivedTick = now;
        e.observedTick = now - std::min(now, uint32_t(d(0, 1) ? 0 : d(0, 30)));
        for (const auto& old : s.evidence) if (old.claim == e.claim && old.root == e.root && d(0, 3)) e.observedTick = old.observedTick;
        e.confidence = uint16_t(d.odd(1, 1000));
        e.credibility = uint16_t(d.odd(0, 1000));
        e.topic = uint8_t(d(0, 90) ? e.claim * 9 % 64 : 5);
        e.polarity = AiIntelPolarity(e.root % 3 == 0);
        const uint64_t revision = s.revision + uint64_t(d.chance(60));
        h.all(timed("rumour", [&] { return recordAiIntel(s, revision, e, now); }), s);
        const uint64_t claim = uint64_t(d(0, 5));
        const uint32_t at = now + uint32_t(d(0, 60));
        const uint64_t allowed = d.word() | d.word() | d.word();
        h.a(timed("belief", [&] { return assessAiIntel(s, claim, uint8_t(claim * 9 % 64), allowed, at, uint16_t(d.wrong ? 500 : 600)); }));
        if (!s.evidence.empty()) h.all(aiIntelWeight(s.evidence[0], s.config, at), validAiIntelEvidence(s.evidence[0]), validAiIntel(s));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void stories(int c) {
    Dice d{Random(c, 10), c % 3 ? 0 : 500};
    H h;
    AiMemory m = memoryOf(d, h, 3, 4, 30);
    AiStoryHistory s;
    std::vector<AiStoryRule> rules;
    for (int i = 1, n = d(0, c % 6 ? 5 : 64); i <= n; ++i) {
        AiStoryRule r;
        r.id = uint32_t(i * 2 - d.chance(300) * 2);
        r.triggerKind = uint32_t(d.odd(1, 5));
        r.precedingKind = uint32_t(d(0, 1) ? 0 : d(1, 5));
        r.windowTicks = uint32_t(d.odd(1, 90));
        r.cooldownTicks = uint32_t(d(0, 60));
        r.minimumCount = uint16_t(d(1, 4));
        r.minimumIntensity = uint16_t(d(0, 500));
        r.target = AiStoryTarget(d(0, 1));
        r.targetId = uint64_t(d(0, 300) ? i : 0);
        r.priority = d(-300, 300);
        r.memoryTopic = uint32_t(d(0, 4));
        r.memoryWeight = int16_t(r.memoryTopic ? d(-1000, 1000) : 0);
        r.relationshipWeight = int16_t(d.odd(-1000, 1000));
        rules.push_back(r);
        h.a(validAiStoryRule(r));
    }
    uint32_t now = uint32_t(m.lastTick);
    uint64_t id = 0;
    for (int i = 0; i < 40; ++i) {
        now += uint32_t(d(0, 9));
        std::vector<AiStoryEvent> batch;
        for (int k = d(0, c % 6 ? 3 : 12); k > 0; --k) batch.push_back({id += uint64_t(d(0, 90) != 0), uint64_t(d(1, 3)), uint64_t(d(0, 3)), now, uint32_t(d.odd(1, 5)), uint16_t(d.odd(0, 1000))});
        const uint64_t revision = s.revision + uint64_t(d.chance(40));
        h.a(timed("events", [&] { return appendAiStoryEvents(s, revision, batch, now); }));
        const uint32_t at = now + uint32_t(d(0, 20)), budget = uint32_t(d(0, 9) ? 131072 : d(0, 3000));
        const AiMemory* with = d(0, 2) ? &m : nullptr;
        const int salt = d(0, 99), strange = d.wrong && d.chance(20) ? 4000 : 0;
        const auto best = timed(c % 6 ? "story" : "story large", [&] { return chooseAiStory(s, rules, with, at, budget, [&](const AiStoryRule& r, const AiStoryEvent& e) {
            const int v = int((r.id * 31 + e.id * 17 + uint64_t(salt)) % 41);
            return v == 7 ? std::optional<int>() : std::optional<int>((v - 20) * 50 + (v == 9 ? strange : 0));
        }); });
        h.a(best);
        if (d(0, 1)) h.a(timed("tried", [&] { return noteAiStoryAttempt(s, s.revision, best, now); }));
        h.all(s, validAiStoryHistory(s));
    }
    if (s.events.size() > 1) { std::swap(s.events[0], s.events[1]); h.a(validAiStoryHistory(s)); }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void forecasts(int c) {
    Dice d{Random(c, 11), c % 3 ? 0 : 900};
    H h;
    AiReflectionState s;
    s.config = {uint16_t(d(1, 16)), uint32_t(d(5, 60))};
    uint32_t tick = 0;
    uint64_t receipt = 0;
    for (int i = 0; i < 40; ++i) {
        const AiFacts facts = d.word() & 0xff;
        std::vector<AiForecastCandidate> list;
        for (int k = 1, n = d(0, c % 5 ? 4 : 32); k <= n; ++k) {
            AiForecastCandidate x;
            x.action.id = uint32_t(k * 2 - d.chance(800) * 2);
            x.action.cost = uint32_t(d.odd(1, 90));
            x.action.requiresFacts = {d.word() & facts & 0x11, d.word() & ~facts & 0x22};
            x.action.set = 1ull << d(0, 7);
            x.action.clear = d(0, 1) ? 0 : (1ull << d(0, 7)) & ~x.action.set;
            x.eligible = d(0, 6);
            int left = 1000;
            for (int w = 1, ways = d(1, 4); w <= ways; ++w) {
                AiForecastScenario q;
                q.id = uint32_t(w);
                q.permille = uint32_t(w == ways ? left : d(1, left / 2));
                left -= int(q.permille);
                q.terminalAdjustment = d(-500, 500);
                for (int t = d(0, 3); t > 0; --t) { AiForecastStep y; if (d.chance(60)) y.requiresFacts.yes = 1ull << d(0, 7); y.set = 1ull << d(0, 9); y.clear = d.chance(3) ? (1ull << d(0, 9)) & ~y.set : 0; y.utilityDelta = d(-200, 200); q.steps.push_back(y); }
                x.scenarios.push_back(q);
            }
            list.push_back(x);
        }
        std::vector<AiForecastUtility> wishes;
        for (int k = d(0, 5); k > 0; --k) wishes.push_back({{1ull << d(0, 9), d(0, 1) ? 0 : 1ull << 10}, d(-300, 300)});
        const uint16_t caution = uint16_t(d(0, 90) ? d(0, 1000) : 1001);
        const int limit = d(-300, 300);
        const uint32_t budget = uint32_t(d(0, 19) ? 131072 : d(0, 90));
        const auto got = timed(c % 5 ? "forecast" : "forecast large", [&] { return forecastAiActions(facts, list, wishes, caution, limit, budget); });
        h.a(got);
        tick += uint32_t(d(0, 9));
        const uint32_t action = got.ranked.empty() ? 1 : got.ranked[size_t(d(0, int(got.ranked.size()) - 1))].action + uint32_t(d.chance(40));
        const uint64_t revision = s.revision + uint64_t(d.chance(40)), context = uint64_t(d(1, 2)), model = uint64_t(d(0, 40) != 0);
        h.a(timed("reflect", [&] { return beginAiReflection(s, revision, receipt + 1, context, model, tick, action, got.ranked); }));
        receipt = s.lastReceipt;
        h.all(s, validAiReflection(s));
        tick += uint32_t(d(0, 20));
        if (d(0, 5)) h.a(timed("outcome", [&] { return finishAiReflection(s, s.revision, receipt, tick, int64_t(d(-900, 900)) * 1000); }));
        else h.a(expireAiReflection(s, s.revision, tick + uint32_t(d(0, 40))));
        tick = std::max(tick, s.lastTick);
        h.a(s);
        const auto told = timed("summary", [&] { return summarizeAiReflection(s, context, 1, 512); });
        h.a(told);
        if (told) for (auto& x : *told) h.a(aiReflectionUtilityPenalty(x, 300, 700, 1));
        auto x = s;
        if (!x.history.empty()) { x.history.back().decision.chosen.worstUtility += 100000; h.a(validAiReflection(x)); }
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void places(int c) {
    Dice d{Random(c, 12), c % 3 ? 0 : 3000};
    H h;
    AiBlackboard b;
    AiSharedBudgetConfig budget;
    for (auto& v : budget.caps) v = uint32_t(d(0, 300) ? d(0, 3000) : 200000);
    h.a(aiVisitCredits(budget));
    for (int i = 0; i < 30; ++i) {
        const uint64_t now = uint64_t(i) * 3;
        for (int k = 0; k < 8; ++k) {
            const uint32_t key = uint32_t(d(0, c % 4 ? 20 : 200));
            const uint64_t revision = b.revision + uint64_t(d.chance(40));
            if (d(0, 5)) h.a(timed("board write", [&] { return writeBlackboard(b, revision, key, {d(-9, 9), d(0, 1) ? 0 : now + uint64_t(d(0, 50))}, now); }));
            else h.a(eraseBlackboard(b, revision, key));
            h.a(readBlackboard(b, uint32_t(d(0, 20)), now + 5));
        }
        if (d.chance(3)) h.a(expireBlackboard(b, now));
        h.a(b);
        std::vector<AiQueryCandidate> list;
        const int many = c % 6 ? d(0, 20) : d(300, 2000);
        const bool shuffled = d(0, 1);
        for (int k = 1; k <= many; ++k) list.push_back({uint64_t(shuffled ? k * 7919 % 10007 : k * 3) | (k % 9 == 8 && shuffled ? 1ull << 63 : 0), d.word() & 15, d.odd(0, 900), d.odd(0, 900), d.odd(-900, 900), d(0, 7) != 0});
        AiQueryConfig q;
        q.requiredTags = d.word() & 1;
        q.excludedTags = d.word() & 2;
        q.maxPathCost = d.odd(300, 1000000);
        q.pathWeight = d(0, 5); q.exposureWeight = d(0, 5); q.utilityWeight = d(0, 9);
        const size_t most = size_t(d(0, 40) ? d(1, 24) : 1025), work = size_t(d(0, 20) ? 65536 : d(0, 20));
        h.a(timed(c % 6 ? "places" : "places large", [&] { return rankEnvironment(list, q, work, most); }));
        std::vector<AiInfluenceSource> from;
        std::vector<AiInfluenceLink> links;
        for (int k = 0, n = c % 6 ? d(0, 9) : 200; k < n; ++k) from.push_back({uint64_t(d.chance(900) ? 1 : k * 77 % 1009 + 1), d(-900, 900), uint32_t(d(0, 60))});
        for (auto& f : from) for (int k = 0; k < 9; ++k) if (d(0, 1)) links.push_back({f.id + uint64_t(d.chance(9000)), uint64_t(k * 13 % 50 + d(0, 3) * 100 + (d.chance(9000) ? 0 : 1)), uint32_t(d(0, 40))});
        std::vector<AiInfluenceLink> mixed;
        for (size_t k = 0; k < links.size(); ++k) mixed.push_back(links[k * 7919 % links.size() % links.size()]);
        if (links.size() % 7919 == 0 || d.chance(9)) mixed = links;
        h.a(timed(c % 6 ? "influence" : "influence large", [&] { return buildInfluence(from, mixed, work); }));
        AiChannelGrant g{1, uint32_t(d.word()) & aiAllChannels, 0};
        for (int k = 0; k < 25; ++k) { const auto channel = AiChannel(d(0, 19)); const uint32_t credits = uint32_t(d(0, 2000)); h.all(timed("grant", [&] { return consumeAiGrant(g, budget, channel, credits); }), g.used); }
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
struct Part { const char* name; void (*run)(int); int cases; uint64_t expected; };
const Part parts[] = {
    {"memory", memory, 60, 0x0ull}, {"character", character, 60, 0x0ull}, {"groups", groups, 100, 0x0ull}, {"difficulty", difficulty, 100, 0x0ull}, {"learning", learning, 60, 0x0ull},
    {"strategies", strategies, 40, 0x0ull}, {"customs", customs, 60, 0x0ull}, {"offices", offices, 60, 0x0ull}, {"rumours", rumours, 60, 0x0ull}, {"stories", stories, 60, 0x0ull},
    {"forecasts", forecasts, 60, 0x0ull}, {"places", places, 60, 0x0ull},
};
} // namespace

int main(int n, char** a) {
#ifndef OLD
    nemi_fdg_on_error([](void*, const char* t) { fprintf(stderr, "FLEDGE %s\n", t); }, nullptr);
#endif
    const int more = n > 1 ? atoi(a[1]) : 1;
    for (const Part& part : parts) {
        for (int i = 0; i < part.cases * more; ++i) { sum = 14695981039346656037ull; part.run(i); printf("%s%d %llx\n", part.name, i, (unsigned long long)sum); }
    }
    for (auto& [k, t] : times) fprintf(stderr, "%s\t%ld\t%.1f\n", k.c_str(), t.n, t.ns / double(t.n));
}

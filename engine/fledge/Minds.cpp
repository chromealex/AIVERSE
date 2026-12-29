#include "Minds.h"
#include "Call.h"
#include <algorithm>
#include <limits>

namespace nemi::lib {
namespace {

using fledge::detail::Items;
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::value;

// Memory that Fledge reads and writes in place, as numbers of the size that a parameter has.
struct Raw {
    const void* data;
    size_t bytes;
    template <class Array> operator Array() const {
        using Item = std::remove_pointer_t<decltype(Array::ptr)>;
        return {static_cast<Item*>(const_cast<void*>(data)), int64_t(bytes / sizeof(Item))};
    }
};
template <class T> Raw raw(const T& object) { return {&object, sizeof(T)}; }
template <class T> Raw list(const std::vector<T>& from) { return {from.data(), from.size() * sizeof(T)}; }
template <class T, size_t N> Raw list(std::span<T, N> from) { return {from.data(), from.size() * sizeof(T)}; }
template <class T, size_t N> Raw list(const std::array<T, N>& from) { return {from.data(), sizeof(from)}; }
// The part of an object before its lists.
template <class T, class M> Raw head(const T& object, const M& member) {
    return {&object, size_t(reinterpret_cast<const char*>(&member) - reinterpret_cast<const char*>(&object))};
}
// A callback of the C code.
struct Call {
    fledge::Asked asked;
    template <class Fn> operator Fn() const {
        Fn out{};
        out.fn = asked.fn;
        out.ctx = asked.self;
        return out;
    }
};
int32_t count(size_t n) { return int32_t(std::min<size_t>(n, 1 << 30)); }

#define NEMI_MEMORY(m) head(m, (m).episodes), head(m, (m).episodes), list((m).episodes)
const AiMemory kNoMemory;

} // namespace

// ---- Memory ----

static_assert(sizeof(AiEpisode) == sizeof(MindEpisode) && offsetof(AiEpisode, topic) == offsetof(MindEpisode, topic) && offsetof(AiEpisode, origin) == offsetof(MindEpisode, origin));
static_assert(offsetof(AiMemory, episodes) == 40 && offsetof(AiMemory, revision) == 16);

bool validAiEpisode(const AiEpisode& e) { return nemi_fdg_memory_sound_one(value(e)); }
bool validAiMemory(const AiMemory& m) { return nemi_fdg_memory_sound(NEMI_MEMORY(m), count(m.episodes.size())); }
uint16_t aiMemoryConfidence(const AiEpisode& e, const AiMemoryConfig& c, uint64_t now) { return uint16_t(nemi_fdg_memory_confidence(value(e), c.decayInterval, c.decayPerInterval, now)); }
uint32_t aiMemoryRetention(const AiEpisode& e, const AiMemoryConfig& c, uint64_t now) { return uint32_t(nemi_fdg_memory_strength(value(e), c.decayInterval, c.decayPerInterval, now)); }
AiRememberResult rememberAiEpisode(AiMemory& m, uint64_t revision, AiEpisode e, uint64_t now) {
    const size_t many = m.episodes.size();
    if (many > aiEpisodeLimit) return AiRememberResult::Invalid;
    m.episodes.resize(many + 1);
    const int32_t told = nemi_fdg_memory_remember(NEMI_MEMORY(m), int32_t(many), revision, value(e), now);
    m.episodes.resize(told < 0 ? many : size_t(told % 128));
    return told < 0 ? AiRememberResult::Invalid : told >= 128 ? AiRememberResult::Forgotten : AiRememberResult::Retained;
}
std::optional<std::vector<AiMemoryRecall>> recallAiEpisodes(const AiMemory& m, uint64_t now, uint64_t subject, uint32_t topic, size_t top) {
    const SmallMemory memory;
    const auto told = nemi_fdg_memory_recall(NEMI_MEMORY(m), now, subject, topic, int64_t(std::min<size_t>(top, 1000)));
    if (told.len == 1) return {};
    std::vector<AiMemoryRecall> out;
    out.reserve(size_t(told.len / 2));
    for (int64_t i = 0; i < told.len; i += 2) out.push_back({m.episodes[size_t(told.ptr[i])], uint16_t(told.ptr[i + 1])});
    return out;
}

// ---- Character ----

static_assert(sizeof(AiPersonality) == 48 && offsetof(AiPersonality, revision) == 16 && offsetof(AiPersonality, affect) == 40);
static_assert(sizeof(AiMotivationGoal) == 48 && offsetof(AiMotivationGoal, memorySubject) == 32 && offsetof(AiMotivationGoal, memoryWeight) == 44 && offsetof(AiMotivationGoal, eligible) == 46);

bool validAiPersonality(const AiPersonality& p) { return nemi_fdg_temper_sound(raw(p), raw(p)); }
std::optional<std::array<uint16_t, aiAffectCount>> aiAffectAt(const AiPersonality& p, uint64_t now) {
    std::array<uint16_t, aiAffectCount> out;
    if (!nemi_fdg_temper_feelings(raw(p), raw(p), now, list(out))) return {};
    return out;
}
bool applyAiAffect(AiPersonality& p, uint64_t revision, const AiAffectEvent& event, uint64_t now) {
    return nemi_fdg_temper_feel(raw(p), raw(p), revision, event.id, list(event.impulse), event.confidence, now);
}
AiMotivationChoice chooseAiMotivation(const AiPersonality& p, const AiMemory* memory, std::span<const AiMotivationGoal> goals, uint64_t now, size_t workBudget) {
    const SmallMemory work;
    const AiMemory& m = memory ? *memory : kNoMemory;
    int64_t out[2];
    if (!nemi_fdg_temper_choose(raw(p), raw(p), memory != nullptr, NEMI_MEMORY(m), list(goals), list(goals), list(goals), list(goals), now, int64_t(std::min<size_t>(workBudget, 65537)), raw(out)))
        return {};
    return {true, uint32_t(out[0]), out[1]};
}

// ---- Groups ----

static_assert(sizeof(AiGroupMember) == 48 && offsetof(AiGroupMember, leadership) == 8 && offsetof(AiGroupMember, leaderEligible) == 10 && offsetof(AiGroupMember, eligibleRoles) == 12 &&
              offsetof(AiGroupMember, suitability) == 16);
static_assert(sizeof(AiGroupRole) == 16 && offsetof(AiGroupRole, priority) == 8 && sizeof(AiGroupAssignment) == sizeof(MindDuty) && offsetof(AiGroupPlan, assignments) == 40);

AiGroupProposal proposeAiGroup(std::span<const AiGroupMember> members, std::span<const AiGroupRole> roles, std::optional<uint64_t> incumbent, uint16_t leadershipMargin, uint32_t edgeBudget) {
    if (roles.size() > aiGroupRoleLimit) return {};
    const SmallMemory memory;
    int64_t told[2];
    AiGroupProposal out;
    out.assignments.resize(roles.size());
    out.status = AiGroupStatus(nemi_fdg_team_assign(list(members), list(members), list(members), list(roles), list(roles), incumbent.has_value(), incumbent.value_or(0), leadershipMargin, edgeBudget,
                                                    list(out.assignments), raw(told)));
    out.inspectedEdges = uint32_t(told[1]);
    if (out.status == AiGroupStatus::Complete) out.leader = members[size_t(told[0])].id;
    else out.assignments.clear();
    return out;
}
bool validAiGroupPlan(const AiGroupPlan& p) { return nemi_fdg_team_sound(head(p, p.assignments), list(p.assignments), p.active); }
bool publishAiGroup(AiGroupPlan& p, uint64_t revision, uint64_t goal, uint64_t now, uint64_t ttl, const AiGroupProposal& proposal) {
    if (!nemi_fdg_team_publish(head(p, p.assignments), list(p.assignments), p.active, revision, goal, now, ttl, proposal.status == AiGroupStatus::Complete, proposal.leader,
                               list(proposal.assignments)))
        return false;
    p.assignments = proposal.assignments;
    p.active = true;
    return true;
}
bool clearAiGroup(AiGroupPlan& p, uint64_t revision, uint64_t now) {
    if (!nemi_fdg_team_clear(head(p, p.assignments), list(p.assignments), p.active, revision, now)) return false;
    p.assignments.clear();
    p.active = false;
    return true;
}
bool currentAiGroup(const AiGroupPlan& p, uint64_t now) { return nemi_fdg_team_current(head(p, p.assignments), list(p.assignments), p.active, now); }

// ---- How hard the game is ----

static_assert(sizeof(AiDirectorConfig) == 36 && sizeof(AiDirectorState) == 16 && offsetof(AiDirectorState, initialized) == 12 && offsetof(AiDirectorState, issuedCue) == 13);
static_assert(sizeof(DifficultyPolicy) == 44 && offsetof(DifficultyPolicy, weights) == 24 && sizeof(DifficultyPower) == 40);
static_assert(sizeof(DifficultyObservation) == 36 && offsetof(DifficultyObservation, excluded) == 32);
static_assert(sizeof(DifficultyAdvice) == 16 && offsetof(DifficultyAdvice, cue) == 8 && offsetof(DifficultyAdvice, hint) == 9 && offsetof(DifficultyAdvice, calibrated) == 12);

bool validDirectorConfig(const AiDirectorConfig& c) { return nemi_fdg_tension_sound_settings(raw(c)); }
bool validDirectorState(const AiDirectorState& s) { return nemi_fdg_tension_sound(raw(s)); }
std::optional<AiDirectorDecision> stepAiDirector(const AiDirectorConfig& c, AiDirectorState& s, AiDirectorSample sample, uint32_t tick) {
    const int32_t cue = nemi_fdg_tension_step(raw(c), raw(s), sample.performance, sample.pressure, tick);
    if (cue < 0) return {};
    return AiDirectorDecision{s.difficulty, AiDirectorCue(cue)};
}
std::optional<int> difficultyPowerPercent(const DifficultyPower& build) {
    const SmallMemory memory;
    const int32_t percent = nemi_fdg_tension_power(raw(build));
    return percent < 0 ? std::optional<int>() : percent;
}
bool validDifficultyPolicy(const DifficultyPolicy& p) { return nemi_fdg_tension_sound_policy(raw(p)); }
std::optional<DifficultyAdvice> adviseDifficulty(const DifficultyPolicy& p, AiDirectorState& s, const DifficultyObservation& o, int baseLoss, uint32_t checkpoint) {
    const SmallMemory memory;
    DifficultyAdvice out;
    if (!nemi_fdg_tension_advise(raw(p), raw(s), raw(o), baseLoss, checkpoint, raw(out))) return {};
    return out;
}

// ---- Learning ----

static_assert(sizeof(AiLearnedAction) == 36 && sizeof(AiTrainingSample) == 48 && offsetof(AiTrainingSample, features) == 8 && offsetof(AiTrainingSample, demonstrated) == 40);
static_assert(offsetof(AiOnlineLearning, revision) == 16 && offsetof(AiOnlineLearning, pending) == 32 && offsetof(AiOnlineLearning, values) == 56 && offsetof(AiLearningTrial, active) == 20);
static_assert(sizeof(AiExperienceValue) == 24 && offsetof(AiExperienceValue, lastReceipt) == 16);

bool validFeatures(const AiFeatures& f) {
    for (int32_t v : f)
        if (v < -1000 || v > 1000) return false;
    return true;
}
bool validFrozenPolicy(const AiFrozenPolicy& p) { return nemi_fdg_habit_sound_policy(p.version, list(p.actions), list(p.actions)); }
int64_t learnedScore(const AiLearnedAction& a, const AiFeatures& f) { return nemi_fdg_habit_score(raw(a), 0, list(f), 0); }
std::optional<uint32_t> chooseLearnedAction(const AiFrozenPolicy& p, const AiFeatures& f, fledge::Asked eligible) {
    const SmallMemory memory;
    const int32_t best = nemi_fdg_habit_choose(p.version, list(p.actions), list(p.actions), list(f), Call{eligible});
    if (best < 0) return {};
    return p.actions[size_t(best)].id;
}
std::optional<AiFrozenPolicy> trainAiImitation(AiFrozenPolicy p, std::span<const AiTrainingSample> samples, uint32_t epochs, int32_t rate) {
    const fledge::detail::ThreadMemory memory;
    if (!nemi_fdg_habit_imitate(p.version, list(p.actions), list(p.actions), list(samples), list(samples), list(samples), epochs, rate)) return {};
    return p;
}
#define NEMI_LEARNING(s) head(s, (s).values), head(s, (s).values), head(s, (s).values), list((s).values)
uint32_t aiLearningContext(const AiFeatures& f) { return uint32_t(nemi_fdg_habit_context(list(f))); }
bool validAiOnlineLearning(const AiOnlineLearning& s) { return nemi_fdg_habit_sound(NEMI_LEARNING(s), list(s.values), count(s.values.size())); }
std::optional<uint32_t> chooseOnlineLearnedAction(const AiFrozenPolicy& seed, const AiOnlineLearning& s, const AiFeatures& f, fledge::Asked eligible) {
    const SmallMemory memory;
    const int64_t best = nemi_fdg_habit_decide(seed.version, list(seed.actions), list(seed.actions), NEMI_LEARNING(s), list(s.values), list(s.values), list(f), Call{eligible});
    return best ? std::optional<uint32_t>(uint32_t(best)) : std::nullopt;
}
bool beginAiLearningTrial(AiOnlineLearning& s, uint64_t revision, uint64_t receipt, uint32_t tick, uint32_t action, const AiFeatures& f) {
    return nemi_fdg_habit_begin(NEMI_LEARNING(s), list(s.values), revision, receipt, tick, action, list(f));
}
bool finishAiLearningTrial(AiOnlineLearning& s, uint64_t revision, uint64_t receipt, uint32_t tick, int32_t reward) {
    const size_t many = s.values.size();
    if (many > aiOnlineLearningLimit) return false;
    s.values.resize(many + 1);
    const int32_t told = nemi_fdg_habit_finish(NEMI_LEARNING(s), list(s.values), list(s.values), int32_t(many), revision, receipt, tick, reward);
    s.values.resize(told < 0 ? many : size_t(told));
    return told >= 0;
}
bool expireAiLearningTrial(AiOnlineLearning& s, uint64_t revision, uint32_t tick) { return nemi_fdg_habit_expire(NEMI_LEARNING(s), list(s.values), revision, tick); }

bool validAiCapture(const AiTrainingCapture& c) { return nemi_fdg_habit_sound_examples(c.capacity, list(c.labels), list(c.samples), list(c.samples), list(c.samples)); }
AiCaptureStatus recordAiSample(AiTrainingCapture& c, const AiTrainingSample& sample) {
    static constexpr AiCaptureStatus kWords[] = {AiCaptureStatus::Recorded, AiCaptureStatus::Duplicate, AiCaptureStatus::Stale, AiCaptureStatus::Invalid, AiCaptureStatus::Full};
    const auto out = kWords[nemi_fdg_habit_record(c.capacity, list(c.labels), list(c.samples), list(c.samples), list(c.samples), sample.id, list(sample.features), sample.demonstrated)];
    if (out == AiCaptureStatus::Recorded) c.samples.push_back(sample);
    return out;
}

// ---- Strategies that get better ----

static_assert(sizeof(AiStrategyGenome) == 32 && offsetof(AiStrategyGenome, genes) == 4 && offsetof(AiStrategyGenome, samples) == 20 && offsetof(AiStrategyGenome, fitnessSum) == 24);
static_assert(offsetof(AiEvolutionConfig, trialsPerGenome) == 8 && offsetof(AiEvolutionConfig, seed) == 16 && offsetof(AiEvolutionState, revision) == 24 && offsetof(AiEvolutionState, generation) == 40 &&
              offsetof(AiEvolutionState, population) == 48);
static_assert(sizeof(AiEvolutionGoalMapping) == 8 && offsetof(AiEvolutionGoalMapping, weight) == 6);

namespace {
struct Before {
    int64_t of[3];
    explicit Before(const AiEvolutionState& s) : of{s.hasPrevious, s.previousBestMilli, s.previousMeanMilli} {}
};
#define NEMI_STRATEGIES(s, before) head(s, (s).population), head(s, (s).population), head(s, (s).population), raw((before).of), list((s).population), list((s).population), list((s).population)
} // namespace

bool validAiStrategyGenes(const AiStrategyGenes& g) {
    for (int16_t v : g)
        if (v < -1000 || v > 1000) return false;
    return true;
}
bool validAiEvolution(const AiEvolutionState& s) {
    const Before before(s);
    return nemi_fdg_strategy_sound(NEMI_STRATEGIES(s, before));
}
bool recordAiEvolutionFitness(AiEvolutionState& s, uint64_t revision, const AiEvolutionFitness& f, uint32_t now) {
    const Before before(s);
    return nemi_fdg_strategy_record(NEMI_STRATEGIES(s, before), revision, f.receipt, f.generation, f.genome, f.reward, now);
}
bool aiEvolutionReady(const AiEvolutionState& s) {
    const Before before(s);
    return nemi_fdg_strategy_ready(NEMI_STRATEGIES(s, before));
}
bool advanceAiEvolution(AiEvolutionState& s, uint64_t revision, uint32_t now, uint32_t budget) {
    const SmallMemory memory;
    Before before(s);
    if (!nemi_fdg_strategy_advance(NEMI_STRATEGIES(s, before), revision, now, budget)) return false;
    s.hasPrevious = true;
    s.previousBestMilli = before.of[1];
    s.previousMeanMilli = before.of[2];
    return true;
}
std::optional<std::vector<AiMotivationGoal>> applyAiEvolutionGenes(const AiStrategyGenes& genes, std::span<const AiMotivationGoal> goals, std::span<const AiEvolutionGoalMapping> mapping) {
    if (goals.size() > aiMotivationLimit || mapping.size() > aiMotivationLimit) return {};
    std::vector<AiMotivationGoal> out(goals.begin(), goals.end());
    if (!nemi_fdg_strategy_sway(list(genes), list(out), list(out), list(mapping), list(mapping), list(mapping))) return {};
    return out;
}

// ---- Customs ----

static_assert(sizeof(AiCulturalNorm) == sizeof(MindNorm) && offsetof(AiCulturalNorm, adopted) == offsetof(MindNorm, adopted));
static_assert(offsetof(AiCulture, revision) == 16 && offsetof(AiCulture, lastTick) == 32 && offsetof(AiCulture, norms) == 40 && sizeof(AiCultureConfig) == 10);
static_assert(offsetof(AiCulturalLearner, generation) == 16 && offsetof(AiCulturalLearner, preferences) == 24);
static_assert(sizeof(AiCultureOutcome) == 16 && offsetof(AiCultureOutcome, norm) == 8 && offsetof(AiCultureOutcome, reward) == 12);
#define NEMI_CULTURE(c) head(c, (c).norms), head(c, (c).norms), head(c, (c).norms), list((c).norms)
#define NEMI_LEARNER(l) head(l, (l).preferences), head(l, (l).preferences), list((l).preferences)

bool validAiCultureConfig(const AiCultureConfig& c) { return nemi_fdg_culture_sound_config(raw(c)); }
bool validAiCulturalNorm(const AiCulturalNorm& n, const AiCultureConfig& c) { return nemi_fdg_culture_sound_norm(value(n), raw(c)); }
bool validAiCulture(const AiCulture& c) { return nemi_fdg_culture_sound(NEMI_CULTURE(c)); }
void updateAiCultureNorm(AiCulturalNorm& n, const AiCultureConfig& c, uint16_t target, uint16_t rate) {
    const MindNorm next = nemi_fdg_culture_moved(value(n), raw(c), target, rate);
    n.strength = next.strength;
    n.adopted = next.adopted;
}
bool applyAiCultureOutcomes(AiCulture& c, uint64_t revision, std::span<const AiCultureOutcome> outcomes, uint32_t now) {
    return nemi_fdg_culture_learn(NEMI_CULTURE(c), list(outcomes), list(outcomes), list(outcomes), revision, now);
}
bool exchangeAiCulture(AiCulture& target, uint64_t revision, const AiCulture& source, uint64_t receipt, std::span<const uint32_t> allowed, uint16_t trust, uint32_t now) {
    return &target != &source && nemi_fdg_culture_exchange(NEMI_CULTURE(target), NEMI_CULTURE(source), revision, receipt, list(allowed), trust, now);
}
bool advanceAiCultureGeneration(AiCulture& c, uint64_t revision, uint64_t receipt, uint32_t now) { return nemi_fdg_culture_next(NEMI_CULTURE(c), revision, receipt, now); }
bool validAiCulturalLearner(const AiCulturalLearner& l) { return nemi_fdg_culture_sound_learner(NEMI_LEARNER(l), count(l.preferences.size())); }
bool teachAiCulture(AiCulturalLearner& l, uint64_t revision, const AiCulture& source, uint64_t receipt, uint32_t generation, std::span<const uint32_t> allowed, uint32_t now) {
    const size_t many = l.preferences.size();
    if (many > aiCultureLimit || allowed.size() > aiCultureLimit) return false;
    l.preferences.resize(many + allowed.size());
    const int32_t told = nemi_fdg_culture_teach(NEMI_LEARNER(l), int32_t(many), NEMI_CULTURE(source), revision, receipt, generation, list(allowed), now);
    l.preferences.resize(told < 0 ? many : size_t(told));
    return told >= 0;
}
int32_t aiCulturalUtility(const AiCulturalLearner& l, uint32_t norm, int16_t weight) { return nemi_fdg_culture_worth(NEMI_LEARNER(l), norm, weight); }

// ---- Offices ----

static_assert(sizeof(AiOffice) == 40 && offsetof(AiOffice, permissions) == 8 && offsetof(AiOffice, occupant) == 24 && offsetof(AiOffice, filled) == 32);
static_assert(sizeof(AiOfficeDelegation) == sizeof(MindLoan) && offsetof(AiOfficeDelegation, to) == 4 && offsetof(AiOrganization, offices) == 16);
static_assert(sizeof(AiOfficeCandidate) == 16 && offsetof(AiOfficeCandidate, suitability) == 8 && offsetof(AiOfficeCandidate, eligible) == 10);
#define NEMI_OFFICES(o) head(o, (o).offices), list((o).offices), list((o).offices), list((o).delegations)

const AiOffice* findAiOffice(const AiOrganization& o, uint32_t id) {
    const auto it = std::lower_bound(o.offices.begin(), o.offices.end(), id, [](const AiOffice& a, uint32_t key) { return a.id < key; });
    return it != o.offices.end() && it->id == id ? &*it : nullptr;
}
bool validAiOrganization(const AiOrganization& o) { return nemi_fdg_office_sound(NEMI_OFFICES(o), count(o.delegations.size())); }
uint64_t aiOfficeAuthority(const AiOrganization& o, uint32_t id, uint64_t now) { return nemi_fdg_office_rights(NEMI_OFFICES(o), id, now); }
bool appointAiOffice(AiOrganization& o, uint64_t revision, uint32_t id, std::optional<uint64_t> occupant, uint64_t now) {
    if (!nemi_fdg_office_appoint(NEMI_OFFICES(o), revision, id, occupant.has_value(), occupant.value_or(0), now)) return false;
    o.delegations.clear();
    return true;
}
bool delegateAiOffice(AiOrganization& o, uint64_t revision, uint32_t from, uint32_t to, uint64_t permissions, uint64_t now, uint64_t ttl) {
    const size_t many = o.delegations.size();
    if (many > aiDelegationLimit) return false;
    o.delegations.resize(many + 1);
    const int32_t told = nemi_fdg_office_lend(NEMI_OFFICES(o), int32_t(many), revision, from, to, permissions, now, ttl);
    o.delegations.resize(told < 0 ? many : size_t(told));
    return told >= 0;
}
bool revokeAiOfficeDelegation(AiOrganization& o, uint64_t revision, uint32_t from, uint32_t to, uint64_t now) {
    const int32_t at = nemi_fdg_office_revoke(NEMI_OFFICES(o), revision, from, to, now);
    if (at < 0) return false;
    o.delegations.erase(o.delegations.begin() + at);
    return true;
}
AiOfficeProposal proposeAiOffice(const AiOrganization& o, uint32_t id, std::span<const AiOfficeCandidate> candidates, uint16_t margin, uint32_t budget) {
    int64_t at = 0;
    const auto status = AiGroupStatus(nemi_fdg_office_propose(NEMI_OFFICES(o), id, list(candidates), list(candidates), margin, budget, raw(at)));
    if (status != AiGroupStatus::Complete) return {status, 0, 0};
    return {status, id, candidates[size_t(at)].member};
}

// ---- Rumours ----

static_assert(sizeof(AiIntelEvidence) == sizeof(MindReport) && offsetof(AiIntelEvidence, confidence) == offsetof(MindReport, confidence) && offsetof(AiIntelEvidence, polarity) == offsetof(MindReport, against));
static_assert(offsetof(AiIntelConfig, decayInterval) == 8 && offsetof(AiIntelState, revision) == 16 && offsetof(AiIntelState, lastTick) == 32 && offsetof(AiIntelState, evidence) == 40);
#define NEMI_RUMOURS(s) head(s, (s).evidence), head(s, (s).evidence), head(s, (s).evidence), list((s).evidence)

bool validAiIntelEvidence(const AiIntelEvidence& e) { return nemi_fdg_rumour_sound_one(value(e)); }
bool validAiIntel(const AiIntelState& s) { return nemi_fdg_rumour_sound(NEMI_RUMOURS(s), count(s.evidence.size())); }
uint16_t aiIntelWeight(const AiIntelEvidence& e, const AiIntelConfig& c, uint32_t now) { return uint16_t(nemi_fdg_rumour_weight(value(e), c.decayPerInterval, c.decayInterval, now)); }
AiIntelIntake recordAiIntel(AiIntelState& s, uint64_t revision, AiIntelEvidence e, uint32_t now) {
    const size_t many = s.evidence.size();
    if (many > aiIntelLimit) return AiIntelIntake::Invalid;
    s.evidence.resize(many + 1);
    const int32_t told = nemi_fdg_rumour_hear(NEMI_RUMOURS(s), int32_t(many), revision, value(e), now);
    s.evidence.resize(told < 0 ? many : size_t(told % 1000));
    if (told < 0) return AiIntelIntake::Invalid;
    return told >= 2000 ? AiIntelIntake::Forgotten : told >= 1000 ? AiIntelIntake::DuplicateRoot : AiIntelIntake::Stored;
}
AiIntelAssessment assessAiIntel(const AiIntelState& s, uint64_t claim, uint8_t topic, uint64_t authorizedTopics, uint32_t now, uint16_t threshold) {
    int32_t told[4];
    const auto status = AiIntelStatus(nemi_fdg_rumour_believe(NEMI_RUMOURS(s), claim, topic, authorizedTopics, now, threshold, raw(told)));
    if (status == AiIntelStatus::Invalid) return {};
    return {status, uint16_t(told[0]), uint16_t(told[1]), uint16_t(told[2]), uint16_t(told[3]), uint32_t(s.evidence.size() + 1)};
}

// ---- Dialogues ----

static_assert(sizeof(AiDialogueContext) == 48 && offsetof(AiDialogueContext, trust) == 40 && sizeof(AiDialogueOption) == 72 && offsetof(AiDialogueOption, memoryTopic) == 24 &&
              offsetof(AiDialogueOption, priority) == 32 && offsetof(AiDialogueOption, traitWeights) == 44 && offsetof(AiDialogueOption, eligible) == 64);

bool validAiDialogueContext(const AiDialogueContext& c) { return c.conversation && c.turn && c.listenerIdentity && c.trust <= 1000 && c.affinity <= 1000 && c.fear <= 1000; }
AiDialogueChoice chooseAiDialogue(const AiDialogueContext& context, const AiPersonality* personality, const AiMemory* memory, std::span<const AiDialogueOption> options, uint64_t now, uint32_t budget) {
    static const AiPersonality nobody;
    const SmallMemory work;
    const AiPersonality& p = personality ? *personality : nobody;
    const AiMemory& m = memory ? *memory : kNoMemory;
    int64_t told[3];
    const auto status = AiDialogueStatus(nemi_fdg_talk_choose(raw(context), raw(context), personality != nullptr, raw(p), raw(p), memory != nullptr, NEMI_MEMORY(m), list(options), list(options), list(options),
                                                              list(options), now, budget, raw(told)));
    if (status == AiDialogueStatus::Invalid) return {};
    if (status != AiDialogueStatus::Chosen) return {status, 0, 0, 0, uint32_t(told[2])};
    const AiDialogueOption& best = options[size_t(told[0])];
    return {status, best.choice, best.disclosedTopics, told[1], uint32_t(told[2])};
}

// ---- Stories ----

static_assert(sizeof(AiStoryEvent) == sizeof(MindEvent) && offsetof(AiStoryEvent, intensity) == offsetof(MindEvent, intensity) && sizeof(AiStoryAttempt) == 16 && offsetof(AiStoryAttempt, event) == 8);
static_assert(offsetof(AiStoryHistory, lastTick) == 16 && offsetof(AiStoryHistory, events) == 24);
static_assert(sizeof(AiStoryRule) == 56 && offsetof(AiStoryRule, minimumCount) == 20 && offsetof(AiStoryRule, target) == 24 && offsetof(AiStoryRule, targetId) == 32 && offsetof(AiStoryRule, priority) == 40 &&
              offsetof(AiStoryRule, memoryWeight) == 48);
#define NEMI_HISTORY(h) head(h, (h).events), head(h, (h).events), list((h).events), list((h).attempts), list((h).attempts)

bool validAiStoryHistory(const AiStoryHistory& h) { return nemi_fdg_tale_sound(NEMI_HISTORY(h)); }
bool appendAiStoryEvents(AiStoryHistory& h, uint64_t revision, std::span<const AiStoryEvent> batch, uint32_t now) {
    const int32_t old = nemi_fdg_tale_note(NEMI_HISTORY(h), revision, list(batch), now);
    if (old < 0) return false;
    h.events.insert(h.events.end(), batch.begin(), batch.end());
    h.events.erase(h.events.begin(), h.events.begin() + old);
    return true;
}
bool validAiStoryRule(const AiStoryRule& r) { return nemi_fdg_tale_sound_rule(raw(r), raw(r), raw(r), 0); }
AiStoryOpportunity chooseAiStory(const AiStoryHistory& h, std::span<const AiStoryRule> rules, const AiMemory* memory, uint32_t now, uint32_t budget, fledge::Asked admit) {
    const SmallMemory work;
    const AiMemory& m = memory ? *memory : kNoMemory;
    int64_t told[4];
    const auto status = AiStoryStatus(
        nemi_fdg_tale_choose(NEMI_HISTORY(h), list(rules), list(rules), list(rules), list(rules), memory != nullptr, NEMI_MEMORY(m), now, budget, Call{admit}, raw(told)));
    if (status == AiStoryStatus::Invalid) return {};
    if (status != AiStoryStatus::Chosen) return {status, 0, uint32_t(told[3])};
    const AiStoryRule& r = rules[size_t(told[0])];
    const AiStoryEvent& e = h.events[size_t(told[1])];
    return {status, r.id, uint32_t(told[3]), e.id, e.subject, e.object, r.targetId, r.target, told[2]};
}
bool noteAiStoryAttempt(AiStoryHistory& h, uint64_t revision, const AiStoryOpportunity& p, uint32_t now) {
    if (p.status != AiStoryStatus::Chosen || !p.targetId || p.targetId > uint64_t(INT64_MAX)) return false;
    const int32_t told = nemi_fdg_tale_tried(NEMI_HISTORY(h), revision, p.rule, p.event, p.subject, p.object, now);
    if (told < 0) return false;
    if (told >= 1000) h.attempts.insert(h.attempts.begin() + (told - 1000), {p.rule, now, p.event});
    return true;
}

// ---- Forecasts ----

static_assert(sizeof(AiResponseTopic) == 8 && sizeof(AiForecastRank) == 40 && offsetof(AiForecastRank, expectedMilli) == 8 && offsetof(AiForecastRank, downsidePermille) == 32);

AiResponseForecast estimateAiResponses(const AiMemory& m, uint64_t subject, std::span<const AiResponseTopic> topics, uint64_t now, uint32_t unknownWeight, bool allowReports) {
    const SmallMemory memory;
    const auto told = nemi_fdg_memory_expect(NEMI_MEMORY(m), subject, list(topics), now, unknownWeight, allowReports);
    AiResponseForecast out;
    if (told.len == 0) return out;
    out.valid = true;
    out.unknownPermille = uint32_t(told.ptr[0]);
    out.samples = uint32_t(told.ptr[1]);
    out.responses.reserve(topics.size());
    for (int64_t i = 2; i < told.len; i += 2) out.responses.push_back({uint32_t(told.ptr[i]), uint32_t(told.ptr[i + 1])});
    return out;
}
AiForecastResult forecastAiActions(AiFacts initial, std::span<const AiForecastCandidate> candidates, std::span<const AiForecastUtility> utilities, uint16_t riskAversion, int32_t downsideThreshold,
                                   uint32_t budget) {
    if (candidates.size() > aiForecastCandidateLimit || utilities.size() > aiForecastUtilityLimit) return {};
    size_t size = 0;
    for (const AiForecastCandidate& c : candidates) {
        if (c.scenarios.size() > aiForecastScenarioLimit) return {};
        size += 8 + 4 * c.scenarios.size();
        for (const AiForecastScenario& s : c.scenarios) {
            if (s.steps.size() > aiForecastHorizonLimit) return {};
            size += 5 * s.steps.size();
        }
    }
    static thread_local std::vector<uint64_t> given;
    if (given.size() < size) given.resize(size);
    uint64_t wishes[3 * aiForecastUtilityLimit];
    uint64_t* to = wishes;
    const auto put = [&to](auto... numbers) { ((*to++ = uint64_t(numbers)), ...); };
    for (const AiForecastUtility& u : utilities) put(u.condition.yes, u.condition.no, int64_t(u.utility));
    to = given.data();
    for (const AiForecastCandidate& c : candidates) {
        const AiAction& a = c.action;
        put(a.id, a.cost, a.requiresFacts.yes, a.requiresFacts.no, a.set, a.clear, c.eligible, c.scenarios.size());
        for (const AiForecastScenario& s : c.scenarios) {
            put(s.id, s.permille, int64_t(s.terminalAdjustment), s.steps.size());
            for (const AiForecastStep& t : s.steps) put(t.requiresFacts.yes, t.requiresFacts.no, t.set, t.clear, int64_t(t.utilityDelta));
        }
    }
    const SmallMemory memory;
    int64_t told[2];
    const auto rows = nemi_fdg_forecast_rate(initial, {given.data(), int64_t(size)}, {wishes, int64_t(3 * utilities.size())}, int32_t(candidates.size()), riskAversion, downsideThreshold, budget, raw(told));
    AiForecastResult out{AiForecastStatus(told[0]), {}, uint32_t(told[1])};
    if (out.status != AiForecastStatus::Complete) return out;
    out.ranked.reserve(size_t(rows.len / 5));
    for (const int64_t* r = rows.ptr; r < rows.ptr + rows.len; r += 5) out.ranked.push_back({uint32_t(r[0]), r[1], r[2], r[3], uint32_t(r[4])});
    return out;
}

// ---- Looking back ----

static_assert(sizeof(AiReflectionDecision) == 112 && offsetof(AiReflectionDecision, tick) == 24 && offsetof(AiReflectionDecision, chosen) == 32 && offsetof(AiReflectionDecision, alternative) == 72);
static_assert(sizeof(AiReflectionOutcome) == 128 && offsetof(AiReflectionOutcome, tick) == 112 && offsetof(AiReflectionOutcome, actualMilli) == 120);
static_assert(offsetof(AiReflectionConfig, timeoutTicks) == 4 && offsetof(AiReflectionState, revision) == 8 && offsetof(AiReflectionState, lastTick) == 24);
namespace {
const AiReflectionDecision kNoDecision;
}
#define NEMI_REFLECTION(s, d) \
    head(s, (s).pending), head(s, (s).pending), head(s, (s).pending), (s).pending.has_value(), raw(d), raw(d), list((s).history), list((s).history)

bool validAiReflection(const AiReflectionState& s) { return nemi_fdg_forecast_sound(NEMI_REFLECTION(s, s.pending ? *s.pending : kNoDecision)); }
bool beginAiReflection(AiReflectionState& s, uint64_t revision, uint64_t receipt, uint64_t context, uint64_t model, uint32_t tick, uint32_t action, std::span<const AiForecastRank> ranked) {
    if (s.pending) return false;
    AiReflectionDecision d;
    if (!nemi_fdg_forecast_begin(NEMI_REFLECTION(s, d), revision, receipt, context, model, tick, action, list(ranked), list(ranked))) return false;
    s.pending = d;
    return true;
}
bool finishAiReflection(AiReflectionState& s, uint64_t revision, uint64_t receipt, uint32_t tick, int64_t actualMilli) {
    if (!s.pending || !nemi_fdg_forecast_finish(NEMI_REFLECTION(s, *s.pending), revision, receipt, tick, actualMilli)) return false;
    if (s.history.size() == s.config.capacity) s.history.erase(s.history.begin());
    s.history.push_back({*s.pending, tick, actualMilli});
    s.pending.reset();
    return true;
}
bool expireAiReflection(AiReflectionState& s, uint64_t revision, uint32_t tick) {
    if (!s.pending || !nemi_fdg_forecast_expire(NEMI_REFLECTION(s, *s.pending), revision, tick)) return false;
    s.pending.reset();
    return true;
}
std::optional<std::vector<AiReflectionSummary>> summarizeAiReflection(const AiReflectionState& s, uint64_t context, uint64_t model, uint32_t budget) {
    const SmallMemory memory;
    const auto rows = nemi_fdg_forecast_summary(NEMI_REFLECTION(s, s.pending ? *s.pending : kNoDecision), context, model, budget);
    if (rows.len == 1) return {};
    std::vector<AiReflectionSummary> out;
    out.reserve(size_t(rows.len / 7));
    for (const int64_t* r = rows.ptr; r < rows.ptr + rows.len; r += 7) out.push_back({uint32_t(r[0]), uint32_t(r[1]), uint32_t(r[2]), r[3], r[4], r[5], r[6]});
    return out;
}
int32_t aiReflectionUtilityPenalty(const AiReflectionSummary& a, int32_t scaleMilli, uint16_t weight, uint32_t minimumComparisons) {
    if (!minimumComparisons || a.comparisons < minimumComparisons || scaleMilli <= 0 || weight > 1000 || a.meanModeledRiskRegretMilli <= 0) return 0;
    return int32_t(std::min<int64_t>(1000, a.meanModeledRiskRegretMilli / scaleMilli) * weight / 1000);
}

// ---- The budget of thinking ----

static_assert(sizeof(AiSharedBudgetConfig) == 4 * (2 + aiChannelCount) && sizeof(AiChannelGrant) == 16 && offsetof(AiChannelGrant, allowed) == 8);

std::optional<uint32_t> aiVisitCredits(const AiSharedBudgetConfig& c) {
    const int64_t work = nemi_fdg_attention_turn(raw(c));
    return work < 0 ? std::optional<uint32_t>() : uint32_t(work);
}
bool consumeAiGrant(AiChannelGrant& grant, const AiSharedBudgetConfig& c, AiChannel channel, uint32_t credits) {
    return nemi_fdg_attention_use(raw(grant), raw(c), int32_t(channel), credits);
}

// ---- What a group knows, places and influence ----

static_assert(sizeof(AiQueryCandidate) == sizeof(MindPlace) && offsetof(AiQueryCandidate, reachable) == offsetof(MindPlace, reachable) && sizeof(AiQueryConfig) == sizeof(MindWish));
static_assert(sizeof(AiInfluenceSource) == sizeof(MindForce) && sizeof(AiInfluenceLink) == sizeof(MindReach));
namespace {
uint32_t firstOf(const AiBlackboard& b) { return b.values.empty() ? 1 : b.values.begin()->first; }
constexpr AiQueryStatus kQueryWords[] = {AiQueryStatus::Complete, AiQueryStatus::Invalid, AiQueryStatus::BudgetExceeded};
} // namespace

bool validBlackboard(const AiBlackboard& b) { return b.values.size() <= aiBlackboardCapacity && (b.values.empty() || (b.revision && firstOf(b))); }
std::optional<int64_t> readBlackboard(const AiBlackboard& b, uint32_t key, uint64_t now) {
    const auto it = b.values.find(key);
    if (!key || it == b.values.end() || (it->second.expiresAt && now >= it->second.expiresAt)) return {};
    return it->second.value;
}
bool writeBlackboard(AiBlackboard& b, uint64_t revision, uint32_t key, AiBlackboardValue value, uint64_t now) {
    const auto it = b.values.lower_bound(key);
    const bool there = it != b.values.end() && it->first == key;
    if (!nemi_fdg_board_may_write(int64_t(b.values.size()), b.revision, firstOf(b), revision, key, there, value.expiresAt, now)) return false;
    if (there) it->second = value;
    else b.values.emplace_hint(it, key, value);
    ++b.revision;
    return true;
}
bool eraseBlackboard(AiBlackboard& b, uint64_t revision, uint32_t key) {
    const auto it = b.values.find(key);
    if (!nemi_fdg_board_may_erase(int64_t(b.values.size()), b.revision, firstOf(b), revision, key, it != b.values.end())) return false;
    b.values.erase(it);
    ++b.revision;
    return true;
}
bool expireBlackboard(AiBlackboard& b, uint64_t now) {
    if (!validBlackboard(b)) return false;
    const auto expired = [&](const auto& pair) { return pair.second.expiresAt && now >= pair.second.expiresAt; };
    if (std::none_of(b.values.begin(), b.values.end(), expired)) return true;
    if (b.revision == std::numeric_limits<uint64_t>::max()) return false;
    std::erase_if(b.values, expired);
    ++b.revision;
    return true;
}
AiQueryResult rankEnvironment(std::span<const AiQueryCandidate> candidates, const AiQueryConfig& c, size_t budget, size_t top) {
    const SmallMemory memory;
    int32_t told = 0;
    const auto rows = nemi_fdg_places_rank(list(candidates), value(c), int64_t(std::min<size_t>(budget, 65537)), int64_t(std::min<size_t>(top, 1025)), raw(told));
    AiQueryResult out{kQueryWords[told], {}};
    out.ranked.reserve(size_t(rows.len / 2));
    for (int64_t i = 0; i < rows.len; i += 2) out.ranked.push_back({candidates[size_t(rows.ptr[i])].id, rows.ptr[i + 1]});
    return out;
}
AiInfluenceResult buildInfluence(std::span<const AiInfluenceSource> sources, std::span<const AiInfluenceLink> links, size_t budget) {
    const fledge::detail::ThreadMemory memory;
    int32_t told = 0;
    const auto rows = nemi_fdg_places_influence(list(sources), list(links), int64_t(std::min<size_t>(budget, 65537)), raw(told));
    AiInfluenceResult out{kQueryWords[told], {}};
    for (int64_t i = 0; i < rows.len; i += 2) out.values.emplace_hint(out.values.end(), uint64_t(rows.ptr[i]), rows.ptr[i + 1]);
    return out;
}

} // namespace nemi::lib

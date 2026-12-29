#pragma once
// What makes the characters of a game act like persons: memory, character, groups, learning, customs, offices, rumours, stories and forecasts. All of it is plain
// data of the game that these functions read and change; they never look at the world, never act and draw no random numbers but those of a seed in the
// data. A `revision` that is not the one of the data, an id that is not after the last one or a tick before the last one changes nothing.
// The rules are in memories.fdg, temper.fdg, teams.fdg, habits.fdg, tension.fdg, strategies.fdg, culture.fdg, offices.fdg, rumours.fdg, small_talk.fdg, tales.fdg,
// forecast.fdg, attention.fdg and whereabouts.fdg; they read the types below in place.
#include "engine/fledge/Facts.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <type_traits>
#include <vector>

namespace nemi::fledge {
// Asks the caller something; Fledge calls it while it works.
struct Asked {
    int64_t (*fn)(void*, int64_t);
    void* self;
};
template <class F> Asked asked(F& f) {
    return {[](void* self, int64_t v) { return int64_t((*static_cast<F*>(self))(v)); }, &f};
}
} // namespace nemi::fledge

namespace nemi::lib {

// ---- Memory ----

// Personal episodic history, not current perception, shared knowledge or relationship state.
// An authorized observation/receipt owner supplies monotonically ordered event IDs per observer.
// Subject/source are stable historical IDs, never live Entity handles or authority to act.
inline constexpr std::size_t aiEpisodeLimit=64;

enum class AiEpisodeOrigin : std::uint8_t { Experienced, Witnessed, Reported };

struct AiEpisode {
    std::uint64_t id{}, subject{}, source{}, occurredAt{}, learnedAt{};
    std::uint32_t topic{};
    std::uint16_t importance{}, confidence{}; // 0..1000
    AiEpisodeOrigin origin{};
    bool operator==(const AiEpisode&) const=default;
};

struct AiMemoryConfig {
    std::uint32_t capacity=32, decayInterval=1000;
    std::uint16_t decayPerInterval=1;
};

struct AiMemory {
    AiMemoryConfig config;
    std::uint64_t revision{}, lastEvent{}, lastTick{};
    std::vector<AiEpisode> episodes; // ascending event ID
};

struct AiMemoryRecall {
    AiEpisode episode;
    std::uint16_t effectiveConfidence{};
};

enum class AiRememberResult { Invalid, Retained, Forgotten };

bool validAiEpisode(const AiEpisode& episode);
bool validAiMemory(const AiMemory& memory);
std::uint16_t aiMemoryConfidence(const AiEpisode& episode, const AiMemoryConfig& config, std::uint64_t now);
std::uint32_t aiMemoryRetention(const AiEpisode& episode, const AiMemoryConfig& config, std::uint64_t now);
// An event that is too weak to stay is used up too.
AiRememberResult rememberAiEpisode(AiMemory& memory, std::uint64_t revision, AiEpisode episode, std::uint64_t now);
// The strongest first; subject 0 and topic 0 stand for all.
std::optional<std::vector<AiMemoryRecall>> recallAiEpisodes(const AiMemory& memory, std::uint64_t now, std::uint64_t subject, std::uint32_t topic, std::size_t top);

// ---- Character ----

// Authored traits are not needs, skills, relationships or permissions.
// The project maps its own goals and event receipts onto these dimensions.
enum class AiTrait : std::uint8_t { Caution, Sociability, Ambition, Curiosity, Compassion, Discipline, Count };

inline constexpr std::size_t aiTraitCount=static_cast<std::size_t>(AiTrait::Count);

enum class AiAffect : std::uint8_t { Fear, Anger, Joy, Sadness, Count };

inline constexpr std::size_t aiAffectCount=static_cast<std::size_t>(AiAffect::Count);

struct AiPersonality {
    std::array<std::uint16_t,aiTraitCount> traits{500,500,500,500,500,500};
    std::uint16_t recoveryPerTick=1;
    std::uint64_t revision{},lastEvent{},lastTick{};
    std::array<std::uint16_t,aiAffectCount> affect{};
};

struct AiAffectEvent {
    std::uint64_t id{}; // same monotonically increasing owner receipt ID as memory when linked
    std::array<std::int16_t,aiAffectCount> impulse{}; // signed milli-units
    std::uint16_t confidence=1000;
};

struct AiMotivationGoal {
    std::uint32_t id{}; // existing host goal/definition ID, not an action
    std::int32_t baseUtility{}; // includes owner sampled needs and feasibility
    std::array<std::int16_t,aiTraitCount> traitWeights{};
    std::array<std::int16_t,aiAffectCount> affectWeights{};
    std::uint64_t memorySubject{};
    std::uint32_t memoryTopic{};
    std::int16_t memoryWeight{}; // authored sign: attraction or aversion
    bool eligible{};
};

struct AiMotivationChoice {
    bool valid{};
    std::uint32_t goal{}; // 0 = no eligible goal
    std::int64_t score{};
};

inline constexpr std::size_t aiMotivationLimit=128;

bool validAiPersonality(const AiPersonality& person);
std::optional<std::array<std::uint16_t, aiAffectCount>> aiAffectAt(const AiPersonality& person, std::uint64_t now);
bool applyAiAffect(AiPersonality& person, std::uint64_t revision, const AiAffectEvent& event, std::uint64_t now);
// Goals by rising ids. The strongest memory that fits counts once.
AiMotivationChoice chooseAiMotivation(const AiPersonality& person, const AiMemory* memory, std::span<const AiMotivationGoal> goals, std::uint64_t now, std::size_t workBudget);

// ---- Groups ----

// Advisory coordination over owner-supplied membership and task snapshots.
// No task claims, resource reservations, relationship graph or command execution.
inline constexpr std::size_t aiGroupMemberLimit=32, aiGroupRoleLimit=16;

struct AiGroupRole {
    std::uint64_t task{}; // canonical task/slot identity; unique in this request
    std::int16_t priority{};
};

struct AiGroupMember {
    std::uint64_t id{}; // packed Entity; zero is a valid ID
    std::int16_t leadership{};
    bool leaderEligible{};
    std::uint32_t eligibleRoles{}; // bit by sorted role index
    std::array<std::int16_t,aiGroupRoleLimit> suitability{};
};

struct AiGroupAssignment {
    std::uint64_t task{},member{};
    bool operator==(const AiGroupAssignment&) const=default;
};

enum class AiGroupStatus : std::uint8_t { Invalid, BudgetExceeded, Infeasible, Complete };

struct AiGroupProposal {
    AiGroupStatus status{AiGroupStatus::Invalid};
    std::uint64_t leader{};
    std::vector<AiGroupAssignment> assignments;
    std::uint32_t inspectedEdges{};
};

// A published plan is an expiring recommendation, never a lease.
// The existing task owner checks actual availability/permissions again at use.
struct AiGroupPlan {
    std::uint64_t revision{},publishedAt{},expiresAt{},goal{},leader{};
    std::vector<AiGroupAssignment> assignments;
    bool active{};
};

// Everybody by rising ids. Fills all tasks if that is possible, not with the greatest sum.
AiGroupProposal proposeAiGroup(std::span<const AiGroupMember> members, std::span<const AiGroupRole> roles, std::optional<std::uint64_t> incumbent, std::uint16_t leadershipMargin,
                               std::uint32_t edgeBudget);
bool validAiGroupPlan(const AiGroupPlan& plan);
bool publishAiGroup(AiGroupPlan& plan, std::uint64_t revision, std::uint64_t goal, std::uint64_t now, std::uint64_t ttl, const AiGroupProposal& proposal);
bool clearAiGroup(AiGroupPlan& plan, std::uint64_t revision, std::uint64_t now);
bool currentAiGroup(const AiGroupPlan& plan, std::uint64_t now);

// ---- How hard the game is ----

// Integer milli-units; observations are supplied by existing gameplay owners.
struct AiDirectorConfig {
    std::int32_t minimum{0}, maximum{1000}, target{500}, deadband{50}, slew{25};
    std::int32_t restAt{800}, challengeAt{200};
    std::uint32_t interval{10}, cooldown{60};
};

enum class AiDirectorCue : std::uint8_t { None, Rest, Challenge };

struct AiDirectorState {
    std::uint32_t lastTick{}, lastCueTick{};
    std::int32_t difficulty{500};
    bool initialized{}, issuedCue{};
};

struct AiDirectorSample {std::int32_t performance{}, pressure{};};

struct AiDirectorDecision {std::int32_t difficulty{};AiDirectorCue cue{};};

// Host policy at a checkpoint. The project owns observations, authorization
// and per-player state. Never write into a live match from the editor.
// The director's difficulty is a signed offset centred on 500, in thousandths.
enum class DifficultyMode : std::uint8_t {
    Off, Level, Power, WinRate, Rating, Assistance, Performance, Director, Smart
};

struct DifficultyPolicy {
    DifficultyMode mode{DifficultyMode::Off};
    int ease{250}, harden{200}, step{50}, minGames{10}, powerShare{600};
    // Base (zero correction), power, performance, wins, retries.
    std::array<int,5> weights{40,20,20,15,5};
};

// Five project-owned metrics in the same units as their respective benchmarks.
// Equipment including upgrades, learned skills and talents, party, economy, form.
struct DifficultyPower {
    struct Metric { int value{}, reference{}; };
    std::array<Metric,5> metrics{};
};

struct DifficultyObservation {
    int levelPercent{100}, powerPercent{100}, ratingGap{}, performance{500}, pressure{500};
    int wins{}, games{}, failures{};
    bool excluded{}, ranked{};
};

struct DifficultyAdvice {
    int target{}, offset{};
    AiDirectorCue cue{};
    bool hint{}, resource{}, offerEasy{}, calibrated{};
};

bool validDirectorConfig(const AiDirectorConfig& config);
bool validDirectorState(const AiDirectorState& state);
std::optional<AiDirectorDecision> stepAiDirector(const AiDirectorConfig& config, AiDirectorState& state, AiDirectorSample sample, std::uint32_t tick);
std::optional<int> difficultyPowerPercent(const DifficultyPower& build);
bool validDifficultyPolicy(const DifficultyPolicy& policy);
std::optional<DifficultyAdvice> adviseDifficulty(const DifficultyPolicy& policy, AiDirectorState& state, const DifficultyObservation& seen, int baseLoss, std::uint32_t checkpoint);

// ---- Learning ----

// Frozen integer linear policy, trained offline by bounded imitation learning.
// A simulation reads a pinned model; never updates weights in gameplay ticks.
inline constexpr std::size_t aiFeatureCount=8;

using AiFeatures=std::array<std::int32_t,aiFeatureCount>;

struct AiLearnedAction {
    std::uint32_t id{};
    AiFeatures weights{};
};

struct AiFrozenPolicy {
    std::uint32_t version{1};
    std::vector<AiLearnedAction> actions;
};

struct AiTrainingSample {
    std::uint64_t id{};
    AiFeatures features{};
    std::uint32_t demonstrated{};
};

bool validFeatures(const AiFeatures& features);
bool validFrozenPolicy(const AiFrozenPolicy& policy);
std::int64_t learnedScore(const AiLearnedAction& action, const AiFeatures& features);
std::optional<std::uint32_t> chooseLearnedAction(const AiFrozenPolicy& policy, const AiFeatures& features, fledge::Asked eligible);
template <class Eligible> std::optional<std::uint32_t> chooseLearnedAction(const AiFrozenPolicy& policy, const AiFeatures& features, Eligible eligible) {
    auto may = [&](std::int64_t id) { return eligible(std::uint32_t(id)) ? 1 : 0; };
    return chooseLearnedAction(policy, features, fledge::asked(may));
}
// Learns from examples, always the same way.
std::optional<AiFrozenPolicy> trainAiImitation(AiFrozenPolicy policy, std::span<const AiTrainingSample> samples, std::uint32_t epochs, std::int32_t rate);

// ---- Learning from the own results ----

// Online contextual bandit: one verified accepted action, then one delayed
// outcome. Frozen model weights remain immutable. No RNG or world access.
inline constexpr std::size_t aiOnlineLearningLimit=128;

inline constexpr std::uint32_t aiOnlineInferenceCredits=512;

inline constexpr std::uint32_t aiLearningContextCount=6561; // 3^8

struct AiOnlineLearningConfig {
    std::uint16_t capacity{64},alphaPermille{250},explorationBonus{200};
    std::uint32_t timeoutTicks{600};
};

struct AiExperienceValue {
    std::uint32_t context{},action{},visits{};
    std::int32_t rewardMilli{};
    std::uint64_t lastReceipt{};
};

struct AiLearningTrial {
    std::uint64_t receipt{};
    std::uint32_t acceptedTick{},context{},action{};
    bool active{};
};

struct AiOnlineLearning {
    AiOnlineLearningConfig config;
    std::uint64_t revision{},lastReceipt{};
    AiLearningTrial pending;
    std::vector<AiExperienceValue> values; // sorted (context,action)
};

std::uint32_t aiLearningContext(const AiFeatures& features);
bool validAiOnlineLearning(const AiOnlineLearning& state);
std::optional<std::uint32_t> chooseOnlineLearnedAction(const AiFrozenPolicy& seed, const AiOnlineLearning& state, const AiFeatures& features, fledge::Asked eligible);
template <class Eligible> std::optional<std::uint32_t> chooseOnlineLearnedAction(const AiFrozenPolicy& seed, const AiOnlineLearning& state, const AiFeatures& features, Eligible eligible) {
    auto may = [&](std::int64_t id) { return eligible(std::uint32_t(id)) ? 1 : 0; };
    return chooseOnlineLearnedAction(seed, state, features, fledge::asked(may));
}
bool beginAiLearningTrial(AiOnlineLearning& state, std::uint64_t revision, std::uint64_t receipt, std::uint32_t tick, std::uint32_t action, const AiFeatures& features);
bool finishAiLearningTrial(AiOnlineLearning& state, std::uint64_t revision, std::uint64_t receipt, std::uint32_t tick, std::int32_t reward);
// No outcome in time is no result; the receipt is used up.
bool expireAiLearningTrial(AiOnlineLearning& state, std::uint64_t revision, std::uint32_t tick);

// ---- Examples of a player ----

// Opt-in deterministic recording of confirmed command-owner demonstrations.
// IDs are globally monotonic accepted-event IDs supplied by that owner.
// No player identifiers, timestamps, text or live model mutation are stored.
struct AiTrainingCapture {
    std::uint32_t capacity{4096};
    std::vector<std::uint32_t> labels;
    std::vector<AiTrainingSample> samples;
};

enum class AiCaptureStatus : std::uint8_t { Recorded, Duplicate, Stale, Invalid, Full, Refused };

bool validAiCapture(const AiTrainingCapture& capture);
AiCaptureStatus recordAiSample(AiTrainingCapture& capture, const AiTrainingSample& sample);

// ---- Strategies that get better ----

// Evolution of abstract strategy coefficients, not entities or biological
// traits. The existing game owner defines their meaning and verifies fitness.
inline constexpr std::size_t aiEvolutionPopulationLimit=32,aiEvolutionGeneCount=8;

inline constexpr std::uint32_t aiEvolutionSampleLimit=1024,aiEvolutionCredits=4096;

using AiStrategyGenes=std::array<std::int16_t,aiEvolutionGeneCount>;

struct AiEvolutionConfig {
    std::uint16_t eliteCount{2},parentCount{4},mutationPermille{200},mutationAmplitude{100};
    std::uint32_t trialsPerGenome{8};
    std::uint64_t seed{1};
};

struct AiStrategyGenome {
    std::uint32_t id{}; // stable slot, interpreted only within this generation
    AiStrategyGenes genes{};
    std::uint32_t samples{};
    std::int64_t fitnessSum{};
};

struct AiEvolutionState {
    AiEvolutionConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t generation{},lastTick{};
    std::vector<AiStrategyGenome> population; // ascending contiguous IDs
    bool hasPrevious{};
    std::int64_t previousBestMilli{},previousMeanMilli{};
};

struct AiEvolutionFitness {
    std::uint64_t receipt{};
    std::uint32_t generation{},genome{};
    std::int16_t reward{}; // normalized, comparable owner-confirmed trial
};

struct AiEvolutionGoalMapping {std::uint32_t goal{};std::uint8_t gene{};std::int16_t weight{1000};};

bool validAiStrategyGenes(const AiStrategyGenes& genes);
bool validAiEvolution(const AiEvolutionState& state);
inline const AiStrategyGenome* findAiGenome(const AiEvolutionState& state, std::uint32_t id) {
    return id && id <= state.population.size() && state.population[id - 1].id == id ? &state.population[id - 1] : nullptr;
}
bool recordAiEvolutionFitness(AiEvolutionState& state, std::uint64_t revision, const AiEvolutionFitness& fitness, std::uint32_t now);
bool aiEvolutionReady(const AiEvolutionState& state);
bool advanceAiEvolution(AiEvolutionState& state, std::uint64_t revision, std::uint32_t now, std::uint32_t budget);
std::optional<std::vector<AiMotivationGoal>> applyAiEvolutionGenes(const AiStrategyGenes& genes, std::span<const AiMotivationGoal> goals, std::span<const AiEvolutionGoalMapping> mapping);

// ---- Customs ----

// Fictional, authored gameplay practices (e.g. communal repair or trade).
// Not biological traits, factual knowledge, legal permission or real-world
// demographic attributes. Each group maintains a single bounded norm profile.
inline constexpr std::size_t aiCultureLimit=64;

struct AiCulturalNorm {
    std::uint32_t id{};
    std::uint16_t strength{500};
    bool adopted{};
};

struct AiCultureConfig {
    std::uint16_t learningRate{100},exchangeRate{50},teachingRate{500};
    std::uint16_t adoptAt{700},retireAt{300};
};

struct AiCulture {
    AiCultureConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t lastTick{},generation{};
    std::vector<AiCulturalNorm> norms; // sorted authored IDs
};

struct AiCultureOutcome {
    std::uint64_t receipt{};
    std::uint32_t norm{};
    std::int16_t reward{}; // actual owner-confirmed gameplay outcome -1000..1000
    std::uint16_t confidence{1000};
};

// Individual cultural preferences, not another personality or membership
// owner. A population/lifecycle owner creates the recipient and confirms teaching.
struct AiCulturalLearner {
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t generation{},lastTick{};
    std::vector<AiCulturalNorm> preferences;
};

bool validAiCultureConfig(const AiCultureConfig& config);
bool validAiCulturalNorm(const AiCulturalNorm& norm, const AiCultureConfig& config);
bool validAiCulture(const AiCulture& culture);
void updateAiCultureNorm(AiCulturalNorm& norm, const AiCultureConfig& config, std::uint16_t target, std::uint16_t rate);
bool applyAiCultureOutcomes(AiCulture& culture, std::uint64_t revision, std::span<const AiCultureOutcome> outcomes, std::uint32_t now);
bool exchangeAiCulture(AiCulture& target, std::uint64_t revision, const AiCulture& source, std::uint64_t receipt, std::span<const std::uint32_t> allowed, std::uint16_t trust, std::uint32_t now);
bool advanceAiCultureGeneration(AiCulture& culture, std::uint64_t revision, std::uint64_t receipt, std::uint32_t now);
bool validAiCulturalLearner(const AiCulturalLearner& learner);
bool teachAiCulture(AiCulturalLearner& learner, std::uint64_t revision, const AiCulture& source, std::uint64_t receipt, std::uint32_t generation, std::span<const std::uint32_t> allowed,
                    std::uint32_t now);
std::int32_t aiCulturalUtility(const AiCulturalLearner& learner, std::uint32_t norm, std::int16_t weight);

// ---- Offices ----

// Governance is separate from spatial Parent, group advice and task leases.
// Office IDs are authored; occupant IDs are packed generation-safe Entities
// at the ECS boundary. A filled flag makes packed ID zero unambiguous.
inline constexpr std::size_t aiOfficeLimit=64,aiDelegationLimit=64;

struct AiOffice {
    std::uint32_t id{},parent{};
    std::uint64_t permissions{},delegable{},occupant{};
    bool filled{};
};

struct AiOfficeDelegation {
    std::uint32_t from{},to{};
    std::uint64_t permissions{},expiresAt{};
};

struct AiOrganization {
    std::uint64_t revision{},lastTick{};
    std::vector<AiOffice> offices; // ascending office ID
    std::vector<AiOfficeDelegation> delegations; // ascending (from,to)
};

struct AiOfficeCandidate {std::uint64_t member{};std::int16_t suitability{};bool eligible{};};

struct AiOfficeProposal {
    AiGroupStatus status{AiGroupStatus::Invalid};
    std::uint32_t office{};
    std::uint64_t member{};
};

const AiOffice* findAiOffice(const AiOrganization& organization, std::uint32_t id);
bool validAiOrganization(const AiOrganization& organization);
// The rights of an office now, with those that were lent to it; none if an office above is empty.
std::uint64_t aiOfficeAuthority(const AiOrganization& organization, std::uint32_t id, std::uint64_t now);
// Ends all loans of rights.
bool appointAiOffice(AiOrganization& organization, std::uint64_t revision, std::uint32_t id, std::optional<std::uint64_t> occupant, std::uint64_t now);
bool delegateAiOffice(AiOrganization& organization, std::uint64_t revision, std::uint32_t from, std::uint32_t to, std::uint64_t permissions, std::uint64_t now, std::uint64_t ttl);
bool revokeAiOfficeDelegation(AiOrganization& organization, std::uint64_t revision, std::uint32_t from, std::uint32_t to, std::uint64_t now);
AiOfficeProposal proposeAiOffice(const AiOrganization& organization, std::uint32_t id, std::span<const AiOfficeCandidate> candidates, std::uint16_t margin, std::uint32_t budget);

// ---- Rumours ----

// Fictional game reports about an authored binary proposition. Root is the
// original evidence identity assigned by the trusted game owner, not a relay.
// A forwarded report never creates another independent source of evidence.
inline constexpr std::size_t aiIntelLimit=64;

enum class AiIntelPolarity:std::uint8_t {Supports,Contradicts};

struct AiIntelEvidence {
    std::uint64_t receipt{},claim{},root{},source{};
    std::uint32_t observedTick{},receivedTick{};
    std::uint16_t confidence{},credibility{}; // owner-authorized 0..1000
    std::uint8_t topic{}; // existing SOCIETY bit index
    AiIntelPolarity polarity{};
};

struct AiIntelConfig {
    std::uint16_t capacity{32},decayPerInterval{25},unknownWeight{1000};
    std::uint32_t decayInterval{60};
};

struct AiIntelState {
    AiIntelConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t lastTick{};
    std::vector<AiIntelEvidence> evidence; // sorted (claim,root)
};

enum class AiIntelIntake:std::uint8_t {Invalid,Stored,DuplicateRoot,Forgotten};

enum class AiIntelStatus:std::uint8_t {Invalid,Unknown,Supported,Contradicted,Disputed};

struct AiIntelAssessment {
    AiIntelStatus status{AiIntelStatus::Invalid};
    std::uint16_t supports{},contradicts{},unknown{1000},independentRoots{};
    std::uint32_t work{};
};

bool validAiIntelEvidence(const AiIntelEvidence& evidence);
bool validAiIntel(const AiIntelState& state);
std::uint16_t aiIntelWeight(const AiIntelEvidence& evidence, const AiIntelConfig& config, std::uint32_t now);
AiIntelIntake recordAiIntel(AiIntelState& state, std::uint64_t revision, AiIntelEvidence evidence, std::uint32_t now);
// What somebody believes, not what is true.
AiIntelAssessment assessAiIntel(const AiIntelState& state, std::uint64_t claim, std::uint8_t topic, std::uint64_t authorizedTopics, std::uint32_t now, std::uint16_t threshold = 600);
inline bool aiIntelNeedsVerification(const AiIntelAssessment& a) { return a.status == AiIntelStatus::Unknown || a.status == AiIntelStatus::Disputed; }

// ---- Dialogues ----

// Choice IDs and topic mappings are authored by the existing narrative owner.
// This policy neither stores dialogue graphs nor generates or reveals text.
inline constexpr std::size_t aiDialogueLimit=128;

struct AiDialogueContext {
    std::uint64_t conversation{},turn{},listenerIdentity{},knownTopics{},disclosureTopics{};
    std::uint16_t trust{},affinity{500},fear{};
};

struct AiDialogueOption {
    std::uint64_t choice{},requiredTopics{},disclosedTopics{};
    std::uint32_t memoryTopic{};
    std::uint16_t minimumTrust{},minimumConfidence{};
    std::int32_t priority{};
    std::int16_t trustWeight{},affinityWeight{},fearWeight{},memoryWeight{};
    std::array<std::int16_t,aiTraitCount> traitWeights{};
    std::array<std::int16_t,aiAffectCount> affectWeights{};
    bool eligible{},allowReportedMemory{};
};

enum class AiDialogueStatus:std::uint8_t {Invalid,BudgetExceeded,NoChoice,Chosen};

struct AiDialogueChoice {
    AiDialogueStatus status{AiDialogueStatus::Invalid};
    std::uint64_t choice{},disclosedTopics{};
    std::int64_t score{};
    std::uint32_t work{};
};

bool validAiDialogueContext(const AiDialogueContext& context);
AiDialogueChoice chooseAiDialogue(const AiDialogueContext& context, const AiPersonality* personality, const AiMemory* memory, std::span<const AiDialogueOption> options, std::uint64_t now,
                                  std::uint32_t budget);

// ---- Stories ----

// Detached semantic evidence, never live Entity handles or a second event bus.
// Each event is projected from the existing trusted owner event stream.
inline constexpr std::size_t aiStoryEventLimit=128,aiStoryRuleLimit=64;

enum class AiStoryTarget:std::uint8_t {Scene,Quest};

struct AiStoryEvent {
    std::uint64_t id{},subject{},object{};
    std::uint32_t tick{},kind{};
    std::uint16_t intensity{}; // owner normalized 0..1000
};

struct AiStoryRule {
    std::uint32_t id{},triggerKind{},precedingKind{},windowTicks{600},cooldownTicks{600};
    std::uint16_t minimumCount{1},minimumIntensity{};
    AiStoryTarget target{AiStoryTarget::Scene};
    std::uint64_t targetId{};
    std::int32_t priority{};
    std::uint32_t memoryTopic{};
    std::int16_t memoryWeight{},relationshipWeight{};
};

struct AiStoryAttempt {std::uint32_t rule{},tick{};std::uint64_t event{};};

struct AiStoryHistory {
    std::uint64_t revision{},lastEvent{};
    std::uint32_t lastTick{};
    std::vector<AiStoryEvent> events;
    std::vector<AiStoryAttempt> attempts; // sorted rule ID; no eviction of replay watermark
};

enum class AiStoryStatus:std::uint8_t {Invalid,BudgetExceeded,NoOpportunity,Chosen};

struct AiStoryOpportunity {
    AiStoryStatus status{AiStoryStatus::Invalid};
    std::uint32_t rule{},work{};
    std::uint64_t event{},subject{},object{},targetId{};
    AiStoryTarget target{AiStoryTarget::Scene};
    std::int64_t score{};
};

bool validAiStoryHistory(const AiStoryHistory& history);
bool appendAiStoryEvents(AiStoryHistory& history, std::uint64_t revision, std::span<const AiStoryEvent> batch, std::uint32_t now);
bool validAiStoryRule(const AiStoryRule& rule);
// `admit` gets rule*256+event, places in the lists, and gives how the two are to each other, or kAiStoryDenied.
inline constexpr std::int64_t kAiStoryDenied = -1000000;
AiStoryOpportunity chooseAiStory(const AiStoryHistory& history, std::span<const AiStoryRule> rules, const AiMemory* memory, std::uint32_t now, std::uint32_t budget, fledge::Asked admit);
// `admit(rule, event)` gives -1000 to 1000, or nothing for what may not be.
template <class Admit>
AiStoryOpportunity chooseAiStory(const AiStoryHistory& history, std::span<const AiStoryRule> rules, const AiMemory* memory, std::uint32_t now, std::uint32_t budget, Admit admit) {
    auto ask = [&](std::int64_t at) -> std::int64_t {
        const auto relation = admit(rules[std::size_t(at / 256)], history.events[std::size_t(at % 256)]);
        if (!relation) return kAiStoryDenied;
        return *relation == kAiStoryDenied ? kAiStoryDenied - 1 : std::int64_t(*relation);
    };
    return chooseAiStory(history, rules, memory, now, budget, fledge::asked(ask));
}
// The story was offered, whether it was taken or not: only a new event brings it again.
bool noteAiStoryAttempt(AiStoryHistory& history, std::uint64_t revision, const AiStoryOpportunity& proposal, std::uint32_t now);

// ---- Forecasts ----

// Prediction uses only the actor's authorized historical evidence. Topic
// mappings are project-defined observed response labels, not hidden actions.
// Unknown is an explicit probability bucket; no evidence implies 100% unknown.
inline constexpr std::size_t aiResponseLimit=32;

struct AiResponseTopic {std::uint32_t topic{},response{};};

struct AiResponseChance {std::uint32_t response{},permille{};};

struct AiResponseForecast {
    bool valid{};
    std::uint32_t unknownPermille{1000},samples{};
    std::vector<AiResponseChance> responses;
};

// Conditional, project-authored future transitions over the existing Boolean
// fact vocabulary. They never run a real command or mutate the live world.
// Each candidate supplies an explicit complete probability distribution;
// an unknown branch must be included if uncertainty is not otherwise modeled.
inline constexpr std::size_t aiForecastCandidateLimit=32,aiForecastScenarioLimit=16,
    aiForecastHorizonLimit=8,aiForecastUtilityLimit=64;

struct AiForecastStep {
    AiCondition requiresFacts{};
    AiFacts set{},clear{};
    std::int32_t utilityDelta{};
};

struct AiForecastScenario {
    std::uint32_t id{},permille{};
    std::vector<AiForecastStep> steps;
    std::int32_t terminalAdjustment{};
};

struct AiForecastCandidate {
    AiAction action;
    std::vector<AiForecastScenario> scenarios;
    bool eligible{};
};

struct AiForecastUtility {AiCondition condition;std::int32_t utility{};};

enum class AiForecastStatus : std::uint8_t { Invalid, BudgetExceeded, Complete };

struct AiForecastRank {
    std::uint32_t action{};
    std::int64_t expectedMilli{},worstUtility{},riskAdjustedMilli{};
    std::uint32_t downsidePermille{};
};

struct AiForecastResult {
    AiForecastStatus status{AiForecastStatus::Invalid};
    std::vector<AiForecastRank> ranked;
    std::uint32_t work{};
};

// What to expect of somebody after what is remembered. `topics` by rising topics, each response once.
AiResponseForecast estimateAiResponses(const AiMemory& memory, std::uint64_t subject, std::span<const AiResponseTopic> topics, std::uint64_t now, std::uint32_t unknownWeight = 1000,
                                       bool allowReports = false);
inline bool validAiForecastValue(std::int32_t x) { return x >= -1000000 && x <= 1000000; }
AiForecastResult forecastAiActions(AiFacts initial, std::span<const AiForecastCandidate> candidates, std::span<const AiForecastUtility> utilities, std::uint16_t riskAversion,
                                   std::int32_t downsideThreshold, std::uint32_t budget);

// ---- Looking back ----

// Retrospective comparison of predictions actually available at decision
// time. A hypothetical alternative is not an observed outcome or a reward.
// No live-world rollback, cloning, hidden facts or post-hoc scenario fitting.
inline constexpr std::size_t aiReflectionLimit=16;

inline constexpr std::int64_t aiReflectionUtilityLimit=4400000000000LL;

struct AiReflectionDecision {
    std::uint64_t receipt{},context{},model{};
    std::uint32_t tick{};
    AiForecastRank chosen{},alternative{};
};

struct AiReflectionOutcome {
    AiReflectionDecision decision;
    std::uint32_t tick{};
    std::int64_t actualMilli{};
};

struct AiReflectionConfig {
    std::uint16_t capacity{8};
    std::uint32_t timeoutTicks{600};
};

struct AiReflectionState {
    AiReflectionConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t lastTick{};
    std::optional<AiReflectionDecision> pending;
    std::vector<AiReflectionOutcome> history;
};

struct AiReflectionSummary {
    std::uint32_t action{},samples{},comparisons{};
    std::int64_t meanActualMilli{},meanForecastErrorMilli{},meanAbsForecastErrorMilli{},
        meanModeledRiskRegretMilli{};
};

inline constexpr std::uint32_t aiReflectionCredits=512;

bool validAiReflection(const AiReflectionState& state);
bool beginAiReflection(AiReflectionState& state, std::uint64_t revision, std::uint64_t receipt, std::uint64_t context, std::uint64_t model, std::uint32_t tick, std::uint32_t action,
                       std::span<const AiForecastRank> ranked);
bool finishAiReflection(AiReflectionState& state, std::uint64_t revision, std::uint64_t receipt, std::uint32_t tick, std::int64_t actualMilli);
bool expireAiReflection(AiReflectionState& state, std::uint64_t revision, std::uint32_t tick);
std::optional<std::vector<AiReflectionSummary>> summarizeAiReflection(const AiReflectionState& state, std::uint64_t context, std::uint64_t model, std::uint32_t budget);
std::int32_t aiReflectionUtilityPenalty(const AiReflectionSummary& summary, std::int32_t scaleMilli, std::uint16_t weight, std::uint32_t minimumComparisons);

// ---- The budget of thinking ----

// One admission per channel on each scheduled actor. Blackboard expiry and
// SOCIETY propagation are mandatory lifecycle stages, not decision channels.
enum class AiChannel : std::uint8_t { Planning, Environment, Influence, Director, Learned, Social, Negotiation, Motivation, Group, Prediction, Dialogue, Story, Intelligence, Organization, Culture, Counterfactual, Creativity, LlmBridge, Evolution, Count };
inline constexpr std::size_t aiChannelCount=static_cast<std::size_t>(AiChannel::Count);
inline constexpr std::size_t aiLegacyChannelCount=7;
inline constexpr std::uint32_t aiLegacyChannels=(std::uint32_t{1}<<aiLegacyChannelCount)-1;
inline constexpr std::uint32_t aiAllChannels=(std::uint32_t{1}<<aiChannelCount)-1;
inline constexpr std::uint32_t aiChannelBit(AiChannel channel) {
    const auto i=static_cast<std::uint8_t>(channel);
    return i<aiChannelCount?std::uint32_t{1}<<i:0;
}
inline constexpr bool aiExecutableChannel(AiChannel channel) {
    return aiChannelBit(channel) && channel!=AiChannel::Environment && channel!=AiChannel::Influence &&
        channel!=AiChannel::Motivation && channel!=AiChannel::Group && channel!=AiChannel::Prediction && channel!=AiChannel::Intelligence && channel!=AiChannel::Culture && channel!=AiChannel::Counterfactual && channel!=AiChannel::Creativity && channel!=AiChannel::LlmBridge && channel!=AiChannel::Evolution;
}
struct AiSharedBudgetConfig {
    std::uint32_t tickCredits{65536},desiredPeriod{1};
    std::array<std::uint32_t,aiChannelCount> caps{4096,256,4352,1,32,128,256,0,0,0,0,0,0,0,0,0,0,0,0};
    bool operator==(const AiSharedBudgetConfig&) const=default;
};
// The work that a turn of one character may take, the same for all.
std::optional<std::uint32_t> aiVisitCredits(const AiSharedBudgetConfig& config);
struct AiChannelGrant {
    std::uint64_t entity{};
    std::uint32_t allowed{},used{};
};
bool consumeAiGrant(AiChannelGrant& grant, const AiSharedBudgetConfig& config, AiChannel channel, std::uint32_t credits);
inline bool validAiGrant(const AiChannelGrant& g) { return g.allowed && !(g.allowed & ~aiAllChannels) && !(g.used & ~g.allowed); }

// The same action gate handles proposals of any channel without narrowing
// stable 64-bit offer/action IDs. One attempted commit per actor/revision/tick.
struct AiActionRevision {std::uint32_t tick{};std::uint64_t revision{};};
struct AiDispatchStamp {std::uint32_t tick{};std::uint64_t revision{};bool consumed{};};
struct AiChannelProposal {
    AiChannel channel{AiChannel::Planning};
    std::uint64_t action{};
    AiActionRevision observed{};
};
enum class AiChannelAdmission : std::uint8_t { Accepted, Stale, Duplicate, Refused };
template<class Commit>
AiChannelAdmission admitAiChannelProposal(AiDispatchStamp& stamp,
    const AiChannelProposal& p,AiActionRevision current,Commit commit) {
    if (!aiExecutableChannel(p.channel) || !p.action || p.observed.tick!=current.tick ||
        p.observed.revision!=current.revision) return AiChannelAdmission::Stale;
    if (stamp.consumed && (current.tick<=stamp.tick || current.revision<=stamp.revision))
        return AiChannelAdmission::Duplicate;
    stamp={current.tick,current.revision,true};
    return commit(p.channel,p.action)?AiChannelAdmission::Accepted:AiChannelAdmission::Refused;
}

// ---- What a group knows, places and influence ----

// Explicitly shared decision memory, not a second perception or inventory owner.
// One revision per accepted mutation; zero is the initial board revision.
struct AiBlackboardValue {
    std::int64_t value{};
    std::uint64_t expiresAt{}; // zero = permanent; exclusive expiry
};

struct AiBlackboard {
    std::uint64_t revision{};
    std::map<std::uint32_t,AiBlackboardValue> values;
};

inline constexpr std::size_t aiBlackboardCapacity=128;

enum class AiQueryStatus : std::uint8_t { Complete, Invalid, BudgetExceeded };

// Candidates and measurements are owner-produced, visibility-filtered snapshots.
// No new spatial index, LOS or path solver lives here.
struct AiQueryCandidate {
    std::uint64_t id{}, tags{};
    std::int32_t pathCost{}, exposure{}, utility{};
    bool reachable{};
};

struct AiQueryConfig {
    std::uint64_t requiredTags{}, excludedTags{};
    std::int32_t maxPathCost{1000000}, maxExposure{1000000};
    std::int32_t pathWeight{1}, exposureWeight{1}, utilityWeight{1};
};

struct AiRankedCandidate {
    std::uint64_t id{};
    std::int64_t score{};
    bool operator==(const AiRankedCandidate&) const=default;
};

struct AiQueryResult {
    AiQueryStatus status{AiQueryStatus::Invalid};
    std::vector<AiRankedCandidate> ranked;
};

// Influence is a derived snapshot over the owner's arbitrary graph/grid cells.
// A link is a measured distance/cost from a visible source to a cell. Missing
// links contribute zero. Supply zero-cost self links explicitly if needed.
struct AiInfluenceSource {std::uint64_t id{};std::int32_t strength{};std::uint32_t falloff{};};

struct AiInfluenceLink {std::uint64_t source{}, cell{};std::uint32_t cost{};};

struct AiInfluenceResult {
    AiQueryStatus status{AiQueryStatus::Invalid};
    std::map<std::uint64_t,std::int64_t> values;
};

bool validBlackboard(const AiBlackboard& board);
std::optional<std::int64_t> readBlackboard(const AiBlackboard& board, std::uint32_t key, std::uint64_t now);
bool writeBlackboard(AiBlackboard& board, std::uint64_t revision, std::uint32_t key, AiBlackboardValue value, std::uint64_t now);
bool eraseBlackboard(AiBlackboard& board, std::uint64_t revision, std::uint32_t key);
bool expireBlackboard(AiBlackboard& board, std::uint64_t now);
AiQueryResult rankEnvironment(std::span<const AiQueryCandidate> candidates, const AiQueryConfig& config, std::size_t budget, std::size_t top);
AiInfluenceResult buildInfluence(std::span<const AiInfluenceSource> sources, std::span<const AiInfluenceLink> links, std::size_t budget);

} // namespace nemi::lib

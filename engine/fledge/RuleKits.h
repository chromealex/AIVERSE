#pragma once
// Small kits of rules for strategy, card, factory, music and roguelike games. Each keeps its state in plain data that games save
// (nemilib/strategy/Persistence.h); commands carry numbers that have to grow, and a wrong one changes nothing. The rules are in
// turn_order.fdg, card_stack.fdg, factory.fdg, rhythm.fdg and room_run.fdg. nemilib/strategy/*.h bring them to games.
#include "engine/core/progression/Progression.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace nemi::lib {

struct Ingredient { size_t resource; int64_t amount; };
// Takes the whole recipe from the stock, or nothing. The same resource may be there several times.
bool consume(std::span<int64_t> stock, std::span<const Ingredient> recipe);

} // namespace nemi::lib

namespace nemi::lib::strategy {

// ---------------------------------------------------------------- turns
struct TurnActor { int64_t id = 0; int32_t owner = 0, initiative = 0, maxAp = 0, ap = 0; bool alive = true; bool operator==(const TurnActor&) const = default; };
struct TurnAction { uint64_t sequence = 0; int64_t actor = 0, target = 0; int32_t kind = 0, cost = 0; bool reaction = false; bool operator==(const TurnAction&) const = default; };
struct TurnState {
    std::map<int64_t, TurnActor> actors;
    std::vector<int64_t> order;
    std::vector<TurnAction> pending;
    uint64_t round = 1, lastSequence = 0;
    size_t cursor = 0;
    bool operator==(const TurnState&) const = default;
};
bool valid(const TurnState& s);
std::optional<TurnState> beginTurns(const std::vector<TurnActor>& actors);
int64_t activeActor(const TurnState& s); // 0 if it died
// `authorize` checks what only the game knows: the kind, the range, and whether others may react now. Points are paid at once and do
// not come back.
bool queueAction(TurnState& s, int32_t player, TurnAction action, const std::function<bool(const TurnState&, const TurnAction&)>& authorize);
// The last one first, so that reactions to reactions work. Only the game carries it out.
std::optional<TurnAction> resolveAction(TurnState& s);
bool endTurn(TurnState& s, int32_t player);

// ---------------------------------------------------------------- cards
enum class CardZone : uint8_t { Deck, Hand, Board, Discard, Exile };
enum class CardEffectKind : uint8_t { Damage, Guard, Heal, Energy, Draw };
struct CardEffect { CardEffectKind kind = CardEffectKind::Damage; int32_t amount = 0; bool targetOpponent = true; bool operator==(const CardEffect&) const = default; };
struct CardRule { int32_t id = 0, cost = 0; bool instant = false, permanent = false; std::vector<CardEffect> effects; };
using CardRules = std::map<int32_t, CardRule>;
struct CardInstance { uint64_t id = 0; int32_t definition = 0, owner = 0; bool operator==(const CardInstance&) const = default; };
struct CardSeat {
    int32_t health = 30, guard = 0, energy = 3;
    std::array<std::vector<uint64_t>, 5> zones; // by CardZone, the top last
    bool operator==(const CardSeat&) const = default;
};
struct CardFrame { uint64_t card = 0; int32_t caster = 0, target = 0; bool operator==(const CardFrame&) const = default; };
struct CardState {
    std::vector<CardSeat> seats;
    std::map<uint64_t, CardInstance> cards;
    std::vector<CardFrame> stack;
    int32_t active = 0, priority = 0, passes = 0;
    uint64_t turn = 1, lastCommand = 0;
    bool operator==(const CardState&) const = default;
};
bool valid(const CardRules& rules);
bool valid(const CardState& s);
bool compatible(const CardRules& rules, const CardState& state);
std::optional<CardState> makeCards(const CardRules& rules, const std::vector<std::vector<int32_t>>& decks, int32_t hand = 5);
// Before the hands are dealt. draw(n) gives 0 to n-1; anything else and nothing changes.
bool shuffleDeck(CardState& s, int32_t player, const std::function<int64_t(uint32_t)>& draw);
bool playCard(const CardRules& rules, CardState& s, int32_t player, uint64_t card, int32_t target, uint64_t command);
// When all have passed in a row, the top card of the stack takes effect.
bool passCards(const CardRules& rules, CardState& s, int32_t player, uint64_t command);
bool nextCardTurn(CardState& s, int32_t player, uint64_t command, int32_t energy = 3);
struct CardSeatView { int32_t health = 0, guard = 0, energy = 0; size_t deckCount = 0, handCount = 0; std::vector<CardInstance> hand, board, discard, exile; };
struct CardView { std::vector<CardSeatView> seats; std::vector<CardInstance> stack; int32_t active = 0, priority = 0; };
// What a player, or a spectator (-1), may know: nothing about decks and the hands of others.
std::optional<CardView> cardView(const CardState& s, int32_t viewer = -1);

// ---------------------------------------------------------------- factories
struct FactoryNode { int64_t id = 0; std::vector<int64_t> stock, capacity; bool operator==(const FactoryNode&) const = default; };
struct FactoryRecipe { int64_t node = 0; std::vector<Ingredient> inputs, outputs; };
struct FactoryLink { int64_t id = 0, from = 0, to = 0; size_t resource = 0; int64_t rate = 0; };
struct FactoryState { uint64_t tick = 0; std::map<int64_t, FactoryNode> nodes; bool operator==(const FactoryState&) const = default; };
struct FactoryRules { std::vector<FactoryRecipe> recipes; std::vector<FactoryLink> links; }; // recipes by node, links by id
bool valid(const FactoryState& s);
bool compatible(const FactoryRules& rules, const FactoryState& s);
// Every node makes its recipe once, then links carry goods one node further. What arrives cannot leave in the same tick.
bool stepFactory(const FactoryRules& rules, FactoryState& state, uint64_t tick);

// ---------------------------------------------------------------- rhythm; all times are whole microseconds
inline constexpr int64_t kRhythmHorizon = 86400000000LL; // 24 hours
struct TempoPoint { int64_t pulse = 0, usPerQuarter = 500000; };
struct TempoMap { int64_t ppq = 480; std::vector<TempoPoint> points; };
std::optional<int64_t> pulseTime(const TempoMap& map, int64_t pulse);
struct RhythmNote { uint32_t lane = 0; int64_t start = 0, end = 0; }; // equal for a tap
struct RhythmChart { uint32_t lanes = 4; int64_t perfect = 25000, good = 80000; std::vector<RhythmNote> notes; };
enum class Judgement : uint8_t { Pending, Holding, Perfect, Good, Miss };
struct RhythmState {
    int64_t time = -1000000, calibration = 0;
    uint64_t lastCommand = 0, score = 0;
    uint32_t combo = 0, maxCombo = 0;
    std::vector<uint8_t> held;
    std::vector<Judgement> results, heads;
    bool operator==(const RhythmState&) const = default;
};
bool valid(const RhythmChart& c);
bool valid(const RhythmState& s);
bool compatible(const RhythmChart& c, const RhythmState& s);
std::optional<RhythmState> beginRhythm(const RhythmChart& c, int64_t calibration = 0);
bool advanceRhythm(const RhythmChart& c, RhythmState& s, int64_t now);
// The time of the audio clock when the key moved; the calibration is taken off here. Give all of them before advancing beyond.
bool rhythmInput(const RhythmChart& c, RhythmState& s, uint32_t lane, bool down, int64_t timestamp, uint64_t sequence);

// ---------------------------------------------------------------- runs through a map of rooms
struct RunEncounter { int64_t id = 0, weight = 0; uint32_t cost = 0; };
struct RunConfig {
    std::vector<uint32_t> widths, budgets; // rooms of each layer and the cost of all their encounters
    std::vector<RunEncounter> encounters;
    std::vector<Weighted> rewards;
    uint32_t offerCount = 3;
};
struct RunRoom {
    uint32_t layer = 0, cost = 0;
    int64_t encounter = 0;
    std::vector<int64_t> offers;
    bool operator==(const RunRoom&) const = default;
};
enum class RunPhase : uint8_t { Encounter, Reward, Travel, Completed, Failed };
struct RunState {
    std::vector<RunRoom> rooms;
    std::vector<std::vector<uint32_t>> edges;
    std::vector<uint32_t> path;
    std::map<uint32_t, int64_t> claims;
    RunPhase phase = RunPhase::Encounter;
    uint64_t lastCommand = 0;
    bool operator==(const RunState&) const = default;
};
bool valid(const RunConfig& c);
bool valid(const RunState& s);
// draw(n) gives 1 to n; anything else and there is no run.
std::optional<RunState> generateRun(const RunConfig& c, const std::function<int64_t(int64_t)>& draw);
bool finishRunRoom(RunState& s, bool won, uint64_t sequence);
// `grant` puts the reward into the inventory at once, or gives false and changes nothing.
bool claimRunReward(RunState& s, int64_t reward, uint64_t sequence, const std::function<bool(int64_t)>& grant);
bool travelRun(RunState& s, uint32_t room, uint64_t sequence);

} // namespace nemi::lib::strategy

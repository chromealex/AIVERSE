#pragma once
// A card game for 2 to 4 players with units, spells and instants: shuffled decks, a first exchange of cards, phases, fights, a stack
// where every player may answer, and hands that others do not see. The rules are in card_game.fdg, the player for the computer in
// card_bot.fdg; cards and variants of the rules are data (card_library.fdg). Randomness is only in shuffles, from the Random of the
// caller. Commands carry numbers that have to grow; a wrong one gives nothing and changes nothing.
// nemilib/mechanics/CardGame*.h and nemilib/bots/CardBot.h bring it to games.
#include "RuleKits.h"
#include "engine/core/Random.h"
#include <compare>
#include <string>

namespace nemi {
class Json; // engine/data/Json.h
}

namespace nemi::lib::mechanics {

enum class CardGameZone : uint8_t { Deck, Hand, Board, Discard, Exile, Stack };
static_assert(uint8_t(CardGameZone::Exile) == uint8_t(strategy::CardZone::Exile) && uint8_t(CardGameZone::Hand) == uint8_t(strategy::CardZone::Hand));
inline std::optional<strategy::CardZone> cardRuntimeZone(CardGameZone z) {
    if (z == CardGameZone::Stack) return std::nullopt;
    return strategy::CardZone(uint8_t(z));
}

inline constexpr int32_t kCardMaxSeats = 4, kCardValueLimit = 1000000, kCardNoWinner = -1, kCardDraw = -2;
inline constexpr size_t kCardMaxDefs = 1024, kCardMaxEffects = 8, kCardMaxDeck = 200, kCardMaxStack = 32, kCardMaxHand = 20, kCardMaxBoard = 12, kCardMaxActions = 4096;
inline constexpr uint32_t kCardMaxMulliganEnumerated = 10; // up to this hand every choice of an exchange is listed
inline constexpr uint8_t kCardPublic = 0xFF;               // every seat and spectators see it

enum class CardKind : uint8_t { Unit, Spell, Instant };
enum class CardTarget : uint8_t { None, Player, Unit, Character, StackItem };
enum class CardSide : uint8_t { Any, Enemy, Friendly };
enum class CardEffectOp : uint8_t { Damage, Heal, Draw, Energy, Buff, Counter, Reveal, Mill };
enum class CardEffectTo : uint8_t { Target, Controller, Opponents, EnemyUnits, FriendlyUnits };
struct CardEffectDef { CardEffectOp op = CardEffectOp::Damage; int32_t amount = 0; CardEffectTo to = CardEffectTo::Target; bool operator==(const CardEffectDef&) const = default; };
struct CardDef {
    int64_t id = 0;
    std::string name; // a key of the texts of the game
    CardKind kind = CardKind::Spell;
    int32_t cost = 0, power = 0, health = 0;
    CardTarget target = CardTarget::None;
    CardSide side = CardSide::Any;
    bool guard = false, rush = false; // guard: others of the seat cannot be attacked; rush: it attacks in the turn when it comes
    std::vector<CardEffectDef> effects;
    bool operator==(const CardDef&) const = default;
};
enum class CardMulligan : uint8_t { None, Partial, Full };
struct CardRules { // turns count from 1, those of all players
    int32_t seats = 2, startingHand = 4, maxHand = 10, startingHealth = 20, energyStart = 1, energyGain = 1, energyMax = 10, drawPerTurn = 1, boardLimit = 6, turnLimit = 60, mulliganPenalty = 0;
    int32_t deckMin = 1, deckMax = 60;
    bool firstPlayerSkipsDraw = true, fatigue = true, separateCombat = false, unitsAttackImmediately = false;
    CardMulligan mulligan = CardMulligan::Partial;
    bool operator==(const CardRules&) const = default;
};
struct CardLibrary { CardRules rules; std::map<int64_t, CardDef> cards; bool operator==(const CardLibrary&) const = default; };
// What is wrong, as "cards.<path>: ..."; nothing for a library that works.
std::vector<std::string> cardLibraryErrors(const CardLibrary& lib);
bool valid(const CardLibrary& lib);

// ---------------------------------------------------------------- the state
enum class CardPhase : uint8_t { Mulligan, Main, Combat, GameOver };
enum class CardStackKind : uint8_t { Card, Attack };
enum class CardTargetType : uint8_t { None, Player, Unit, Stack };
struct CardTargetRef { CardTargetType type = CardTargetType::None; uint32_t value = 0; bool operator==(const CardTargetRef&) const = default; auto operator<=>(const CardTargetRef&) const = default; }; // a seat, a card or an item of the stack
struct CardGameCard {
    uint32_t id = 0;
    int64_t def = 0;
    int32_t owner = 0;
    CardGameZone zone = CardGameZone::Deck;
    uint8_t known = 0;             // bits of the seats that may know it in a deck or a hand
    int32_t damage = 0, bonus = 0; // of a unit on the board
    bool exhausted = false;
    bool operator==(const CardGameCard&) const = default;
};
struct CardGameSeat {
    int32_t health = 0, energy = 0, maxEnergy = 0, fatigue = 0, turnsTaken = 0;
    bool eliminated = false, mulliganed = false;
    std::vector<uint32_t> deck, hand, board, discard, exile; // the top last
    bool operator==(const CardGameSeat&) const = default;
};
struct CardStackItem { uint32_t id = 0; CardStackKind kind = CardStackKind::Card; uint32_t source = 0; int32_t controller = 0; CardTargetRef target; bool operator==(const CardStackItem&) const = default; };
struct CardGameState {
    std::vector<CardGameSeat> seats;
    std::map<uint32_t, CardGameCard> cards;
    std::vector<CardStackItem> stack;
    CardPhase phase = CardPhase::Mulligan;
    uint32_t turn = 0, nextStackId = 1;
    int32_t active = 0, priority = 0, passes = 0, winner = kCardNoWinner;
    uint64_t lastCommand = 0;
    bool operator==(const CardGameState&) const = default;
};
enum class CardActionKind : uint8_t { Pass, Mulligan, Play, Attack };
struct CardAction { CardActionKind kind = CardActionKind::Pass; uint32_t card = 0; CardTargetRef target; uint32_t replaceMask = 0; bool operator==(const CardAction&) const = default; auto operator<=>(const CardAction&) const = default; };
struct CardCommand { uint64_t seq = 0; int32_t player = 0; CardAction action; };
enum class CardEventKind : uint8_t {
    Shuffled, Drew, Burned, Fatigue, Mulligan, TurnStarted, PhaseChanged, PriorityPassed, Played, Attacked, Resolved, Fizzled, Countered,
    Damaged, Healed, Buffed, EnergyGained, Revealed, Milled, UnitDied, PlayerEliminated, GameOver
};
// Only the seats of `visible` may know card and def: use cardEventsFor before sending.
struct CardEvent {
    CardEventKind kind = CardEventKind::Shuffled;
    int32_t player = -1;
    uint32_t card = 0;
    int64_t def = 0;
    CardTargetRef target;
    int32_t value = 0;
    uint8_t visible = kCardPublic;
    bool operator==(const CardEvent&) const = default;
};
struct CardStepReport { std::vector<CardEvent> events; };
struct CardSetupResult { CardGameState state; std::vector<CardEvent> events; };

bool valid(const CardGameState& s);
bool cardStateCompatible(const CardLibrary& lib, const CardGameState& s);
inline int32_t cardPower(const CardLibrary& lib, const CardGameCard& c) { return lib.cards.at(c.def).power + c.bonus; }
inline int32_t cardHealth(const CardLibrary& lib, const CardGameCard& c) { return lib.cards.at(c.def).health + c.bonus - c.damage; }

// ---------------------------------------------------------------- what one seat, or a spectator (-1), may know
struct CardViewCard { uint32_t id = 0; int64_t def = 0; int32_t owner = 0, power = 0, health = 0; bool exhausted = false; bool operator==(const CardViewCard&) const = default; };
struct CardSeatView {
    int32_t health = 0, energy = 0, maxEnergy = 0, fatigue = 0;
    bool eliminated = false, mulliganed = false;
    uint32_t deckCount = 0, handCount = 0;
    std::vector<CardViewCard> hand, board, discard, exile; // of the hand only what this viewer may see
    bool operator==(const CardSeatView&) const = default;
};
struct CardStackView { uint32_t id = 0; CardStackKind kind = CardStackKind::Card; CardViewCard source; int32_t controller = 0; CardTargetRef target; bool operator==(const CardStackView&) const = default; };
struct CardGameView {
    int32_t viewer = -1;
    CardPhase phase = CardPhase::Mulligan;
    uint32_t turn = 0;
    int32_t active = 0, priority = 0, passes = 0, winner = kCardNoWinner;
    std::vector<CardSeatView> seats;
    std::vector<CardStackView> stack;
    bool operator==(const CardGameView&) const = default;
};
std::optional<CardGameView> cardViewFor(const CardLibrary& lib, const CardGameState& s, int32_t viewer);
std::vector<CardEvent> cardEventsFor(const std::vector<CardEvent>& events, int32_t viewer);

// All that a seat may do now, ascending. From the view alone, so that nothing hidden can show in it.
std::vector<CardAction> cardLegalActions(const CardLibrary& lib, const CardGameView& v);
std::vector<CardAction> cardLegalActions(const CardLibrary& lib, const CardGameState& s, int32_t player);

// Shuffles every deck in the order of the seats, deals, and opens the exchange or the first turn.
std::optional<CardSetupResult> cardGameSetup(const CardLibrary& lib, const std::vector<std::vector<int64_t>>& decks, int32_t firstPlayer, Random& rng);
// The command must come from the seat that has the priority and be one of its cardLegalActions.
std::optional<CardStepReport> stepCardGame(const CardLibrary& lib, CardGameState& state, const CardCommand& cmd, Random& rng);

// From JSON files, as examples/libraries/mechanics/cards-turns/duel.json; throw JsonError with the place. What `rules` of the file does
// not name comes from `defaults`. In CardLibrary.cpp, so that the rules do without Json.
CardLibrary readCardLibrary(const Json& root, const CardRules& defaults = {});
std::vector<std::vector<int64_t>> readCardDecks(const Json& root, const CardLibrary& lib); // one for each seat

} // namespace nemi::lib::mechanics

namespace nemi::lib::bots {

struct CardBotConfig {
    uint32_t nodeBudget = 256, depth = 2; // actions tried in one decision, and own actions in a row (1 to 4)
    int32_t healthWeight = 10, powerWeight = 6, toughnessWeight = 4, handWeight = 3;
    int32_t mulliganCostAbove = 3; // dearer cards go back in the exchange
    bool operator==(const CardBotConfig&) const = default;
};
bool valid(const CardBotConfig& c);
struct CardBotChoice { mechanics::CardAction action; int64_t score = 0; uint32_t nodes = 0; };
// The game that shows just this view: hidden cards are not there.
std::optional<mechanics::CardGameState> cardStateFromView(const mechanics::CardLibrary& lib, const mechanics::CardGameView& v);
int64_t cardEvaluate(const mechanics::CardLibrary& lib, const mechanics::CardGameState& s, int32_t seat, const CardBotConfig& c);
// Tries its actions with the real rules while the others pass. The same view always gives the same choice.
std::optional<CardBotChoice> cardBotChoose(const mechanics::CardLibrary& lib, const mechanics::CardGameView& view, const CardBotConfig& cfg = {});

} // namespace nemi::lib::bots

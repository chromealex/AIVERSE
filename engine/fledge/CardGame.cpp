#include "CardGame.h"
#include "CardRows.h"
#include "RandomCall.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

static_assert(sizeof(CardAction) == 20);

namespace {

using Row = std::vector<int64_t>;
Items list(const Row& row) { return items(std::span<const int64_t>(row)); }

// Writes numbers one after the other into a row that is long enough.
struct Put {
    int64_t* at;
    template <class... T> void operator()(const T&... x) { ((*at++ = int64_t(x)), ...); }
};
template <class T> T take(const int64_t*& at) { return T(*at++); }
template <> bool take<bool>(const int64_t*& at) { return *at++ != 0; }
std::vector<uint32_t> takeAll(const int64_t*& at) {
    const size_t n = take<size_t>(at);
    const std::vector<uint32_t> out(at, at + n);
    at += n;
    return out;
}

// The rows of card_game.fdg: `read` and `put` there.
Row& rowOf(const CardGameState& s) {
    static thread_local Row out;
    if (s.seats.size() > 1000 || s.stack.size() > 1000 || s.cards.size() > 100000) {
        out.assign(11, 0); // no game is as large
        return out;
    }
    size_t size = 11 + s.cards.size() * 8 + s.seats.size() * 12 + s.stack.size() * 6;
    for (const CardGameSeat& p : s.seats) size += p.deck.size() + p.hand.size() + p.board.size() + p.discard.size() + p.exile.size();
    out.resize(size);
    Put put{out.data()};
    put(s.seats.size(), s.cards.size(), s.stack.size(), s.phase, s.active, s.priority, s.passes, s.winner, s.turn, s.nextStackId, s.lastCommand);
    for (const auto& [id, c] : s.cards) put(id == c.id ? id : 0, c.def, c.owner, c.zone, c.known, c.damage, c.bonus, c.exhausted);
    for (const CardGameSeat& p : s.seats) {
        put(p.health, p.energy, p.maxEnergy, p.fatigue, p.turnsTaken, p.eliminated, p.mulliganed);
        for (const auto* zone : {&p.deck, &p.hand, &p.board, &p.discard, &p.exile}) {
            put(zone->size());
            put.at = std::copy(zone->begin(), zone->end(), put.at);
        }
    }
    for (const CardStackItem& f : s.stack) put(f.id, f.kind, f.source, f.controller, f.target.type, f.target.value);
    return out;
}

void takeState(const int64_t*& at, CardGameState& s) {
    s.seats.resize(take<size_t>(at));
    const size_t cards = take<size_t>(at);
    s.stack.resize(take<size_t>(at));
    s.phase = take<CardPhase>(at);
    s.active = take<int32_t>(at);
    s.priority = take<int32_t>(at);
    s.passes = take<int32_t>(at);
    s.winner = take<int32_t>(at);
    s.turn = take<uint32_t>(at);
    s.nextStackId = take<uint32_t>(at);
    s.lastCommand = take<uint64_t>(at);
    const bool fresh = s.cards.size() != cards; // a step keeps the cards
    if (fresh) s.cards.clear();
    auto known = s.cards.begin();
    for (size_t i = 0; i < cards; ++i, at += 8) {
        CardGameCard c{uint32_t(at[0]), at[1], int32_t(at[2]), CardGameZone(at[3]), uint8_t(at[4]), int32_t(at[5]), int32_t(at[6]), at[7] != 0};
        if (fresh) s.cards.emplace_hint(s.cards.end(), c.id, c);
        else (known++)->second = c;
    }
    for (CardGameSeat& p : s.seats) {
        for (int32_t* to : {&p.health, &p.energy, &p.maxEnergy, &p.fatigue, &p.turnsTaken}) *to = take<int32_t>(at);
        p.eliminated = take<bool>(at);
        p.mulliganed = take<bool>(at);
        for (auto* zone : {&p.deck, &p.hand, &p.board, &p.discard, &p.exile}) {
            const size_t n = take<size_t>(at);
            zone->assign(at, at + n);
            at += n;
        }
    }
    for (CardStackItem& f : s.stack) {
        f = {uint32_t(at[0]), CardStackKind(at[1]), uint32_t(at[2]), int32_t(at[3]), {CardTargetType(at[4]), uint32_t(at[5])}};
        at += 6;
    }
}

std::vector<CardEvent> takeEvents(const int64_t* at, size_t many) {
    std::vector<CardEvent> out;
    out.reserve(many);
    for (size_t i = 0; i < many; ++i, at += 8)
        out.push_back({CardEventKind(at[0]), int32_t(at[1]), uint32_t(at[2]), at[3], {CardTargetType(at[4]), uint32_t(at[5])}, int32_t(at[6]), uint8_t(at[7])});
    return out;
}

void putSeen(Put& put, const CardViewCard& c) { put(c.id, c.def, c.owner, c.power, c.health, c.exhausted); }
CardViewCard takeSeen(const int64_t*& at) {
    at += 6;
    return {uint32_t(at[-6]), at[-5], int32_t(at[-4]), int32_t(at[-3]), int32_t(at[-2]), at[-1] != 0};
}
// `read_view` and `put_view`
Row& rowOf(const CardGameView& v) {
    static thread_local Row out;
    size_t size = 9 + v.seats.size() * 12 + v.stack.size() * 11;
    for (const CardSeatView& p : v.seats) size += 6 * (p.hand.size() + p.board.size() + p.discard.size() + p.exile.size());
    out.resize(size);
    Put put{out.data()};
    put(v.viewer, v.phase, v.turn, v.active, v.priority, v.passes, v.winner, v.seats.size(), v.stack.size());
    for (const CardSeatView& p : v.seats) {
        put(p.health, p.energy, p.maxEnergy, p.fatigue, p.eliminated, p.mulliganed, p.deckCount, p.handCount);
        for (const auto* zone : {&p.hand, &p.board, &p.discard, &p.exile}) {
            put(zone->size());
            for (const CardViewCard& c : *zone) putSeen(put, c);
        }
    }
    for (const CardStackView& f : v.stack) {
        put(f.id, f.kind);
        putSeen(put, f.source);
        put(f.controller, f.target.type, f.target.value);
    }
    return out;
}
CardGameView viewOf(const int64_t* at) {
    CardGameView v;
    v.viewer = take<int32_t>(at);
    v.phase = take<CardPhase>(at);
    v.turn = take<uint32_t>(at);
    v.active = take<int32_t>(at);
    v.priority = take<int32_t>(at);
    v.passes = take<int32_t>(at);
    v.winner = take<int32_t>(at);
    v.seats.resize(take<size_t>(at));
    v.stack.resize(take<size_t>(at));
    for (CardSeatView& p : v.seats) {
        for (int32_t* to : {&p.health, &p.energy, &p.maxEnergy, &p.fatigue}) *to = take<int32_t>(at);
        p.eliminated = take<bool>(at);
        p.mulliganed = take<bool>(at);
        p.deckCount = take<uint32_t>(at);
        p.handCount = take<uint32_t>(at);
        for (auto* zone : {&p.hand, &p.board, &p.discard, &p.exile}) {
            zone->resize(take<size_t>(at));
            for (CardViewCard& c : *zone) c = takeSeen(at);
        }
    }
    for (CardStackView& f : v.stack) {
        f.id = take<uint32_t>(at);
        f.kind = take<CardStackKind>(at);
        f.source = takeSeen(at);
        f.controller = take<int32_t>(at);
        f.target.type = take<CardTargetType>(at);
        f.target.value = take<uint32_t>(at);
    }
    return v;
}

CardAction actionOf(const CardDeed& a) { return {CardActionKind(a.kind), uint32_t(a.card), {CardTargetType(a.to), uint32_t(a.target)}, uint32_t(a.mask)}; }
template <class List> std::vector<CardAction> actionsOf(const List& from) {
    std::vector<CardAction> out;
    out.reserve(size_t(from.len));
    for (int64_t i = 0; i < from.len; ++i) out.push_back(actionOf(from.ptr[i]));
    return out;
}

} // namespace

std::vector<std::string> cardLibraryErrors(const CardLibrary& lib) {
    const ThreadMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    return texts(nemi_fdg_card_faults(CARD_LAWS(l)));
}
bool valid(const CardLibrary& lib) {
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    return nemi_fdg_card_valid_library(CARD_LAWS(l));
}
bool valid(const CardGameState& s) {
    const SmallMemory memory;
    return nemi_fdg_card_valid(list(rowOf(s)));
}
bool cardStateCompatible(const CardLibrary& lib, const CardGameState& s) {
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    return nemi_fdg_card_fits(CARD_LAWS(l), list(rowOf(s)));
}
std::optional<CardGameView> cardViewFor(const CardLibrary& lib, const CardGameState& s, int32_t viewer) {
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    const auto row = nemi_fdg_card_view(CARD_LAWS(l), list(rowOf(s)), viewer);
    return row.len == 0 ? std::nullopt : std::optional(viewOf(row.ptr));
}
std::vector<CardEvent> cardEventsFor(const std::vector<CardEvent>& events, int32_t viewer) {
    std::vector<CardEvent> out = events;
    for (CardEvent& e : out) {
        if (nemi_fdg_card_sees(e.visible, viewer)) continue;
        e.card = 0;
        e.def = 0;
        if (e.target.type == CardTargetType::Unit) e.target = {};
    }
    return out;
}
std::vector<CardAction> cardLegalActions(const CardLibrary& lib, const CardGameView& v) {
    if (v.priority != v.viewer) return {}; // nothing to ask for
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    return actionsOf(nemi_fdg_card_view_actions(CARD_LAWS(l), list(rowOf(v))));
}
std::vector<CardAction> cardLegalActions(const CardLibrary& lib, const CardGameState& s, int32_t player) {
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    return actionsOf(nemi_fdg_card_actions(CARD_LAWS(l), list(rowOf(s)), player));
}
std::optional<CardSetupResult> cardGameSetup(const CardLibrary& lib, const std::vector<std::vector<int64_t>>& decks, int32_t firstPlayer, Random& rng) {
    const ThreadMemory memory;
    Row all;
    std::vector<int32_t> sizes;
    for (const auto& d : decks) {
        if (d.size() > kCardMaxDeck || sizes.size() == size_t(kCardMaxSeats)) return std::nullopt;
        sizes.push_back(int32_t(d.size()));
        all.insert(all.end(), d.begin(), d.end());
    }
    const CardLaws& l = CardLaws::of(lib);
    Stream chance(rng);
    const auto row = nemi_fdg_card_begin(CARD_LAWS(l), list(all), items(std::span<const int32_t>(sizes)), firstPlayer, Items(chance));
    if (row.len == 0) return std::nullopt;
    CardSetupResult out;
    const int64_t* at = row.ptr;
    const size_t events = take<size_t>(at);
    takeState(at, out.state);
    out.events = takeEvents(at, events);
    return out;
}
std::optional<CardStepReport> stepCardGame(const CardLibrary& lib, CardGameState& state, const CardCommand& cmd, Random& rng) {
    if (cmd.seq <= state.lastCommand) return std::nullopt;
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    const CardAction& a = cmd.action;
    const CardDeed deed{a.card, a.target.value, a.replaceMask, int32_t(a.kind), int32_t(a.target.type)};
    Stream chance(rng);
    const auto row = nemi_fdg_card_step(CARD_LAWS(l), list(rowOf(state)), int64_t(cmd.seq), cmd.player, deed, Items(chance));
    if (row.len == 0) return std::nullopt;
    const int64_t* at = row.ptr;
    const size_t events = take<size_t>(at);
    takeState(at, state);
    return CardStepReport{takeEvents(at, events)};
}

} // namespace nemi::lib::mechanics

namespace nemi::lib::bots {

using namespace fledge::detail;
using namespace mechanics;

static CardWeights weightsOf(const CardBotConfig& c) {
    return {int64_t(c.nodeBudget), int32_t(std::min(c.depth, 5u)), c.healthWeight, c.powerWeight, c.toughnessWeight, c.handWeight, c.mulliganCostAbove};
}
bool valid(const CardBotConfig& c) { return nemi_fdg_card_good_weights(weightsOf(c)); }
std::optional<CardGameState> cardStateFromView(const CardLibrary& lib, const CardGameView& v) {
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    const auto row = nemi_fdg_card_game_of_view(CARD_LAWS(l), list(rowOf(v)));
    if (row.len == 0) return std::nullopt;
    CardGameState s;
    const int64_t* at = row.ptr + 1; // after the number of events
    takeState(at, s);
    return s;
}
int64_t cardEvaluate(const CardLibrary& lib, const CardGameState& s, int32_t seat, const CardBotConfig& c) {
    const SmallMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    static thread_local std::vector<int64_t> row;
    row.clear();
    for (const CardGameSeat& p : s.seats) {
        row.insert(row.end(), {p.health, int64_t(p.hand.size()), int64_t(p.board.size())});
        for (const uint32_t id : p.board) {
            const CardGameCard& u = s.cards.at(id);
            row.insert(row.end(), {u.def, u.bonus, u.damage});
        }
    }
    return nemi_fdg_card_value(CARD_LAWS(l), s.winner, list(row), seat, weightsOf(c));
}
std::optional<CardBotChoice> cardBotChoose(const CardLibrary& lib, const CardGameView& view, const CardBotConfig& cfg) {
    const ThreadMemory memory;
    const CardLaws& l = CardLaws::of(lib);
    const auto found = nemi_fdg_card_choose(CARD_LAWS(l), list(rowOf(view)), weightsOf(cfg));
    if (found.len == 0) return std::nullopt;
    const CardChoice& c = found.ptr[0];
    return CardBotChoice{actionOf(c.action), c.score, uint32_t(c.nodes)};
}

} // namespace nemi::lib::bots

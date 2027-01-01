#include "RuleKits.h"
#include "Call.h"
#include <algorithm>
#include <utility>

namespace nemi::lib {

using namespace fledge::detail;

namespace {
template <class T> Items list(const std::vector<T>& from) { return items(std::span<const T>(from)); }
template <class T> Items one(T& from) { return items(std::span<T, 1>(&from, 1)); }
template <class To, class From> const To& as(const From& from) {
    static_assert(sizeof(To) == sizeof(From));
    return reinterpret_cast<const To&>(from);
}
template <class T> void add(std::vector<T>& to, const std::vector<T>& from) { to.insert(to.end(), from.begin(), from.end()); }
constexpr int32_t kWrong = -1; // a count that no rules allow

int64_t drawn(void* draw, int64_t n) { return (*static_cast<const std::function<int64_t(int64_t)>*>(draw))(n); }
} // namespace

bool consume(std::span<int64_t> stock, std::span<const Ingredient> recipe) {
    const SmallMemory memory;
    return nemi_fdg_factory_pay(items(stock), items(recipe));
}

namespace strategy {

// ---------------------------------------------------------------- turns
static_assert(sizeof(TurnActor) == sizeof(TurnRow) && offsetof(TurnActor, alive) == offsetof(TurnRow, alive));
static_assert(sizeof(TurnAction) == sizeof(TurnDeed) && offsetof(TurnAction, reaction) == offsetof(TurnDeed, reaction));

// The actors by number; no rows if a number is not that of its key.
static std::vector<TurnActor>& rowsOf(const TurnState& s) {
    static thread_local std::vector<TurnActor> rows;
    rows.clear();
    for (const auto& [id, a] : s.actors) {
        if (id != a.id) {
            rows.clear();
            break;
        }
        rows.push_back(a);
    }
    return rows;
}
static TurnPlace placeOf(const TurnState& s) { return {s.round, s.lastSequence, s.cursor < s.order.size() && s.order.size() <= 1024 ? int32_t(s.cursor) : kWrong}; }
#define TURNS(s) list(rowsOf(s)), list((s).order), list((s).pending), placeOf(s)

bool valid(const TurnState& s) {
    const SmallMemory memory;
    return nemi_fdg_turns_valid(TURNS(s));
}
std::optional<TurnState> beginTurns(const std::vector<TurnActor>& actors) {
    const SmallMemory memory;
    std::vector<TurnActor> rows = actors;
    std::sort(rows.begin(), rows.end(), [](const TurnActor& a, const TurnActor& b) { return a.id < b.id; });
    const auto found = nemi_fdg_turns_begin(list(rows));
    if (found.len == 0) return std::nullopt;
    TurnState s;
    for (const TurnActor& a : rows) s.actors.emplace_hint(s.actors.end(), a.id, a);
    s.cursor = size_t(found.ptr[0]);
    s.order.assign(found.ptr + 1, found.ptr + found.len);
    return s;
}
int64_t activeActor(const TurnState& s) {
    const SmallMemory memory;
    return nemi_fdg_turns_active(TURNS(s));
}
bool queueAction(TurnState& s, int32_t player, TurnAction action, const std::function<bool(const TurnState&, const TurnAction&)>& authorize) {
    {
        const SmallMemory memory;
        if (nemi_fdg_turns_may(TURNS(s), player, value(action)) < 0) return false;
    }
    if (!authorize(s, action)) return false;
    s.actors.at(action.actor).ap -= action.cost;
    s.lastSequence = action.sequence;
    s.pending.push_back(action);
    return true;
}
std::optional<TurnAction> resolveAction(TurnState& s) {
    if (s.pending.empty() || !valid(s)) return std::nullopt;
    const TurnAction last = s.pending.back();
    s.pending.pop_back();
    return last;
}
bool endTurn(TurnState& s, int32_t player) {
    const SmallMemory memory;
    std::vector<TurnActor>& rows = rowsOf(s);
    const TurnPlace next = nemi_fdg_turns_end(list(rows), list(s.order), list(s.pending), placeOf(s), player);
    if (next.at < 0) return false;
    if (next.round != s.round) {
        size_t i = 0;
        for (auto& [id, a] : s.actors) a.ap = rows[i++].ap;
    }
    s.round = next.round;
    s.cursor = size_t(next.at);
    return true;
}

// ---------------------------------------------------------------- cards
static_assert(sizeof(CardEffect) == sizeof(StackEffect) && sizeof(CardInstance) == sizeof(StackCard) && sizeof(CardFrame) == sizeof(StackFrame));

struct Laws { // CardRules in rows
    std::vector<StackRule> rules;
    std::vector<CardEffect> effects;
    static const Laws& of(const CardRules& from) {
        static thread_local Laws l;
        l.rules.clear();
        l.effects.clear();
        for (const auto& [id, r] : from) {
            l.rules.push_back({r.id == id ? id : kWrong, r.cost, int32_t(std::min<size_t>(r.effects.size(), 65)), r.instant, r.permanent});
            if (r.effects.size() <= 64) add(l.effects, r.effects);
        }
        return l;
    }
};
struct Table { // CardState in rows
    std::vector<CardInstance> cards;
    std::vector<StackSeat> seats;
    std::vector<uint64_t> held;
    std::vector<int32_t> ends;
    std::vector<CardFrame> stack;
    StackTurn turn;

    static Table& of(const CardState& s) {
        static thread_local Table t;
        t.cards.clear();
        t.seats.clear();
        t.held.clear();
        t.ends.clear();
        bool right = s.seats.size() <= 8 && s.cards.size() <= 4096 && s.stack.size() <= 64;
        if (right) {
            for (const auto& [id, c] : s.cards) {
                t.cards.push_back(c);
                right = right && id == c.id;
            }
            for (const CardSeat& p : s.seats) {
                t.seats.push_back({p.health, p.guard, p.energy});
                for (const auto& zone : p.zones) {
                    add(t.held, zone);
                    t.ends.push_back(int32_t(t.held.size()));
                }
            }
        }
        if (!right || t.held.size() > t.cards.size()) t.seats.clear(); // no game has none
        t.held.resize(std::max(t.held.size(), t.cards.size()));
        t.stack = s.stack;
        t.stack.resize(std::max<size_t>(t.stack.size(), 64));
        t.turn = {s.turn, s.lastCommand, s.active, s.priority, s.passes, int32_t(s.stack.size())};
        return t;
    }
    void into(CardState& s) const {
        auto from = held.begin();
        size_t k = 0;
        for (size_t p = 0; p < seats.size(); ++p) {
            s.seats[p].health = seats[p].health;
            s.seats[p].guard = seats[p].guard;
            s.seats[p].energy = seats[p].energy;
            for (auto& zone : s.seats[p].zones) {
                const auto end = held.begin() + ends[k++];
                zone.assign(from, end);
                from = end;
            }
        }
        s.stack.assign(stack.begin(), stack.begin() + turn.waiting);
        s.turn = turn.turn;
        s.lastCommand = turn.last;
        s.active = turn.active;
        s.priority = turn.priority;
        s.passes = turn.passes;
    }
};
#define LAWS(l) list((l).rules), list((l).effects)
#define TABLE(t) list((t).cards), list((t).seats), list((t).held), list((t).ends), list((t).stack), one((t).turn)

bool valid(const CardRules& rules) {
    const SmallMemory memory;
    const Laws& l = Laws::of(rules);
    return nemi_fdg_stack_valid_rules(LAWS(l));
}
bool valid(const CardState& s) {
    const SmallMemory memory;
    Table& t = Table::of(s);
    return nemi_fdg_stack_valid(TABLE(t));
}
bool compatible(const CardRules& rules, const CardState& state) {
    const SmallMemory memory;
    const Laws& l = Laws::of(rules);
    Table& t = Table::of(state);
    return nemi_fdg_stack_fits(LAWS(l), TABLE(t));
}
std::optional<CardState> makeCards(const CardRules& rules, const std::vector<std::vector<int32_t>>& decks, int32_t hand) {
    const SmallMemory memory;
    if (decks.size() > 8) return std::nullopt;
    std::vector<int32_t> all, sizes;
    for (const auto& d : decks) {
        add(all, d);
        sizes.push_back(int32_t(d.size()));
    }
    const Laws& l = Laws::of(rules);
    Table t;
    t.held.resize(all.size());
    t.ends.resize(decks.size() * 5);
    if (nemi_fdg_stack_deal(LAWS(l), list(all), list(sizes), hand, list(t.held), list(t.ends)) < 0) return std::nullopt;
    CardState s;
    s.seats.resize(decks.size());
    uint64_t id = 0;
    for (size_t p = 0; p < decks.size(); ++p) {
        t.seats.push_back({s.seats[p].health, s.seats[p].guard, s.seats[p].energy});
        for (const int32_t rule : decks[p]) {
            ++id;
            s.cards.emplace_hint(s.cards.end(), id, CardInstance{id, rule, int32_t(p)});
        }
    }
    t.turn = {s.turn, 0, 0, 0, 0, 0};
    t.into(s);
    return s;
}
bool shuffleDeck(CardState& s, int32_t player, const std::function<int64_t(uint32_t)>& draw) {
    if (!valid(s) || player < 0 || size_t(player) >= s.seats.size() || !s.stack.empty()) return false;
    const SmallMemory memory;
    std::vector<uint64_t> deck = s.seats[size_t(player)].zones[0];
    const auto drawnBelow = [](void* from, int64_t n) { return (*static_cast<const std::function<int64_t(uint32_t)>*>(from))(uint32_t(n)); };
    if (!nemi_fdg_stack_shuffle(list(deck), {drawnBelow, const_cast<void*>(static_cast<const void*>(&draw))})) return false;
    s.seats[size_t(player)].zones[0] = std::move(deck);
    return true;
}
bool playCard(const CardRules& rules, CardState& s, int32_t player, uint64_t card, int32_t target, uint64_t command) {
    const SmallMemory memory;
    const Laws& l = Laws::of(rules);
    Table& t = Table::of(s);
    if (!nemi_fdg_stack_play(LAWS(l), TABLE(t), player, card, target, command)) return false;
    t.into(s);
    return true;
}
bool passCards(const CardRules& rules, CardState& s, int32_t player, uint64_t command) {
    const SmallMemory memory;
    const Laws& l = Laws::of(rules);
    Table& t = Table::of(s);
    if (!nemi_fdg_stack_pass(LAWS(l), TABLE(t), player, command)) return false;
    t.into(s);
    return true;
}
bool nextCardTurn(CardState& s, int32_t player, uint64_t command, int32_t energy) {
    const SmallMemory memory;
    Table& t = Table::of(s);
    if (!nemi_fdg_stack_end_turn(TABLE(t), player, energy, command)) return false;
    t.into(s);
    return true;
}
std::optional<CardView> cardView(const CardState& s, int32_t viewer) {
    if (viewer < -1 || viewer >= int32_t(s.seats.size()) || !valid(s)) return std::nullopt;
    CardView out;
    out.active = s.active;
    out.priority = s.priority;
    for (size_t p = 0; p < s.seats.size(); ++p) {
        const CardSeat& seat = s.seats[p];
        CardSeatView v{seat.health, seat.guard, seat.energy, seat.zones[0].size(), seat.zones[1].size(), {}, {}, {}, {}};
        std::vector<CardInstance>* to[] = {nullptr, &v.hand, &v.board, &v.discard, &v.exile};
        for (size_t z = 0; z < 5; ++z) {
            if (!nemi_fdg_stack_seen(viewer, int32_t(p), int32_t(z))) continue;
            for (const uint64_t id : seat.zones[z]) to[z]->push_back(s.cards.at(id));
        }
        out.seats.push_back(std::move(v));
    }
    for (const CardFrame& f : s.stack) out.stack.push_back(s.cards.at(f.card));
    return out;
}

// ---------------------------------------------------------------- factories
static_assert(sizeof(Ingredient) == sizeof(FactoryGood) && sizeof(FactoryLink) == sizeof(FactoryBelt));

struct Plant { // FactoryState and FactoryRules in rows
    std::vector<int64_t> nodes, stock, capacity;
    std::vector<FactoryMaking> makings;
    std::vector<Ingredient> goods;

    static Plant& of(const FactoryState& s) {
        static thread_local Plant p;
        p.nodes.clear();
        p.stock.clear();
        p.capacity.clear();
        const size_t kinds = s.nodes.empty() ? 0 : s.nodes.begin()->second.stock.size();
        for (const auto& [id, n] : s.nodes) {
            if (id != n.id || n.stock.size() != kinds || n.capacity.size() != kinds) {
                p.nodes.clear();
                break;
            }
            p.nodes.push_back(id);
            add(p.stock, n.stock);
            add(p.capacity, n.capacity);
        }
        return p;
    }
    void take(const FactoryRules& rules) {
        makings.clear();
        goods.clear();
        for (const FactoryRecipe& r : rules.recipes) {
            const bool right = r.inputs.size() <= 64 && r.outputs.size() <= 64;
            makings.push_back({r.node, right ? int32_t(r.inputs.size()) : 0, right ? int32_t(r.outputs.size()) : 0}); // none is wrong
            if (!right) continue;
            add(goods, r.inputs);
            add(goods, r.outputs);
        }
    }
};
#define PLANT(p) list((p).nodes), list((p).stock), list((p).capacity)

bool valid(const FactoryState& s) {
    const SmallMemory memory;
    const Plant& p = Plant::of(s);
    return nemi_fdg_factory_valid(PLANT(p));
}
bool compatible(const FactoryRules& rules, const FactoryState& s) {
    const SmallMemory memory;
    Plant& p = Plant::of(s);
    p.take(rules);
    return nemi_fdg_factory_fits(PLANT(p), list(p.makings), list(p.goods), list(rules.links));
}
bool stepFactory(const FactoryRules& rules, FactoryState& state, uint64_t tick) {
    if (state.tick == UINT64_MAX || tick != state.tick + 1) return false;
    const SmallMemory memory;
    Plant& p = Plant::of(state);
    p.take(rules);
    if (!nemi_fdg_factory_step(PLANT(p), list(p.makings), list(p.goods), list(rules.links))) return false;
    auto from = p.stock.begin();
    for (auto& [id, n] : state.nodes) {
        std::copy_n(from, n.stock.size(), n.stock.begin());
        from += ptrdiff_t(n.stock.size());
    }
    state.tick = tick;
    return true;
}

// ---------------------------------------------------------------- rhythm
static_assert(sizeof(RhythmNote) == sizeof(RhythmMark) && sizeof(TempoPoint) == sizeof(RhythmTempo));

static RhythmChartRow rowOf(const RhythmChart& c) { return {c.perfect, c.good, int32_t(std::min(c.lanes, 33u))}; }
static RhythmCount countOf(const RhythmState& s) { return {s.time, s.calibration, s.lastCommand, s.score, int32_t(s.combo), int32_t(s.maxCombo)}; }
static void keep(RhythmState& s, const RhythmCount& n) {
    s.time = n.time;
    s.lastCommand = n.last;
    s.score = n.score;
    s.combo = uint32_t(n.combo);
    s.maxCombo = uint32_t(n.best);
}
static Items bytes(const std::vector<Judgement>& from) { return {const_cast<Judgement*>(from.data()), from.size(), 1}; }
#define PLAY(s) countOf(s), list((s).held), bytes((s).results), bytes((s).heads)

std::optional<int64_t> pulseTime(const TempoMap& map, int64_t pulse) {
    const int64_t time = nemi_fdg_rhythm_pulse_time(list(map.points), map.ppq, pulse);
    return time < 0 ? std::nullopt : std::optional(time);
}
bool valid(const RhythmChart& c) {
    const SmallMemory memory;
    return nemi_fdg_rhythm_valid_chart(rowOf(c), list(c.notes));
}
bool valid(const RhythmState& s) { return nemi_fdg_rhythm_valid(PLAY(s)); }
bool compatible(const RhythmChart& c, const RhythmState& s) {
    const SmallMemory memory;
    return nemi_fdg_rhythm_fits(rowOf(c), list(c.notes), PLAY(s));
}
std::optional<RhythmState> beginRhythm(const RhythmChart& c, int64_t calibration) {
    if (!valid(c)) return std::nullopt;
    RhythmState s;
    s.calibration = calibration;
    s.held.resize(c.lanes);
    if (!valid(s)) return std::nullopt; // the calibration
    s.results.resize(c.notes.size());
    s.heads.resize(c.notes.size());
    return s;
}
bool advanceRhythm(const RhythmChart& c, RhythmState& s, int64_t now) {
    const SmallMemory memory;
    RhythmCount moved{};
    if (!nemi_fdg_rhythm_advance(rowOf(c), list(c.notes), PLAY(s), now, one(moved))) return false;
    keep(s, moved);
    return true;
}
bool rhythmInput(const RhythmChart& c, RhythmState& s, uint32_t lane, bool down, int64_t timestamp, uint64_t sequence) {
    const SmallMemory memory;
    RhythmCount moved{};
    if (!nemi_fdg_rhythm_press(rowOf(c), list(c.notes), PLAY(s), int64_t(lane), down, timestamp, sequence, one(moved))) return false;
    keep(s, moved);
    return true;
}

// ---------------------------------------------------------------- runs
static_assert(sizeof(RunEncounter) == sizeof(RunFoe) && sizeof(Weighted) == sizeof(RunPrize));

struct Map { // RunState in rows
    std::vector<RunSpot> rooms;
    std::vector<int64_t> offers;
    std::vector<uint32_t> doors;
    std::vector<RunClaim> claims;

    static const Map& of(const RunState& s) {
        static thread_local Map m;
        m.rooms.clear();
        m.offers.clear();
        m.doors.clear();
        m.claims.clear();
        if (s.rooms.size() > 1024 || s.edges.size() != s.rooms.size()) return m; // no run has no rooms
        for (size_t i = 0; i < s.rooms.size(); ++i) {
            const RunRoom& r = s.rooms[i];
            if (r.offers.size() > 16 || s.edges[i].size() > 16) {
                m.rooms.clear();
                break;
            }
            m.rooms.push_back({r.encounter, int32_t(r.layer), int32_t(r.cost), int32_t(r.offers.size()), int32_t(s.edges[i].size())});
            add(m.offers, r.offers);
            add(m.doors, s.edges[i]);
        }
        for (const auto& [room, reward] : s.claims) m.claims.push_back({reward, int64_t(room)});
        return m;
    }
};
#define RUN(m, s) list((m).rooms), list((m).offers), view((m).doors), view((s).path), list((m).claims), int32_t((s).phase)
#define CONFIG(c) view((c).widths), view((c).budgets), list((c).encounters), list((c).rewards), int32_t(std::min((c).offerCount, 17u))

bool valid(const RunConfig& c) {
    const SmallMemory memory;
    return nemi_fdg_run_valid_config(CONFIG(c));
}
bool valid(const RunState& s) {
    const SmallMemory memory;
    const Map& m = Map::of(s);
    return nemi_fdg_run_valid(RUN(m, s));
}
std::optional<RunState> generateRun(const RunConfig& c, const std::function<int64_t(int64_t)>& draw) {
    const ThreadMemory memory;
    const auto row = nemi_fdg_run_generate(CONFIG(c), {drawn, const_cast<void*>(static_cast<const void*>(&draw))});
    if (row.len == 0) return std::nullopt;
    RunState s;
    const int64_t* at = row.ptr;
    s.rooms.resize(size_t(*at++));
    s.edges.resize(s.rooms.size());
    for (size_t i = 0; i < s.rooms.size(); ++i) {
        RunRoom& r = s.rooms[i];
        r.layer = uint32_t(at[0]);
        r.cost = uint32_t(at[1]);
        r.encounter = at[2];
        const int64_t offers = at[3], doors = at[4];
        at += 5;
        r.offers.assign(at, at + offers);
        at += offers;
        for (int64_t k = 0; k < doors; ++k) s.edges[i].push_back(uint32_t(at[k]));
        at += doors;
    }
    s.path = {0};
    return s;
}
static bool goOn(RunState& s, int32_t phase, uint64_t sequence) {
    if (phase < 0) return false;
    s.phase = RunPhase(phase);
    s.lastCommand = sequence;
    return true;
}
bool finishRunRoom(RunState& s, bool won, uint64_t sequence) {
    if (sequence <= s.lastCommand) return false;
    const SmallMemory memory;
    const Map& m = Map::of(s);
    return goOn(s, nemi_fdg_run_finish(RUN(m, s), won), sequence);
}
bool claimRunReward(RunState& s, int64_t reward, uint64_t sequence, const std::function<bool(int64_t)>& grant) {
    if (sequence <= s.lastCommand) return false;
    int32_t phase = -1;
    {
        const SmallMemory memory;
        const Map& m = Map::of(s);
        phase = nemi_fdg_run_claim(RUN(m, s), reward);
    }
    if (phase < 0 || !grant(reward)) return false;
    s.claims.emplace(s.path.back(), reward);
    return goOn(s, phase, sequence);
}
bool travelRun(RunState& s, uint32_t room, uint64_t sequence) {
    if (sequence <= s.lastCommand) return false;
    const SmallMemory memory;
    const Map& m = Map::of(s);
    if (!nemi_fdg_run_may_travel(RUN(m, s), int32_t(room))) return false;
    s.path.push_back(room);
    return goOn(s, int32_t(RunPhase::Encounter), sequence);
}

} // namespace strategy
} // namespace nemi::lib

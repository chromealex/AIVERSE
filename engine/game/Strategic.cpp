// The C++ side of engine/fledge/campaign.fdg: a campaign lies in the World, orders get all of it as one list of numbers and give back what changed.
#include "Strategic.h"
#include <algorithm>
#include <array>
#include <memory>
#include "engine/core/Random.h"
#include "engine/fledge/JsonOut.h"
#include "engine/fledge/Packet.h"
#include "engine/fledge/RulesDoc.h"
#include "engine/game/GameCore.h"
#include "engine/sim/Simulation.h"

namespace nemi::strategic {
using namespace fledge::detail;

// What campaign.fdg changes, and all that it knows; the fields go in its order.
struct ArmyRow { uint64_t seq = 0; int id = 0, owner = 0, at = 0, movesLeft = 0; std::vector<Stack> units; };
struct LandRow { std::string id, name; std::vector<int> adj; std::vector<std::pair<int, Real>> income; Real x{}, y{}; Json terrain; };
struct CampaignChange {
    int turn = 1, current = 1, winner = 0, nextArmy = 1;
    uint64_t nextSeq = 1;
    std::vector<Real> money;           // a row of resources for each player, from 0 on
    std::vector<int> owners;           // of the provinces
    std::vector<ArmyRow> armies;
    std::vector<int64_t> treaties;     // empty without diplomacy
    std::vector<BattleReport> battles; // those that are new
};
struct CampaignRows {
    uint64_t seed = 1;
    int movesPerTurn = 1, players = 0;
    std::string mode;
    int seconds = 0, w = 0, h = 0;
    std::vector<std::string> resources, names;
    std::vector<LandRow> lands;
    std::vector<std::pair<std::string, std::vector<std::pair<int, Real>>>> costs;
    std::vector<std::pair<std::string, Real>> power;
    CampaignChange now;
};
template <class F> void fields(Stack& s, F&& f) { f(s.type, s.count); }
template <class F> void fields(BattleReport& r, F&& f) {
    f(r.turn, r.province, r.attacker, r.defender, r.winner, r.simulated, r.attackerBefore, r.defenderBefore, r.attackerAfter, r.defenderAfter);
}
template <class F> void fields(ArmyRow& a, F&& f) { f(a.seq, a.id, a.owner, a.at, a.movesLeft, a.units); }
template <class F> void fields(LandRow& p, F&& f) { f(p.id, p.name, p.adj, p.income, p.x, p.y, p.terrain); }
template <class F> void fields(CampaignChange& c, F&& f) {
    f(c.turn, c.current, c.winner, c.nextArmy, c.nextSeq, c.money, c.owners, c.armies, c.treaties, c.battles);
}
template <class F> void fields(CampaignRows& c, F&& f) {
    f(c.seed, c.movesPerTurn, c.players, c.mode, c.seconds, c.w, c.h, c.resources, c.names, c.lands, c.costs, c.power, c.now);
}

namespace {
CampaignState& St(World& w) { return *w.resource<CampaignState>(); }
const CampaignState& St(const World& w) { return *w.resourceConst<CampaignState>(); }

// Fixed visiting orders: provinces by authored index, factions by seat, armies by creation sequence.
std::vector<Entity> provinceList(const World& w) {
    std::vector<std::pair<int, Entity>> v;
    w.eachExistingConst<CampaignProvince>([&](Entity e, const CampaignProvince& p) { v.push_back({p.index, e}); });
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    std::vector<Entity> out;
    for (auto& [i, e] : v) out.push_back(e);
    return out;
}
std::vector<Entity> factionList(const World& w) {   // [0] = kNullEntity (neutral)
    std::vector<Entity> out(size_t(St(w).players) + 1, kNullEntity);
    w.eachExistingConst<CampaignFaction>([&](Entity e, const CampaignFaction& f) { if (f.slot > 0 && size_t(f.slot) < out.size()) out[size_t(f.slot)] = e; });
    return out;
}
std::vector<Entity> armyList(const World& w) {
    std::vector<std::pair<uint64_t, Entity>> v;
    w.eachExistingConst<CampaignArmy>([&](Entity e, const CampaignArmy& a) { v.push_back({a.seq, e}); });
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    std::vector<Entity> out;
    for (auto& [s, e] : v) out.push_back(e);
    return out;
}
const CampaignProvince& provinceOf(const World& w, Entity e) { return *w.tryGetConst<CampaignProvince>(e); }
const CampaignArmy& armyOf(const World& w, Entity e) { return *w.tryGetConst<CampaignArmy>(e); }
int provinceIndex(const World& w, Entity e) { return e.valid() ? provinceOf(w, e).index : -1; }
Army viewOf(const World& w, const CampaignArmy& a) {
    Army v; v.id = a.id; v.owner = a.owner; v.at = provinceIndex(w, a.at); v.movesLeft = a.movesLeft; v.units = a.units;
    return v;
}

Items numbers(const fledge::Packed& p) { return items(std::span(p.n)); }

fledge::Packed packed(const World& w, bool history = false) {
    const CampaignState& S = St(w);
    CampaignRows c;
    c.seed = S.seed; c.movesPerTurn = S.movesPerTurn; c.players = S.players;
    c.mode = S.battleMode; c.seconds = S.battleSeconds; c.w = S.battleW; c.h = S.battleH;
    c.resources = S.resources; c.costs = S.recruitCost; c.power = S.power;
    c.now.turn = S.turn; c.now.current = S.current; c.now.winner = S.winner; c.now.nextArmy = S.nextArmy; c.now.nextSeq = S.nextSeq;
    for (Entity e : factionList(w)) {
        const auto* f = e.valid() ? w.tryGetConst<CampaignFaction>(e) : nullptr;
        c.names.push_back(f ? f->name : "");
        for (size_t r = 0; r < S.resources.size(); ++r) c.now.money.push_back(f ? f->treasury[r] : Real{});
    }
    for (Entity e : provinceList(w)) {
        const CampaignProvince& p = provinceOf(w, e);
        LandRow& row = c.lands.emplace_back();   // its terrain stays here
        row.id = p.id; row.name = p.name; row.income = p.income; row.x = p.x; row.y = p.y;
        for (Entity nb : p.adj) row.adj.push_back(provinceIndex(w, nb));
        c.now.owners.push_back(p.owner);
    }
    for (Entity e : armyList(w)) {
        const CampaignArmy& a = armyOf(w, e);
        c.now.armies.push_back({a.seq, a.id, a.owner, provinceIndex(w, a.at), a.movesLeft, a.units});
    }
    if (S.diplomacy) c.now.treaties = S.diplomacy->kept;
    if (history) c.now.battles = S.battles;
    fledge::Packed out;
    out(c);
    return out;
}

// Factions and provinces are there already, armies come and go.
void apply(World& w, CampaignChange&& c) {
    CampaignState& S = St(w);
    S.turn = c.turn; S.current = c.current; S.winner = c.winner; S.nextArmy = c.nextArmy; S.nextSeq = c.nextSeq;
    if (!c.treaties.empty()) S.diplomacy = CampaignDiplomacy{std::move(c.treaties)};
    for (BattleReport& r : c.battles) S.battles.push_back(std::move(r));
    const auto factions = factionList(w);
    const auto wide = std::ptrdiff_t(S.resources.size());
    for (size_t p = 1; p < factions.size(); ++p) {
        const auto row = c.money.begin() + std::ptrdiff_t(p) * wide;
        w.get<CampaignFaction>(factions[p]).treasury.assign(row, row + wide);
    }
    const auto lands = provinceList(w);
    for (size_t i = 0; i < lands.size(); ++i) w.get<CampaignProvince>(lands[i]).owner = c.owners[i];
    const auto old = armyList(w);
    auto known = old.begin();   // both lists are in the order of creation
    for (ArmyRow& a : c.armies) {
        while (known != old.end() && armyOf(w, *known).seq < a.seq) w.destroy(*known++);
        CampaignArmy army;
        army.seq = a.seq; army.id = a.id; army.owner = a.owner; army.at = lands[size_t(a.at)]; army.movesLeft = a.movesLeft; army.units = std::move(a.units);
        if (known != old.end() && armyOf(w, *known).seq == a.seq) w.get<CampaignArmy>(*known++) = std::move(army);
        else w.add<CampaignArmy>(w.create(), std::move(army));
    }
    while (known != old.end()) w.destroy(*known++);
}

Json battleMapOf(const fledge::Packed& campaign, const fledge::Packed& sides, const Json& terrain) {
    const ThreadMemory memory;
    Json map = fledge::jsonFrom(pick<Real>(nemi_fdg_campaign_battle_map, nemi_fdg_campaign_battle_map_float)(numbers(campaign), numbers(sides)));
    if (terrain.isObject()) map.set("terrain", terrain);
    return map;
}

// Plays a battle as a match of two machines and gives who is left of both sides.
std::array<std::vector<Stack>, 2> simulate(const CampaignState& S, int province, const Json& map) {
    Json rules = S.rules;
    Json v = Json::object();
    v.set("mode", Json::string("score")); v.set("seconds", Json::number(int64_t(100000))); v.set("keyLoses", Json::fromBool(false));
    rules.set("victory", v);
    SimConfig cfg;
    cfg.seed = S.seed ^ (uint64_t(S.turn) * 1000003ull) ^ (uint64_t(province) * 7919ull);
    Simulation sim(cfg, std::make_unique<game::GameCore>());
    sim.setup(rules, map);
    auto& mod = sim.module().as<game::GameCore>();
    World& w = sim.world();
    auto alive = [&](uint8_t side) {
        int n = 0;
        w.each<game::Unit, Owner>([&](Entity, game::Unit& u, Owner& o) { if (o.player == side && u.hp > Real{}) ++n; });
        return n;
    };
    const int ticks = S.battleSeconds * int(sim.tickRate());
    for (int i = 0; i < ticks && alive(1) > 0 && alive(2) > 0; ++i) {
        if (i % int(sim.tickRate()) == 0) {   // every second: idle fighters attack-move to the nearest enemy
            for (uint8_t side = 1; side <= 2; ++side) {
                std::vector<Vec3> foes;
                w.each<game::Unit, Owner, Transform>([&](Entity, game::Unit& u, Owner& o, Transform& t) { if (o.player != side && o.player != 0 && u.hp > Real{}) foes.push_back(t.pos); });
                if (foes.empty()) continue;
                w.each<game::Unit, Owner, Transform>([&](Entity e, game::Unit& u, Owner& o, Transform& t) {
                    if (o.player != side || u.hp <= Real{}) return;
                    auto* ord = w.tryGet<game::Orders>(e);
                    auto* c = w.tryGet<game::Combat>(e);
                    if ((ord && !ord->queue.empty()) || (c && w.alive(c->target))) return;
                    Vec3 best = foes[0];
                    for (auto& f : foes) if ((f - t.pos).xz().lengthSq() < (best - t.pos).xz().lengthSq()) best = f;
                    Command cmd; cmd.player = side; cmd.type = game::kCmdAttack; cmd.units = {e}; cmd.point = best;
                    sim.submit(cmd);
                });
            }
        }
        sim.step();
    }
    std::array<std::vector<Stack>, 2> left;
    w.each<game::Unit, Owner>([&](Entity, game::Unit& u, Owner& o) {
        if (o.player < 1 || o.player > 2 || u.hp <= Real{}) return;
        auto& side = left[size_t(o.player) - 1];
        const std::string& id = mod.rules().types[u.type].id;
        for (auto& s : side) if (s.type == id) { ++s.count; return; }
        side.push_back({id, 1});
    });
    return left;
}

// What a call gives, without the memory of the call: a match may follow.
template <class F> std::vector<int64_t> kept(F&& call) {
    const ThreadMemory memory;
    const fl_arr_long out = call();
    return {out.ptr, out.ptr + out.len};
}

enum Order : int { Move, Recruit, EndTurn, BotTurn };
enum Answer : int { Refused, Done, Battle };

// What an order answered; Battle: a match has been played, and the results are longer.
Answer answered(World& w, const fledge::Packed& campaign, std::vector<int64_t> said, fledge::Packed& results, std::string* err) {
    fledge::Unpacked in(fl_arr_long{said.data(), int64_t(said.size())});
    const auto what = in.get<Answer>();
    if (what == Refused) {
        const auto why = in.get<std::string>();
        if (err) *err = why;
    } else if (what == Done) apply(w, in.get<CampaignChange>());
    else {
        const int province = in.get<int>();
        fledge::Packed sides;
        for (int i = 0; i < 2; ++i) {
            sides(in.get<int>());
            sides(in.get<std::vector<Stack>>());
        }
        const auto left = simulate(St(w), province, battleMapOf(campaign, sides, provinceOf(w, provinceList(w)[size_t(province)]).terrain));
        results(left[0], left[1]);
    }
    return what;
}

bool give(World& w, Order what, int player, int a = 0, int b = 0, const std::string& type = {}, std::string* err = nullptr) {
    const auto campaign = packed(w);
    fledge::Packed results;
    for (;;) {
        auto said = kept([&] { return pick<Real>(nemi_fdg_campaign_act, nemi_fdg_campaign_act_float)(numbers(campaign), what, player, a, b, given(type), numbers(results)); });
        if (const auto answer = answered(w, campaign, std::move(said), results, err); answer != Battle) return answer == Done;
    }
}

int entry(const World& w, int player, int province) {   // 0 denied, 1 on the way through, 2 to conquer it
    const auto campaign = packed(w);
    return pick<Real>(nemi_fdg_campaign_entry, nemi_fdg_campaign_entry_float)(numbers(campaign), player, province);
}
} // namespace

CampaignState& campaignState(StrategicGame& g) { return St(g.world); }
const CampaignState& campaignState(const StrategicGame& g) { return St(g.world); }
int campaignCurrent(const StrategicGame& g) { return St(g.world).current; }
int campaignTurn(const StrategicGame& g) { return St(g.world).turn; }
int campaignWinner(const StrategicGame& g) { return St(g.world).winner; }
const std::vector<BattleReport>& campaignBattles(const StrategicGame& g) { return St(g.world).battles; }

int campaignFindProvince(const StrategicGame& g, const std::string& id) {
    for (Entity e : provinceList(g.world)) { const CampaignProvince& p = provinceOf(g.world, e); if (p.id == id) return p.index; }
    return -1;
}

std::vector<Province> campaignProvinces(const StrategicGame& g) {
    std::vector<Province> out;
    for (Entity e : provinceList(g.world)) {
        const CampaignProvince& p = provinceOf(g.world, e);
        Province v; v.id = p.id; v.name = p.name; v.owner = p.owner; v.income = p.income; v.terrain = p.terrain; v.x = p.x; v.y = p.y;
        for (Entity nb : p.adj) v.adj.push_back(provinceIndex(g.world, nb));
        out.push_back(std::move(v));
    }
    return out;
}
std::vector<Army> campaignArmies(const StrategicGame& g) {
    std::vector<Army> out;
    for (Entity e : armyList(g.world)) out.push_back(viewOf(g.world, armyOf(g.world, e)));
    return out;
}

Real campaignTreasury(const StrategicGame& g, int player, int res) {
    const World& w = g.world;
    const auto fl = factionList(w);
    if (player <= 0 || size_t(player) >= fl.size() || !fl[size_t(player)].valid()) return Real{};
    const auto& t = w.tryGetConst<CampaignFaction>(fl[size_t(player)])->treasury;
    if (res < 0 || size_t(res) >= t.size()) return Real{};
    return t[size_t(res)];
}

StrategicGame campaignCreate(const Json& def, const Json& rules, uint64_t seed) {
    CampaignRows c;
    {
        const fledge::RulesDoc doc({&def, &rules});
        const ThreadMemory memory;
        fl_arr_long out{};
        doc.done(pick<Real>(nemi_fdg_campaign_read, nemi_fdg_campaign_read_float)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), int64_t(seed), &out));
        c = fledge::Unpacked(out, [&](int64_t row) -> const Json& { return doc.at(row); }).get<CampaignRows>();
    }
    StrategicGame g;
    World& w = g.world;
    CampaignState& S = w.setResource<CampaignState>();
    S.rules = rules;
    S.seed = c.seed; S.movesPerTurn = c.movesPerTurn; S.players = c.players;
    S.battleMode = c.mode; S.battleSeconds = c.seconds; S.battleW = c.w; S.battleH = c.h;
    S.resources = std::move(c.resources); S.recruitCost = std::move(c.costs); S.power = std::move(c.power);
    for (int slot = 1; slot <= c.players; ++slot) w.add<CampaignFaction>(w.create(), CampaignFaction{slot, c.names[size_t(slot)], {}});
    std::vector<Entity> lands;
    for (LandRow& row : c.lands) {
        CampaignProvince p;
        p.index = int(lands.size()); p.id = std::move(row.id); p.name = std::move(row.name);
        p.income = std::move(row.income); p.terrain = std::move(row.terrain); p.x = row.x; p.y = row.y;
        lands.push_back(w.create());
        w.add<CampaignProvince>(lands.back(), std::move(p));
    }
    for (size_t i = 0; i < lands.size(); ++i)
        for (int nb : c.lands[i].adj) w.get<CampaignProvince>(lands[i]).adj.push_back(lands[size_t(nb)]);
    apply(w, std::move(c.now));
    return g;
}

StrategicGame campaignFromJson(const Json& state, const Json& rules) { return campaignCreate(state, rules); }

Json campaignToJson(const StrategicGame& g) {
    const auto campaign = packed(g.world, true);
    const ThreadMemory memory;
    Json out = fledge::jsonFrom(pick<Real>(nemi_fdg_campaign_write, nemi_fdg_campaign_write_float)(numbers(campaign)));
    Json& lands = out.member("provinces");
    size_t i = 0;
    for (Entity e : provinceList(g.world)) {
        if (const Json& terrain = provinceOf(g.world, e).terrain; !terrain.isNull()) lands.at(i).set("terrain", terrain);
        ++i;
    }
    return out;
}

uint64_t campaignChecksum(const StrategicGame& g) {
    const std::string s = campaignToJson(g).dump(0);
    uint64_t h = 1469598103934665603ull;
    for (unsigned char c : s) { h ^= c; h *= 1099511628211ull; }
    return h;
}

Json campaignBattleMap(const StrategicGame& g, const Army& att, const Army& def, int province) {
    const auto lands = provinceList(g.world);
    fledge::Packed sides;
    sides(att.owner, att.units, def.owner, def.units);
    return battleMapOf(packed(g.world), sides, province >= 0 && size_t(province) < lands.size() ? provinceOf(g.world, lands[size_t(province)]).terrain : Json());
}

bool campaignMayEnterProvince(const StrategicGame& g, int player, int province) { return entry(g.world, player, province) > 0; }
bool campaignMayConquerProvince(const StrategicGame& g, int player, int province) { return entry(g.world, player, province) == 2; }
bool campaignCanBotPlay(const StrategicGame& g, int player) {
    const CampaignState& S = St(g.world);
    return !S.diplomacy || S.diplomacy->autonomous(player);
}
Json campaignDiplomacyView(const StrategicGame& g) {
    const auto campaign = packed(g.world);
    const ThreadMemory memory;
    return fledge::jsonFrom(pick<Real>(nemi_fdg_campaign_view, nemi_fdg_campaign_view_float)(numbers(campaign)));
}

bool campaignDiplomaticOrder(StrategicGame& g, int player, const Json& order, std::string* err) {
    const auto campaign = packed(g.world);
    const fledge::RulesDoc doc(order);
    auto said = kept([&] {
        fl_arr_long out{};
        if (pick<Real>(nemi_fdg_campaign_request, nemi_fdg_campaign_request_float)(numbers(campaign), player, doc.texts(), doc.spots(), &out))
            throw std::invalid_argument(nemi_fdg_error());
        return out;
    });
    fledge::Packed none;
    return answered(g.world, campaign, std::move(said), none, err) == Done;
}
bool campaignMove(StrategicGame& g, int player, int army, int to, std::string* err) { return give(g.world, Move, player, army, to, {}, err); }
bool campaignRecruit(StrategicGame& g, int player, int province, const std::string& type, int count, std::string* err) {
    return give(g.world, Recruit, player, province, count, type, err);
}
bool campaignEndTurn(StrategicGame& g, int player, std::string* err) { return give(g.world, EndTurn, player, 0, 0, {}, err); }
void campaignBotTurn(StrategicGame& g, int player) { give(g.world, BotTurn, player); }

} // namespace nemi::strategic

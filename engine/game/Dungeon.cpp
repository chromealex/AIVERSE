// Dungeon management and territory: diggable terrain, per-cell territory (DK floor claiming and
// territory-war front lines), painted rooms, portal recruitment, creature needs and morale, the
// hand (pick up / drop / slap), possession, auto-training structures and player abilities.
#include "Internal.h"
#include "CampaignFight.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
constexpr int kDx4[4] = {1, -1, 0, 0};
constexpr int kDy4[4] = {0, 0, 1, -1};


constexpr uint16_t kSlapSource = kNoType - 1;
} // namespace

// ================================================================= territory helpers

void GameCore::setTerritory(Simulation& sim, int cell, uint8_t owner) {
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;
    if (cell < 0 || size_t(cell) >= g.territory.size()) return;
    uint8_t old = g.territory[size_t(cell)];
    if (old == owner) return;
    if (old < game::sideCount<game::SideTerritory>(sim.world())) game::sideOf<game::SideTerritory>(sim.world(), old).cells--;
    if (owner < game::sideCount<game::SideTerritory>(sim.world())) game::sideOf<game::SideTerritory>(sim.world(), owner).cells++;
    g.territory[size_t(cell)] = owner;
    if (g.room[size_t(cell)] >= 0) { g.room[size_t(cell)] = -1; gs.roomsDirty = true; } // rooms are lost with the floor
    gs.territoryDirty = true;
    sim.emit({kEvTerritory, owner, kNullEntity, kNullEntity, cell, g.cellCenter(cell % g.w, cell / g.w)});
}

int territoryCellCount(const World& w, uint8_t player) {
    return player < game::sideCount<game::SideTerritory>(w) ? game::sideOf<game::SideTerritory>(w, player).cells : 0;
}

int GameCore::territoryOf(Simulation& sim, uint8_t player) const {
    return territoryCellCount(sim.world(), player);
}

int GameCore::roomCellsOf(Simulation& sim, uint8_t player, int room) const {
    if (player >= game::sideCount<game::SideRoomCells>(sim.world()) || room < 0 || size_t(room) >= game::sideOf<game::SideRoomCells>(sim.world(), player).perRoom.size()) return 0;
    return game::sideOf<game::SideRoomCells>(sim.world(), player).perRoom[size_t(room)];
}

bool abilityAvailable(const World& w, uint32_t tick, uint8_t player, int index) {
    const Rules& rules = *gameRules(w);
    if (index < 0 || size_t(index) >= rules.playerAbilities.size() || player == 0 || player >= game::sideCount<game::SideAbilities>(w)) return false;
    if (rules.mech.deck && !abilityInHand(w, player, index)) return false;   // agent-mech: card deck
    const auto& list = game::sideOf<game::SideAbilities>(w, player).list;
    if (size_t(index) >= list.size()) return false;
    const PlayerAbilityState& st = list[size_t(index)];
    const PlayerAbilityDef& a = rules.advancedEffects ? abilityDefinition(w, player, index) : rules.playerAbilities[size_t(index)];
    if (rules.advancedEffects) {
        if (!st.owned || a.passive || st.pendingAt) return false;
        if (player < sideEconomySlots(w) && (sideEconomy(w, player).statusFlags & kStSilence) && abilitySilenced(w, tick, player, index)) return false;
        for (int rq : a.requires_) if (!meetsRequirements(w, player, {Requirement{(rq & 0x8000) != 0, uint16_t(rq & 0x7FFF)}})) return false;
    }
    if (st.readyAt > tick) return false;
    if (a.chargesMax > 0 && st.charges <= 0) return false;
    return canPayCost(w, player, a.cost);
}

bool GameCore::canUsePlayerAbility(Simulation& sim, uint8_t player, int index) const {
    return abilityAvailable(sim.world(), sim.tick(), player, index);
}

// ================================================================= setup

void GameCore::setupDungeon(Simulation& sim, const Json& map) {
    World& w = sim.world();
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;
    const size_t np = sideEconomySlots(w);
    (void)np;
    assignSides<SideTerritory>(w, SideTerritory{});
    assignSides<SideHand>(w, SideHand{});
    assignSides<SidePossessed>(w, SidePossessed{});
    if (rules_->possession.firstPerson)
        sim.registerPersistentComponent<CampaignFight>("game.campaign_fight", 1);
    assignSides<SideRoomCells>(w, SideRoomCells{std::vector<int>(rules_->rooms.size(), 0)});
    {
        SideAbilities abilities{std::vector<PlayerAbilityState>(rules_->playerAbilities.size())};
        for (size_t k = 0; k < abilities.list.size(); ++k) abilities.list[k].charges = rules_->playerAbilities[k].chargesMax;
        assignSides<SideAbilities>(w, abilities);
    }
    gs.territoryTotal = 0;
    for (size_t i = 0; i < g.flags.size(); ++i) if ((g.flags[i] & kCellGround) || g.dig[i]) ++gs.territoryTotal;
    if (!rules_->territory.enabled) return;

    auto own = [&](int x, int y, uint8_t p) {
        if (!g.inside(x, y) || p == 0 || p >= np) return;
        size_t i = size_t(g.index(x, y));
        if (!(g.flags[i] & kCellGround) || g.territory[i]) return;
        g.territory[i] = p;
    };
    // explicit layer: digits are player slots
    if (const Json& t = map["territory"]; t.isObject()) {
        const Json& rows = t["rows"];
        for (size_t y = 0; y < rows.size(); ++y) {
            std::string row = rows[y].str();
            for (size_t x = 0; x < row.size(); ++x)
                if (row[x] >= '1' && row[x] <= '9') own(int(x), int(y), uint8_t(row[x] - '0'));
        }
    }
    if (rules_->territory.startFromRegions && !gs.regions.empty())
        for (int y = 0; y < g.h; ++y)
            for (int x = 0; x < g.w; ++x) {
                int ri = g.region[size_t(g.index(x, y))];
                if (ri >= 0) own(x, y, mapRegion(w, gs, size_t(ri)).owner);
            }
    if (rules_->territory.startRadius > 0) {
        const int r = rules_->territory.startRadius;
        std::vector<std::pair<Vec3, uint8_t>> anchors;
        for (size_t p = 1; p < np; ++p) {
            const Json& pj = map["players"][p - 1];
            if (pj.has("start")) anchors.push_back({g.surf ? mapPos(sim, pj["start"]) : Vec3{pj["start"][0].fx(), Real{}, pj["start"][1].fx()}, uint8_t(p)});
        }
        if (g.surf) {
            // planets: the same squares / discs, as cell offsets across face seams
            auto ownC = [&](int c, uint8_t p) { if (c >= 0) own(c % g.w, c / g.w, p); };
            w.each<Unit, Owner, Footprint>([&](Entity, Unit&, Owner& o, Footprint& f) {
                if (o.player == 0 || o.player >= np) return;
                for (int y = f.y; y < f.y + f.h; ++y)
                    for (int x = f.x; x < f.x + f.w; ++x)
                        for (int dy = -r; dy <= r; ++dy)
                            for (int dx = -r; dx <= r; ++dx) ownC(g.offsetCell(g.index(x, y), dx, dy), o.player);
                for (int y = f.y; y < f.y + f.h; ++y)
                    for (int x = f.x; x < f.x + f.w; ++x)
                        if (g.inside(x, y) && !g.territory[size_t(g.index(x, y))]) g.territory[size_t(g.index(x, y))] = o.player;
            });
            for (auto& [pos, p] : anchors) {
                const int c0 = g.cellOf(pos);
                if (c0 < 0) continue;
                for (int dy = -r; dy <= r; ++dy)
                    for (int dx = -r; dx <= r; ++dx)
                        if (dx * dx + dy * dy <= r * r) ownC(g.offsetCell(c0, dx, dy), p);
            }
            anchors.clear();
        } else
        w.each<Unit, Owner, Footprint>([&](Entity, Unit&, Owner& o, Footprint& f) {
            if (o.player == 0 || o.player >= np) return;
            for (int y = f.y - r; y < f.y + f.h + r; ++y)
                for (int x = f.x - r; x < f.x + f.w + r; ++x) own(x, y, o.player);
            for (int y = f.y; y < f.y + f.h; ++y)
                for (int x = f.x; x < f.x + f.w; ++x)
                    if (g.inside(x, y) && !g.territory[size_t(g.index(x, y))]) g.territory[size_t(g.index(x, y))] = o.player;
        });
        for (auto& [pos, p] : anchors) {
            int cx = g.cellX(pos.x), cy = g.cellY(pos.z);
            for (int y = cy - r; y <= cy + r; ++y)
                for (int x = cx - r; x <= cx + r; ++x)
                    if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= r * r) own(x, y, p);
        }
    }
    for (auto t : g.territory) if (t < np) game::sideOf<game::SideTerritory>(w, t).cells++;
}

// ================================================================= rooms

namespace {
} // namespace

// ================================================================= orders

// ================================================================= commands

// ================================================================= possession movement

// ================================================================= per-tick system

// ================================================================= hashing

void GameCore::hashDungeon(Simulation& sim, Hasher& h) {
    World& w = sim.world();
    GameState& gs = state(sim);
    const MapGrid& g = gs.grid;
    for (size_t i = 0; i < g.dig.size(); ++i) {
        h.u32(uint32_t(g.dig[i]) | uint32_t(g.digMark[i]) << 8 | uint32_t(g.territory[i]) << 16 | uint32_t(g.flags[i]) << 24);
        h.i32(g.room[i]);
        if (g.wall[i]) h.u32(uint32_t(g.wall[i]) | uint32_t(i) << 8);
        if (g.dig[i]) h.fx(g.digHp[i]);
    }
    for (size_t p = 0; p < sideCount<SideTerritory>(w); ++p) h.i32(sideOf<SideTerritory>(w, p).cells);
    for (size_t p = 0; p < sideCount<SideHand>(w); ++p) {
        const auto& hand = sideOf<SideHand>(w, p).units;
        h.u32(uint32_t(hand.size())); for (Entity e : hand) h.u64(e.packed());
    }
    for (size_t p = 0; p < sideCount<SidePossessed>(w); ++p) h.u64(sideOf<SidePossessed>(w, p).unit.packed());
    for (size_t p = 0; p < sideCount<SideAbilities>(w); ++p)
        for (auto& st : sideOf<SideAbilities>(w, p).list) { h.u32(st.readyAt); h.i32(st.charges); h.fx(st.rearm); }
    w.each<Needs>([&](Entity e, Needs& n) { h.u64(e.packed()); h.fx(n.hunger); h.fx(n.sleep); h.fx(n.happiness); h.fx(n.payTimer); h.fx(n.unhappyTime); h.u32(n.leaving); });
    w.each<PortalState>([&](Entity e, PortalState& p) { h.u64(e.packed()); h.fx(p.timer); });
    w.each<AutoTrainState>([&](Entity e, AutoTrainState& p) { h.u64(e.packed()); h.fx(p.timer); });
    w.each<ClaimState>([&](Entity e, ClaimState& p) { h.u64(e.packed()); h.fx(p.acc); });
    w.each<Possessed>([&](Entity e, Possessed& p) { h.u64(e.packed()); h.v3(p.dir); h.u32(p.fire); h.u32(p.lastTick); });
}

} // namespace nemi::game

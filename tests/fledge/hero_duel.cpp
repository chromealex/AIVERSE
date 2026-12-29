// The duel that tests the network of battles and its players without a person (engine/fledge/hero_duel.fdg over apps/battle/HeroDuel.h):
// the sums below are those of the rules in C++ that were there before.
#include <cinttypes>
#include <cstdio>
#include <map>
#include <memory>
#include "apps/battle/BattleLoad.h"
#include "apps/battle/HeroDuel.h"
#include "engine/core/Hash.h"

using namespace nemi;

namespace {
int failed = 0;
void check(bool ok, const char* what) {
    if (!ok) { ++failed; std::printf("FAIL %s\n", what); }
}

void take(Hasher& into, const std::vector<uint8_t>& bytes) { into.bytes(bytes.data(), bytes.size()); }

// Duels of 1 to 8 players: bots, then commands of any bits. Every tick is in the sum.
uint64_t duels(int many, int ticks, bool bots) {
    Hasher all;
    Random chance(77);
    const auto game = battle::heroDuelGame();
    for (int m = 0; m < many; ++m) {
        const int players = 1 + int(chance.below(8));
        SimConfig cfg;
        cfg.seed = chance.next();
        cfg.tickRate = 10 + int(chance.below(4)) * 10;
        net::MatchPayloadMsg payload;
        for (int p = 0; p < players; ++p) {
            net::BattlePlayer one;
            one.slot = uint8_t(p + 1);
            if (chance.below(2)) one.loadout = {uint8_t(1 + chance.below(255)), uint8_t(chance.below(60))};
            payload.players.push_back(one);
        }
        const auto sim = game->create(cfg, &payload, battle::heroDuelMap(players, ticks * 3 / 4, 1 + int(chance.below(12))));
        std::vector<battle::BotThumbs> thumbs(static_cast<size_t>(players));
        for (auto& t : thumbs) t.rng.reseed(chance.next());
        for (int t = 0; t < ticks; ++t) {
            std::vector<Command> commands;
            for (int p = 0; p < players; ++p) {
                const size_t before = commands.size();
                if (bots) game->bot(*sim, uint8_t(p + 1), thumbs[size_t(p)], uint64_t(t) * 1000 / uint64_t(cfg.tickRate), commands);
                else if (chance.below(3) == 0) {
                    Command c;
                    c.type = chance.below(4) ? net::kCmdHeroInput : net::kCmdHeroAbility;
                    c.param = int64_t(uint64_t(chance.next()) << 32 | chance.next());
                    if (c.type == net::kCmdHeroInput && chance.below(4)) c.param |= direct_control::kAim | direct_control::kFire;
                    if (c.type == net::kCmdHeroAbility && chance.below(4)) c.param &= 0x3FFFFFFFE00;
                    commands.push_back(c);
                }
                for (size_t i = before; i < commands.size(); ++i) commands[i].player = uint8_t(p + 1);
            }
            for (const Command& c : commands) { all.i64(c.param); sim->submit(c); }
            sim->step();
            all.u64(sim->checksum());
            all.i32(sim->result());
            for (const SimEvent& e : sim->events()) { all.u32(e.type); all.u32(e.player); all.i64(int64_t(e.value)); }
            std::map<uint64_t, std::pair<float, float>> places;
            game->heroPositions(*sim, places);
            for (const auto& [id, at] : places) { all.u64(id); all.bytes(&at.first, 4); all.bytes(&at.second, 4); }
        }
        take(all, game->resultBlob(*sim));
    }
    return all.value();
}

uint64_t lines(int many) {
    Hasher all;
    Random chance(5);
    const auto number = [&](double most) { return double(chance.next()) / 4294967296.0 * most; };
    for (int i = 0; i < many; ++i) {
        battle::BattleLoadResult r;
        r.matches = chance.below(500); r.finished = chance.below(500); r.consensus = chance.below(500); r.aborted = chance.below(9);
        r.desyncs = chance.below(3); r.brokenSessions = chance.below(3); r.rollbacks = chance.next(); r.maxRollback = chance.below(99);
        r.resimulatedTicks = uint64_t(chance.next()) * 9; r.stalls = chance.next(); r.aheadAvg = number(20); r.aheadMax = chance.below(40);
        r.serverUpdateP50Ms = number(2); r.serverUpdateP99Ms = number(9); r.serverUpdateMaxMs = number(300); r.serverCpuShare = number(1);
        r.upBytesPerSec = number(90000); r.downBytesPerSec = number(9000); r.handshakes = chance.next(); r.migrations = chance.below(9);
        r.reconnects = chance.below(9); r.corrections = chance.next(); r.snaps = chance.below(99); r.maxCorrection = float(number(4));
        r.maxRawJump = float(number(4)); r.maxDrawnJump = i % 7 ? float(number(4)) : 0.125f; r.wallMs = number(100000);
        const std::string s = r.summary();
        all.bytes(s.data(), s.size());
    }
    return all.value();
}
} // namespace

int main() {
    const uint64_t bots = duels(80, 1200, true), any = duels(80, 1200, false), text = lines(5000);
    std::printf("bots %016" PRIx64 ", any commands %016" PRIx64 ", lines %016" PRIx64 "\n", bots, any, text);
    if constexpr (std::is_same_v<Real, Fixed>) {
        check(bots == 0x1cfcca5d63929f59, "duels of bots");
        check(any == 0x6560262259c3d13f, "duels with any commands");
    }
    check(text == 0x25992703941c8852, "lines of a report");
    std::puts(failed ? "hero duel: failed" : "hero duel: ok");
    return failed ? 1 : 0;
}

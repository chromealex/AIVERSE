// Standings.h and Lobby.h through the original LastStanding.cpp adapter.
#include "engine/mechanics/laststanding/Standings.h"
#include "engine/mechanics/laststanding/Lobby.h"
#include <cstdio>
#include <cstdlib>

using namespace nemi::lib::mechanics;
static int64_t sum = 17;
static void word(int64_t v) { sum = (sum * 257 + v) % 1000000007; }
static void feed(const std::optional<KillFeedEvents>& events) {
    if (!events) std::abort();
    word(events->size());
    for (auto e : *events) {
        word(int(e.kind)); word(e.subject); word(e.actor); word(e.value); word(e.tick);
    }
}

int main() {
    for (int mask = 0; mask < 8; ++mask) {
        LastStandingStandings s;
        LastStandingStandingsConfig cfg{bool(mask & 1), bool(mask & 2), bool(mask & 4)};
        for (auto id : {6, 3, 5, 1, 4, 2}) word(addLastStandingCompetitor(s, id, (id + 1) / 2));
        word(addLastStandingCompetitor(s, 1, 3));
        feed(startLastStandingStandings(s, 1));
        word(addLastStandingCompetitor(s, 7, 3));
        word(reportDamage(s, 3, 1, 77, 2));
        feed(reportDown(cfg, s, 1, 3, 11, 3));
        if (cfg.knockdowns) {
            feed(reportRevive(s, 1, 2, 4));
            feed(reportDown(cfg, s, 1, 2, 9, 5));
        }
        auto before = s;
        if (reportOutTogether(cfg, s, {{2, 3}, {2, 4}}, 6) || s != before) std::abort();
        if (reportOutTogether(cfg, s, {{2, 3}, {42, 4}}, 6) || s != before) std::abort();
        feed(reportOut(cfg, s, 2, 3, 17, 6));
        word(lastStandingTeamsIn(s)); word(lastStandingTeamStanding(s, 1));
        feed(reportOutTogether(cfg, s, {{5, 3}, {6, 4}, {3, 5}, {4, 6}}, 7));
        for (const auto& [id, c] : s.players) {
            word(id); word(c.team); word(int(c.life)); word(c.kills); word(c.knocks);
            word(c.revives); word(c.outTick); word(c.damage); word(c.knockedBy); word(c.knockedWeapon);
        }
        for (auto [id, place] : lastStandingRanking(s)) { word(id); word(place); }
        word(s.winner); word(s.lastTick);
    }
    std::printf("standings %lld\n", (long long)sum);
    for (int n = 0; n < 8; ++n) {
        LastStandingLobbyDef def{2, 5, 8, 3, uint32_t(n / 2), bool(n & 1)};
        LastStandingLobbyState s;
        uint32_t tick = 0;
        for (auto players : {1, 5, 1, 2, 2, 3, 4, 4, 4}) {
            auto events = stepLastStandingLobby(def, s, players, tick);
            if (!events) std::abort();
            word(events->size());
            for (auto e : *events) { word(int(e.kind)); word(e.players); word(e.botFill); }
            word(lastStandingLobbyTicksLeft(def, s, tick++));
        }
    }
    std::printf("lobby %lld\n", (long long)sum);
}

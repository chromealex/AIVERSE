// Agent playtest observer (engine/playtest/Playtest.h, docs/playtest.md) on a small genre-free probe module:
// stuck mover, dead end, idle player, passive slot, frozen world, timeout, crash classification, frames, report pages,
// and that observing never changes the simulation (same checksum with and without the observer).
#include <cstdio>
#include <iostream>
#include <memory>
#include "engine/playtest/Playtest.h"
#include "engine/game/PlaytestHost.h"
#include <stdexcept>
#include "engine/sim/CommonComponents.h"
#include "tests/AlwaysCheck.h"

using namespace nemi;

namespace {
// Entities: 1 = slot 1 "wants to move" to (30, 30) but never does; 2 = slot 2 walks +x until 30 s, then stops;
// 3 = slot 3 stands. Nothing emits events, so the world freezes once object 2 stops.
struct Probe {
    Entity a, b, c;
    std::string name() const { return "probe"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        auto& w = sim.world();
        auto make = [&](uint8_t owner, int x, int z) {
            Entity e = w.create();
            const Vec3 p{Real::fromInt(x), Real{}, Real::fromInt(z)};
            w.add<Transform>(e, Transform{p, p, Real{}});
            w.add<Owner>(e, Owner{owner});
            return e;
        };
        a = make(1, 5, 5); b = make(2, 20, 20); c = make(3, 40, 40);
        sim.addSystem("probe.move", [this](Simulation& s) {
            auto& t = s.world().get<Transform>(b);
            t.prevPos = t.pos;
            if (s.tick() < 30 * s.tickRate()) t.pos.x = t.pos.x + Real::fromRatio(1, 20);
            auto& ta = s.world().get<Transform>(a);
            ta.prevPos = ta.pos;
            auto& tc = s.world().get<Transform>(c);
            tc.prevPos = tc.pos;
        });
        Simulation* sp = &sim;
        sim.registerDiagnosticSource(playtest::kIntentSource, [this, sp]() -> Simulation::DiagnosticReader {
            return [this, sp](uint64_t) {
                Json out = Json::object();
                Json bounds = Json::array();
                for (int v : {0, 0, 64, 64}) bounds.push(Json::number(int64_t(v)));
                out.set("bounds", bounds);
                Json movers = Json::array();
                for (Entity e : {a, b}) {
                    const auto& t = static_cast<const Simulation*>(sp)->world().tryGetConst<Transform>(e);
                    if (e == b && sp->tick() >= 30 * sp->tickRate()) continue;   // b arrived: no longer a mover
                    Json row = Json::array();
                    row.push(Json::number(int64_t(e.packed())));
                    row.push(Json::number(t->pos.x.toDouble(), 2)); row.push(Json::number(t->pos.z.toDouble(), 2));
                    row.push(Json::number(30.0, 2)); row.push(Json::number(30.0, 2));
                    movers.push(row);
                }
                out.set("movers", movers);
                return out;
            };
        });
    }
    void applyCommand(Simulation&, const Command&) {}   // commands change nothing: a dead end
    void hashState(Simulation& sim, Hasher& h) {
        for (Entity e : {a, b, c}) h.v3(sim.world().get<Transform>(e).pos);
    }
    int result(Simulation&) { return 0; }
};

Json probeMap() {
    Json players = Json::array();
    for (int i = 1; i <= 3; ++i) { Json p = Json::object(); p.set("name", Json::string("P" + std::to_string(i))); players.push(p); }
    Json m = Json::object();
    m.set("players", players);
    return m;
}

int countKind(const playtest::Observer& o, playtest::IncidentKind k) {
    int n = 0;
    for (auto& i : o.incidents()) n += i.kind == k;
    return n;
}

void step(Simulation& sim, uint32_t seconds, playtest::Observer* obs) {
    const uint32_t end = sim.tick() + seconds * sim.tickRate();
    while (sim.tick() < end) {
        if (sim.tick() % (5 * sim.tickRate()) == 0) { Command c; c.player = 1; c.type = 7; sim.submit(c); }
        sim.step();
        if (obs) obs->afterStep(sim);
    }
}
} // namespace

int main() {
    try {
        SimConfig cfg;
        cfg.seed = 3;
        // Exceptions in native callbacks stay inside the host, including
        // a driver that fails while consuming a completed second.
        for (bool failProgress : {true, false}) {
            Simulation probe(cfg, std::make_unique<Probe>());
            probe.setup(Json::object(), probeMap());
            game::PlaytestMatchOptions options;
            options.seconds = 2;
            options.observer.frames = false;
            bool attempted = false;
            options.onSecond = [&](Simulation&, const Replay&) {
                if (failProgress) throw std::runtime_error("observer progress test");
            };
            options.makeTwin = [&]() -> std::unique_ptr<Simulation> {
                attempted = true;
                throw std::runtime_error("observer twin test");
            };
            const auto outcome = game::runPlaytestMatch(probe, cfg.seed, options);
            NEMI_TEST_CHECK(attempted != failProgress);
            NEMI_TEST_CHECK(outcome.replay.endTick == (failProgress ? 1u : 2u) * probe.tickRate());
            NEMI_TEST_CHECK(outcome.replay.finalChecksum == probe.checksum());
            NEMI_TEST_CHECK(outcome.run.has("deterministic") == attempted);
            if (attempted) NEMI_TEST_CHECK(!outcome.run["deterministic"].boolean());
            const auto report = outcome.run["incidents"].dump(-1);
            const auto detail = failProgress ? "exception: observer progress test" : "replay re-simulation threw: observer twin test";
            NEMI_TEST_CHECK(report.find(detail) != std::string::npos);
        }
        Simulation sim(cfg, std::make_unique<Probe>()), plain(cfg, std::make_unique<Probe>());
        sim.setup(Json::object(), probeMap());
        plain.setup(Json::object(), probeMap());
        playtest::Config pc;
        pc.stuckSeconds = 10; pc.deadEndSeconds = 20; pc.idleSeconds = 20; pc.frozenSeconds = 15;
        pc.passiveSlots = {2};
        pc.timelineSeconds = 20;
        playtest::Observer obs(pc);
        obs.begin(sim);
        NEMI_TEST_CHECK(obs.hasIntent());
        step(sim, 60, &obs);
        step(plain, 60, nullptr);
        NEMI_TEST_CHECK(sim.checksum() == plain.checksum());   // read-only observer
        obs.finish(sim, true);

        NEMI_TEST_CHECK(countKind(obs, playtest::IncidentKind::Stuck) == 1);
        const playtest::Incident* stuck = nullptr;
        for (auto& i : obs.incidents()) if (i.kind == playtest::IncidentKind::Stuck) stuck = &i;
        NEMI_TEST_CHECK(stuck && stuck->player == 1 && stuck->hasPos && stuck->hasGoal && stuck->count == 1);
        NEMI_TEST_CHECK(stuck->x > 4.5 && stuck->x < 5.5 && stuck->goalX > 29.0);
        NEMI_TEST_CHECK(stuck->tick >= 10 * sim.tickRate() && stuck->tick <= 12 * sim.tickRate());
        NEMI_TEST_CHECK(countKind(obs, playtest::IncidentKind::DeadEnd) == 1);   // slot 1 commands, nothing changes
        int idleSlot3 = 0, idleOther = 0;
        for (auto& i : obs.incidents())
            if (i.kind == playtest::IncidentKind::Idle) (i.player == 3 ? idleSlot3 : idleOther)++;
        NEMI_TEST_CHECK(idleSlot3 == 1 && idleOther == 0);   // slot 2 is passive, slot 1 commands
        NEMI_TEST_CHECK(countKind(obs, playtest::IncidentKind::Frozen) == 1);   // b stops at 30 s, frozen at 45 s
        for (auto& i : obs.incidents())
            if (i.kind == playtest::IncidentKind::Frozen) NEMI_TEST_CHECK(i.tick >= 45 * sim.tickRate() && i.tick <= 46 * sim.tickRate());
        NEMI_TEST_CHECK(countKind(obs, playtest::IncidentKind::Timeout) == 1);
        NEMI_TEST_CHECK(obs.players().size() == 3 && obs.players()[0].commands == 12);

        // frames: one per incident + timeline (20 s, 40 s, 60 s) + final, all PNG
        NEMI_TEST_CHECK(obs.frames().size() == obs.incidents().size() + 4);
        for (auto& f : obs.frames()) NEMI_TEST_CHECK(f.png.size() > 100 && f.png[1] == 'P' && f.png[2] == 'N' && f.png[3] == 'G');
        for (auto& i : obs.incidents()) NEMI_TEST_CHECK(i.frame >= 0);

        Json run = obs.toJson(sim, "frames/probe-");
        run.set("map", Json::string("maps/probe.json"));
        run.set("seed", Json::number(int64_t(3)));
        run.set("winner", Json::string("none (time limit)"));
        NEMI_TEST_CHECK(run.getStr("schema") == "aiverse.playtest.run/1");
        NEMI_TEST_CHECK(run.getBool("stuckDetection"));
        NEMI_TEST_CHECK(playtest::classify(run) == "timeout");
        NEMI_TEST_CHECK(run["incidents"][size_t(0)].getStr("frame").rfind("frames/probe-incident-", 0) == 0);

        // a crash run fails the report; balance excludes it
        Simulation crashed(cfg, std::make_unique<Probe>());
        crashed.setup(Json::object(), probeMap());
        playtest::Observer co(pc);
        co.begin(crashed);
        co.noteCrash(crashed, "exception: probe");
        co.finish(crashed, false);
        Json crun = co.toJson(crashed, "frames/c-");
        crun.set("seed", Json::number(int64_t(4)));
        NEMI_TEST_CHECK(playtest::classify(crun) == "crash");
        const Json summary = playtest::summarize({run, crun});
        NEMI_TEST_CHECK(summary.getBool("failed"));
        NEMI_TEST_CHECK(summary["classes"].getInt("crash") == 1 && summary["classes"].getInt("timeout") == 1);
        NEMI_TEST_CHECK(summary["incidents"]["stuck"].getInt("incidents") == 1);
        NEMI_TEST_CHECK(summary["slots"].size() == 2 && summary["slots"][size_t(0)].getInt("games") == 1);   // passive slot 2 excluded
        const std::string md = playtest::reportMarkdown(summary, {run, crun}), html = playtest::reportHtml(summary, {run, crun});
        NEMI_TEST_CHECK(md.find("**Result: FAILED**") != std::string::npos && md.find("![stuck](frames/probe-incident-") != std::string::npos);
        NEMI_TEST_CHECK(html.find("<img loading=\"lazy\" src=\"frames/probe-incident-") != std::string::npos);

        // Wilson interval and the imbalance flag: slot 1 wins 10 of 10
        std::vector<Json> wins;
        for (int k = 0; k < 10; ++k) {
            Json r = Json::object();
            r.set("result", Json::number(int64_t(1))); r.set("seconds", Json::number(100.0, 1)); r.set("incidents", Json::array());
            Json ps = Json::array();
            for (int s = 1; s <= 2; ++s) {
                Json p = Json::object();
                p.set("slot", Json::number(int64_t(s))); p.set("team", Json::number(int64_t(s))); p.set("name", Json::string("P" + std::to_string(s)));
                p.set("won", Json::fromBool(s == 1));
                ps.push(p);
            }
            r.set("players", ps);
            wins.push_back(r);
        }
        const Json ws = playtest::summarize(wins);
        NEMI_TEST_CHECK(!ws.getBool("failed") && ws["classes"].getInt("win") == 10);
        NEMI_TEST_CHECK(ws["slots"][size_t(0)].getBool("imbalanced") && ws["imbalance"].size() == 2);
        NEMI_TEST_CHECK(ws["slots"][size_t(0)]["winRate95"][size_t(0)].toDouble() > 0.69);
        std::cout << "playtest_test: OK (" << obs.incidents().size() << " incidents, " << obs.frames().size() << " frames)\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "playtest_test: " << e.what() << "\n";
        return 1;
    }
}

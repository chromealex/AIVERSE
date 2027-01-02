// Agent playtest on the GameCore host (PlaytestHost.h, docs/playtest.md).
// A match driver loop: control code outside the GPU-twin rule (the simulation and bots it drives keep their own twins;
// the observer's exemption is catalogued for engine/playtest/Playtest.cpp).
#include "PlaytestHost.h"
#include <algorithm>
#include <array>
#include <stdexcept>
#include "fledge/MatchCallback.h"
#include "fledge/generated/nemi_game_fdg.h"
#include "ComputerPlayer.h"
#include "GameCore.h"
#include "Script.h"

namespace nemi::game {

std::vector<uint8_t> passiveSlotsOfMap(const Json& map) {
    std::vector<uint8_t> out;
    const auto& players = map["players"].items();
    for (size_t i = 0; i < players.size(); ++i) {
        const Json& p = players[i];
        auto truthy = [](const Json& v) { return !v.isNull() && !(v.type() == Json::Type::Bool && !v.boolean()); };
        if (p.isObject() && (truthy(p["waves"]) || truthy(p["monsters"]))) out.push_back(uint8_t(i + 1));
    }
    return out;
}

static std::string copyText(fl_str text) {
    if (!text.ptr) throw std::runtime_error(nemi_game_fdg_error() ? nemi_game_fdg_error() : "invalid playtest result");
    return std::string(text.ptr, size_t(text.len));
}

PlaytestMatchResult runPlaytestMatch(Simulation& sim, uint64_t seed, const PlaytestMatchOptions& o, const std::string& framePrefix) {
    PlaytestMatchResult res;
    playtest::Observer obs(o.observer);
    Replay& rep = res.replay;
    rep.module = o.module; rep.rulesPath = o.rulesPath; rep.mapPath = o.mapPath; rep.dataHash = o.dataHash;
    rep.seed = seed; rep.tickRate = sim.tickRate(); rep.inputDelay = sim.config().inputDelayTicks;
    auto* core = sim.module().getIf<GameCore>();
    const Rules* rules = core ? &core->rules() : nullptr;
    constexpr size_t eventCount = 1 + std::max({kEvDied, kEvTrainDone, kEvBuildDone, kEvGathered, kEvResearched});
    std::array<uint8_t, eventCount> typed{};
    std::array<std::string, eventCount> counters;
    int64_t think = 0;
    const auto names = nemi_game_fdg_playtest_setup(o.difficulty, {&think, 1}, {typed.data(), int64_t(typed.size())});
    if (names.len != int64_t(typed.size())) throw std::runtime_error("invalid playtest counters");
    for (size_t i = 0; i < counters.size(); ++i) if (names.ptr[i].len) counters[i] = copyText(names.ptr[i]);
    AIConfig ai;
    ai.thinkTicks = uint32_t(think);
    std::vector<ComputerPlayer> bots;
    for (auto& p : sim.players()) bots.emplace_back(p.slot, seed, ai);
    obs.begin(sim);
    std::array<playtest::PlayerStats*, 256> seats{};
    for (auto& p : obs.players()) if (p.slot && !seats[p.slot]) seats[p.slot] = &p;
    int scriptErrors = (core && core->scripts()) ? core->scripts()->errorCount() : 0;
    // A crash ends play but must not suppress the observer and partial replay.
    std::exception_ptr crash, error;
    auto step = [&]() -> int64_t {
        if (sim.result() != 0) return -1;
        for (auto& b : bots) b.update(sim);
        sim.step();
        for (const auto& ev : sim.events()) {
            auto* p = seats[ev.player];
            if (!p || ev.type >= counters.size() || counters[ev.type].empty()) continue;
            const auto& key = counters[ev.type];
            ++p->counters[key];
            if (typed[ev.type] && rules && ev.value >= 0 && size_t(ev.value) < rules->types.size()) {
                const auto& id = rules->types[size_t(ev.value)].id;
                if (!id.empty()) ++p->counters[key + ":" + id];
            }
        }
        if (core && core->scripts() && core->scripts()->errorCount() > scriptErrors) {
            scriptErrors = core->scripts()->errorCount();
            const auto& log = core->scripts()->log();
            const auto it = std::find_if(log.rbegin(), log.rend(), [](const auto& line) { return line.error; });
            obs.noteScriptError(sim, it == log.rend() ? "script error" : it->text);
        }
        obs.afterStep(sim);
        return sim.tick();
    };
    auto sample = [&](bool progress) {
        if (progress) {
            rep.commands = sim.executedCommands();
            rep.endTick = sim.tick();
            rep.finalChecksum = sim.checksum();
            o.onSecond(sim, rep);
        } else rep.checksums.emplace_back(sim.tick(), sim.checksum());
        return true;
    };
    auto finish = [&](bool crashed, bool timeout) {
        if (crashed) {
            try { std::rethrow_exception(crash); }
            catch (const std::exception& e) { obs.noteCrash(sim, std::string("exception: ") + e.what()); }
            catch (...) { obs.noteCrash(sim, "unknown exception"); }
        }
        obs.finish(sim, timeout);
        rep.endTick = sim.tick();
        rep.commands = sim.executedCommands();
        try { rep.finalChecksum = sim.checksum(); } catch (...) { rep.finalChecksum = 0; }
        return true;
    };
    auto replay = [&] {
        auto twin = o.makeTwin();
        for (auto& c : rep.commands) twin->inject(c);
        while (twin->tick() < rep.endTick) twin->step();
        return twin->checksum() == rep.finalChecksum;
    };
    const int status = nemi_game_fdg_playtest_clock(o.seconds, sim.tick(), sim.tickRate(), rep.checksumInterval,
        bool(o.onSecond), bool(o.makeTwin), MatchCallback{crash, step, -2}, MatchCallback{crash, sample},
        MatchCallback{error, finish}, MatchCallback{error, replay});
    if (const char* why = nemi_game_fdg_error()) throw std::runtime_error(why);
    if (status != 0 && error) std::rethrow_exception(error);
    if (status == 0) {
        auto difference = [&](const char* why) {
            obs.addIncident(sim, {.kind = playtest::IncidentKind::Nondeterministic, .tick = sim.tick(),
                .detail = copyText(nemi_game_fdg_playtest_difference(fl_cstr(why)))});
        };
        if (error) {
            try { std::rethrow_exception(error); }
            catch (const std::exception& e) { difference(e.what()); }
        }
        auto mismatch = [](const auto& i) { return i.kind == playtest::IncidentKind::Nondeterministic; };
        if (std::none_of(obs.incidents().begin(), obs.incidents().end(), mismatch)) difference("");
    }
    res.run = obs.toJson(sim, framePrefix);
    int result = 0;
    if (!crash) { try { result = sim.result(); } catch (...) {} }
    std::string winner = "?";
    if (result > 0) for (auto& p : sim.players()) if (p.team == result && p.alive) { winner = p.name; break; }
    const auto fields = Json::parse(copyText(nemi_game_fdg_playtest_fields(seed, rep.finalChecksum,
        int64_t(rep.commands.size()), status, result, {winner.data(), int64_t(winner.size())})));
    for (const auto& [key, value] : fields.members()) res.run.set(key, value);
    res.frames = obs.frames();
    return res;
}

} // namespace nemi::game

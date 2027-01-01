// Headless runner: bot-vs-bot matches, replay recording and verification for any game project.
//   nemi_headless --project templates/skirmish [--map maps/valley.json] --seed 7 --record m.rpl
//   nemi_headless --replay m.rpl
//   nemi_headless --project templates/skirmish --seed 3 --playtest out/   (agent playtest run; --playtest-report out/)
#include "engine/fledge/MatchReport.h"
#include "engine/game/fledge/generated/nemi_game_fdg.h"
#include <bit>
#include "engine/platform/TemplatesDir.h"
#include <algorithm>
#include "engine/data/JsonCompose.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iterator>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "engine/game/fledge/MatchSession.h"
#include "engine/sim/Replay.h"
#include "engine/core/WorkerPool.h"
#include "engine/sim/Simulation.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/livepatch/LuaTwinParity.h"
#include "engine/game/GameCore.h"
#include "engine/game/Tiles.h"
#include "engine/game/Script.h"
#include "engine/game/gen/MapGen.h"
#include "engine/game/PlaytestHost.h"
#include "engine/game/fledge/MatchCrossing.h"

using namespace nemi;
namespace report = nemi::fledge::match_report;
namespace fs = std::filesystem;

static std::unique_ptr<game::GameCore> makeModule(const std::string& name) {
    if (name == "game" || name == "voxel") return std::make_unique<game::GameCore>();   // voxel worlds run on GameCore (HostSystems.h)
    throw std::runtime_error("unknown module " + name);
}

static JsonReadText projectReader(const std::string& root) {
    return [read = fileReader(), root](const std::string& path, std::string& out) { return read(root + "/" + path, out); };
}

// Map JSON with tile-map terrain applied (2D games: the tileset decides cell kinds/levels/fields).
static Json loadMap(const std::string& mapPath, const std::string& projectDir) {
    Json map = Json::parseFile(mapPath);
    std::string err;
    if (!game::applyTilesToMap(map, projectReader(projectDir), &err)) throw std::runtime_error(err);
    return map;
}

// rules.json with the game's scripts embedded (Script.h)
static Json loadRules(const std::string& rulesPath, const Json& map, const std::string& projectDir) {
    Json rules = readComposedJson(rulesPath, fileReader());   // + included files, extends applied
    std::string err;
    if (!game::embedScripts(rules, map, projectReader(projectDir), &err)) throw std::runtime_error(err);
    return rules;
}

// Script log lines (errors always, prints unless --quiet).
static void attachScriptLog(Simulation& sim, bool quiet) {
    auto* m = sim.module().getIf<game::GameCore>();
    if (!m || !m->scripts()) return;
    for (auto& e : m->scripts()->log()) if (e.error || !quiet) std::printf("[script%s] %s\n", e.error ? " error" : "", e.text.c_str());
    m->scripts()->onLog = [quiet](const game::ScriptLogEntry& e) {
        if (e.error || !quiet) std::printf("[script%s t=%u] %s\n", e.error ? " error" : "", e.tick, e.text.c_str());
    };
}

struct Args : HeadlessFlags {
    std::string project, map, replay, record, desyncReport, desyncDiffA, desyncDiffB;
    std::string generate, symmetry, genOut, genParams, saveFile, loadFile, checksumLog, tickTimes, playtest, playtestReport, softlock;
    Real benchRatio;
};

static void printMatchReport(Simulation& sim, const game::MatchArgs& args) {
    std::vector<int64_t> text;
    game::callMatch(sim, game::MatchCall::HeadlessReport, args, &text);
    const auto lines = game::readMatchText(text);
    if (!lines.empty()) std::puts(lines.c_str());
}

static int benchGrid(Simulation& sim, const Args& a) {
    game::MatchArgs args;
    args.add(std::bit_cast<int64_t>(a.seed)).add(a.benchPaths).add(a.benchNav)
        .add(a.benchBody).add(a.benchClear).add(a.benchRatio);
    std::vector<int64_t> text;
    const auto code = game::callMatch(sim, game::MatchCall::GridBenchmark, args, &text);
    std::puts(game::readMatchText(text).c_str());
    return int(code);
}

static void printProfile(Simulation& sim) {
    std::vector<std::string> names;
    std::vector<int64_t> ns;
    for (size_t i = 0; i < sim.systemCount(); ++i) { names.push_back(sim.systemName(i)); ns.push_back(sim.systemTime(i)); }
    std::printf("%s", report::profile(names, ns, sim.tick()).c_str());
}

// Keep project systems on their host. Fledge prepares and samples the same
// group as standalone headless, including units on a planetary surface.
static int benchGroup(Simulation& sim, const Args& a) {
    std::vector<int64_t> words;
    const auto type = game::callMatch(sim, game::MatchCall::GroupBenchmark, game::MatchArgs().add(a.benchGroup), &words);
    sim.settle();
    if (type < 0) { std::puts(game::readMatchText(words).c_str()); return 1; }
    Command c;
    if (!game::readSentCommand(words, c)) return 2;
    sim.submit(c);
    auto* m = sim.module().getIf<game::GameCore>();
    auto& g = m->state(sim).grid;
    game::MatchArgs positions;
    positions.w.reserve(c.units.size() * 4);
    auto sample = [&](uint32_t t, bool mean, bool hist) {
        positions.w.clear();
        for (Entity e : c.units) if (sim.world().alive(e)) {
            positions.add(sim.world().get<Transform>(e).pos - c.point).add(hist && sim.world().get<game::Mobile>(e).moving);
        }
        int64_t count = 0;
        const auto text = nemi_game_fdg_group_sample(a.benchGroup, t, sim.tickRate(), mean, hist,
            {positions.w.data(), int64_t(positions.w.size())}, {&count, 1});
        if (text.len) std::printf("%.*s\n", int(text.len), text.ptr);
        return count;
    };
    auto clock = [] { return int64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()); };
    g.clockNs = clock;
    const uint32_t ticks = a.maxSeconds * sim.tickRate();
    const auto t0 = std::chrono::steady_clock::now();
    size_t peakFields = 0, peakBytes = 0;
    uint32_t done = 0;
    int64_t peakPathNs = 0;
    for (uint32_t t = 0; t < ticks; ++t) {
        const int64_t before = g.pathNs;
        sim.step();
        peakPathNs = std::max(peakPathNs, g.pathNs - before);
        peakFields = std::max(peakFields, g.flowCount()); peakBytes = std::max(peakBytes, g.flowBytes());
        if (t % 20 == 0 && sample(t, !a.quiet && t % 400 == 0, false) >= int64_t(a.benchGroup) * 9 / 10 && !done) done = t;
    }
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    const auto near = sample(ticks, false, std::getenv("NEMI_BENCH_HIST") != nullptr);
    if (a.profile) printProfile(sim);
    std::printf("%s | %016llx\n", report::group(m->rules().types[size_t(type)].id, g.surf != nullptr, {a.benchGroup, g.w, g.h, ticks, sim.tickRate(), g.pathNs, peakPathNs, near,
        done, int64_t(peakFields), int64_t(peakBytes)}, ms).c_str(), (unsigned long long)sim.checksum());
    return 0;
}

// Bind a synchronous native operation. Exceptions stay on this side of
// the ABI, and subsequent callbacks do no work until the host rethrows.
template<class F> struct MatchCallback {
    std::exception_ptr& error;
    F call;
    template<class R, class... A> static R invoke(void* ctx, A... args) noexcept {
        auto& self = *static_cast<MatchCallback*>(ctx);
        if (!self.error) {
            try { return self.call(args...); }
            catch (...) { self.error = std::current_exception(); }
        }
        return {};
    }
    template<class Callback> operator Callback() { return {invoke, this}; }
};

static bool scriptErrors(Simulation& sim) {
    auto* game = sim.module().getIf<game::GameCore>();
    return game && game->scripts() && game->scripts()->errorCount() > 0;
}

// Native extensions own the simulation objects. Fledge runs the same
// verification passes as standalone, including the first-failure policy.
static bool verifyRestore(Simulation& sim, const std::vector<game::ComputerPlayer>& bots,
                          const SimSnapshot& snapshot, const std::string& bytes,
                          const std::vector<std::string>& savedBots, uint64_t initialHash,
                          std::vector<int64_t>& expected, const SimConfig& cfg,
                          const Json& rules, const Json& map) {
    const auto commands = sim.executedCommands();
    std::vector<std::string> finalBots;
    for (const auto& bot : bots) finalBots.push_back(bot.saveState(sim));
    std::unique_ptr<Simulation> fresh;
    Simulation* target = &sim;
    std::exception_ptr error;
    std::string why;
    const bool ok = nemi_game_fdg_restore_verify(snapshot.tick, std::bit_cast<int64_t>(initialHash),
        {expected.data(), int64_t(expected.size())},
        MatchCallback{error, [&](int32_t mode) {
            if (mode == 2) {
                fresh = std::make_unique<Simulation>(cfg, makeModule(sim.module().name()));
                fresh->setup(rules, map);
                attachScriptLog(*fresh, true);
            }
            target = fresh ? fresh.get() : &sim;
            if (mode == 0) target->loadState(snapshot);
            else if (!target->deserialize(bytes, &why)) return fl_cstr(why.c_str());
            return fl_cstr("");
        }},
        MatchCallback{error, [&](bool load) -> int64_t {
            for (size_t i = 0; i < bots.size(); ++i)
                if (load ? !bots[i].loadState(*target, savedBots[i]) : bots[i].saveState(*target) != finalBots[i])
                    return bots[i].player();
            return -1;
        }},
        MatchCallback{error, [&](bool advance) {
            if (advance) {
                for (auto& bot : bots) bot.update(*target);
                target->step();
            }
            return ReplayMark{target->tick(), std::bit_cast<int64_t>(target->checksum())};
        }},
        MatchCallback{error, [&] { return target->executedCommands() == commands; }},
        MatchCallback{error, [&] { return scriptErrors(*target); }},
        MatchCallback{error, [](fl_str line) { std::printf("%.*s\n", int(line.len), line.ptr); return true; }});
    if (error) std::rethrow_exception(error);
    return ok;
}

// ---------------------------------------------------------------- agent playtest (docs/playtest.md)
static fl_str rawText(const std::string& s) { return {s.data(), int64_t(s.size())}; }
static std::string copyText(fl_str s) { return s.len ? std::string(s.ptr, size_t(s.len)) : std::string{}; }
static uint64_t recordingSum(const std::string& rules, const std::string& map) {
    auto sum = nemi_game_fdg_recording_sum(rawText(rules), rawText(map));
    if (const char* why = nemi_game_fdg_error()) throw std::runtime_error(why);
    return sum;
}
static bool readBytes(const std::string& path, std::string& out) {
    fl_str data{};
    if (nemi_game_fdg_read_file(rawText(path), &data)) return false;
    out = copyText(data);
    return true;
}
static bool writeBytes(const std::string& path, const std::string& bytes) {
    return nemi_game_fdg_write_file(rawText(path), rawText(bytes));
}
static bool writeBytes(const fs::path& path, const std::vector<uint8_t>& bytes) {
    return nemi_game_fdg_write_file(rawText(path.string()), {reinterpret_cast<const char*>(bytes.data()), int64_t(bytes.size())});
}

static int runPlaytest(Simulation& sim, const Args& a, const SimConfig& cfg, const std::string& module, const std::string& rulesPath,
                       const std::string& mapPath, const Json& rulesJson, const Json& mapJson) {
    const fs::path dir(a.playtest);
    fs::create_directories(dir / "frames");
    fs::create_directories(dir / "replays");
    fs::create_directories(dir / "runs");
    const std::string id = fs::path(mapPath).stem().string() + "-s" + std::to_string(a.seed);
    game::PlaytestMatchOptions o;
    o.seconds = a.maxSeconds;
    o.difficulty = a.difficulty;
    o.module = module; o.rulesPath = rulesPath; o.mapPath = mapPath;
    o.dataHash = recordingSum(rulesPath, mapPath);
    o.observer.passiveSlots = game::passiveSlotsOfMap(mapJson);
    if (a.stuckSeconds > 0) o.observer.stuckSeconds = a.stuckSeconds;
    if (a.deadEndSeconds > 0) o.observer.deadEndSeconds = a.deadEndSeconds;
    if (a.idleSeconds > 0) o.observer.idleSeconds = a.idleSeconds;
    if (a.frozenSeconds > 0) o.observer.frozenSeconds = a.frozenSeconds;
    o.observer.frames = a.playtestFrames;
    if (a.playtestTwin)
        o.makeTwin = [&]() { auto t = std::make_unique<Simulation>(cfg, makeModule(module)); t->setup(rulesJson, mapJson); return t; };
    const fs::path partial = dir / "replays" / (id + ".partial.rpl");
    o.onSecond = [&](Simulation& s, const Replay& rep) {
        // progress for the driver (tools/playtest/playtest.py): the last tick before a hard crash, and a partial replay
        std::printf("Playtest-tick: %u\n", s.tick());
        std::fflush(stdout);
        if (s.tick() % (s.tickRate() * 30) == 0) writeBytes(partial.string(), rep.encode());
    };
    auto res = game::runPlaytestMatch(sim, a.seed, o, "frames/" + id + "-");
    for (auto& f : res.frames) writeBytes(dir / "frames" / (id + "-" + f.label + ".png"), f.png);
    const fs::path replay = dir / "replays" / (id + ".rpl");
    if (writeBytes(replay.string(), res.replay.encode())) res.run.set("replay", Json::string("replays/" + id + ".rpl"));
    std::error_code ec;
    fs::remove(partial, ec);
    const auto path = dir / "runs" / (id + ".json");
    int64_t code = 2;
    const auto result = nemi_game_fdg_playtest_output(fl_cstr(res.run.dump(-1).c_str()), fl_cstr(id.c_str()),
        fl_cstr(path.generic_string().c_str()), fl_cstr(a.project.c_str()), fl_cstr(a.map.c_str()),
        fl_cstr(fs::relative(mapPath, a.project, ec).generic_string().c_str()), fl_cstr(a.playtest.c_str()),
        fl_cstr(replay.generic_string().c_str()), a.seed, a.maxSeconds, {&code, 1});
    if (result.len != 2) throw std::runtime_error(std::string(result.ptr[0].ptr, size_t(result.ptr[0].len)));
    std::puts(copyText(result.ptr[1]).c_str());
    return int(code);
}

// Exit code 0: no way to get stuck found, 1: stuck or no way to win, 2: not decided (budget, no start).
static int runSoftlock(Simulation& sim, const Args& a, const Json& mapJson) {
    game::MatchWords state;
    game::giveMatch(state, sim);
    // Geometry and triggers are already in the snapshot. Only the two
    // authored inputs of SoftlockMap.cpp are still needed from the map.
    const auto inputs = "{\"softlock\":" + mapJson["softlock"].dump(-1) + ",\"players\":" + mapJson["players"].dump(-1) + "}";
    std::vector<uint8_t> buffer;
    auto png = [](void* ctx, int32_t w, int32_t h, fl_arr_u8 pixels) noexcept -> fl_arr_u8 {
        auto& bytes = *static_cast<std::vector<uint8_t>*>(ctx);
        try { bytes = playtest::encodePng(w, h, {pixels.ptr, pixels.ptr + pixels.len}); }
        catch (...) { return {}; }
        return {bytes.data(), int64_t(bytes.size())};
    };
    int64_t code = 2;
    fl_str text{};
    if (nemi_game_fdg_softlock_output({state.w.data(), int64_t(state.w.size())}, fl_cstr(inputs.c_str()),
            fl_cstr(a.softlock.c_str()), a.playtestFrames, {png, &buffer}, {&code, 1}, &text))
        throw std::runtime_error(nemi_game_fdg_error());
    std::puts(std::string(text.ptr, size_t(text.len)).c_str());
    return int(code);
}

static ReplayMark replayMark(void* context, int32_t i) {
    auto& rep = *static_cast<Replay*>(context);
    auto [tick, sum] = i < 0 ? std::pair{rep.endTick, rep.finalChecksum} : rep.checksums[size_t(i)];
    return {tick, std::bit_cast<int64_t>(sum)};
}

static int play(const Args& a, const std::string& module, const std::string& rulesPath, std::string mapPath) {
    SimConfig cfg;
    cfg.seed = a.seed;
    Simulation sim(cfg, makeModule(module));
    sim.setWorkers(std::make_shared<WorkerPool>(a.workers < 0 ? WorkerPool::recommendedWorkers(kSimulationWorkers) : size_t(a.workers)));
    if (!a.generate.empty()) {
        // the map with a "generate" block is written next to the replay (or the scratch output) so that
        // --replay regenerates exactly the same terrain from the recorded seed
        Json m = Json::parseFile(mapPath);
        fl_str request{};
        if (nemi_game_fdg_generate_request(fl_cstr(a.generate.c_str()), fl_cstr(a.symmetry.c_str()),
                fl_cstr(a.genParams.c_str()), fl_cstr(fs::relative(mapPath, a.project).generic_string().c_str()),
                a.players, int(m["players"].size()), &request)) throw std::runtime_error(nemi_game_fdg_error());
        m.set("generate", Json::parse(std::string(request.ptr, size_t(request.len))));
        mapPath = (a.record.empty() ? (fs::temp_directory_path() / ("nemi_gen_" + a.generate + "_" + std::to_string(a.seed) + "_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".json")).string() : a.record + ".map.json");
        if (!writeBytes(mapPath, m.dump())) throw std::runtime_error("cannot write " + mapPath);
    }
    Json mapJson = loadMap(mapPath, a.project);
    const auto setupT0 = std::chrono::steady_clock::now();
    Json rulesJson = loadRules(rulesPath, mapJson, a.project);
    if (a.benchFlow >= 0) {   // benchmark switch: shared flow fields for every group order (on) or none (off)
        Json ff = Json::object();
        ff.set("minGroup", Json::number(int64_t(a.benchFlow ? 2 : 0)));
        rulesJson.member("movement").set("flowField", ff);
    }
    sim.setup(rulesJson, mapJson);
    if(a.cowSnapshots)sim.world().enableCowSnapshots(true);
    attachScriptLog(sim, a.quiet);
    if (!a.quiet && (a.benchPaths > 0 || mapJson["world"].isObject()))   // planets / benchmarks: setup cost incl. the HPA* graphs
        std::printf("Setup: %.0f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - setupT0).count());
    if (auto* rm = sim.module().getIf<game::GameCore>(); rm && rm->generatedMap()) {
        const Json& gm = *rm->generatedMap();
        if (!a.quiet) {
            const bool planet = gm["world"].isObject();
            fl_str summary{};
            if (nemi_game_fdg_generate_summary(fl_cstr(gm["generated"].dump(-1).c_str()),
                    fl_cstr((planet ? gm["world"]["bodies"] : gm["size"]).dump(-1).c_str()),
                    planet, int64_t(gm["entities"].size()), gen::mapHash(gm), &summary))
                throw std::runtime_error(nemi_game_fdg_error());
            std::printf("%.*s\n", int(summary.len), summary.ptr);
        }
        if (!a.genOut.empty()) { if (!writeBytes(a.genOut, gm.dump())) throw std::runtime_error("cannot write " + a.genOut); if (!a.quiet) std::printf("Generated map written: %s\n", a.genOut.c_str()); }
    }
    if (!a.softlock.empty()) return runSoftlock(sim, a, mapJson);
    if (a.maxSeconds == 0) return 0;   // --max-seconds 0: set up (and generate) only

    if (a.profile) sim.setProfileClock([] { return int64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()); });
    if ((a.benchPaths > 0 || a.benchNav > 0 || a.benchGroup > 0) && !sim.module().as<game::GameCore>().hasGrid()) {
        std::fprintf(stderr, "--bench-paths/--bench-nav/--bench-group: not supported on voxel projects (no grid state)\n");
        return 2;
    }
    if (!a.playtest.empty()) return runPlaytest(sim, a, cfg, module, rulesPath, mapPath, rulesJson, mapJson);
    if (a.benchPaths > 0 || a.benchNav > 0) return benchGrid(sim, a);
    if (a.benchGroup > 0) return benchGroup(sim, a);
    std::vector<game::ComputerPlayer> bots;
    for (auto& p : sim.players()) bots.emplace_back(p.slot, a.seed);

    Replay rep;
    // Only a recording consumes the archive header. Hash its inputs before the first tick.
    if (!a.record.empty()) {
        rep.module = module; rep.rulesPath = rulesPath; rep.mapPath = mapPath;
        rep.dataHash = recordingSum(rulesPath, mapPath);
        rep.seed = a.seed; rep.tickRate = cfg.tickRate; rep.inputDelay = cfg.inputDelayTicks;
    }
    const auto interval = a.record.empty() && a.checksumLog.empty() ? 0 : rep.checksumInterval;

    std::vector<int64_t> slots;
    if (!a.loadFile.empty() || !a.saveFile.empty())
        for (const auto& bot : bots) slots.push_back(bot.player());
    const fl_arr_long seats{slots.data(), int64_t(slots.size())};
    const auto emit = [](fl_str line) { std::printf("%.*s\n", int(line.len), line.ptr); return true; };
    if (!a.loadFile.empty()) {
        std::exception_ptr error;
        std::string why;
        bool loaded = false;
        const auto status = nemi_game_fdg_load_match(rawText(a.loadFile), a.quiet, seats,
            MatchCallback{error, [&](fl_str bytes) {
                return sim.deserialize(copyText(bytes), &why) ? fl_cstr("") : rawText(why);
            }},
            MatchCallback{error, [&] { return int64_t(sim.tick() / sim.tickRate()); }},
            MatchCallback{error, [&](int32_t i, fl_str bytes) {
                try { return bots.at(size_t(i)).loadState(sim, copyText(bytes)); }
                catch (...) { return false; } // rejected sidecar, as for a failed loadState
            }}, MatchCallback{error, emit}, &loaded);
        if (error) std::rethrow_exception(error);
        if (status) throw std::runtime_error(nemi_game_fdg_error());
        if (!loaded) return 2;
    }
    std::map<uint16_t, int> ev;
    SimSnapshot restoreSnapshot;
    std::vector<std::string> restoreBots;
    std::vector<int64_t> restoreChecks;
    std::string restoreBytes;
    uint64_t restoreHash=0;
    std::vector<ReplayMark> stepTimes;   // --tick-times
    std::chrono::steady_clock::time_point t0;
    const auto begin = [&] {
        t0 = std::chrono::steady_clock::now();
        if (!a.quiet) std::printf("Match: %s  seed=%llu\n", mapPath.c_str(), (unsigned long long)a.seed);
        return true;
    };
    const auto capture = [&] {
        sim.saveState(restoreSnapshot);
        restoreBytes = sim.serialize();
        restoreHash = sim.checksum();
        for (const auto& bot : bots) restoreBots.push_back(bot.saveState(sim));
        return true;
    };
    const auto step = [&] {
        for (auto& b : bots) b.update(sim);
        if (!a.tickTimes.empty() || game::luaProfileEnabled()) {
            game::luaProfileTickBegin();
            const auto s0 = std::chrono::steady_clock::now();
            sim.step();
            const int64_t us = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - s0).count();
            game::luaProfileTickEnd(sim.tick(), us);
            if (!a.tickTimes.empty()) stepTimes.push_back({sim.tick(), us});
        } else sim.step();
        for (auto& e : sim.events()) ev[e.type]++;
        // A streaming stall keeps the tick unchanged and the match running.
        return ReplayMark{sim.tick(), sim.result() == 0 ? 1 : 0};
    };
    const auto sample = [&](bool last) {
        restoreChecks.push_back(std::bit_cast<int64_t>(sim.checksum()));
        return !last || verifyRestore(sim, bots, restoreSnapshot, restoreBytes, restoreBots,
                                      restoreHash, restoreChecks, cfg, rulesJson, mapJson);
    };
    const auto writeSave = [&] {
        std::exception_ptr failure;
        const auto bytes = sim.serialize();
        std::string state; // keep the returned view alive until the next bot
        fl_str line{};
        const auto status = nemi_game_fdg_save_match(rawText(a.saveFile), rawText(bytes), a.saveAt,
            sim.checksum(), seats, MatchCallback{failure, [&](int32_t i) {
                state = bots.at(size_t(i)).saveState(sim);
                return rawText(state);
            }}, &line);
        if (failure) std::rethrow_exception(failure);
        if (status) throw std::runtime_error(nemi_game_fdg_error());
        return emit(line);
    };
    std::exception_ptr error;
    int64_t code = -1;
    const auto problem = nemi_game_fdg_match_clock(a, sim.tick(), sim.tickRate(), interval,
        sim.result() != 0, !a.saveFile.empty(), MatchCallback{error, begin}, MatchCallback{error, capture},
        MatchCallback{error, step}, MatchCallback{error, sample},
        MatchCallback{error, [&] { rep.checksums.emplace_back(sim.tick(), sim.checksum()); return true; }},
        MatchCallback{error, [&] { printMatchReport(sim, game::MatchArgs{}.add(1).add(0)); return true; }},
        MatchCallback{error, writeSave}, MatchCallback{error, [&] { return scriptErrors(sim); }}, {&code, 1});
    if (error) std::rethrow_exception(error);
    if (const char* why = nemi_game_fdg_error()) throw std::runtime_error(why);
    if (code < 0 || code > 2 || !problem.ptr || problem.len < 0 || problem.len > INT32_MAX)
        throw std::runtime_error("invalid Fledge match clock result");
    if (problem.len) std::fprintf(stderr, "%.*s\n", int(problem.len), problem.ptr);
    if (code) return int(code);
    double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    rep.endTick = sim.tick();
    rep.finalChecksum = sim.checksum();
    const auto& commands = sim.executedCommands();
    if (!a.record.empty()) rep.commands = commands;
    game::MatchArgs reportArgs;
    reportArgs.add(!a.quiet).add(1).add(sim.result()).add(commands.size()).add(std::bit_cast<int64_t>(ms));
    std::vector<size_t> perSlot(sim.players().size() + 1, 0);
    for (const auto& c : commands) if (c.player < perSlot.size()) ++perSlot[c.player];
    reportArgs.add(perSlot.size());
    for (auto count : perSlot) reportArgs.add(count);
    reportArgs.add(ev.size());
    for (auto [kind, count] : ev) reportArgs.add(kind).add(count);
    printMatchReport(sim, reportArgs.add(a.dump));
    if (a.profile) printProfile(sim);
    game::luaProfileWrite();
    const int status = nemi_game_fdg_finish_match(rawText(a.tickTimes), rawText(a.checksumLog), rawText(a.record),
        rawText(a.record.empty() ? std::string{} : rep.encode()), {stepTimes.data(), int64_t(stepTimes.size())},
        sim.tickRate(), replayMark(&rep, -1), int32_t(rep.checksums.size()), {replayMark, &rep}, MatchCallback{error, emit});
    if (error) std::rethrow_exception(error);
    if (const char* why = nemi_game_fdg_error()) throw std::runtime_error(why);
    return status;
}

static std::unique_ptr<Simulation> replaySimulation(const Replay& rep) {
    SimConfig cfg;
    cfg.seed = rep.seed; cfg.tickRate = rep.tickRate; cfg.inputDelayTicks = rep.inputDelay;
    auto sim = std::make_unique<Simulation>(cfg, makeModule(rep.module));
    const std::string dir = fs::path(rep.rulesPath).parent_path().string();
    Json map = loadMap(rep.mapPath, dir);
    sim->setup(loadRules(rep.rulesPath, map, dir), map);
    return sim;
}

static int replay(const Args& a) {
    Replay rep;
    std::string err;
    std::string bytes;
    if (!readBytes(a.replay, bytes)) { std::fprintf(stderr, "replay: cannot open %s\n", a.replay.c_str()); return 2; }
    if (!rep.decode(bytes, &err)) { std::fprintf(stderr, "replay: %s\n", err.c_str()); return 2; }
    if (recordingSum(rep.rulesPath, rep.mapPath) != rep.dataHash) { std::fprintf(stderr, "replay: data files changed\n"); return 2; }
    if (!rep.playableHere(&err)) { std::fprintf(stderr, "replay: %s\n", err.c_str()); return 2; }
    std::unique_ptr<Simulation> sim;
    try { sim = replaySimulation(rep); }
    catch (const std::exception& e) {
        if (a.desyncReport.empty()) throw;
        std::fprintf(stderr, "desync report: %s\n", e.what());
        return 2;
    }
    for (auto& c : rep.commands) sim->submit(c);
    // Keep exceptions inside the C++ host while Fledge owns the checkpoint cursor.
    std::exception_ptr error;
    const auto seek = [&](int64_t tick) { while (sim->tick() < tick) sim->step(); };
    const auto advance = [&](int64_t tick) {
        seek(tick);
        return ReplayMark{sim->tick(), std::bit_cast<int64_t>(sim->checksum())};
    };
    int64_t code = 2;
    fl_str text{};
    if (!a.desyncReport.empty()) {
        seek(std::min(a.desyncAt, rep.endTick));
        const auto sections = sim->checksumSections(a.desyncDetail, false);
        auto state = a.desyncState ? sim->serialize() : std::string{};
        const ReplayMark mark{sim->tick(), state.empty() ? std::bit_cast<int64_t>(sim->checksum()) : 0};
        // Extension section names and hashes are opaque. Borrow them for this call only.
        const auto entry = [&](int32_t i, fl_arr_u64 row) {
            const auto& e = sections.entries.at(size_t(i));
            row.ptr[0] = e.id;
            row.ptr[1] = e.hash;
            row.ptr[2] = e.level;
            return rawText(e.name);
        };
        text = nemi_game_fdg_desync_report(rawText(a.desyncReport), rawText(a.replay), rawText(Replay::currentBuildId()),
            mark, rep.dataHash, rep.seed, a.desyncDetail, int32_t(sections.entries.size()),
            {reinterpret_cast<uint8_t*>(state.data()), int64_t(state.size())}, MatchCallback{error, entry}, {&code, 1});
    } else text = nemi_game_fdg_play_recording(sim->tick(), replayMark(&rep, -1), rep.commands.size(),
        int32_t(rep.checksums.size()), {replayMark, &rep}, MatchCallback{error, advance}, {&code, 1});
    if (error) std::rethrow_exception(error);
    if (const char* why = nemi_game_fdg_error()) throw std::runtime_error(why);
    std::fprintf(code == 2 ? stderr : stdout, "%.*s\n", int(text.len), text.ptr);
    return int(code);
}

#include "ActorRunner.h"

// LivePatch Stage 39: every project module with a Lua twin (native/**/<id>.twin.lua) against its C++, same seed and
// bots on both sides; prints "LUA TWIN PARITY {json}" and exits 0 only when the state hash stayed equal every tick.

static int luaTwinParity(const Args& a, const std::string& module, const std::string& rulesPath, std::string mapPath) {
    const Json mapJson = loadMap(mapPath, a.project);
    const Json rulesJson = loadRules(rulesPath, mapJson, a.project);
    const auto modules = rulesJson["nativeModules"].dump(-1);
    const auto requested = nemi_game_fdg_twin_ids(fl_cstr(modules.c_str()));
    if (requested.len == 2 && !requested.ptr[0].len) throw std::runtime_error(copyText(requested.ptr[1]));
    std::vector<std::string> ids;
    for (int64_t i = 0; i < requested.len; ++i) ids.push_back(copyText(requested.ptr[i]));
    const auto twins = livepatch::findLuaTwins(a.project, ids);
    SimConfig cfg;
    cfg.seed = a.seed;
    auto make = [&] {
        auto sim = std::make_unique<Simulation>(cfg, makeModule(module));
        sim->setup(rulesJson, mapJson);
        return sim;
    };
    std::vector<game::ComputerPlayer> bots[2];
    bool botsReady[2] = {false, false};
    auto drive = [&](Simulation& sim, int side) {
        if (!botsReady[side]) {
            for (auto& p : sim.players()) bots[side].emplace_back(p.slot, a.seed);
            botsReady[side] = true;
        }
        for (auto& b : bots[side]) b.update(sim);
    };
    const auto report = livepatch::runLuaTwinParity(make, twins, a.twinTicks, drive);
    int64_t code = 2;
    const auto json = report.toJson().dump(-1);
    const auto line = nemi_game_fdg_twin_report(fl_cstr(json.c_str()), a.seed, a.requireTwins, {&code, 1});
    if (code == 2) throw std::runtime_error(copyText(line));
    std::printf("%.*s\n", int(line.len), line.ptr);
    return int(code);
}

int main(int argc, char** argv) {
    std::vector<fl_str> words;
    for (int i = 1; i < argc; ++i) words.push_back(fl_cstr(argv[i]));
    const auto project = nemi::platform::templatesDir(".") + "/skirmish";
    HeadlessFlags flags{};
    const auto strings = nemi_game_fdg_options({words.data(), int64_t(words.size())}, fl_cstr(project.c_str()), {&flags, 1});
    auto text = [&](int i) { return std::string(strings.ptr[i].ptr, size_t(strings.ptr[i].len)); };
    if (strings.len == 2) {
        if (strings.ptr[0].len) std::puts(text(0).c_str());
        if (strings.ptr[1].len) std::fprintf(stderr, "%s\n", text(1).c_str());
        return 2;
    }
    if (strings.len != 18) return 2;
    const Args a{flags, text(0), text(1), text(2), text(3), text(4), text(5), text(6), text(7), text(8),
                 text(9), text(10), text(11), text(12), text(13), text(14), text(15), text(16), text(17),
                 std::bit_cast<Real>(flags.ratioBits)};
    if (a.planetHpa >= 0) {
#if defined(_WIN32)
        _putenv_s("NEMI_PLANET_HPA", a.planetHpa ? "1" : "0");
#else
        setenv("NEMI_PLANET_HPA", a.planetHpa ? "1" : "0", 1);
#endif
    }
    if (!a.desyncDiffA.empty() || !a.playtestReport.empty()) {
        int64_t code = 2;
        const auto text = nemi_game_fdg_offline_report(fl_cstr(a.desyncDiffA.c_str()), fl_cstr(a.desyncDiffB.c_str()),
                                                       fl_cstr(a.playtestReport.c_str()), {&code, 1});
        if (text.len != 2) return 2;
        if (text.ptr[0].len) std::fprintf(stdout, "%.*s\n", int(text.ptr[0].len), text.ptr[0].ptr);
        if (text.ptr[1].len) std::fprintf(stderr, "%.*s\n", int(text.ptr[1].len), text.ptr[1].ptr);
        return int(code);
    }
    try {
        if (!a.replay.empty() && !a.luaTwinParity) return replay(a);
        const auto manifest = Json::parseFile(a.project + "/game.json").dump(-1);
        const auto plan = nemi_game_fdg_twin_plan(fl_cstr(a.project.c_str()), fl_cstr(a.map.c_str()), fl_cstr(manifest.c_str()));
        if (!plan.len) throw std::runtime_error(nemi_game_fdg_error());
        if (plan.len != 3) throw std::runtime_error(copyText(plan.ptr[0]));
        // Own the strings before map composition can enter the game library again.
        const auto module = copyText(plan.ptr[0]);
        if (a.replay.empty() && module == "actor") return playFps(a);
        return (a.luaTwinParity ? luaTwinParity : play)(a, module, copyText(plan.ptr[1]), copyText(plan.ptr[2]));
    }
    catch (const std::exception& e) { std::fprintf(stderr, "error: %s\n", e.what()); return 2; }
}

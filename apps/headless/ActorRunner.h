#pragma once
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/actor/Project.h"
#include "engine/platform/ContentReader.h"
#include "engine/game/fledge/generated/nemi_game_fdg.h"
#include "engine/game/fledge/MatchCallback.h"
#include <memory>

// The native content reader also handles protected packs and split chunks.
static int playFps(const Args& args) {
    auto data = actor::readProject([&](const std::string& file, std::string& text) { return readBytes(args.project + "/" + file, text); });
    if (!args.map.empty()) data.map = Json::parseFile((fs::path(args.project) / args.map).string());
    const auto reason = nemi_game_fdg_actor_mode(!args.record.empty(), !args.generate.empty());
    if (reason.len) throw std::runtime_error(copyText(reason));

    std::exception_ptr error;
    fl_str text{};
    const auto finish = [&](int status) {
        if (error) std::rethrow_exception(error);
        if (status) throw std::runtime_error(nemi_game_fdg_error());
        std::printf("%.*s\n", int(text.len), text.ptr);
        return 0;
    };
#if !defined(NEMI_GAME_NO_ACTOR_SYSTEMS)
    // Shared grids need their project callbacks. Keep VehicleRace on the
    // existing host until a full race meets its simulation time budget.
    if (game::GameCore::worldSpaceMap(data.map) && !game::GameCore::gridContent(data.rules, data.map) &&
        !data.map.has("race")) {
        auto reader = platform::makeContentReader(args.project);
        std::string contents;
        return finish(nemi_game_fdg_actor_arena(args, rawText(data.rules.dump(-1)), rawText(data.map.dump(-1)),
            rawText(args.loadFile), rawText(args.saveFile), MatchCallback{error, [&](fl_str file, fl_arr_long ok) -> fl_str {
                if (ok.len != 1 || !ok.ptr) throw std::runtime_error("invalid actor content status");
                ok.ptr[0] = reader(copyText(file), contents) ? 1 : 0;
                return ok.ptr[0] ? rawText(contents) : fl_cstr("");
            }}, &text));
    }
#endif

    const SimConfig cfg{args.seed, actor::readConfig(data.rules).tickRate, 0};
    Simulation sim(cfg, std::make_unique<game::GameCore>());
    sim.setup(data.rules, data.map);
    auto reader = platform::makeContentReader(args.project);
    actor::host(sim).setContentReader(reader);

    struct Verification {
        Simulation other;
        SimSnapshot snapshot;
        explicit Verification(SimConfig config) : other(config, std::make_unique<game::GameCore>()) {}
    };
    std::unique_ptr<Verification> check;
    std::string bytes;
    const auto status = nemi_game_fdg_actor_run(args, cfg.tickRate, rawText(args.loadFile), rawText(args.saveFile),
        MatchCallback{error, [&](fl_str saved) -> int64_t {
            std::string why;
            if (!args.loadFile.empty() && !sim.deserialize(copyText(saved), &why)) throw std::runtime_error(why);
            return sim.tick();
        }, -1},
        MatchCallback{error, [&] {
            auto state = sim.serialize();
            check = std::make_unique<Verification>(cfg);
            check->other.setup(data.rules, data.map);
            actor::host(check->other).setContentReader(reader);
            if (!check->other.deserialize(state)) return false;
            sim.saveState(check->snapshot);
            return true;
        }},
        MatchCallback{error, [&](bool other) -> int64_t {
            auto& target = other ? check->other : sim;
            target.step();
            return target.tick();
        }, -1},
        MatchCallback{error, [&] {
            sim.loadState(check->snapshot);
            check.reset();
            return true;
        }},
        MatchCallback{error, [&] { bytes = sim.serialize(); return rawText(bytes); }},
        MatchCallback{error, [&] { return sim.result(); }},
        MatchCallback{error, [&](bool other) { return (other ? check->other : sim).checksum(); }}, &text);
    return finish(status);
}

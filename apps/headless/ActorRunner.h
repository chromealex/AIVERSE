#pragma once
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/actor/Project.h"
#include "engine/platform/ContentReader.h"
#include "engine/game/fledge/generated/nemi_game_fdg.h"
#include "engine/game/fledge/MatchCallback.h"
#include <memory>

// Fledge drives the schedule. The host owns both simulations and their content reader.
static int playFps(const Args& args) {
    auto data = actor::readProject([&](const std::string& file, std::string& text) { return readBytes(args.project + "/" + file, text); });
    if (!args.map.empty()) data.map = Json::parseFile((fs::path(args.project) / args.map).string());
    const auto reason = nemi_game_fdg_actor_mode(!args.record.empty(), !args.generate.empty());
    if (reason.len) throw std::runtime_error(copyText(reason));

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
    std::exception_ptr error;
    fl_str text{};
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
    if (error) std::rethrow_exception(error);
    if (status) throw std::runtime_error(nemi_game_fdg_error());
    std::printf("%.*s\n", int(text.len), text.ptr);
    return 0;
}

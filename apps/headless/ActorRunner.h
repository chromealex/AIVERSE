#pragma once
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/actor/Project.h"
#include "engine/platform/ContentReader.h"
#include "engine/game/fledge/generated/nemi_game_fdg.h"
#include <algorithm>
#include <array>
#include <thread>
// Included after Args; keeps the RTS runner's behavior and checksums unchanged.
static int playFps(const Args& args) {
    auto data=actor::readProject([&](const std::string& file,std::string& text){std::ifstream f(args.project+"/"+file);if(!f)return false;text.assign(std::istreambuf_iterator<char>(f),{});return true;});
    if(!args.map.empty())data.map=Json::parseFile((fs::path(args.project)/args.map).string());
    auto require = [](fl_str reason) {
        if (reason.len) throw std::runtime_error(std::string(reason.ptr, size_t(reason.len)));
    };
    require(nemi_game_fdg_actor_mode(!args.record.empty(), !args.generate.empty()));
    auto cfg=actor::readConfig(data.rules);Simulation sim({args.seed,cfg.tickRate,0},std::make_unique<game::GameCore>());sim.setup(data.rules,data.map);
    auto contentReader=platform::makeContentReader(args.project);
    actor::host(sim).setContentReader(contentReader);
    auto step = [&](Simulation& target) {
        const auto before = target.tick();
        const auto start = std::chrono::steady_clock::now();
        for (;;) {
            target.step();
            if (target.tick() != before) return;
            const auto elapsed = std::chrono::steady_clock::now() - start;
            require(nemi_game_fdg_actor_stall(std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count()));
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    };
    auto read=[](const std::string& path){std::ifstream f(path,std::ios::binary);if(!f)throw std::runtime_error("cannot read FPS save");return std::string(std::istreambuf_iterator<char>(f),{});};
    if(!args.loadFile.empty()){std::string error;if(!sim.deserialize(read(args.loadFile),&error))throw std::runtime_error(error);}
    const auto start = std::chrono::steady_clock::now();
    const auto schedule = nemi_game_fdg_actor_plan(sim.tick(), cfg.tickRate, args.maxSeconds,
        args.verifyRestore, args.restoreAt, !args.saveFile.empty(), args.saveAt);
    // A native simulation can re-enter the game library. Own the boundaries
    // before stepping, even if a streamed world has to wait repeatedly.
    std::array<ActorBoundary, 3> plan{};
    if (schedule.len > int64_t(plan.size())) throw std::runtime_error("invalid FPS schedule");
    if (schedule.len) std::copy_n(schedule.ptr, schedule.len, plan.begin());
    for (int64_t i = 0; i < schedule.len; ++i) {
        const auto& at = plan[size_t(i)];
        while (sim.tick() < at.tick && !sim.result()) step(sim);
        if (sim.tick() != at.tick) break;
        if (at.verify) {
            auto bytes=sim.serialize();Simulation check({args.seed,cfg.tickRate,0},std::make_unique<game::GameCore>());check.setup(data.rules,data.map);
            actor::host(check).setContentReader(contentReader);
            if(!check.deserialize(bytes)||check.checksum()!=sim.checksum())throw std::runtime_error("FPS restore mismatch");
            SimSnapshot snapshot;sim.saveState(snapshot);
            for(uint32_t i=0;i<args.restoreTicks;++i){step(sim);step(check);if(sim.checksum()!=check.checksum())throw std::runtime_error("FPS continuation mismatch");}
            sim.loadState(snapshot);
        }
        if (at.save) {
            std::ofstream out(args.saveFile, std::ios::binary);
            out << sim.serialize();
            if (!out) throw std::runtime_error("cannot write FPS save");
        }
    }
    auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-start).count();
    const auto text = nemi_game_fdg_actor_result(sim.result(), sim.tick(), ms, sim.checksum());
    std::printf("%.*s\n", int(text.len), text.ptr);
    return 0;
}

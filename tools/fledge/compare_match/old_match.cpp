// The match of the old C++ as numbers to compare the one in Fledge with: PROJECT MAP SEED OUT [STEPS]. Writes the whole rules and map (raw_rules.json,
// raw_map.json), the checksum after the setup and after each step (sums.txt), and the parts of the first checksum (parts.txt). A map that is refused:
// the words go to the output and the code is 1. It goes with the last C++ of engine/game; README.md here says how it is built.
#include "engine/core/Random.h"
#include "engine/data/JsonCompose.h"
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include "engine/game/Tiles.h"
#include "engine/sim/Simulation.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
using namespace nemi;


// Map JSON with tile-map terrain applied (2D games: the tileset decides cell kinds/levels/fields).
static Json loadMap(const std::string& mapPath, const std::string& projectDir) {
    Json map = Json::parseFile(mapPath);
    std::string err;
    auto read = [&](const std::string& p, std::string& out) {
        std::ifstream f(projectDir + "/" + p, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
    if (!game::applyTilesToMap(map, read, &err)) throw std::runtime_error(err);
    return map;
}

// rules.json with the game's scripts embedded (Script.h)
static Json loadRules(const std::string& rulesPath, const Json& map, const std::string& projectDir) {
    Json rules = readComposedJson(rulesPath, fileReader());   // + included files, extends applied
    std::string err;
    auto read = [&](const std::string& p, std::string& out) {
        std::ifstream f(projectDir + "/" + p, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
    if (!game::embedScripts(rules, map, read, &err)) throw std::runtime_error(err);
    return rules;
}

int main(int argc, char** argv) {
    if (argc < 5) { std::puts("old_match PROJECT MAP SEED OUT [STEPS]"); return 2; }
    const std::string project = argv[1], out = argv[4];
    const int steps = argc > 5 ? std::atoi(argv[5]) : 120;
    std::filesystem::create_directories(out);
    try {
        const Json game = Json::parseFile(project + "/game.json");
        const Json map = loadMap(project + "/" + argv[2], project);
        const Json rules = loadRules(project + "/" + game.getStr("rules", "rules.json"), map, project);
        std::ofstream(out + "/raw_rules.json") << rules.dump(-1);
        std::ofstream(out + "/raw_map.json") << map.dump(-1);
        SimConfig cfg;
        cfg.tickRate = uint32_t(rules["actor"].isObject() ? rules["actor"].getInt("tickRate", 60) : 20);
        cfg.seed = std::strtoull(argv[3], nullptr, 10);
        std::ofstream(out + "/start.txt") << cfg.seed << " " << cfg.tickRate << " " << steps;
        Simulation sim(cfg, std::make_unique<game::GameCore>());
        sim.setup(rules, map);
        {
            std::ofstream parts(out + "/parts.txt");
            for (const auto& e : sim.checksumSections(1).entries) parts << e.name << " " << e.hash << "\n";
        }
        std::ofstream sums(out + "/sums.txt");
        sums << sim.checksum() << "\n";
        for (int i = 0; i < steps; ++i) { sim.step(); sums << sim.checksum() << "\n"; }
    } catch (const std::exception& e) {
        std::printf("%s %s: %s\n", argv[1], argv[2], e.what());
        return 1;
    }
}

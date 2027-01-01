// Run with the path to tests/livepatch/twins. All three simulations use
// the same NativeStore, configuration validator and tick scheduling.
#include "engine/game/GameCore.h"
#include "engine/game/NativeLua.h"
#include "engine/data/JsonCompose.h"
#include "fledge_pulse.h"
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace nemi;
using namespace nemi::game;
std::unique_ptr<NativeModule> createPulseModule();
std::unique_ptr<NativeModule> createPulseModuleV2();

namespace {
using Program = std::shared_ptr<fledge_program>;
using Clock = std::chrono::steady_clock;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

std::string source(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::string s((std::istreambuf_iterator<char>(in)), {});
    check(!s.empty() && s.find('\0') == std::string::npos, "missing or invalid twin");
    return s;
}

Program openScript(const std::string& s) {
    char* error = nullptr;
    Program p(pulse_open(s.c_str(), &error), fledge_free);
    if (error) {
        std::cerr << error << '\n';
        fledge_free_error(error);
    }
    check(p && !fledge_is_jit(p.get()), "expected the interpreter");
    return p;
}

void reloadTest(const std::string& v1, const std::string& v2) {
    auto p = openScript(v1);
    int64_t value = 0;
    check(!pulse_tick(p.get(), 0, 7, 42, &value, nullptr) && value == 42, "first pulse");
    check(fledge_reload(p.get(), "fn tick(", nullptr) != 0, "bad source admitted");
    check(!pulse_tick(p.get(), 7, 7, 42, &value, nullptr) && value == 84, "failed reload lost v1");
    check(!fledge_reload(p.get(), v2.c_str(), nullptr), "v2 rejected");
    check(!pulse_tick(p.get(), 8, 7, 42, &value, nullptr) && value == 84, "off-period edit");
    check(!pulse_tick(p.get(), 14, 7, 42, &value, nullptr) && value == 168, "failed to double after edit");
    check(pulse_tick(p.get(), 0, 0, 42, &value, nullptr) && value == 168, "invalid config committed");
    check(!pulse_tick(p.get(), UINT32_MAX, 5, 1, &value, nullptr) && value == 170, "unsigned simulation tick");
    auto runaway = openScript("fn tick(now,period,amount,pulse:long)->long { var i=now\n while i<10000 { i+=1 }\n return i }");
    check(pulse_tick(runaway.get(), 0, 7, 42, &value, nullptr) == 101 && value == 170, "budget failure committed");
}

// The engine's factory is a plain function pointer. Stage only a program
// while setup creates the module. Each hook captures its program by value.
Program staged;
std::unique_ptr<NativeModule> interpreted() {
    auto module = createPulseModule();
    module->tick = [p = staged](GameCore&, Simulation& sim, NativeState& state) {
        auto& v = state.values;
        check(!pulse_tick(p.get(), sim.tick(), v.at("cfg.period"), v.at("cfg.amount"),
                          &v.at("pulse"), nullptr), "Fledge tick failed");
    };
    return module;
}

void compare(const Json& rules, const Json& map, NativeFactory factory,
             const std::string& fdg, const std::string& lua) {
    auto make = [&](NativeFactory f) {
        std::vector<NativeDefinition> defs{{"pulse", 1, f}};
        auto sim = std::make_unique<Simulation>(SimConfig{5, 20, 0, true}, std::make_unique<GameCore>(defs));
        sim->setup(rules, map);
        return sim;
    };
    staged = openScript(fdg);
    auto cpp = make(factory), script = make(interpreted), legacy = make(factory);
    check(legacy->applyLiveData("lua:pulse", lua) == LiveEditResult::Ok, "legacy script rejected");
    auto& game = cpp->module().as<GameCore>();
    auto& state = cpp->world().resource<NativeStore>()->modules.at(0);
    // Time identical, active ticks (simulation time 0) on detached state copies.
    auto bench = [&](const char* name, const NativeModule& instance) {
        auto copy = state;
        auto start = Clock::now();
        for (int i = 0; i < 10000; ++i) instance.tick(game, *cpp, copy);
        auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-start).count();
        std::cout << name << ' ' << ns << " ns ";
        return copy.values.at("pulse");
    };
    auto native = factory();
    auto old = makeLuaTwin(factory(), "pulse", lua);
    check(old != nullptr, "legacy wrapper unavailable");
    auto total = bench("native", *native);
    check(total > 0 && bench("Lua", *old) == total && bench("Fledge", *interpreted()) == total, "timed calls differ");
    staged.reset();
    SimSnapshot snap;
    for (int i = 0; i < 300; ++i) {
        if (i == 149) script->saveState(snap);
        cpp->step();
        script->step();
        legacy->step();
        if (i == 149) {
            script->loadState(snap);
            script->step();
        }
        check(cpp->stateChecksum() == script->stateChecksum(), "Fledge diverged");
        check(cpp->stateChecksum() == legacy->stateChecksum(), "Lua diverged");
    }
    check(!legacy->module().as<GameCore>().native().luaTwinErrors("pulse"), "Lua errors");
    std::cout << "ticks 300 sum " << total << " checksum " << cpp->stateChecksum() << '\n';
}
}

int main(int argc, char** argv) try {
    check(argc == 2, "expected the twins directory");
    const auto base = std::string(NEMI_TEMPLATES_DIR) + "/mushrooms/";
    const auto path = std::string(argv[1]) + "/";
    auto rules = readComposedJson(base + "rules.json", fileReader());
    auto map = Json::parseFile(base + "maps/duel.json");
    rules.set("nativeModules", Json::parse(R"([{"id":"pulse","config":{"period":7,"amount":1.5,"unit":"mushroom"}}])"));
    auto v1 = source(path+"pulse.twin.fdg"), v2 = source(path+"pulse_v2.twin.fdg");
    reloadTest(v1, v2);
    compare(rules, map, createPulseModule, v1, source(path+"pulse.twin.lua"));
    compare(rules, map, createPulseModuleV2, v2, source(path+"pulse_v2.twin.lua"));
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

// Training range: the rules commands "enable_oaks" / "disable_oaks" ("native": "selection_range") switch
// the player's oaks between the scenery type and the selectable type. Project C++ module
// (docs/native-modules.md), ported from the former scripts/selection.lua (2026-12-05).
#include "engine/game/GameCore.h"
#include "engine/game/Native.h"
#include <memory>
#include <stdexcept>
#include <string>

namespace {
using namespace aiverse;
using namespace aiverse::game;

class SelectionRules final : public NativeModule {
public:
    void setup(GameCore& game, Simulation&, NativeState& state, const Json& config) const override {
        auto type = [&](const char* key, const char* def) {
            const int t = game.rules().findType(config.getStr(key, def));
            if (t < 0) throw std::runtime_error(std::string("native module 'selection_range': unknown type in '") + key + "'");
            return int64_t(t);
        };
        state.values["plain"] = type("plain", "oak");
        state.values["marked"] = type("marked", "markedOak");
    }
    bool scriptCommand(GameCore& game, Simulation& sim, NativeState& state, const ScriptCommandDef& def,
                       const Command& cmd) const override {
        const auto& v = state.values;
        int64_t from, to;
        if (def.id == "enable_oaks") { from = v.at("plain"); to = v.at("marked"); }
        else if (def.id == "disable_oaks") { from = v.at("marked"); to = v.at("plain"); }
        else return false;
        for (Entity oak : game.unitsOf(sim, cmd.player, int(from))) game.transformUnit(sim, oak, uint16_t(to));
        return true;
    }
};
} // namespace

std::unique_ptr<aiverse::game::NativeModule> createSelectionRules() { return std::make_unique<SelectionRules>(); }

// SpectraFX opt-in project GPU event routes, authored as fx/gpu/routes.json.
// Safe default: only events belonging to the local viewer are forwarded.
// Presentation routing does not mutate or subscribe to authoritative ECS state.
#pragma once
#include <cstdint>
#include <unordered_map>
#include <string>
#include <optional>
#include "../data/Json.h"
#include "SpectraFxHybridPlayback.h"
#include "SpectraFxSignificance.h"

namespace nemi::fx {

struct SpectraFxGpuEventRoute {
    uint16_t eventType = 0;
    SpectraFxHybridPlayback::Route playback;
    // A source game must explicitly opt in to its own event types. Never
    // render opponents' hidden events merely because they exist in the sim.
    bool ownPlayerOnly = true;
    float importance = 1.0f; // host-defined presentation order, not gameplay
};

class SpectraFxGpuRouteAsset {
public:
    using Routes = std::unordered_map<uint16_t, SpectraFxGpuEventRoute>;
    // Nothing changes if the file is refused; `error` gets the reason (engine/fledge/effect_routes.fdg).
    static bool read(const Json& doc, Routes& result, std::string* error=nullptr,
                     SpectraFxGpuBudgetGovernor::Config* gpuBudget=nullptr,
                     std::optional<FxQuality>* sceneQuality=nullptr,
                     SpectraFxSignificance::Config* cuePriority=nullptr);
    static bool readText(const std::string& text,Routes& routes,
                         std::string* error=nullptr,
                         SpectraFxGpuBudgetGovernor::Config* gpuBudget=nullptr,
                         std::optional<FxQuality>* sceneQuality=nullptr,
                         SpectraFxSignificance::Config* cuePriority=nullptr);
};
} // namespace nemi::fx

#pragma once
// Immutable map input for one initially dry NEREID grid. The host resolves
// the authored surface ID to an existing body before publishing the resource.
#include "LiquaFlood.h"
#include "engine/data/fledge/RuleRows.h"
#include <optional>

namespace nemi::fluid {

struct LiquaFloodScene {
    uint32_t surfaceId = 0;
    lib::nereid::WaterFloodResource grid;
    std::vector<LiquaFloodLink> links;

    lib::nereid::WaterFloodResource bind(Entity body) const {
        auto result = grid;
        for (auto& port : result.ports)
            if (port.kind == lib::nereid::WaterFloodPortKind::Inflow) port.waterBody = body;
        lib::nereid::validateNereidFlood(result);
        return result;
    }
};

// Map I/O only (liquid_file.fdg). The initial resource is validated once during setup.
// All routing is implemented by NEREID. LIQUA owns the existing exchange.
inline LiquaFloodScene liquaReadFlood(fledge::RuleRows& in) {
    namespace nw = lib::nereid;
    LiquaFloodScene scene;
    auto& grid = scene.grid;
    in(scene.surfaceId, grid.gridCm, grid.originXcm, grid.originZcm);
    in.list(grid.cells, [&](nw::WaterFloodCell& c) { in(c.x, c.z, c.groundCm); });
    try { nw::validateNereidFlood(grid); }
    catch (const std::invalid_argument& e) { throw JsonError(std::string("flood: ") + e.what()); }
    in.list(scene.links, [&](LiquaFloodLink& link) {
        uint32_t maxCm = 0;
        in(link.x, link.z, link.release, maxCm);
        if (link.release) in(link.jetCmPerSec);
        else in(link.lipCm, link.maxIntake);
        grid.ports.push_back({link.x, link.z, link.release ? nw::WaterFloodPortKind::Outflow : nw::WaterFloodPortKind::Inflow, maxCm});
    });
    return scene;
}

inline void liquaWriteFlood(fledge::RuleRow& to, const LiquaFloodScene& scene) {
    const auto& grid = scene.grid;
    to(scene.surfaceId)(grid.gridCm)(grid.originXcm)(grid.originZcm)(int64_t(grid.cells.size()));
    for (const auto& c : grid.cells) to(c.x)(c.z)(c.groundCm);
    to(int64_t(scene.links.size()));
    for (size_t i = 0; i < scene.links.size(); ++i) {
        const auto& link = scene.links[i];
        to(link.release)(link.x)(link.z)(grid.ports.at(i).maxCmPerTick);
        if (link.release) to(link.jetCmPerSec);
        else to(link.lipCm)(link.maxIntake);
    }
}

} // namespace nemi::fluid

#pragma once
// Shared adapter connecting spline road spans (engine/roads) to the ARCHON engineering
// bridge generator (engine/toolkit/BridgeGenerator.h). The materials and
// the sizes are in engine/fledge/road_stuff.fdg. No GPU.
#include "RoadNet.h"
#include "engine/roads/fledge/RoadLooks.h"
#include "engine/toolkit/BridgeGenerator.h"
#include <algorithm>
#include <cstdint>
#include <vector>

namespace nemi::roads {

// Zero-I/O inline architectural material table used when RoadView builds a ARCHON bridge
// directly from RoadEdge::bridge without requiring a separate JSON style file on disk.
inline const nemi::lib::systems::BuildingStyle& defaultRoadBridgeStyle() {
    using namespace nemi::lib::systems;
    static const BuildingStyle kStyle = [] {
        BuildingStyle s;
        s.id = "road-bridge-builtin";
        s.name = "RoadView Builtin Bridge Style";
        for (int i = 0; i < fledge::kRoadBridgeParts; ++i) {
            const fledge::RoadStuff look = fledge::roadBridgePart(i);
            StyleMaterial m{};
            m.id = fledge::roadBridgePartName(i);
            m.color = {look.color[0], look.color[1], look.color[2]};
            m.metallic = look.metallic;
            m.roughness = look.roughness;
            m.emissive = {look.light[0], look.light[1], look.light[2]};
            m.emissiveStrength = look.lightStrength;
            s.materials.push_back(m);
        }
        enum { iConcrete, iSteel, iAsphalt, iStone, iTimber, iGlow, iGlass };
        s.shell = iConcrete;
        s.interior = iConcrete;
        s.roof = iConcrete;
        s.structure.hull = iConcrete;
        s.structure.plate = iConcrete;
        s.structure.dark = iSteel;
        s.structure.pad = iAsphalt;
        s.structure.glow = iGlow;
        s.facade.groundMaterial = iStone;
        s.facade.timberMaterial = iTimber;
        s.engineering.frameMaterial = iSteel;
        s.engineering.secondaryMaterial = iSteel;
        s.window.glass = iGlass;
        s.window.lit = iGlow;
        return s;
    }();
    return kStyle;
}

inline nemi::lib::systems::BridgeSpec bridgeSpecForRoadSpan(
    const RoadEdge& edge, float spanLenM, float deckWidthM, float deckHeightM) {
    using namespace nemi::lib::systems;
    BridgeSpec spec;
    spec.scheme = parseBridgeScheme(edge.bridge.scheme);
    spec.material = parseBridgeMaterial(edge.bridge.material);
    const fledge::RoadBridgeSize size = fledge::roadBridgeSize({spanLenM, deckWidthM, deckHeightM, float(edge.bridge.waterLevel.toDouble()),
                                                                float(edge.bridge.openFraction.toDouble())});
    spec.length = size.length;
    spec.width = size.width;
    spec.deckHeight = size.height;
    spec.waterLevel = size.water;
    spec.openFraction = size.open;
    spec.footingDepth = 1.8f;
    spec.spans = edge.bridge.spans;
    spec.sidewalks = true;
    spec.streetLamps = true;
    spec.seed = uint64_t(std::max<int32_t>(1, edge.id));
    spec.detail = BuildingDetailMode::Standard;
    return spec;
}

// A bridge as road_strips.fdg bends it along a road: the height of its road, its width and length, then for each triangle the
// material and three corners (place, normal, u, v), in metres. Empty if this road cannot have one.
inline std::vector<float> roadBridgeRow(const RoadEdge& edge, float spanLenM, float deckWidthM, float deckHeightM) {
    using namespace nemi::lib::systems;
    const BridgeSpec spec = bridgeSpecForRoadSpan(edge, spanLenM, deckWidthM, deckHeightM);
    const auto br = generateBridge(defaultRoadBridgeStyle(), spec);
    if (!br) return {};
    std::vector<float> row{br.deckTopY, spec.width, spec.length};
    const auto& mesh = br.structure.mesh;
    for (const auto& part : mesh.parts) {
        if (part.material < 0 || size_t(part.material) >= mesh.materials.size()) continue;
        const float material = float(fledge::roadBridgeStuff(mesh.materials[size_t(part.material)].id));
        for (size_t k = 0; k + 2 < part.indices.size(); k += 3) {
            row.push_back(material);
            for (size_t c = k; c < k + 3; ++c) {
                const auto& v = mesh.vertices[part.indices[c]];
                row.insert(row.end(), {v.pos[0], v.pos[1], v.pos[2], v.nrm[0], v.nrm[1], v.nrm[2], v.uv[0], v.uv[1]});
            }
        }
    }
    return row;
}

} // namespace nemi::roads

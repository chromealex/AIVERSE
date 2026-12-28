#pragma once
// Shared adapter connecting spline road spans (engine/roads) to the ARCHON engineering
// bridge generator (engine/toolkit/BridgeGenerator.h). Pure CPU math, zero GPU or
// game dependencies; consumed directly by RoadView.cpp and unit tests.
#include "RoadNet.h"
#include "RoadView.h"
#include "engine/toolkit/BridgeGenerator.h"
#include <algorithm>
#include <cmath>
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
        auto addMat = [&](const char* id, float r, float g, float b, float met, float rough, bool glow = false) {
            StyleMaterial m{};
            m.id = id;
            m.color = {r, g, b};
            m.metallic = met;
            m.roughness = rough;
            if (glow) { m.emissive = {1.0f, 0.92f, 0.72f}; m.emissiveStrength = 2.0f; }
            const int idx = int(s.materials.size());
            s.materials.push_back(m);
            return idx;
        };
        const int iConcrete = addMat("concrete", 0.56f, 0.56f, 0.54f, 0.04f, 0.86f);
        const int iSteel    = addMat("steel",    0.22f, 0.25f, 0.29f, 0.78f, 0.42f);
        const int iAsphalt  = addMat("pad",      0.16f, 0.17f, 0.18f, 0.02f, 0.90f);
        const int iStone    = addMat("stone",    0.52f, 0.50f, 0.46f, 0.02f, 0.92f);
        const int iTimber   = addMat("timber",   0.38f, 0.26f, 0.16f, 0.02f, 0.82f);
        const int iGlow     = addMat("light",    0.95f, 0.90f, 0.72f, 0.05f, 0.25f, true);
        const int iGlass    = addMat("glass",    0.16f, 0.24f, 0.30f, 0.18f, 0.14f);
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

inline int mapBridgeStyleMaterialToRoadView(const std::string& matId) {
    if (matId == "steel" || matId == "trim" || matId == "iron") return RoadView::kDark;
    if (matId == "pad" || matId == "asphalt") return RoadView::kAsphalt;
    if (matId == "stone") return RoadView::kCobble;
    if (matId == "timber") return RoadView::kWood;
    if (matId == "light") return RoadView::kGlow;
    if (matId == "glass") return RoadView::kGlass;
    return RoadView::kBridge;
}

inline nemi::lib::systems::BridgeSpec bridgeSpecForRoadSpan(
    const RoadEdge& edge, float spanLenM, float deckWidthM, float deckHeightM) {
    using namespace nemi::lib::systems;
    BridgeSpec spec;
    spec.scheme = parseBridgeScheme(edge.bridge.scheme);
    spec.material = parseBridgeMaterial(edge.bridge.material);
    spec.length = std::clamp(spanLenM, 12.f, 320.f);
    spec.width = std::clamp(deckWidthM, 4.f, 36.f);
    spec.deckHeight = std::clamp(deckHeightM, 2.2f, 45.f);
    spec.waterLevel = std::clamp(float(edge.bridge.waterLevel.toDouble()), 0.f, std::max(0.f, spec.deckHeight - 1.0f));
    spec.footingDepth = 1.8f;
    spec.spans = edge.bridge.spans;
    spec.openFraction = std::clamp(float(edge.bridge.openFraction.toDouble()), 0.f, 1.f);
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
    const BridgeSpec spec = bridgeSpecForRoadSpan(edge, std::max(12.f, spanLenM), deckWidthM, deckHeightM);
    const auto br = generateBridge(defaultRoadBridgeStyle(), spec);
    if (!br) return {};
    std::vector<float> row{br.deckTopY, spec.width, spec.length};
    const auto& mesh = br.structure.mesh;
    for (const auto& part : mesh.parts) {
        if (part.material < 0 || size_t(part.material) >= mesh.materials.size()) continue;
        const float material = float(mapBridgeStyleMaterialToRoadView(mesh.materials[size_t(part.material)].id));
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

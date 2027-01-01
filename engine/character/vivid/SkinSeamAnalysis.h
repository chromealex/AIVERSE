// Detect shared skin vertices whose primitive palettes interpret the same
// 8-bit vertex joint slots differently. In Fledge: engine/fledge/skin_weights.fdg.
// Read-only; no morph/LOD remapping.
#pragma once
#include "engine/render/Model.h"
#include <cstdint>
#include <vector>

namespace nemi::vivid {
struct SkinSeamConflict {
    std::uint32_t vertex=0;
    std::size_t firstMesh=0,firstPrimitive=0;
    std::size_t otherMesh=0,otherPrimitive=0;
};
class SkinSeamAnalysis final {
public:
    static std::vector<SkinSeamConflict> detect(
        const render::Model& model,std::size_t maxConflicts=65536);
};
} // namespace nemi::vivid

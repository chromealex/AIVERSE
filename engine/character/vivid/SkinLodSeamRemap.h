// Extend authored LOD correspondence for appended seam-clone vertices.
// Immutable sidecar remains untouched; clones inherit their source vertex
// barycentric sample and are published only on the private candidate model.
#pragma once
#include "MorphLodMapping.h"
#include "SkinSeamSplit.h"
#include <vector>

namespace nemi::vivid {
class SkinLodSeamRemap final {
public:
    static MorphLodMapping expandTarget(
        const MorphLodMapping& original,
        const std::vector<SkinSeamSplit::Clone>& clones,
        std::size_t targetMesh);
};
} // namespace nemi::vivid

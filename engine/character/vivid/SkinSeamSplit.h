// VIVID pre-upload palette seam separation with full-model morph replication.
// Source vertex IDs never move. Clones append at the end of the model stream.
// This bounded authoring operation is intentionally independent of all games.
#pragma once
#include "SkinSeamAnalysis.h"
#include "SparseMorph.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::vivid {
class SkinSeamSplit final {
public:
    struct Clone {std::uint32_t source=0,target=0;std::size_t mesh=0,primitive=0;};
    struct Result {
        std::vector<Clone> clones;
        std::size_t primitives=0;
    };
    // Guarantees no writes to source Model or source facial sparse data
    // until the whole replacement has been compiled successfully.
    static Result apply(render::Model& model,SparseMorphLibrary& morph,
                        std::size_t maxClones=65536);
};
} // namespace nemi::vivid

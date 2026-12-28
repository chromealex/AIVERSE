// Per-scene grouping of model items whose materials resolve to the same GPU state.
#pragma once
#include "Model.h"
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class ModelMaterialGroups {
public:
    // Material GPU-state equivalence is pass-independent within one scene.
    // Resolve each distinct (model, material) once for shadows, colour,
    // reflection and outline. All containers are cleared at beginScene(),
    // retaining capacity to avoid per-pass allocations. Distinct pointers
    // still require exact GPU-state equivalence, never pointer-only batching.
    struct MaterialStatePointer {
        const Material* material = nullptr;
        const Model* model = nullptr;
        bool operator==(const MaterialStatePointer&) const = default;
    };
    struct MaterialStatePointerHash {
        size_t operator()(const MaterialStatePointer& p) const {
            const size_t a = std::hash<const Material*>{}(p.material);
            const size_t b = std::hash<const Model*>{}(p.model);
            return a ^ (b + size_t(0x9e3779b9) + (a << 6) + (a >> 2));
        }
    };
    void clear() {
        materialStateIds_.clear();
        materialHashCandidates_.clear();
        materialRepresentatives_.clear();
        materialItemIds_.clear();
    }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::unordered_map<MaterialStatePointer, uint32_t, MaterialStatePointerHash> materialStateIds_;
    std::unordered_map<uint64_t, std::vector<uint32_t>> materialHashCandidates_;
    std::vector<uint32_t> materialRepresentatives_;
    std::vector<uint32_t> materialItemIds_; // UINT32_MAX = unclassified
};

} // namespace aiverse::render

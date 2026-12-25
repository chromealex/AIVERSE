// Caches of unchanged models in the forward renderer: eligibility, culling state, draw packets and shared material
// hashes, keyed by persistent identity and revisions.
#pragma once
#include "Model.h"
#include "ModelStaticEligibility.h"
#include "Renderer3DItems.h"
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class StaticModelCaches {
public:
    using ModelItem = renderer3d_detail::ModelItem;

    // Opt-in CPU cache of per-node rigid bind transforms for stationary objects
    // with stable persistentId. Does NOT cache visibility, LOD, materials or draws.
    struct StaticModelCacheStats {
        uint64_t hits = 0, rebuilds = 0, declined = 0, evicted = 0;
        size_t live = 0;
    };
    // Invariant model eligibility is classified once per geometry revision
    // instead of traversing node and primitive arrays for every instance.
    struct StaticEligibilityStats {
        uint64_t hits = 0, misses = 0, evicted = 0;
        size_t live = 0;
    };
    struct StaticRenderPacketStats {
        uint64_t hits = 0, rebuilds = 0, declined = 0, evicted = 0;
        size_t live = 0, retainedBytes = 0;
    };
    struct SharedMaterialStateStats {
        uint64_t hits = 0, misses = 0, evicted = 0;
        size_t live = 0, retainedBytes = 0;
    };
    // Immutable rigid packet templates; views / shadows / depth are replayed
    // for the current camera. Stored items own no GPU or Model resources.
    struct StaticPacketEntry {
        ModelDraw draw;
        uint64_t geometryRevision = 0;
        uint64_t materialRevision = 0;
        // 0: conservative per-packet GPU-state equality. Nonzero: shared
        // versioned-owner signature, checked via a monotonic renderer serial.
        uint64_t sharedMaterialSerial = 0;
        uint32_t vertexBuffer = 0, indexBuffer = 0;
        uint64_t seen = 0;
        std::vector<Material> materialsSnapshot;
        std::vector<uint64_t> materialHashes;
        std::vector<int> selectedMeshes; // by node index; -1 = node without mesh
        // Node-level material assignments may be owned by a transient caller.
        // Compare a value snapshot on replay; never retain vector pointers.
        bool hasNodeMaterialOverride = false;
        std::vector<int> nodeMaterialSnapshot;
        std::vector<ModelItem> items;
    };
    static size_t staticPacketBytes(const StaticPacketEntry& packet) {
        return packet.items.size() * sizeof(ModelItem) +
            packet.materialsSnapshot.size() * sizeof(Material) +
            packet.materialHashes.size() * sizeof(uint64_t) +
            packet.selectedMeshes.size() * sizeof(int) +
            packet.nodeMaterialSnapshot.size() * sizeof(int);
    }
    // Reused per-draw scratch: hot packet replay must not allocate one vector
    // for every visible entity. Renderer3D submission is non-reentrant.
    struct StaticPacketNodeState {
        bool inView = false, inShadow = false;
        int mesh = -1;
        size_t level = 0;
        bool transitioning = false;
    };
    // Immutable GPU material signatures shared by many static draw packets.
    // Key is an explicit owner token scoped to a Model, never Material* or a
    // temporary vector allocation address. Revisions are owner supplied.
    struct MaterialOwnerKey {
        const Model* model = nullptr;
        uint64_t ownerKey = 0;
        bool operator==(const MaterialOwnerKey&) const = default;
    };
    struct MaterialOwnerKeyHash {
        size_t operator()(const MaterialOwnerKey& p) const {
            const size_t a = std::hash<const Model*>{}(p.model);
            const size_t b = std::hash<uint64_t>{}(p.ownerKey);
            return a ^ (b + size_t(0x9e3779b9) + (a << 6) + (a >> 2));
        }
    };
    struct SharedMaterialEntry {
        uint64_t ownerRevision = 0, modelMaterialRevision = 0;
        uint64_t geometryRevision = 0, serial = 0, seen = 0;
        size_t count = 0;
        int minVertexOffsetQuality = 2147483647; // INT_MAX = no displacement
        std::vector<uint64_t> hashes; // resolved GPU state, computed once/revision
    };
    struct StaticCacheEntry {
        StaticModelCache cache;
        uint64_t seen = 0;
        uint32_t vertexBuffer = 0, indexBuffer = 0;
        uint64_t geometryRevision = 0;
    };
    struct StaticEligibilityEntry {
        ModelStaticEligibility eligibility{};
        uint64_t geometryRevision = 0;
        uint64_t seen = 0;
        uint32_t vb = 0, ib = 0;
        size_t nodes = 0, meshes = 0, bindNodes = 0;
        size_t skins = 0, materials = 0;
        const GeometryData* geometry = nullptr;
    };
    void invalidate(uint64_t persistentId);
    void invalidateSharedMaterialState(const Model* model, uint64_t materialOwnerKey);
    const SharedMaterialEntry* sharedMaterialState(
        const Model& model, const ModelDraw& draw,
        const std::vector<Material>& materials);
    ModelStaticEligibility eligibility(const Model& source);
    void clear();
    void beginScene();   // reads the opt-in flags and retires entries no view has used for a while

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::vector<StaticPacketNodeState> staticPacketNodeScratch_;
    std::unordered_map<MaterialOwnerKey, SharedMaterialEntry, MaterialOwnerKeyHash>
        staticMaterialOwners_;
    uint64_t staticMaterialOwnerSerial_ = 0;
    uint64_t staticMaterialOwnerEpoch_ = 0;
    size_t staticMaterialOwnerBytes_ = 0;
    SharedMaterialStateStats sharedMaterialStateStats_{};
    std::unordered_map<uint64_t, StaticPacketEntry> staticRenderPackets_;
    size_t staticRenderPacketBytes_ = 0;
    StaticRenderPacketStats staticRenderPacketStats_{};
    bool staticRenderPacketsEnabled_ = false;
    uint64_t staticRenderPacketEpoch_ = 0;
    std::unordered_map<uint64_t, StaticCacheEntry> staticModelCaches_;
    uint64_t staticModelCacheEpoch_ = 0;
    bool staticModelCacheEnabled_ = false;
    StaticModelCacheStats staticModelCacheStats_{};
    std::unordered_map<const Model*, StaticEligibilityEntry> staticModelEligibility_;
    uint64_t staticEligibilityEpoch_ = 0;
    StaticEligibilityStats staticEligibilityStats_{};
};

} // namespace aiverse::render

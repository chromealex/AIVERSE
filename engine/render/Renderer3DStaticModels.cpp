// Caches of unchanged models in the forward renderer (Renderer3DStaticModels.h).
#include "Renderer3D.h"
#include "StaticModelCachePolicy.h"
#include <algorithm>
#include <limits>
#include <utility>
#include <vector>

namespace aiverse::render {

const Renderer3D::SharedMaterialEntry* StaticModelCaches::sharedMaterialState(
    const Model& model, const ModelDraw& draw,
    const std::vector<Material>& materials) {
    if (!draw.materialOwnerKey || !draw.materialOwnerRevision ||
        !draw.staticPacketRevision || !draw.persistentId ||
        !(draw.flags & kDrawStatic) || materials.empty())
        return nullptr;
    // Large unique/streamed material sets use exact per-packet validation.
    // Cap owner count and the actual retained signature payload separately.
    constexpr size_t kMaxMaterialEntries = 4096;
    constexpr size_t kMaxMaterialBytes = 8u * 1024u * 1024u;
    constexpr size_t kMaxMaterialsPerOwner = 512;
    if (materials.size() > kMaxMaterialsPerOwner) return nullptr;
    const MaterialOwnerKey key{&model, draw.materialOwnerKey};
    auto it = staticMaterialOwners_.find(key);
    if (it != staticMaterialOwners_.end()) {
        SharedMaterialEntry& state = it->second;
        if (state.ownerRevision == draw.materialOwnerRevision &&
            state.modelMaterialRevision == model.materialRevision &&
            state.geometryRevision == model.geometryRevision &&
            state.count == materials.size()) {
            state.seen = staticMaterialOwnerEpoch_;
            ++sharedMaterialStateStats_.hits;
            return &state;
        }
    }
    ++sharedMaterialStateStats_.misses;
    const size_t newBytes = materials.size() * sizeof(uint64_t);
    const size_t replacedBytes = it == staticMaterialOwners_.end()
        ? 0 : it->second.hashes.size() * sizeof(uint64_t);
    if ((it == staticMaterialOwners_.end() &&
         staticMaterialOwners_.size() >= kMaxMaterialEntries) ||
        newBytes > kMaxMaterialBytes ||
        newBytes > kMaxMaterialBytes - (staticMaterialOwnerBytes_ - replacedBytes))
        return nullptr;
    // Every new owner revision receives a different serial, so packets
    // referencing an earlier signature can never accidentally hot-replay.
    // The cache is effectively bounded far below the 64-bit wrap interval.
    SharedMaterialEntry& state = staticMaterialOwners_[key];
    state.hashes = staticPacketMaterialHashes(model, materials);
    state.minVertexOffsetQuality = std::numeric_limits<int>::max();
    for (const Material& material : materials)
        if (material.shaderGraph &&
            material.shaderGraph->outputs.count("vertexOffset"))
            state.minVertexOffsetQuality = std::min(
                state.minVertexOffsetQuality, int(material.shaderGraph->minQuality));
    state.ownerRevision = draw.materialOwnerRevision;
    state.modelMaterialRevision = model.materialRevision;
    state.geometryRevision = model.geometryRevision;
    state.count = materials.size();
    state.seen = staticMaterialOwnerEpoch_;
    // A wrap can only occur after 2^64 signature changes; treat it as
    // a global packet invalidation rather than reusing an old serial.
    if (++staticMaterialOwnerSerial_ == 0) {
        staticRenderPackets_.clear();
        staticRenderPacketBytes_ = 0;
        staticMaterialOwnerSerial_ = 1;
    }
    state.serial = staticMaterialOwnerSerial_;
    staticMaterialOwnerBytes_ = staticMaterialOwnerBytes_ - replacedBytes + newBytes;
    return &state;
}

ModelStaticEligibility StaticModelCaches::eligibility(const Model& source) {
    // Model* is a lookup key, not proof of identity or unchanged content.
    // Revision, GPU allocation, public cardinalities and geometry attachment
    // are checked on every hit; asset owners must invalidate before destruction.
    auto it = staticModelEligibility_.find(&source);
    if (it != staticModelEligibility_.end()) {
        const auto& entry = it->second;
        if (entry.geometryRevision == source.geometryRevision &&
            entry.vb == source.vb.id && entry.ib == source.ib.id &&
            entry.nodes == source.nodes.size() &&
            entry.meshes == source.meshes.size() &&
            entry.bindNodes == source.bindWorld.size() &&
            entry.skins == source.skins.size() &&
            entry.materials == source.materials.size() &&
            entry.geometry == source.geometry.get()) {
            it->second.seen = staticEligibilityEpoch_;
            ++staticEligibilityStats_.hits;
            return entry.eligibility;
        }
    }
    ++staticEligibilityStats_.misses;
    const ModelStaticEligibility result = classifyModelStaticEligibility(source);
    // Retain the hottest assets without unbounded growth from procedural or
    // streamed one-shot models. At capacity, unmatched models are evaluated
    // directly until the next epoch sweep or an explicit asset invalidation.
    constexpr size_t kMaximumModelEntries = 8192;
    if (it != staticModelEligibility_.end() ||
        staticModelEligibility_.size() < kMaximumModelEntries) {
        StaticEligibilityEntry entry{};
        entry.eligibility = result;
        entry.geometryRevision = source.geometryRevision;
        entry.seen = staticEligibilityEpoch_;
        entry.vb = source.vb.id;
        entry.ib = source.ib.id;
        entry.nodes = source.nodes.size();
        entry.meshes = source.meshes.size();
        entry.bindNodes = source.bindWorld.size();
        entry.skins = source.skins.size();
        entry.materials = source.materials.size();
        entry.geometry = source.geometry.get();
        staticModelEligibility_[&source] = entry;
    }
    return result;
}

// Static cache entries hold borrowed Model/Primitive pointers only. Remove
// them before the owner unloads an asset or reuses a persistent draw identity.
// These methods must be called on the renderer's submission thread, between
// drawModel calls; they do not cancel items already queued this frame.
void StaticModelCaches::invalidate(uint64_t persistentId) {
    if (!persistentId) return;
    if (staticModelCaches_.erase(persistentId))
        ++staticModelCacheStats_.evicted;
    auto it = staticRenderPackets_.find(persistentId);
    if (it != staticRenderPackets_.end()) {
        staticRenderPacketBytes_ -= staticPacketBytes(it->second);
        staticRenderPackets_.erase(it);
        ++staticRenderPacketStats_.evicted;
    }
}

void StaticModelCaches::invalidateSharedMaterialState(
    const Model* model, uint64_t materialOwnerKey) {
    if (!model || !materialOwnerKey) return;
    auto it = staticMaterialOwners_.find(MaterialOwnerKey{model, materialOwnerKey});
    if (it == staticMaterialOwners_.end()) return;
    staticMaterialOwnerBytes_ -= it->second.hashes.size() * sizeof(uint64_t);
    staticMaterialOwners_.erase(it);
    ++sharedMaterialStateStats_.evicted;
}

void StaticModelCache::prepare(const Model& source,const mat4& transform) {
    model=&source;world=transform;transforms.clear();primitiveOffsets.clear();
    for(const auto& m:source.bindWorld)transforms.push_back(world*m);
    size_t offset=0;for(const auto& mesh:source.meshes){primitiveOffsets.push_back(offset);offset+=mesh.primitives.size();}
    displaced=std::any_of(source.materials.begin(),source.materials.end(),[](const Material& m){return m.shaderGraph&&m.shaderGraph->outputs.count("vertexOffset");});
    const auto c=(source.boundsMin+source.boundsMax)*.5f,e=(source.boundsMax-source.boundsMin)*.75f+float3{.1f,.1f,.1f};
    min={1e30f,1e30f,1e30f};max={-1e30f,-1e30f,-1e30f};
    for(int i=0;i<8;++i){auto p=world.transformPoint({c.x+(i&1?e.x:-e.x),c.y+(i&2?e.y:-e.y),c.z+(i&4?e.z:-e.z)});min=min3(min,p);max=max3(max,p);}
}

void StaticModelCaches::clear() {
    staticModelCaches_.clear();
    staticRenderPackets_.clear();
    staticModelEligibility_.clear();
    staticMaterialOwners_.clear();
    staticMaterialOwnerBytes_ = 0;
    staticMaterialOwnerSerial_ = 0;
    staticMaterialOwnerEpoch_ = 0;
    staticRenderPacketBytes_ = 0;
    staticModelCacheEpoch_ = 0;
    staticRenderPacketEpoch_ = 0;
    staticEligibilityEpoch_ = 0;
}

void StaticModelCaches::beginScene() {
    static const bool enableCpuStaticCache = [] {
        const char* value = std::getenv("AIVERSE_PERSISTENT_CPU_MODEL_CACHE");
        return value && std::strcmp(value, "1") == 0;
    }();
    staticModelCacheEnabled_ = enableCpuStaticCache;
    staticModelCacheStats_ = {};
    static const bool enablePackets = [] {
        const char* value = std::getenv("AIVERSE_PERSISTENT_CPU_PACKETS");
        return value && std::strcmp(value, "1") == 0;
    }();
    staticRenderPacketsEnabled_ = enablePackets;
    staticRenderPacketStats_ = {};
    staticEligibilityStats_ = {};
    sharedMaterialStateStats_ = {};
    if (staticRenderPacketsEnabled_) {
        ++staticMaterialOwnerEpoch_;
        if ((staticMaterialOwnerEpoch_ % 64u) == 0u) {
            for (auto it = staticMaterialOwners_.begin();
                 it != staticMaterialOwners_.end();) {
                if (staticMaterialOwnerEpoch_ > it->second.seen + 128u) {
                    staticMaterialOwnerBytes_ -= it->second.hashes.size() * sizeof(uint64_t);
                    it = staticMaterialOwners_.erase(it);
                    ++sharedMaterialStateStats_.evicted;
                } else ++it;
            }
        }
    }
    if (staticModelCacheEnabled_ || staticRenderPacketsEnabled_) {
        ++staticEligibilityEpoch_;
        // Memo is model-scoped, not per visible entity; keep entries alive
        // across transient Scene/Game viewports and prune abandoned assets.
        if ((staticEligibilityEpoch_ % 64u) == 0u) {
            for (auto it = staticModelEligibility_.begin();
                 it != staticModelEligibility_.end();) {
                if (staticEligibilityEpoch_ > it->second.seen + 128u) {
                    it = staticModelEligibility_.erase(it);
                    ++staticEligibilityStats_.evicted;
                } else ++it;
            }
        }
    }
    if (staticRenderPacketsEnabled_) {
        ++staticRenderPacketEpoch_;
        // Bound packet templates by retiring long-unseen object identities.
        // The grace period protects alternating Scene/Game viewports.
        if ((staticRenderPacketEpoch_ % 64u) == 0u) {
            for (auto it = staticRenderPackets_.begin(); it != staticRenderPackets_.end();) {
                if (it->second.seen + 4 < staticRenderPacketEpoch_) {
                    staticRenderPacketBytes_ -= staticPacketBytes(it->second);
                    it = staticRenderPackets_.erase(it);
                    ++staticRenderPacketStats_.evicted;
                } else ++it;
            }
        }
    }
    if (staticModelCacheEnabled_) {
        ++staticModelCacheEpoch_;
        // Bounded persistent memory. Delayed removal tolerates alternating
        // Scene/Game viewports and temporary invisibility without rebuilding.
        if ((staticModelCacheEpoch_ % 64u) == 0u) {
            for (auto it = staticModelCaches_.begin(); it != staticModelCaches_.end();) {
                if (it->second.seen + 4 < staticModelCacheEpoch_) {
                    it = staticModelCaches_.erase(it);
                    ++staticModelCacheStats_.evicted;
                } else ++it;
            }
        }
    }
}

} // namespace aiverse::render

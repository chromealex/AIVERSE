// Hardware ray-traced reflections, stage 2 (rt/materials): material and instance tables read at a
// ray hit. GPU-free bookkeeping (packing, stable slots, incremental dirty ranges, deferred slot
// reuse) plus an optional uploader to storage buffers and a bindless texture table (gfx::Device).
//
// ---- CONTRACT with rt/accel (TLAS / RtScene) ------------------------------------------------------
//  * Rows: RtScene publishes a STABLE row per objectId as the TLAS instance custom index
//    (RtInstanceRecord::userId == Vulkan instanceCustomIndex == Metal user_instance_id; rows may have
//    holes, table size RtSceneStats::tableSize). RtDrawObject::row carries that row and the instance
//    table writes the record exactly there: shaders read instances[customIndex] directly (no remap).
//    Objects without a row (row == kRtNoSlot, CPU tests / custom users) get a table-owned stable slot
//    (RtInstanceTable::slotOf); one table uses one of the two modes.
//  * Instance mask: bit0 opaque, bit1 transparent (alpha blended), bit2 alpha-tested (kRtMask*), equal
//    to gfx::kAccelMask*. RtInstanceGpu::mask holds the value put in the TLAS instance.
//  * Object ids, rows and draw data come from RtScene::instances() (rtDrawObjectsFromScene in
//    RtReflections.h): owner = Model* (or Mesh*), the Material* of the draw, tint, buffers and ranges.
//  * Geometry for barycentric interpolation: RtInstanceGpu carries the vertex/index buffer device
//    addresses (gfx::Device::bufferDeviceAddress: Vulkan buffer device address / Metal gpuAddress,
//    through RtGeometryResolver) and element offsets (firstIndex, baseVertex). Layouts: ModelVertex
//    (60 bytes: position 0, normal 12, uv 24, tangent 32, colour 48) or MeshVertex (28 bytes:
//    position 0, normal 12, RGBA8 colour 24; RtInstanceGpu::flags bit1). Indices are uint32.
//  * Material/texture tables: RtMaterialGpu[materialIndex] (176 B, subsurface rows last); texture indices address the bindless
//    gfx texture table (kRtNoTexture = absent). Unavailable bindless tables => RT path disabled.
// ----------------------------------------------------------------------------------------------------
#pragma once

#include "../gfx/Gfx.h"
#include "Math3D.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace aiverse::render {
struct Model;
struct Material;
struct Primitive;
}

namespace aiverse::render::rt {

constexpr uint32_t kRtNoTexture = 0xFFFFFFFFu;
constexpr uint32_t kRtNoSlot = 0xFFFFFFFFu;
constexpr uint32_t kRtMaxInstanceSlots = (1u << 24);     // Vulkan instanceCustomIndex is 24 bits
// TLAS instance mask bits (contract with rt/accel).
constexpr uint32_t kRtMaskOpaque = 1u, kRtMaskTransparent = 2u, kRtMaskAlphaTested = 4u;
// RtMaterialGpu::flags
constexpr uint32_t kRtMatDoubleSided = 1u, kRtMatAlphaTested = 2u, kRtMatAlphaBlend = 4u, kRtMatUnlit = 8u,
                   kRtMatGraphBaked = 16u, kRtMatVertexColors = 32u, kRtMatLinearBase = 64u,
                   kRtMatLinearEmissive = 128u, kRtMatTwoChannelNormal = 256u;

// std430 / Metal-compatible packed records. Field order is the GPU ABI (RtHitShading.h mirrors it).
struct alignas(16) RtMaterialGpu {
    float baseColor[4] = {1, 1, 1, 1};     // linear RGBA factor
    float emissive[3] = {0, 0, 0};         // linear, already * emissiveStrength
    float alphaCutoff = 0;                 // alpha-tested only
    float metallic = 0, roughness = 0.8f, normalScale = 1, occlusionStrength = 1;
    uint32_t baseTex = kRtNoTexture, normalTex = kRtNoTexture, ormTex = kRtNoTexture, emissiveTex = kRtNoTexture;
    float uvOffset[2] = {0, 0}, uvScale[2] = {1, 1};
    float uvRotation = 0;
    uint32_t flags = 0;
    uint32_t reserved[2] = {0, 0};
    // Universal subsurface block rows (Subsurface.h gpuPackSubsurface, the same five rows as the model
    // shader's U2); all zero = no subsurface. Read by the shared SubsurfaceShaders.h core at hits.
    float subsurface[5][4] = {};
};
static_assert(sizeof(RtMaterialGpu) == 176, "RtMaterialGpu ABI");

struct alignas(16) RtInstanceGpu {
    float normalRow[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};   // inverse-transpose rows; w unused
    float tint[4] = {1, 1, 1, 1};
    uint64_t vertexAddress = 0, indexAddress = 0;    // 0: not resolved (offset path / RT off)
    uint32_t materialIndex = kRtNoSlot;
    uint32_t mask = kRtMaskOpaque;
    uint32_t firstIndex = 0, indexCount = 0;
    uint32_t baseVertex = 0, vertexStride = 60;
    uint32_t flags = 0, reserved = 0;
};
static_assert(sizeof(RtInstanceGpu) == 112, "RtInstanceGpu ABI");

// Engine-agnostic material description (also built by tests without GPU textures).
struct RtMaterialSource {
    RtMaterialGpu constants;                 // texture fields ignored; set from the handles below
    gfx::TextureHandle baseTex, normalTex, ormTex, emissiveTex;
};
// Engine PBR Material -> source. Graph materials (Shader Graph) use their authored constants and the
// first graph texture as base colour when the material has no base texture (kRtMatGraphBaked); the
// per-pixel graph network is NOT evaluated at a hit (documented simplification). Occlusion: the ORM
// texture's R channel only when occlusionTex == mrTex (packed ORM), otherwise no texture AO.
RtMaterialSource materialSource(const Model& model, const Material& material);

// One drawable as the TLAS sees it (RtScene from rt/accel, or Renderer3D::collectRtDrawObjects).
struct RtDrawObject {
    uint64_t objectId = 0;                   // stable, nonzero
    const Model* model = nullptr;
    const Material* material = nullptr;
    int32_t materialIndex = -1;              // into model->materials; -1: override, keyed by `material`
    mat4 world;
    float4 tint{1, 1, 1, 1};
    bool transparent = false;                // drawn blended (alpha blend or kDrawTransparent)
    gfx::BufferHandle vertexBuffer, indexBuffer;
    uint32_t firstIndex = 0, indexCount = 0, baseVertex = 0;
    uint32_t row = kRtNoSlot;                // RtScene userId (TLAS custom index); kRtNoSlot = table slot
    bool meshVertices = false;               // 28-byte MeshVertex (Renderer3D meshes) instead of ModelVertex
    // Bytes per vertex (0 = 28 for meshVertices, else 60). Mesh-layout sources of custom renderers
    // may use a longer stride with the MeshVertex prefix (position, normal, RGBA8 colour).
    uint32_t vertexStride = 0;
    // Mesh-layout lit material (custom renderers): < 0 = defaults (roughness 0.6, metallic 0).
    float meshRoughness = -1.0f, meshMetallic = -1.0f;
};
constexpr uint32_t kRtInstMirrored = 1u, kRtInstMeshVertices = 2u;   // RtInstanceGpu::flags
struct RtGeometryAddress { uint64_t vertex = 0, index = 0; };
using RtGeometryResolver = std::function<RtGeometryAddress(const RtDrawObject&)>;

// Fence pair of the current update: slots released now become reusable once
// completedFence >= the submitted fence they were released at (gfx gpuSubmissionFence/gpuCompletedFence).
struct RtFences { uint64_t submitted = 0, completed = 0; };

// Inclusive-exclusive element range [first, first + count).
struct RtRange { uint32_t first = 0, count = 0; };

// Stable slot allocator with deferred reuse and coalesced dirty ranges.
class RtSlotAllocator {
public:
    uint32_t allocate(const RtFences& f);
    void release(uint32_t slot, const RtFences& f);
    void markDirty(uint32_t slot);
    std::vector<RtRange> takeDirtyRanges();
    uint32_t capacity() const { return capacity_; }     // high-water slot count
    uint32_t live() const { return live_; }
    size_t pendingFree() const { return deferred_.size(); }
private:
    std::vector<uint32_t> free_;
    struct Deferred { uint32_t slot; uint64_t fence; };
    std::vector<Deferred> deferred_;
    std::vector<uint32_t> dirty_;
    uint32_t capacity_ = 0, live_ = 0;
};

// Bindless texture slots: refcounted per texture handle, writes queued for writeTextureTable.
class RtTextureTable {
public:
    uint32_t acquire(gfx::TextureHandle texture, const RtFences& f);   // kRtNoTexture for invalid
    void release(uint32_t slot, const RtFences& f);
    struct Write { uint32_t slot; gfx::TextureHandle texture; };
    std::vector<Write> takeWrites() { return std::move(writes_); }
    uint32_t capacity() const { return slots_.capacity(); }
    uint32_t live() const { return slots_.live(); }
private:
    RtSlotAllocator slots_;
    std::unordered_map<uint32_t, std::pair<uint32_t, uint32_t>> byTexture_;   // texture id -> slot, refs
    std::vector<uint32_t> textureOfSlot_;
    std::vector<Write> writes_;
};

// Material records keyed by (owner, index); refcounted by instances; rewritten only when changed.
struct RtMaterialKey {
    const void* owner = nullptr; int32_t index = -1;
    bool operator==(const RtMaterialKey&) const = default;
};
struct RtMaterialKeyHash {
    size_t operator()(const RtMaterialKey& k) const {
        return std::hash<const void*>()(k.owner) ^ (std::hash<int32_t>()(k.index) * 0x9E3779B97F4A7C15ull);
    }
};
class RtMaterialTable {
public:
    explicit RtMaterialTable(RtTextureTable& textures) : textures_(textures) {}
    // Adds a reference; rewrites the record if its contents changed. Returns the material index.
    uint32_t acquire(const RtMaterialKey& key, const RtMaterialSource& source, const RtFences& f);
    void release(uint32_t index, const RtFences& f);
    const std::vector<RtMaterialGpu>& records() const { return records_; }
    std::vector<RtRange> takeDirtyRanges() { return slots_.takeDirtyRanges(); }
    uint32_t live() const { return slots_.live(); }
    uint32_t capacity() const { return slots_.capacity(); }
    uint64_t rewrites() const { return rewrites_; }
private:
    struct Entry { RtMaterialKey key; RtMaterialSource source; uint32_t refs = 0; uint32_t tex[4]{}; };
    void releaseTextures(Entry& e, const RtFences& f);
    RtTextureTable& textures_;
    RtSlotAllocator slots_;
    std::unordered_map<RtMaterialKey, uint32_t, RtMaterialKeyHash> byKey_;
    std::vector<Entry> entries_;
    std::vector<RtMaterialGpu> records_;
    uint64_t rewrites_ = 0;
};

struct RtUpdateStats {
    uint32_t instances = 0, added = 0, changed = 0, removed = 0, unchanged = 0, rejected = 0;
    uint32_t materials = 0, textures = 0;
};

// Instance records keyed by stable object id.
class RtInstanceTable {
public:
    RtInstanceTable(RtMaterialTable& materials) : materials_(materials) {}
    // Full frame list. Objects missing from `objects` are released (slots reused after the fence).
    RtUpdateStats update(std::span<const RtDrawObject> objects, const RtFences& f,
                         const RtGeometryResolver& geometry = {},
                         const std::function<RtMaterialSource(const RtDrawObject&)>& source = {});
    uint32_t slotOf(uint64_t objectId) const;
    const std::vector<RtInstanceGpu>& records() const { return records_; }
    std::vector<RtRange> takeDirtyRanges() { return slots_.takeDirtyRanges(); }
    uint32_t live() const { return slots_.live() + externalLive_; }
    uint32_t capacity() const { return std::max<uint32_t>(slots_.capacity(), uint32_t(records_.size())); }
    // Rows at least `rows` long (RtScene table size): a TLAS row whose object has no record (rejected material,
    // skipped draw object) reads an empty record (materialIndex kRtNoSlot), never memory past the uploaded table.
    void reserveRows(uint32_t rows);
private:
    struct Entry { uint32_t slot = kRtNoSlot; uint32_t material = kRtNoSlot; uint64_t seen = 0; RtMaterialKey key; bool external = false; };
    void vacate(uint32_t slot, uint64_t objectId);
    RtMaterialTable& materials_;
    RtSlotAllocator slots_;
    std::vector<uint64_t> rowOwner_;          // object id writing each row (0 = empty)
    uint32_t externalLive_ = 0;
    int mode_ = 0;                            // 0 unknown, 1 RtScene rows, 2 table slots
    std::unordered_map<uint64_t, Entry> byObject_;
    std::vector<RtInstanceGpu> records_;
    uint64_t generation_ = 0;
};

// Packs one instance (exposed for tests and RtScene).
RtInstanceGpu packInstance(const RtDrawObject& object, uint32_t materialIndex, const RtMaterialGpu& material,
                           const RtGeometryAddress& address);

// Material + instance + texture tables of one scene, with an optional GPU mirror.
class RtSceneTables {
public:
    RtSceneTables() : materials_(textures_), instances_(materials_) {}
    RtSceneTables(const RtSceneTables&) = delete;
    RtSceneTables& operator=(const RtSceneTables&) = delete;
    ~RtSceneTables();

    RtUpdateStats update(std::span<const RtDrawObject> objects, const RtFences& f,
                         const RtGeometryResolver& geometry = {},
                         const std::function<RtMaterialSource(const RtDrawObject&)>& source = {}) {
        lastStats_ = instances_.update(objects, f, geometry, source);
        lastStats_.textures = textures_.live();
        return lastStats_;
    }
    RtInstanceTable& instances() { return instances_; }
    const RtInstanceTable& instances() const { return instances_; }
    RtMaterialTable& materials() { return materials_; }
    RtTextureTable& textures() { return textures_; }

    // ---- GPU mirror. Requires textureTableCaps().supported; otherwise returns false with reason()
    // and the RT path must stay off. Call outside passes/encoders, inside a frame (uploads are queued
    // in order). Only dirty ranges are uploaded; buffers grow by doubling, old ones are destroyed
    // through the device's deferred destruction.
    bool upload(gfx::Device& dev, uint32_t textureTableCapacity = 4096);
    void releaseGpu(gfx::Device& dev);
    gfx::BufferHandle materialBuffer() const { return materialBuffer_; }
    gfx::BufferHandle instanceBuffer() const { return instanceBuffer_; }
    gfx::TextureTableHandle textureTable() const { return textureTable_; }
    uint32_t textureTableCapacity() const { return tableCapacity_; }
    const std::string& reason() const { return reason_; }
    struct Memory { size_t materialBytes = 0, instanceBytes = 0, textureTableEntries = 0, uploadedBytesLastFrame = 0; };
    Memory memory() const { return memory_; }
    const RtUpdateStats& lastStats() const { return lastStats_; }
private:
    bool uploadTable(gfx::Device& dev, gfx::BufferHandle& buffer, size_t& capacityBytes, const void* data,
                     size_t recordBytes, size_t records, std::vector<RtRange> ranges, const char* label);
    RtTextureTable textures_;
    RtMaterialTable materials_;
    RtInstanceTable instances_;
    RtUpdateStats lastStats_;
    gfx::Device* gpuDevice_ = nullptr;
    gfx::BufferHandle materialBuffer_, instanceBuffer_;
    size_t materialCapacityBytes_ = 0, instanceCapacityBytes_ = 0;
    gfx::TextureTableHandle textureTable_;
    uint32_t tableCapacity_ = 0;
    std::string reason_;
    Memory memory_;
};

} // namespace aiverse::render::rt

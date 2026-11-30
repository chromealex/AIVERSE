// RT material/instance tables (rt/materials stage 2). See RtMaterials.h for the rt/accel contract.
#include "RtMaterials.h"
#include "MaterialSubsurface.h"

#include "Model.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace aiverse::render::rt {

// ---------------------------------------------------------------- slot allocator
uint32_t RtSlotAllocator::allocate(const RtFences& f) {
    // Recycle deferred slots whose release fence has completed (never on a CPU frame count).
    for (size_t i = 0; i < deferred_.size();) {
        if (deferred_[i].fence <= f.completed) {
            free_.push_back(deferred_[i].slot);
            deferred_[i] = deferred_.back();
            deferred_.pop_back();
        } else ++i;
    }
    uint32_t slot;
    if (!free_.empty()) {
        // Lowest free slot first keeps the uploaded range compact.
        auto it = std::min_element(free_.begin(), free_.end());
        slot = *it;
        *it = free_.back();
        free_.pop_back();
    } else {
        if (capacity_ >= kRtMaxInstanceSlots) return kRtNoSlot;
        slot = capacity_++;
    }
    ++live_;
    markDirty(slot);
    return slot;
}

void RtSlotAllocator::release(uint32_t slot, const RtFences& f) {
    if (slot >= capacity_ || !live_) return;
    --live_;
    // Without a submitted fence (no GPU work recorded yet) the slot is immediately reusable.
    deferred_.push_back({slot, f.submitted});
}

void RtSlotAllocator::markDirty(uint32_t slot) { dirty_.push_back(slot); }

std::vector<RtRange> RtSlotAllocator::takeDirtyRanges() {
    std::vector<RtRange> ranges;
    if (dirty_.empty()) return ranges;
    std::sort(dirty_.begin(), dirty_.end());
    dirty_.erase(std::unique(dirty_.begin(), dirty_.end()), dirty_.end());
    RtRange r{dirty_[0], 1};
    for (size_t i = 1; i < dirty_.size(); ++i) {
        // Merge across small gaps (<= 4 records): fewer uploads beat a few redundant bytes.
        if (dirty_[i] <= r.first + r.count + 4) r.count = dirty_[i] - r.first + 1;
        else { ranges.push_back(r); r = {dirty_[i], 1}; }
    }
    ranges.push_back(r);
    dirty_.clear();
    return ranges;
}

// ---------------------------------------------------------------- textures
uint32_t RtTextureTable::acquire(gfx::TextureHandle texture, const RtFences& f) {
    if (!texture.valid()) return kRtNoTexture;
    auto it = byTexture_.find(texture.id);
    if (it != byTexture_.end()) { ++it->second.second; return it->second.first; }
    const uint32_t slot = slots_.allocate(f);
    if (slot == kRtNoSlot) return kRtNoTexture;
    (void)slots_.takeDirtyRanges();   // texture writes are tracked per slot below
    if (textureOfSlot_.size() <= slot) textureOfSlot_.resize(size_t(slot) + 1, 0);
    textureOfSlot_[slot] = texture.id;
    byTexture_[texture.id] = {slot, 1};
    writes_.push_back({slot, texture});
    return slot;
}

void RtTextureTable::release(uint32_t slot, const RtFences& f) {
    if (slot == kRtNoTexture || slot >= textureOfSlot_.size()) return;
    auto it = byTexture_.find(textureOfSlot_[slot]);
    if (it == byTexture_.end() || it->second.first != slot) return;
    if (--it->second.second) return;
    byTexture_.erase(it);
    textureOfSlot_[slot] = 0;
    // The entry is overwritten with the dummy only when the slot is reused (after the fence).
    slots_.release(slot, f);
}

// ---------------------------------------------------------------- materials
RtMaterialSource materialSource(const Model& model, const Material& m) {
    RtMaterialSource s;
    RtMaterialGpu& c = s.constants;
    c.baseColor[0] = m.baseColor.x; c.baseColor[1] = m.baseColor.y; c.baseColor[2] = m.baseColor.z; c.baseColor[3] = m.baseColor.w;
    c.emissive[0] = m.emissive.x * m.emissiveStrength;
    c.emissive[1] = m.emissive.y * m.emissiveStrength;
    c.emissive[2] = m.emissive.z * m.emissiveStrength;
    c.alphaCutoff = m.alpha == AlphaMode::Mask ? m.alphaCutoff : 0.0f;
    c.metallic = m.metallic; c.roughness = m.roughness; c.normalScale = m.normalScale;
    c.occlusionStrength = m.occlusionTex >= 0 && m.occlusionTex == m.mrTex ? m.occlusionStrength : 0.0f;
    c.uvOffset[0] = m.uvOffset.x; c.uvOffset[1] = m.uvOffset.y;
    c.uvScale[0] = m.uvScale.x; c.uvScale[1] = m.uvScale.y;
    c.uvRotation = m.uvRotation;
    uint32_t flags = 0;
    if (m.doubleSided) flags |= kRtMatDoubleSided;
    if (m.alpha == AlphaMode::Mask) flags |= kRtMatAlphaTested;
    if (alphaBlended(m.alpha) || m.transparent) flags |= kRtMatAlphaBlend;
    if (m.shading == ShadingModel::Unlit) flags |= kRtMatUnlit;
    if (m.vertexColors) flags |= kRtMatVertexColors;
    if (resolvedLinearBaseColor(model, m)) flags |= kRtMatLinearBase;
    if (resolvedLinearEmissive(model, m)) flags |= kRtMatLinearEmissive;
    if (resolvedBc5Normal(model, m)) flags |= kRtMatTwoChannelNormal;
    s.baseTex = resolvedMaterialTexture(model, m, &Material::baseTex);
    if (m.shaderGraph) {
        flags |= kRtMatGraphBaked;
        if (!s.baseTex.valid()) s.baseTex = resolvedGraphSourceTexture(model, m, 0);
    }
    s.normalTex = resolvedMaterialTexture(model, m, &Material::normalTex);
    s.ormTex = resolvedMaterialTexture(model, m, &Material::mrTex);
    s.emissiveTex = resolvedMaterialTexture(model, m, &Material::emissiveTex);
    c.flags = flags;
    // Subsurface: the material's effective block (old fields included), constant thickness at hits.
    if (subsurfaceShaderActive(m)) {
        const auto rows = gpuPackSubsurface(effectiveSubsurface(m), 0);
        std::memcpy(c.subsurface, rows.v, sizeof c.subsurface);
    }
    return s;
}

namespace {
bool sameSource(const RtMaterialSource& a, const RtMaterialSource& b) {
    return std::memcmp(&a.constants, &b.constants, sizeof a.constants) == 0 && a.baseTex == b.baseTex &&
           a.normalTex == b.normalTex && a.ormTex == b.ormTex && a.emissiveTex == b.emissiveTex;
}
}

void RtMaterialTable::releaseTextures(Entry& e, const RtFences& f) {
    for (uint32_t& t : e.tex) { textures_.release(t, f); t = kRtNoTexture; }
}

uint32_t RtMaterialTable::acquire(const RtMaterialKey& key, const RtMaterialSource& source, const RtFences& f) {
    uint32_t index;
    bool force = false;
    if (auto it = byKey_.find(key); it != byKey_.end()) {
        index = it->second;
        if (sameSource(entries_[index].source, source)) { ++entries_[index].refs; return index; }
    } else {
        index = slots_.allocate(f);
        if (index == kRtNoSlot) return kRtNoSlot;
        if (entries_.size() <= index) { entries_.resize(size_t(index) + 1); records_.resize(size_t(index) + 1); }
        entries_[index] = Entry{};
        entries_[index].key = key;
        for (uint32_t& t : entries_[index].tex) t = kRtNoTexture;
        byKey_[key] = index;
        force = true;
    }
    Entry& e = entries_[index];
    // New textures first, then release the old ones: a shared handle keeps its bindless slot.
    const gfx::TextureHandle handles[4] = {source.baseTex, source.normalTex, source.ormTex, source.emissiveTex};
    uint32_t next[4];
    for (int i = 0; i < 4; ++i) next[i] = textures_.acquire(handles[i], f);
    releaseTextures(e, f);
    std::memcpy(e.tex, next, sizeof next);
    RtMaterialGpu packed = source.constants;
    packed.baseTex = next[0]; packed.normalTex = next[1]; packed.ormTex = next[2]; packed.emissiveTex = next[3];
    if (force || std::memcmp(&records_[index], &packed, sizeof packed) != 0) {
        records_[index] = packed;
        slots_.markDirty(index);
        ++rewrites_;
    }
    e.source = source;
    ++e.refs;
    return index;
}

void RtMaterialTable::release(uint32_t index, const RtFences& f) {
    if (index >= entries_.size()) return;
    Entry& e = entries_[index];
    if (!e.refs || --e.refs) return;
    releaseTextures(e, f);
    byKey_.erase(e.key);
    e = Entry{};
    slots_.release(index, f);
}

// ---------------------------------------------------------------- instances
RtInstanceGpu packInstance(const RtDrawObject& o, uint32_t materialIndex, const RtMaterialGpu& material,
                           const RtGeometryAddress& address) {
    RtInstanceGpu r;
    // Normal matrix = inverse transpose of the upper 3x3 (cofactors / determinant). Rows of
    // (M^-1)^T are the cofactor rows of M divided by det; mirrored transforms keep their sign.
    const float* m = o.world.m;   // column-major: m[c*4+r]
    auto a = [&](int row, int col) { return m[col * 4 + row]; };
    const float c00 = a(1, 1) * a(2, 2) - a(1, 2) * a(2, 1), c01 = a(1, 2) * a(2, 0) - a(1, 0) * a(2, 2), c02 = a(1, 0) * a(2, 1) - a(1, 1) * a(2, 0);
    const float c10 = a(0, 2) * a(2, 1) - a(0, 1) * a(2, 2), c11 = a(0, 0) * a(2, 2) - a(0, 2) * a(2, 0), c12 = a(0, 1) * a(2, 0) - a(0, 0) * a(2, 1);
    const float c20 = a(0, 1) * a(1, 2) - a(0, 2) * a(1, 1), c21 = a(0, 2) * a(1, 0) - a(0, 0) * a(1, 2), c22 = a(0, 0) * a(1, 1) - a(0, 1) * a(1, 0);
    const float det = a(0, 0) * c00 + a(0, 1) * c01 + a(0, 2) * c02;
    const float inv = std::fabs(det) > 1e-20f ? 1.0f / det : 0.0f;
    const float rows[3][3] = {{c00, c01, c02}, {c10, c11, c12}, {c20, c21, c22}};
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) r.normalRow[i][j] = rows[i][j] * inv;
    r.tint[0] = o.tint.x; r.tint[1] = o.tint.y; r.tint[2] = o.tint.z; r.tint[3] = o.tint.w;
    r.vertexAddress = address.vertex;
    r.indexAddress = address.index;
    r.materialIndex = materialIndex;
    const bool blended = o.transparent || (material.flags & kRtMatAlphaBlend) || o.tint.w < 0.99f;
    r.mask = blended ? kRtMaskTransparent : (material.flags & kRtMatAlphaTested) ? kRtMaskAlphaTested : kRtMaskOpaque;
    r.firstIndex = o.firstIndex; r.indexCount = o.indexCount; r.baseVertex = o.baseVertex;
    r.vertexStride = o.vertexStride ? o.vertexStride : o.meshVertices ? 28u : 60u;
    r.flags = (det < 0.0f ? kRtInstMirrored : 0u) |   // bit0: mirrored (flip triangle winding at the hit)
              (o.meshVertices ? kRtInstMeshVertices : 0u);
    return r;
}

void RtInstanceTable::vacate(uint32_t slot, uint64_t objectId) {
    // A row is cleared only while this object still writes it: RtScene may hand a released row to a
    // new object in the same frame, whose record must survive.
    if (slot >= records_.size() || slot >= rowOwner_.size() || rowOwner_[slot] != objectId) return;
    rowOwner_[slot] = 0;
    records_[slot] = RtInstanceGpu{};
    records_[slot].materialIndex = kRtNoSlot;
    records_[slot].mask = 0;   // a stale TLAS entry can never hit it
    slots_.markDirty(slot);
}

RtUpdateStats RtInstanceTable::update(std::span<const RtDrawObject> objects, const RtFences& f,
                                      const RtGeometryResolver& geometry,
                                      const std::function<RtMaterialSource(const RtDrawObject&)>& source) {
    RtUpdateStats stats;
    const uint64_t gen = ++generation_;
    for (const RtDrawObject& o : objects) {
        if (!o.objectId || (!source && (!o.model || !o.material))) { ++stats.rejected; continue; }
        const bool external = o.row != kRtNoSlot;
        const int mode = external ? 1 : 2;
        if (external && o.row >= kRtMaxInstanceSlots) { ++stats.rejected; continue; }
        if (mode_ && mode_ != mode) { ++stats.rejected; continue; }   // one table, one row source
        mode_ = mode;
        auto [it, inserted] = byObject_.try_emplace(o.objectId);
        Entry& e = it->second;
        if (!inserted && e.seen == gen) { ++stats.rejected; continue; }   // duplicate id in one frame
        e.seen = gen;
        // (model, index) for the model's own materials; the Material object for overrides (index -1).
        const RtMaterialKey key{o.model && o.materialIndex >= 0 ? static_cast<const void*>(o.model)
                                                                : static_cast<const void*>(o.material), o.materialIndex};
        const RtMaterialSource src = source ? source(o) : materialSource(*o.model, *o.material);
        // New reference first, then drop the old one: an unchanged material keeps its slot.
        const uint32_t material = materials_.acquire(key, src, f);
        if (!inserted) materials_.release(e.material, f);
        if (material == kRtNoSlot) {
            ++stats.rejected;
            if (inserted) byObject_.erase(it); else e.material = kRtNoSlot;
            continue;
        }
        e.material = material;
        e.key = key;
        bool fresh = inserted;
        if (inserted) {
            if (external) { e.slot = o.row; e.external = true; ++externalLive_; }
            else {
                e.slot = slots_.allocate(f);
                if (e.slot == kRtNoSlot) { materials_.release(material, f); byObject_.erase(it); ++stats.rejected; continue; }
            }
        } else if (external && e.slot != o.row) {   // RtScene moved the object to another row
            vacate(e.slot, o.objectId);
            e.slot = o.row;
            fresh = true;
        }
        if (records_.size() <= e.slot) records_.resize(size_t(e.slot) + 1);
        if (rowOwner_.size() <= e.slot) rowOwner_.resize(size_t(e.slot) + 1, 0);
        if (rowOwner_[e.slot] != o.objectId) fresh = true;   // row taken over from a released object
        rowOwner_[e.slot] = o.objectId;
        const RtInstanceGpu packed = packInstance(o, material, materials_.records()[material],
                                                  geometry ? geometry(o) : RtGeometryAddress{});
        if (fresh) {
            records_[e.slot] = packed;
            slots_.markDirty(e.slot);
            if (inserted) ++stats.added; else ++stats.changed;
        } else if (std::memcmp(&records_[e.slot], &packed, sizeof packed) != 0) {
            records_[e.slot] = packed;
            slots_.markDirty(e.slot);
            ++stats.changed;
        } else ++stats.unchanged;
    }
    for (auto it = byObject_.begin(); it != byObject_.end();) {
        if (it->second.seen != gen) {
            materials_.release(it->second.material, f);
            vacate(it->second.slot, it->first);
            if (it->second.external) --externalLive_;
            else slots_.release(it->second.slot, f);
            it = byObject_.erase(it);
            ++stats.removed;
        } else ++it;
    }
    if (byObject_.empty()) mode_ = 0;
    stats.instances = live();
    stats.materials = materials_.live();
    return stats;
}

void RtInstanceTable::reserveRows(uint32_t rows) {
    if (rows > kRtMaxInstanceSlots || records_.size() >= rows) return;
    const uint32_t first = uint32_t(records_.size());
    RtInstanceGpu empty;
    empty.materialIndex = kRtNoSlot;
    empty.mask = 0;
    records_.resize(rows, empty);
    if (rowOwner_.size() < rows) rowOwner_.resize(rows, 0);
    for (uint32_t r = first; r < rows; ++r) slots_.markDirty(r);
}

uint32_t RtInstanceTable::slotOf(uint64_t objectId) const {
    auto it = byObject_.find(objectId);
    return it == byObject_.end() ? kRtNoSlot : it->second.slot;
}

// ---------------------------------------------------------------- GPU mirror
RtSceneTables::~RtSceneTables() {
    // GPU handles must be released explicitly on the render thread (releaseGpu); a destructor
    // without device access cannot safely retire them.
}

bool RtSceneTables::uploadTable(gfx::Device& dev, gfx::BufferHandle& buffer, size_t& capacityBytes,
                                const void* data, size_t recordBytes, size_t records,
                                std::vector<RtRange> ranges, const char* label) {
    const size_t needed = std::max<size_t>(records, 1) * recordBytes;
    if (!buffer.valid() || capacityBytes < needed) {
        size_t bytes = std::max<size_t>(capacityBytes ? capacityBytes : recordBytes * 64, recordBytes * 64);
        while (bytes < needed) bytes *= 2;
        gfx::BufferDesc bd;
        bd.type = gfx::BufferType::Storage;
        bd.usage = gfx::Usage::Dynamic;
        bd.size = bytes;
        bd.label = label;
        const gfx::BufferHandle grown = dev.createBuffer(bd);
        if (!grown.valid()) { reason_ = std::string(label) + ": storage buffer allocation failed"; return false; }
        if (buffer.valid()) dev.destroyBuffer(buffer);   // backends defer destruction past in-flight frames
        buffer = grown;
        capacityBytes = bytes;
        ranges.assign(1, RtRange{0, uint32_t(records)});   // a new buffer needs every record
    }
    for (const RtRange& r : ranges) {
        if (!r.count || size_t(r.first) >= records) continue;
        const size_t count = std::min<size_t>(r.count, records - r.first);
        dev.updateBuffer(buffer, static_cast<const uint8_t*>(data) + size_t(r.first) * recordBytes,
                         count * recordBytes, size_t(r.first) * recordBytes);
        memory_.uploadedBytesLastFrame += count * recordBytes;
    }
    return true;
}

bool RtSceneTables::upload(gfx::Device& dev, uint32_t textureTableCapacity) {
    memory_.uploadedBytesLastFrame = 0;
    if (gpuDevice_ && gpuDevice_ != &dev) { reason_ = "RT tables belong to another device"; return false; }
    const gfx::TextureTableCaps caps = dev.textureTableCaps();
    if (!caps.supported) { reason_ = caps.reason ? caps.reason : "bindless texture tables unavailable"; return false; }
    gpuDevice_ = &dev;
    if (!textureTable_.valid()) {
        tableCapacity_ = std::min(std::max(textureTableCapacity, 64u), caps.maxTextures);
        textureTable_ = dev.createTextureTable(tableCapacity_, "RT material textures");
        if (!textureTable_.valid()) { reason_ = "texture table creation failed: " + dev.lastError(); return false; }
    }
    if (textures_.capacity() > tableCapacity_) {
        reason_ = "RT texture table full (" + std::to_string(textures_.capacity()) + " > " + std::to_string(tableCapacity_) + ")";
        return false;
    }
    for (const auto& w : textures_.takeWrites())
        if (!dev.writeTextureTable(textureTable_, w.slot, &w.texture, 1)) {
            reason_ = "texture table write failed: " + dev.lastError();
            return false;
        }
    const auto& mat = materials_.records();
    const auto& inst = instances_.records();
    if (!uploadTable(dev, materialBuffer_, materialCapacityBytes_, mat.data(), sizeof(RtMaterialGpu), mat.size(),
                     materials_.takeDirtyRanges(), "RT material table") ||
        !uploadTable(dev, instanceBuffer_, instanceCapacityBytes_, inst.data(), sizeof(RtInstanceGpu), inst.size(),
                     instances_.takeDirtyRanges(), "RT instance table"))
        return false;
    memory_.materialBytes = materialCapacityBytes_;
    memory_.instanceBytes = instanceCapacityBytes_;
    memory_.textureTableEntries = tableCapacity_;
    reason_.clear();
    return true;
}

void RtSceneTables::releaseGpu(gfx::Device& dev) {
    if (materialBuffer_.valid()) dev.destroyBuffer(materialBuffer_);
    if (instanceBuffer_.valid()) dev.destroyBuffer(instanceBuffer_);
    if (textureTable_.valid()) dev.destroyTextureTable(textureTable_);
    materialBuffer_ = instanceBuffer_ = {};
    textureTable_ = {};
    materialCapacityBytes_ = instanceCapacityBytes_ = 0;
    tableCapacity_ = 0;
    gpuDevice_ = nullptr;
    memory_ = {};
}

} // namespace aiverse::render::rt

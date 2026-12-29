// RT material/instance tables (rt/materials stage 2). See RtMaterials.h for the rt/accel contract.
#include "RtMaterials.h"
#include "MaterialSubsurface.h"

#include "Model.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <new>

namespace nemi::render::rt {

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

// ---------------------------------------------------------------- the tables
namespace {
static_assert(sizeof(RtInstanceGpu) == sizeof(RayThing) && offsetof(RtInstanceGpu, materialIndex) == offsetof(RayThing, material) &&
              offsetof(RtInstanceGpu, flags) == offsetof(RayThing, flags) && sizeof(RayDrawn) == 152 && offsetof(RayDrawn, world) == 32 &&
              offsetof(RayDrawn, index) == 112 && sizeof(RtMaterialGpu) == 176 && offsetof(RtMaterialGpu, baseTex) == 48);
constexpr uint32_t kSeeThrough = 1, kPlainMesh = 2, kWrong = 4;

RayDrawn drawn(const RtDrawObject& o, const RtGeometryAddress& at) {
    RayDrawn d{};
    d.id = o.objectId;
    const bool own = o.model && o.materialIndex >= 0;   // of the model itself; else an override, known by its Material
    d.owner = uint64_t(reinterpret_cast<uintptr_t>(own ? static_cast<const void*>(o.model) : static_cast<const void*>(o.material)));
    d.vertices = at.vertex, d.sides = at.index;
    std::memcpy(&d.world, o.world.m, sizeof d.world);
    d.tint = {o.tint.x, o.tint.y, o.tint.z, o.tint.w};
    d.index = o.materialIndex;
    d.first = o.firstIndex, d.count = o.indexCount, d.base = o.baseVertex, d.stride = o.vertexStride, d.row = o.row;
    d.flags = (o.transparent ? kSeeThrough : 0) | (o.meshVertices ? kPlainMesh : 0);
    return d;
}
} // namespace

RtInstanceGpu packInstance(const RtDrawObject& o, uint32_t materialIndex, const RtMaterialGpu& material, const RtGeometryAddress& address) {
    const RayThing row = nemi_fdg_ray_row(drawn(o, address), materialIndex, material.flags);
    RtInstanceGpu r;
    std::memcpy(static_cast<void*>(&r), &row, sizeof r);
    return r;
}

class RtTableState {
public:
    RtTableState() {
        if (!memory) throw std::bad_alloc();
        const Inside inside(memory);
        tables = nemi_fdg_ray_tables(facts);
    }
    ~RtTableState() { nemi_fdg_memory_free(memory); }
    RtTableState(const RtTableState&) = delete;
    RtTableState& operator=(const RtTableState&) = delete;

    int64_t call(RayDo what, int64_t a = 0, int64_t b = 0, int64_t c = 0, const void* p = nullptr, const void* q = nullptr) {
        const Inside inside(memory);
        return tables.fn(tables.ctx, what, a, b, c, const_cast<void*>(p), const_cast<void*>(q));
    }
    uint32_t fact(int i) const { return uint32_t(facts[i]); }
    void copyRows() {
        materials.resize(fact(9));
        call(RayDo_COPY_MATERIALS, 0, 0, 0, materials.data());
        instances.resize(fact(8));
        call(RayDo_COPY_THINGS, 0, 0, 0, instances.data());
    }
    std::vector<RtRange> ranges(RayDo which) {
        std::vector<RtRange> out(size_t(call(which)) / 2);
        if (!out.empty()) call(RayDo_RANGES, 0, 0, 0, out.data());
        return out;
    }
    // The materials of the objects, each once as far as neighbours tell.
    void look(std::span<const RtDrawObject> objects, const RtGeometryResolver& geometry, const std::function<RtMaterialSource(const RtDrawObject&)>& source) {
        rows.clear(), looks.clear();
        const Model* model = nullptr;
        const Material* material = nullptr;
        for (const RtDrawObject& o : objects) {
            const bool wrong = !o.objectId || (!source && (!o.model || !o.material));
            RayDrawn& d = rows.emplace_back(drawn(o, wrong || !geometry ? RtGeometryAddress{} : geometry(o)));
            if (wrong) {
                d.flags |= kWrong;
                continue;
            }
            if (source || looks.empty() || o.model != model || o.material != material) {
                const RtMaterialSource s = source ? source(o) : materialSource(*o.model, *o.material);
                RtMaterialGpu m = s.constants;
                m.baseTex = s.baseTex.id, m.normalTex = s.normalTex.id, m.ormTex = s.ormTex.id, m.emissiveTex = s.emissiveTex.id;
                if (looks.empty() || std::memcmp(&looks.back(), &m, sizeof m)) looks.push_back(m);
                model = o.model, material = o.material;
            }
            d.source = int(looks.size() - 1);
        }
    }

    std::vector<RtMaterialGpu> materials, looks;
    std::vector<RtInstanceGpu> instances;
    std::vector<RayDrawn> rows;
    int32_t facts[13]{};
    uint64_t rewrites = 0;

private:
    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        Inside(const Inside&) = delete;
        Inside& operator=(const Inside&) = delete;
        fl_memory* before;
    };
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_ray_tables(nullptr)) tables{};
};

std::vector<RtTextureTable::Write> RtTextureTable::takeWrites() {
    static_assert(sizeof(Write) == 8);
    std::vector<Write> out(state_.fact(11) / 2);
    if (!out.empty()) state_.call(RayDo_PICTURES, 0, 0, 0, out.data());
    state_.facts[11] = 0;
    return out;
}
uint32_t RtTextureTable::capacity() const { return state_.fact(12); }
uint32_t RtTextureTable::live() const { return state_.fact(7); }
const std::vector<RtMaterialGpu>& RtMaterialTable::records() const { return state_.materials; }
std::vector<RtRange> RtMaterialTable::takeDirtyRanges() { return state_.ranges(RayDo_MATERIALS); }
uint32_t RtMaterialTable::live() const { return state_.fact(6); }
uint64_t RtMaterialTable::rewrites() const { return state_.rewrites; }
const std::vector<RtInstanceGpu>& RtInstanceTable::records() const { return state_.instances; }
std::vector<RtRange> RtInstanceTable::takeDirtyRanges() { return state_.ranges(RayDo_THINGS); }
uint32_t RtInstanceTable::live() const { return state_.fact(0); }
uint32_t RtInstanceTable::slotOf(uint64_t objectId) const { return uint32_t(state_.call(RayDo_ROW, int64_t(objectId))); }
void RtInstanceTable::reserveRows(uint32_t rows) {
    if (rows > kRtMaxInstanceSlots || rows <= records().size()) return;
    state_.call(RayDo_RESERVE, rows);
    state_.copyRows();
}

RtSceneTables::RtSceneTables() : state_(std::make_unique<RtTableState>()), textures_(*state_), materials_(*state_), instances_(*state_) {}

RtUpdateStats RtSceneTables::update(std::span<const RtDrawObject> objects, const RtFences& f, const RtGeometryResolver& geometry,
                                    const std::function<RtMaterialSource(const RtDrawObject&)>& source) {
    RtTableState& s = *state_;
    s.look(objects, geometry, source);
    s.call(RayDo_UPDATE, int64_t(objects.size()), int64_t(f.submitted), int64_t(f.completed), s.rows.data(), s.looks.data());
    s.copyRows();
    s.rewrites += s.fact(10);
    lastStats_ = {.instances = s.fact(0), .added = s.fact(1), .changed = s.fact(2), .removed = s.fact(3), .unchanged = s.fact(4), .rejected = s.fact(5),
                  .materials = s.fact(6), .textures = s.fact(7)};
    return lastStats_;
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

} // namespace nemi::render::rt

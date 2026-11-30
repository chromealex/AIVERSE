// RT material/instance tables (engine/render/RtMaterials.h), CPU only: GPU ABI packing, the rt/accel
// index contract (stable instance slots = instanceCustomIndex/userID, mask bits), incremental dirty
// ranges, deferred slot reuse behind GPU fences, shared bindless texture slots and the conversion
// from engine PBR / graph materials.
#include "engine/render/RtMaterials.h"
#include "engine/render/Subsurface.h"
#include <cmath>
#include <cstring>
#include "engine/render/Model.h"

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::rt;

namespace {
int failures = 0;
#define CHECK(c) do { if (!(c)) { ++failures; std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

size_t dirtyRecords(const std::vector<RtRange>& ranges) {
    size_t n = 0;
    for (const auto& r : ranges) n += r.count;
    return n;
}
} // namespace

int main() {
    // ---- ABI: field offsets mirrored by RtHitShading.h (std430 / MSL).
    CHECK(sizeof(RtMaterialGpu) == 176 && alignof(RtMaterialGpu) == 16 && offsetof(RtMaterialGpu, subsurface) == 96);
    CHECK(offsetof(RtMaterialGpu, emissive) == 16 && offsetof(RtMaterialGpu, alphaCutoff) == 28);
    CHECK(offsetof(RtMaterialGpu, metallic) == 32 && offsetof(RtMaterialGpu, baseTex) == 48);
    CHECK(offsetof(RtMaterialGpu, uvOffset) == 64 && offsetof(RtMaterialGpu, uvRotation) == 80 && offsetof(RtMaterialGpu, flags) == 84);
    CHECK(sizeof(RtInstanceGpu) == 112 && offsetof(RtInstanceGpu, tint) == 48 && offsetof(RtInstanceGpu, vertexAddress) == 64);
    CHECK(offsetof(RtInstanceGpu, materialIndex) == 80 && offsetof(RtInstanceGpu, mask) == 84 && offsetof(RtInstanceGpu, firstIndex) == 88);
    CHECK(offsetof(RtInstanceGpu, baseVertex) == 96 && offsetof(RtInstanceGpu, flags) == 104);

    // ---- Engine material -> source.
    Model model;
    model.images.resize(3);
    model.images[0].tex = gfx::TextureHandle{11};
    model.images[1].tex = gfx::TextureHandle{12};
    model.images[2].tex = gfx::TextureHandle{13};
    model.materials.resize(4);
    Material& stone = model.materials[0];
    stone.baseColor = {0.5f, 0.4f, 0.3f, 1.0f};
    stone.roughness = 0.7f; stone.metallic = 0.1f;
    stone.emissive = {1, 0.5f, 0}; stone.emissiveStrength = 2;
    stone.baseTex = 0; stone.normalTex = 1; stone.mrTex = 2; stone.occlusionTex = 2;
    Material& leaves = model.materials[1];
    leaves.alpha = AlphaMode::Mask; leaves.alphaCutoff = 0.4f; leaves.doubleSided = true; leaves.baseTex = 0;
    Material& glass = model.materials[2];
    glass.alpha = AlphaMode::Blend; glass.baseColor = {1, 1, 1, 0.3f};
    Material& graphMat = model.materials[3];
    graphMat.shaderGraph = std::make_shared<graph::Program>();
    graphMat.graphTextures[0] = 1;
    graphMat.shading = ShadingModel::Unlit;

    {   // Subsurface rows: the same five rows as the model shader (Subsurface.h), zero without a block.
        Material leaf; leaf.subsurface = subsurfacePreset("foliage");
        const auto rows = gpuPackSubsurface(leaf.subsurface);
        const RtMaterialSource sl = materialSource(model, leaf);
        CHECK(std::memcmp(sl.constants.subsurface, rows.v, sizeof rows.v) == 0 && sl.constants.subsurface[3][0] > 0);
        Material legacy; legacy.thinTransmission = 0.35f;
        CHECK(materialSource(model, legacy).constants.subsurface[3][0] == std::round(0.35f * 255.0f));
        Material plain;
        const RtMaterialSource sp = materialSource(model, plain);
        bool zero = true;
        for (auto& row : sp.constants.subsurface) for (float v : row) zero = zero && v == 0.0f;
        CHECK(zero);
    }
    const RtMaterialSource s0 = materialSource(model, stone);
    CHECK(s0.baseTex.id == 11 && s0.normalTex.id == 12 && s0.ormTex.id == 13 && !s0.emissiveTex.valid());
    CHECK(std::fabs(s0.constants.emissive[0] - 2.0f) < 1e-6f && std::fabs(s0.constants.emissive[1] - 1.0f) < 1e-6f);
    CHECK(s0.constants.occlusionStrength == 1.0f);             // packed ORM: occlusion = mrTex
    CHECK((s0.constants.flags & (kRtMatAlphaTested | kRtMatAlphaBlend | kRtMatGraphBaked)) == 0);
    const RtMaterialSource s1 = materialSource(model, leaves);
    CHECK((s1.constants.flags & kRtMatAlphaTested) && (s1.constants.flags & kRtMatDoubleSided) && s1.constants.alphaCutoff == 0.4f);
    const RtMaterialSource s2 = materialSource(model, glass);
    CHECK(s2.constants.flags & kRtMatAlphaBlend);
    const RtMaterialSource s3 = materialSource(model, graphMat);
    CHECK((s3.constants.flags & kRtMatGraphBaked) && (s3.constants.flags & kRtMatUnlit) && s3.baseTex.id == 12);

    // ---- Tables.
    RtSceneTables tables;
    auto object = [&](uint64_t id, int material, float x) {
        RtDrawObject o;
        o.objectId = id; o.model = &model; o.materialIndex = material; o.material = &model.materials[size_t(material)];
        o.world = mat4::translate({x, 0, 0});
        o.firstIndex = uint32_t(id) * 3; o.indexCount = 36;
        return o;
    };
    std::vector<RtDrawObject> frame = {object(100, 0, 0), object(200, 0, 1), object(300, 1, 2), object(400, 2, 3)};
    RtFences f{1, 0};
    RtUpdateStats st = tables.update(frame, f);
    CHECK(st.added == 4 && st.instances == 4 && st.materials == 3 && st.rejected == 0);
    // Shared texture handles share one bindless slot: stone(11,12,13), leaves(11), glass(none).
    CHECK(tables.textures().live() == 3);
    auto writes = tables.textures().takeWrites();
    CHECK(writes.size() == 3);
    const uint32_t s100 = tables.instances().slotOf(100), s300 = tables.instances().slotOf(300), s400 = tables.instances().slotOf(400);
    CHECK(s100 == 0 && tables.instances().slotOf(200) == 1 && s300 == 2 && s400 == 3);
    const auto& rec = tables.instances().records();
    CHECK(rec[s100].mask == kRtMaskOpaque && rec[s300].mask == kRtMaskAlphaTested && rec[s400].mask == kRtMaskTransparent);
    CHECK(rec[s100].materialIndex == rec[tables.instances().slotOf(200)].materialIndex);   // same material record
    CHECK(rec[s100].firstIndex == 300 && rec[s100].indexCount == 36 && rec[s100].vertexStride == 60);
    const auto& mats = tables.materials().records();
    CHECK(mats[rec[s100].materialIndex].baseTex == mats[rec[s300].materialIndex].baseTex);
    CHECK(mats[rec[s400].materialIndex].baseTex == kRtNoTexture);
    CHECK(dirtyRecords(tables.instances().takeDirtyRanges()) == 4);
    CHECK(dirtyRecords(tables.materials().takeDirtyRanges()) == 3);

    // Same frame again, reordered (TLAS order changes): slots stable, nothing dirty.
    std::vector<RtDrawObject> reordered = {frame[3], frame[1], frame[0], frame[2]};
    st = tables.update(reordered, {2, 1});
    CHECK(st.unchanged == 4 && st.changed == 0 && st.added == 0 && st.removed == 0);
    CHECK(tables.instances().slotOf(100) == s100 && tables.instances().slotOf(400) == s400);
    CHECK(tables.instances().takeDirtyRanges().empty() && tables.materials().takeDirtyRanges().empty());
    CHECK(tables.textures().takeWrites().empty());

    // Move one object: exactly one instance record dirty; materials untouched.
    frame[1].world = mat4::translate({5, 0, 0}) * mat4::scale({2, 1, 1});
    st = tables.update(frame, {3, 2});
    CHECK(st.changed == 1 && st.unchanged == 3);
    auto ranges = tables.instances().takeDirtyRanges();
    CHECK(ranges.size() == 1 && ranges[0].first == 1 && ranges[0].count == 1);
    CHECK(tables.materials().takeDirtyRanges().empty());
    CHECK(std::fabs(tables.instances().records()[1].normalRow[0][0] - 0.5f) < 1e-5f);   // inverse transpose
    CHECK(std::fabs(tables.instances().records()[1].normalRow[1][1] - 1.0f) < 1e-5f);

    // Material edit: one material record, the instances that share it keep their records.
    stone.roughness = 0.2f;
    st = tables.update(frame, {4, 3});
    CHECK(dirtyRecords(tables.materials().takeDirtyRanges()) == 1);
    CHECK(tables.instances().takeDirtyRanges().empty());
    CHECK(std::fabs(tables.materials().records()[rec[s100].materialIndex].roughness - 0.2f) < 1e-6f);

    // Remove object 300 (the only alpha-tested user): instance and material slot are released at
    // fence 5 and must not be reused before the GPU completed fence 5.
    std::vector<RtDrawObject> without = {frame[0], frame[1], frame[3]};
    st = tables.update(without, {5, 4});
    CHECK(st.removed == 1 && st.instances == 3 && st.materials == 2);
    CHECK(tables.instances().slotOf(300) == kRtNoSlot);
    CHECK(tables.instances().records()[s300].mask == 0);    // a stale TLAS entry cannot hit it
    CHECK(tables.textures().live() == 3);                    // texture 11 still used by stone
    (void)tables.instances().takeDirtyRanges();
    std::vector<RtDrawObject> added = without;
    added.push_back(object(500, 1, 9));
    st = tables.update(added, {6, 4});                       // fence 5 not completed yet
    CHECK(st.added == 1 && tables.instances().slotOf(500) == 4);
    std::vector<RtDrawObject> more = added;
    more.push_back(object(600, 0, 10));
    st = tables.update(more, {7, 5});                        // fence 5 completed: slot 2 reused
    CHECK(tables.instances().slotOf(600) == s300);
    CHECK(tables.instances().capacity() == 5);

    // RtScene rows (userId == TLAS custom index, holes allowed): records land exactly at the row.
    {
        RtSceneTables rows;
        std::vector<RtDrawObject> f1 = {object(10, 0, 0), object(20, 1, 0), object(30, 0, 0)};
        f1[0].row = 0; f1[1].row = 3; f1[2].row = 5;          // holes at 1, 2, 4
        st = rows.update(f1, {1, 0});
        CHECK(st.added == 3 && st.rejected == 0 && rows.instances().slotOf(20) == 3);
        CHECK(rows.instances().records().size() == 6 && rows.instances().capacity() == 6);
        CHECK(rows.instances().records()[1].mask == kRtMaskOpaque && rows.instances().records()[3].materialIndex != kRtNoSlot);
        (void)rows.instances().takeDirtyRanges();
        // Same rows next frame: nothing rewritten. Object 10 leaves; new object 40 reuses row 0 at
        // once (RtScene owns reuse): the release must not clear the new record.
        std::vector<RtDrawObject> f2 = {object(40, 1, 0), f1[1], f1[2]};
        f2[0].row = 0;
        st = rows.update(f2, {2, 1});
        CHECK(st.removed == 1 && st.added == 1 && rows.instances().slotOf(40) == 0);
        CHECK(rows.instances().records()[0].mask != 0 && rows.instances().records()[0].materialIndex != kRtNoSlot);
        CHECK(rows.instances().slotOf(10) == kRtNoSlot);
        // An object moved to another row: old row cleared, new row written.
        std::vector<RtDrawObject> f3 = f2;
        f3[2].row = 1;
        st = rows.update(f3, {3, 2});
        CHECK(rows.instances().slotOf(30) == 1 && rows.instances().records()[5].mask == 0 &&
              rows.instances().records()[1].mask != 0);
        // Mixing table slots into a row table is refused.
        std::vector<RtDrawObject> mixed = f3;
        mixed.push_back(object(50, 0, 0));
        st = rows.update(mixed, {4, 3});
        CHECK(st.rejected == 1 && rows.instances().slotOf(50) == kRtNoSlot);
        // Mesh vertices: stride 28 and the flag.
        RtDrawObject mesh = object(60, 0, 0); mesh.meshVertices = true;
        const RtInstanceGpu packed = packInstance(mesh, 0, RtMaterialGpu{}, {});
        CHECK(packed.vertexStride == 28 && (packed.flags & kRtInstMeshVertices));
    }
    // Rejections: zero id, duplicate id in one frame.
    std::vector<RtDrawObject> bad = more;
    bad.push_back(object(0, 0, 0));
    bad.push_back(object(100, 0, 0));
    st = tables.update(bad, {8, 7});
    CHECK(st.rejected == 2 && st.instances == 5);

    // Clearing the scene releases every material and texture reference.
    st = tables.update(std::span<const RtDrawObject>{}, {9, 8});
    CHECK(st.instances == 0 && st.materials == 0 && tables.textures().live() == 0);

    // Geometry addresses from the rt/accel resolver land in the record.
    RtSceneTables withGeometry;
    std::vector<RtDrawObject> one = {object(7, 0, 0)};
    withGeometry.update(one, {1, 0}, [](const RtDrawObject& o) { return RtGeometryAddress{0x1000 + o.objectId, 0x2000}; });
    CHECK(withGeometry.instances().records()[0].vertexAddress == 0x1007 && withGeometry.instances().records()[0].indexAddress == 0x2000);

    // Mirrored transform sets the winding flag.
    RtDrawObject mirrored = object(1, 0, 0);
    mirrored.world = mat4::scale({-1, 1, 1});
    CHECK(packInstance(mirrored, 0, RtMaterialGpu{}, {}).flags & 1u);

    std::printf("rt_material_tables: %s\n", failures ? "FAIL" : "PASS");
    return failures ? 1 : 0;
}

// Calls engine/fledge/moved_vertices.fdg: what stays here reads the model.
#include "engine/fledge/Call.h"
#include "engine/render/SunShadowWindPose.h"
#include <cmath>
#include <limits>

namespace nemi::render {
using namespace fledge::detail;
namespace {
static_assert(int(VertexMoving::Canopy) == Moving_Canopy && int(VertexMoving::Spatial) == Moving_Spatial && int(VertexMoving::Field) == Moving_Field &&
              int(VertexMoving::Parts) == Moving_Parts && int(VertexMoving::Posed) == Moving_Posed && int(CheckedVertices::White) == Checked_White);
static_assert(sizeof(ModelVertex) == sizeof(DraftVertex) && offsetof(ModelVertex, color) == offsetof(DraftVertex, colour) &&
              offsetof(ModelVertex, joints) == offsetof(DraftVertex, joints) && offsetof(ModelVertex, uv) == offsetof(DraftVertex, u));

Items sidesOf(std::span<const uint32_t> sides) { return items(std::span(reinterpret_cast<const int32_t*>(sides.data()), sides.size())); }
fl_arr_u32 pixels(std::span<const uint8_t> from) { return {reinterpret_cast<uint32_t*>(const_cast<uint8_t*>(from.data())), int64_t(from.size() / 4)}; }
} // namespace

bool movedVertices(VertexMoving kind, std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, const mat4& m, const VertexMovers& x, std::span<float3> out) {
    if (out.size() < sides.size()) return false;
    const ThreadMemory memory;
    return nemi_fdg_moved_places(Moving(kind), items(vertices), sidesOf(sides), value(m), {x.wind.x, x.wind.y, x.wind.z, x.wind.w}, pixels(x.rig), items(x.masks), items(x.joints),
                                 items(x.moves), items(x.faces), items(x.shares), int(x.first), int(x.count), x.most, items(out));
}

bool checkedVertexBox(CheckedVertices kind, std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, const Primitive& part, float limit, const VertexMovers& x,
                      float3& lo, float3& hi) {
    float3 box[2]{lo, hi};
    const ThreadMemory memory;
    if (!nemi_fdg_moved_box(Checked(kind), items(vertices), sidesOf(sides), int(part.firstVertex), int(part.vertexCount), limit, pixels(x.rig), items(x.masks), items(std::span(box))))
        return false;
    lo = box[0], hi = box[1];
    return true;
}

bool modelCpuFiniteAffine(const mat4& matrix) noexcept { return nemi_fdg_moved_plain(value(matrix)); }

bool ModelCpuPosePrimitive::prepare(const Model& model, size_t nodeIndex, const Primitive& p, std::span<const mat4> nodeWorld, std::span<const NodePose> pose, const mat4& instance,
                                    bool requireUploadedMorph) {
    ready_ = false;
    delta_ = {};
    activeCount_ = paletteCount_ = 0;
    if (nodeIndex >= model.nodes.size() || nodeWorld.size() != model.nodes.size() || (!pose.empty() && pose.size() != model.nodes.size()) || !modelCpuFiniteAffine(instance) ||
        !modelCpuFiniteAffine(nodeWorld[nodeIndex]) || p.morphTargets < 0 || p.morphTargets > kMaxMorphTargets)
        return false;
    const auto& node = model.nodes[nodeIndex];
    firstVertex_ = p.firstVertex, vertexCount_ = p.vertexCount;
    const bool skinned = node.skin >= 0 && !p.jointPalette.empty();
    if (!p.jointPalette.empty() && !skinned) return false;
    if (skinned) {
        if (size_t(node.skin) >= model.skins.size() || p.jointPalette.size() > kMaxPaletteJoints) return false;
        const auto& skin = model.skins[size_t(node.skin)];
        if (skin.joints.size() != skin.inverseBind.size()) return false;
        for (const auto joint : p.jointPalette) {
            if (joint >= skin.joints.size()) return false;
            const int id = skin.joints[joint];
            if (id < 0 || size_t(id) >= nodeWorld.size() || !modelCpuFiniteAffine(nodeWorld[size_t(id)]) || !modelCpuFiniteAffine(skin.inverseBind[joint])) return false;
            const auto matrix = modelSkinJointMatrix(skin, joint, nodeWorld);
            if (!modelCpuFiniteAffine(matrix)) return false;
            palette_[paletteCount_++] = matrix;
        }
    }
    transform_ = skinned ? instance : instance * nodeWorld[nodeIndex];
    if (!modelCpuFiniteAffine(transform_)) return false;
    const float* weights = pose.empty() ? node.weights : pose[nodeIndex].w;
    for (int channel = 0; channel < p.morphTargets; ++channel) {
        if (!std::isfinite(weights[channel])) return false;
        if (weights[channel] == 0.f) continue;
        faces_[activeCount_] = channel;
        shares_[activeCount_++] = weights[channel];
    }
    if (activeCount_) {
        if (requireUploadedMorph && (!model.morphTex.valid() || model.morphTexWidth <= 0)) return false;
        const Primitive* source = &p;
        if (p.morphAliasMesh >= 0 || p.morphAliasPrimitive >= 0) {
            if (p.morphAliasMesh < 0 || p.morphAliasPrimitive < 0 || size_t(p.morphAliasMesh) >= model.meshes.size() ||
                size_t(p.morphAliasPrimitive) >= model.meshes[size_t(p.morphAliasMesh)].primitives.size())
                return false;
            source = &model.meshes[size_t(p.morphAliasMesh)].primitives[size_t(p.morphAliasPrimitive)];
            if (source == &p || source->morphAliasMesh >= 0 || source->morphAliasPrimitive >= 0 || source->morphTargets != p.morphTargets || source->firstVertex != p.firstVertex ||
                source->vertexCount != p.vertexCount || (requireUploadedMorph && source->morphTexel != p.morphTexel))
                return false;
        }
        const size_t numbers = size_t(p.morphTargets) * 6u;
        if (!vertexCount_ || size_t(vertexCount_) > std::numeric_limits<int32_t>::max() / numbers || source->morphDeltas.size() != numbers * vertexCount_) return false;
        delta_ = source->morphDeltas;
    }
    return ready_ = true;
}

bool ModelCpuPosePrimitive::places(std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, std::span<float3> out, float most) const {
    if (!ready_) return false;
    VertexMovers x;
    x.joints = std::span(palette_).first(paletteCount_);
    x.moves = delta_, x.faces = std::span(faces_).first(activeCount_), x.shares = std::span(shares_).first(activeCount_);
    x.first = firstVertex_, x.count = vertexCount_, x.most = most;
    return movedVertices(VertexMoving::Posed, vertices, sides, transform_, x, out);
}

bool canonicalCanopyParamsValid(float4 a) noexcept { return nemi_fdg_moved_good_wind({a.x, a.y, a.z, a.w}); }

bool canonicalVertexMotionPosition(CanonicalVertexMotionKind kind, const ModelVertex& v, const mat4& xf, float4 anim, float3& out) noexcept {
    const auto moving = vertexMoving(kind);
    if (moving == VertexMoving::Still || moving == VertexMoving::Parts) return false;
    VertexMovers x;
    x.wind = anim;
    const uint32_t only = 0;
    return movedVertices(moving, std::span(&v, 1), std::span(&only, 1), xf, x, std::span(&out, 1));
}

bool sunVsmPackedWindLocalOffset(float4 a, float minLength, float& out) noexcept {
    const float reach = nemi_fdg_moved_reach({a.x, a.y, a.z, a.w}, minLength, kSunVsmFiniteWorldLimit);
    if (reach > 0) out = reach;
    return reach > 0;
}

float sunVsmShortestPart(const CheckedPackedWindRig& r) {
    const ThreadMemory memory;
    return nemi_fdg_moved_shortest(pixels(*r.rig.pixels), items(std::span(*r.atlas.pixels)));
}
} // namespace nemi::render

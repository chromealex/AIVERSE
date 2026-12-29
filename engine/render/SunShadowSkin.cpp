// Calls engine/fledge/skin_covers.fdg for SunShadowSkinSource.h and SunShadowBakedSource.h: what stays here reads the model.
#include "engine/render/SunShadowBakedSource.h"
#include "engine/fledge/Call.h"
#include <atomic>

namespace nemi::render {
using namespace fledge::detail;
namespace {

static_assert(sizeof(SunVsmWorldBounds) == 24 && sizeof(ModelVertex) == 60 && offsetof(ModelVertex, joints) == 52 && offsetof(ModelVertex, weights) == 56);
static_assert(sizeof(Model::Baked::Clip) == 8);

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
auto numbers(std::span<const SunVsmWorldBounds> boxes) { return items(std::span(reinterpret_cast<const float*>(boxes.data()), boxes.size() * 6)); }
bool put(const ShadowBox& from, SunVsmWorldBounds& to) {
    if (from.good) to = {{from.low.x, from.low.y, from.low.z}, {from.high.x, from.high.y, from.high.z}};
    return from.good;
}
bool holds(const SunVsmWorldBounds& b) { return b.lo.x <= b.hi.x; }

// The numbers of a part that fit together, and how much work it is: 0 if they do not.
uint64_t costOf(const Model& m, const Primitive& p, size_t room) {
    if (p.morphTargets < 0 || p.morphTargets > kMaxMorphTargets || p.jointPalette.size() > size_t(kMaxPaletteJoints) || p.jointPalette.size() + size_t(p.morphTargets) > room ||
        !p.indexCount || p.indexCount % 3 || !p.vertexCount || uint64_t(p.firstVertex) + p.vertexCount > m.vertices.size() || uint64_t(p.firstIndex) + p.indexCount > m.indices.size())
        return 0;
    const uint64_t samples = uint64_t(p.vertexCount) * uint64_t(p.morphTargets);
    if (samples && (!m.morphTex.valid() || m.morphTexWidth <= 0 || samples * 6 != p.morphDeltas.size() || uint64_t(p.morphTexel) + samples * 2 > 16777216u)) return 0;
    return p.indexCount + samples;
}

bool capture(const Model& m, const Primitive& p, SunVsmSkinPrimitive& to) {
    to.firstIndex = p.firstIndex, to.indexCount = p.indexCount;
    to.firstVertex = p.firstVertex, to.vertexCount = p.vertexCount;
    to.palette = p.jointPalette;
    to.boxes.resize(to.palette.size() + 1);
    const std::span all(m.vertices);
    if (!nemi_fdg_skin_part(items(std::span(reinterpret_cast<const float*>(all.data()), all.size() * 15)), items(std::span(reinterpret_cast<const uint8_t*>(all.data()), all.size_bytes())),
                            items(std::span(reinterpret_cast<const int32_t*>(m.indices.data()) + p.firstIndex, p.indexCount)), int(p.firstVertex), int(p.vertexCount),
                            int(to.palette.size()), numbers(to.boxes)))
        return false;
    if (!p.morphTargets) return true;
    to.morphTexel = p.morphTexel;
    to.deltas.resize(size_t(p.morphTargets));
    return nemi_fdg_skin_faces(items(std::span(p.morphDeltas)), int(p.vertexCount), numbers(to.deltas));
}

} // namespace

std::shared_ptr<const SunVsmSkinCatalog> captureSunVsmSkinCatalog(const Model& m) {
    if ((m.skins.empty() && !m.morphTex.valid()) || m.vertices.empty() || m.indices.empty() || !m.vb.valid() || !m.ib.valid() || m.geometryPoolPage || m.gpuBaseVertex ||
        m.gpuFirstIndex || m.meshes.size() > 65536 || m.vertices.size() > size_t(INT32_MAX) / 60)
        return {};
    try {
        auto result = std::make_shared<SunVsmSkinCatalog>();
        result->owner = &m, result->revision = m.geometryRevision, result->vertex = m.vb, result->index = m.ib;
        result->morph = m.morphTex, result->morphWidth = m.morphTexWidth;
        size_t budget = 65536, parts = 65536;
        uint64_t work = 16ull * 1024 * 1024;
        for (const auto& mesh : m.meshes) {
            if (mesh.primitives.size() > parts) return {};
            parts -= mesh.primitives.size();
            auto& out = result->meshes.emplace_back(mesh.primitives.size());
            for (size_t i = 0; i < out.size(); ++i) {
                const auto& p = mesh.primitives[i];
                // Parts that only share the indices of others are not certified on this way.
                if ((p.jointPalette.empty() && !p.morphTargets) || p.morphAliasMesh >= 0 || p.morphAliasPrimitive >= 0) continue;
                const uint64_t cost = costOf(m, p, budget);
                if (!cost || cost > work) return {};
                work -= cost, budget -= p.jointPalette.size() + size_t(p.morphTargets);
                if (!capture(m, p, out[i].emplace())) return {};
            }
        }
        return result;
    } catch (...) { return {}; }
}

bool sunVsmMorphBox(const SunVsmWorldBounds& base, std::span<const SunVsmWorldBounds> deltas, const float* weights, SunVsmWorldBounds& out) {
    if (deltas.size() > kMaxMorphTargets) return false;
    const SmallMemory memory;
    return put(nemi_fdg_skin_with_faces(flat(base.lo), flat(base.hi), numbers(deltas), items(std::span(weights, weights ? deltas.size() : 0))), out);
}

bool sunVsmSkinPrimitiveBounds(const Model& m, size_t mi, size_t pi, const Skin& skin, std::span<const mat4> pose, SunVsmWorldBounds& out, const float* weights) {
    const auto* entry = sunVsmDeformPrimitive(m, mi, pi);
    if (!entry || entry->palette.empty() || pose.size() != m.nodes.size() || entry->palette.size() > kMaxPaletteJoints || entry->deltas.size() > kMaxMorphTargets) return false;
    std::array<mat4, kMaxPaletteJoints> turns;
    for (size_t j = 0; j < entry->palette.size(); ++j) {
        const size_t joint = entry->palette[j];
        if (joint >= skin.joints.size() || joint >= skin.inverseBind.size() || skin.joints[joint] < 0 || size_t(skin.joints[joint]) >= pose.size()) return false;
        if (holds(entry->boxes[j + 1])) turns[j] = modelSkinJointMatrix(skin, joint, pose);
    }
    const SmallMemory memory;
    return put(nemi_fdg_skin_posed(numbers(entry->boxes), numbers(entry->deltas), items(std::span(weights, weights ? entry->deltas.size() : 0)),
                                   {reinterpret_cast<::mat4*>(turns.data()), int64_t(entry->palette.size())}), out);
}

// Baked animations

uint64_t nextSunVsmBakedGeneration() noexcept {
    static std::atomic<uint64_t> next{1};
    auto n = next.load(std::memory_order_relaxed);
    while (n != std::numeric_limits<uint64_t>::max())
        if (next.compare_exchange_weak(n, n + 1, std::memory_order_relaxed)) return n;
    return 0;
}

bool sunVsmBakedRows(const Model& model, const BakedSample& b, float4& out) {
    const auto& atlas = model.baked;
    if (!atlas.tex.valid() || atlas.skin < 0 || size_t(atlas.skin) >= model.skins.size() || atlas.joints <= 0 || atlas.joints > 682 || atlas.rows <= 0 ||
        atlas.rows > 16777216 || !std::isfinite(atlas.fps) || atlas.fps <= 0 || !std::isfinite(b.mix))
        return false;
    const auto clips = items(std::span(reinterpret_cast<const int32_t*>(atlas.clips.data()), atlas.clips.size() * 2));
    const int first = nemi_fdg_skin_row(clips, atlas.rows, atlas.fps, b.clipA, b.timeA, b.loopA);
    const int second = nemi_fdg_skin_row(clips, atlas.rows, atlas.fps, b.clipB, b.timeB, b.loopB);
    if (first < 0 || second < 0) return false;
    out = {float(first), float(second), std::clamp(b.mix, 0.f, 1.f), 0};
    return true;
}

std::shared_ptr<const SunVsmBakedCatalog> captureSunVsmBakedCatalog(const Model& m) {
    const auto& b = m.baked;
    if (!b.tex.valid() || b.skin < 0 || size_t(b.skin) >= m.skins.size() || b.joints <= 0 || b.joints > 682 || b.rows <= 0 || b.rows > 8192 || !std::isfinite(b.fps) || b.fps <= 0 ||
        m.skins[size_t(b.skin)].joints.size() != size_t(b.joints) || uint64_t(b.rows) * uint64_t(b.joints) * 12 != b.pending.size() || !m.sunVsmSkinCatalog ||
        !m.sunVsmSkinCatalog->matches(m))
        return {};
    try {
        // What each joint of the atlas moves, of all parts together.
        std::vector<SunVsmWorldBounds> boxes(size_t(b.joints), {{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}});
        for (const auto& node : m.nodes) {
            if (node.mesh < 0 || node.skin != b.skin) continue;
            const size_t mi = size_t(node.mesh);
            if (mi >= m.meshes.size()) return {};
            for (size_t pi = 0; pi < m.meshes[mi].primitives.size(); ++pi) {
                const auto* entry = sunVsmDeformPrimitive(m, mi, pi);
                if (!entry || entry->palette.empty()) return {};
                for (size_t j = 0; j < entry->palette.size(); ++j) {
                    if (entry->palette[j] >= boxes.size()) return {};
                    auto& to = boxes[entry->palette[j]];
                    to = {min3(to.lo, entry->boxes[j + 1].lo), max3(to.hi, entry->boxes[j + 1].hi)};
                }
            }
        }
        const auto used = std::count_if(boxes.begin(), boxes.end(), holds);
        if (!used || uint64_t(used) * uint64_t(b.rows) > 4ull * 1024 * 1024) return {};
        auto result = std::make_shared<SunVsmBakedCatalog>();
        result->owner = &m, result->geometryRevision = m.geometryRevision, result->texture = b.tex;
        result->skin = b.skin, result->joints = b.joints, result->rows = b.rows, result->fps = b.fps;
        for (const auto& clip : b.clips) {
            if (clip.firstRow < 0 || clip.frames <= 0 || uint64_t(clip.firstRow) + uint64_t(clip.frames) > uint64_t(b.rows)) return {};
            result->clips.emplace_back(clip.firstRow, clip.frames);
        }
        result->bounds.resize(size_t(b.rows));
        result->sizes.resize(size_t(b.rows) * 2);
        const ThreadMemory memory;
        if (!nemi_fdg_skin_baked(items(std::span(b.pending)), numbers(boxes), numbers(result->bounds), items(std::span(result->sizes)))) return {};
        result->generation = nextSunVsmBakedGeneration();
        if (!result->generation) return {};
        return result;
    } catch (...) { return {}; }
}

bool sunVsmBakedMorphBounds(const Model& m, const BakedSample& sample, size_t mi, size_t pi, const float* weights, SunVsmWorldBounds& out) {
    SunVsmWorldBounds base;
    const auto* entry = sunVsmDeformPrimitive(m, mi, pi);
    if (!entry || entry->palette.empty() || !sunVsmBakedSampleBounds(m, sample, base)) return false;
    if (entry->deltas.empty()) return out = base, true;
    float4 rows;
    if (!weights || entry->deltas.size() > kMaxMorphTargets || !sunVsmBakedRows(m, sample, rows)) return false;
    const auto& sizes = m.sunVsmBakedCatalog->sizes;
    const double* a = &sizes[size_t(rows.x) * 2];
    const double* b = &sizes[size_t(rows.y) * 2];
    const SmallMemory memory;
    return put(nemi_fdg_skin_baked_faces(flat(base.lo), flat(base.hi), flat(entry->base().lo), flat(entry->base().hi), numbers(entry->deltas),
                                         items(std::span(weights, entry->deltas.size())), std::max(a[0], b[0]), std::max(a[1], b[1])), out);
}

} // namespace nemi::render

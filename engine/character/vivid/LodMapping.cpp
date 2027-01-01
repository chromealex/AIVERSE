// How a coarse face lies on the fine one, and parts of a skinned mesh that get vertices of their own. In Fledge: engine/fledge/lod_map.fdg.
#include "SkinLodSeamRemap.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/JsonOut.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
void need(bool ok, const char* what) {
    if (!ok) throw std::invalid_argument(what);
}
void done(int failed) {
    if (failed != 0) throw std::invalid_argument(nemi_fdg_error());
}
MorphLodMapping mapping(const fl_arr_int& row, std::string mark) {
    MorphLodMapping out;
    out.sourceVertices = std::uint32_t(row.ptr[0]);
    out.sourceTriangles = std::uint32_t(row.ptr[1]);
    out.sourceFingerprint = std::move(mark);
    static_assert(sizeof(LodSurfaceSample) == 5 * sizeof(int));
    const auto* spots = reinterpret_cast<const LodSurfaceSample*>(row.ptr + 3);
    out.samples.assign(spots, spots + row.ptr[2]);
    const auto* ids = reinterpret_cast<const std::uint32_t*>(spots + row.ptr[2]);
    out.targetVertexIds.assign(ids, reinterpret_cast<const std::uint32_t*>(row.ptr + row.len));
    return out;
}
} // namespace

std::string MorphLodMapping::fingerprint(std::span<const render::float3> points, std::span<const std::uint32_t> indices) {
    std::uint64_t hash = 0;
    done(nemi_fdg_lod_mark(view({reinterpret_cast<const std::uint32_t*>(points.data()), points.size() * 3}), view(indices), &hash));
    std::string hex(16, '0');
    for (int i = 15; i >= 0; --i, hash >>= 4) hex[std::size_t(i)] = "0123456789abcdef"[hash & 15u];
    return hex;
}
void MorphLodMapping::validate() const {
    done(nemi_fdg_lod_check(sourceVertices, sourceTriangles, given(sourceFingerprint), items(std::span(samples)), view(targetVertexIds)));
}
Json MorphLodMapping::toJson() const {
    const ThreadMemory memory;
    fl_arr_int out{};
    done(nemi_fdg_lod_write(sourceVertices, sourceTriangles, given(sourceFingerprint), items(std::span(samples)), view(targetVertexIds), &out));
    return fledge::jsonFrom(out);
}
MorphLodMapping MorphLodMapping::fromJson(const Json& root) {
    JsonRows doc;
    doc.add(root);
    std::string mark;
    const ThreadMemory memory;
    fl_arr_int row{};
    done(nemi_fdg_lod_read(items(std::span(reinterpret_cast<const std::uint8_t*>(doc.texts.data()), doc.texts.size())), items(std::span(doc.rows)), {[](void* user, fl_str m) { *static_cast<std::string*>(user) = text(m); }, &mark}, &row));
    return mapping(row, mark);
}
MorphLodMapping SkinLodSeamRemap::expandTarget(const MorphLodMapping& original, const std::vector<SkinSeamSplit::Clone>& clones, std::size_t targetMesh) {
    std::vector<std::uint32_t> pairs;
    for (const auto& clone : clones)
        if (clone.mesh == targetMesh) pairs.insert(pairs.end(), {clone.source, clone.target});
    const ThreadMemory memory;
    fl_arr_int row{};
    done(nemi_fdg_lod_copies(original.sourceVertices, original.sourceTriangles, given(original.sourceFingerprint), items(std::span(original.samples)),
                             view(original.targetVertexIds), view(pairs), &row));
    return mapping(row, original.sourceFingerprint);
}

SkinSeamSplit::Result SkinSeamSplit::apply(render::Model& model, SparseMorphLibrary& morph, std::size_t maxClones) {
    need(!model.vb.valid() && !model.ib.valid() && !model.geometryPoolPage && !model.geometry && morph.vertices() == model.vertices.size(),
         "VIVID seam split: requires private pre-upload Model/morph");
    const auto conflicts = SkinSeamAnalysis::detect(model, maxClones);
    if (conflicts.empty()) return {};
    // All is made aside, so that a model that is refused stays as it was.
    auto vertices = model.vertices;
    auto indices = model.indices;
    auto meshes = model.meshes;
    std::vector<std::pair<std::size_t, std::size_t>> parts; // mesh, primitive
    for (const auto& conflict : conflicts) {
        need(conflict.otherMesh < meshes.size() && conflict.otherPrimitive < meshes[conflict.otherMesh].primitives.size(), "VIVID seam split: conflict primitive missing");
        parts.push_back({conflict.otherMesh, conflict.otherPrimitive});
    }
    std::sort(parts.begin(), parts.end());
    parts.erase(std::unique(parts.begin(), parts.end()), parts.end());
    // A mesh with two skins cannot have one stream of vertices for both, and triangles that two parts share cannot change for one of them.
    std::vector<std::size_t> owners(meshes.size(), 0);
    for (const auto& node : model.nodes)
        if (node.mesh >= 0 && node.skin >= 0) {
            need(std::size_t(node.mesh) < owners.size(), "VIVID seam split: invalid mesh owner");
            ++owners[std::size_t(node.mesh)];
        }
    for (const auto& part : parts) {
        need(owners[part.first] == 1, "VIVID seam split: multi-owner skinned mesh");
        const auto& own = meshes[part.first].primitives[part.second];
        const std::uint64_t begin = own.firstIndex, end = begin + own.indexCount;
        for (std::size_t m = 0; m < meshes.size(); ++m)
            for (std::size_t p = 0; p < meshes[m].primitives.size(); ++p) {
                const auto& other = meshes[m].primitives[p];
                need(part == std::pair(m, p) || begin >= std::uint64_t(other.firstIndex) + other.indexCount || other.firstIndex >= end,
                     "VIVID seam split: overlapping primitive index intervals");
            }
    }
    Result result;
    std::vector<std::uint32_t> own;
    for (const auto& [mesh, primitive] : parts) {
        auto& p = meshes[mesh].primitives[primitive];
        need(!model.morphTex.valid() && p.morphTargets >= 0 && p.morphTargets <= render::kMaxMorphTargets, "VIVID seam split: GPU legacy morph atlas is already resident");
        const std::size_t shapes = std::size_t(p.morphTargets), stride = std::size_t(p.vertexCount) * 6;
        need(shapes == 0 || (stride != 0 && p.morphDeltas.size() == shapes * stride), "VIVID seam split: legacy morph source stride invalid");
        need(p.morphDeltas.empty() || shapes != 0, "VIVID seam split: orphan legacy morph deltas");
        const std::size_t first = p.firstIndex;
        need(first <= indices.size() && p.indexCount <= indices.size() - first && p.indexCount, "VIVID seam split: invalid primitive range");
        own.resize(p.indexCount);
        const auto count = nemi_fdg_own_vertices(view(std::span(indices).subspan(first, p.indexCount)), int(model.vertices.size()), int(vertices.size()), view(own));
        need(count >= 0, "VIVID seam split: primitive index out of range");
        own.resize(std::size_t(count));
        need(own.size() <= maxClones - result.clones.size() && own.size() <= std::numeric_limits<std::uint32_t>::max() - vertices.size(), "VIVID seam split: clone budget exceeded");
        if (shapes > 0) { // [shape][vertex][place, normal]
            need(own.front() >= p.firstVertex && std::uint64_t(own.back()) < std::uint64_t(p.firstVertex) + p.vertexCount, "VIVID seam split: legacy morph references outside vertex interval");
            std::vector<float> packed;
            packed.reserve(shapes * own.size() * 6);
            for (std::size_t shape = 0; shape < shapes; ++shape)
                for (const auto source : own) {
                    const auto from = p.morphDeltas.begin() + std::ptrdiff_t(shape * stride + std::size_t(source - p.firstVertex) * 6);
                    packed.insert(packed.end(), from, from + 6);
                }
            p.morphDeltas = std::move(packed);
            p.morphTexel = 0; // the upload gives it a new place
        }
        p.firstVertex = std::uint32_t(vertices.size());
        p.vertexCount = std::uint32_t(own.size());
        for (const auto source : own) {
            result.clones.push_back({source, std::uint32_t(vertices.size()), mesh, primitive});
            vertices.push_back(model.vertices[source]);
        }
        ++result.primitives;
    }
    // Batches that were made before have old ranges; skinned meshes are drawn part by part without them.
    for (const auto& part : parts) {
        auto& mesh = meshes[part.first];
        mesh.shadowBatch = {};
        mesh.materialBatches.clear();
        for (auto& p : mesh.primitives) p.shadowBatched = false;
    }
    // A copy moves with a face like the vertex it was made from.
    std::vector<std::uint32_t> pairs;
    pairs.reserve(result.clones.size() * 2);
    for (const auto& clone : result.clones) pairs.insert(pairs.end(), {clone.source, clone.target});
    auto expanded = morph.doubled(pairs, vertices.size());
    // Nothing below can fail.
    model.vertices.swap(vertices);
    model.indices.swap(indices);
    model.meshes.swap(meshes);
    morph = std::move(expanded);
    return result;
}
} // namespace nemi::vivid

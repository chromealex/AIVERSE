// Calls engine/fledge/lightmap_uv.fdg.
#include "LightmapUv.h"
#include "engine/fledge/Call.h"
#include <cstring>

namespace nemi::render {
using namespace fledge::detail;
namespace {
static_assert(sizeof(ModelVertex) == 60 && offsetof(ModelVertex, joints) == 52);
fl_arr_u32 words(const std::vector<ModelVertex>& list) {
    return {reinterpret_cast<uint32_t*>(const_cast<ModelVertex*>(list.data())), int64_t(list.size() * 15)};
}
fl_arr_u32 words(const std::vector<uint32_t>& list) { return {const_cast<uint32_t*>(list.data()), int64_t(list.size())}; }

// The parts of a model for the library, six numbers each.
std::vector<uint32_t> partsOf(const Model& m) {
    if (m.vertices.size() > kMost / 15 || m.indices.size() > kMost) throw std::runtime_error("lightmap UVs: the model is too large");
    std::vector<uint32_t> out;
    for (size_t mesh = 0; mesh < m.meshes.size(); ++mesh)
        for (const auto& p : m.meshes[mesh].primitives)
            out.insert(out.end(), {uint32_t(mesh), p.firstVertex, p.vertexCount, p.firstIndex, p.indexCount, uint32_t(!p.jointPalette.empty())});
    nemi_fdg_lightmap_find(view(out), view(m.indices), int32_t(m.vertices.size()));
    return out;
}

// `file` fits the model.
void rebuild(Model& m, std::vector<uint32_t>& parts, const std::vector<uint32_t>& file) {
    const auto meshes = int32_t(m.meshes.size());
    const Sizes sizes = nemi_fdg_lightmap_sizes(words(file), view(parts), meshes);
    std::vector<ModelVertex> vertices(size_t(sizes.vertices));
    std::vector<uint32_t> indices(size_t(sizes.indices));
    nemi_fdg_lightmap_rebuild(words(file), view(parts), meshes, words(m.vertices), view(m.indices), words(vertices), view(indices));
    const uint32_t* row = parts.data();
    for (auto& mesh : m.meshes)
        for (auto& p : mesh.primitives) {
            p.firstVertex = row[1], p.vertexCount = row[2], p.firstIndex = row[3], p.indexCount = row[4];
            if (row[5] == 2) {
                p.lightmapUv = true;
                p.morphTargets = 0;
                p.morphDeltas.clear();
            }
            row += 6;
        }
    m.vertices = std::move(vertices);
    m.indices = std::move(indices);
}

std::vector<uint32_t> fileOf(uint64_t hash, const std::vector<LightmapUvMesh>& meshes) {
    std::vector<uint32_t> out = {0x56554d4cu, 1, uint32_t(hash), uint32_t(hash >> 32), uint32_t(meshes.size())};
    for (const auto& m : meshes) {
        out.insert(out.end(), {uint32_t(m.mesh), uint32_t(m.prims.size())});
        for (const auto& p : m.prims) {
            out.insert(out.end(), {uint32_t(p.xref.size()), uint32_t(p.indices.size())});
            for (size_t i = 0; i < p.xref.size(); ++i) out.insert(out.end(), {p.xref[i], p.uv[i * 2] | uint32_t(p.uv[i * 2 + 1]) << 16});
            out.insert(out.end(), p.indices.begin(), p.indices.end());
        }
    }
    return out;
}
} // namespace

void primitiveVertexRange(const Model& m, const Primitive& p, uint32_t& first, uint32_t& count) {
    uint32_t part[6] = {0, p.firstVertex, p.vertexCount, p.firstIndex, p.indexCount, 0};
    const ThreadMemory memory;
    nemi_fdg_lightmap_find(view(part), view(m.indices), int32_t(m.vertices.size()));
    first = part[1], count = part[2];
}

bool meshHasLightmapUv(const Model& m, int mesh) {
    if (mesh < 0 || size_t(mesh) >= m.meshes.size() || m.meshes[size_t(mesh)].primitives.empty()) return false;
    for (const auto& p : m.meshes[size_t(mesh)].primitives) if (!p.lightmapUv && p.indexCount) return false;
    return true;
}

uint64_t lightmapSourceHash(const Model& m) {
    const ThreadMemory memory;
    const auto parts = partsOf(m);
    return uint64_t(nemi_fdg_lightmap_hash(view(parts), words(m.vertices), view(m.indices)));
}

std::string encodeLightmapUvs(uint64_t sourceHash, const std::vector<LightmapUvMesh>& meshes) {
    const auto file = fileOf(sourceHash, meshes);
    return {reinterpret_cast<const char*>(file.data()), file.size() * 4};
}

void applyLightmapUvMeshes(Model& m, const std::vector<LightmapUvMesh>& meshes) {
    const ThreadMemory memory;
    auto parts = partsOf(m);
    rebuild(m, parts, fileOf(0, meshes));
}

bool applyLightmapUvs(Model& m, const std::string& bytes, std::string* error) {
    const ThreadMemory memory;
    auto parts = partsOf(m);
    std::vector<uint32_t> file(bytes.size() / 4);
    if (!file.empty()) std::memcpy(file.data(), bytes.data(), file.size() * 4);
    const bool known = file.size() >= 5 && file.size() <= kMost;
    const int64_t hash = known ? nemi_fdg_lightmap_hash(view(parts), words(m.vertices), view(m.indices)) : 0;
    const std::string why = known ? text(nemi_fdg_lightmap_trouble(words(file), view(parts), int32_t(m.meshes.size()), hash)) : "not a lightmap UV file";
    if (!why.empty()) {
        if (error) *error = why;
        return false;
    }
    rebuild(m, parts, file);
    return true;
}

} // namespace nemi::render

#include "MeshUnwrap.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

UnwrapResult unwrapMeshes(std::span<const UnwrapInput> meshes, const UnwrapOptions& options) {
    UnwrapResult result;
    const auto failed = [&](std::string text) {
        result = {};
        result.failure = std::move(text);
        return result;
    };
    // The meshes one after another, and how many vertices and indices each has.
    std::vector<float> positions, normals;
    std::vector<uint32_t> indices, sizes;
    size_t vertices = 0;
    for (const UnwrapInput& mesh : meshes) {
        vertices += mesh.vertexCount;
        if (mesh.indices.size() % 3 || (mesh.vertexCount && !mesh.positions) || vertices > kMost / 3 ||
            indices.size() + mesh.indices.size() > kMost)
            return failed("invalid mesh");
        for (uint32_t i : mesh.indices)
            if (i >= mesh.vertexCount) return failed("an index is not a vertex of the mesh");
        append(positions, mesh.positions, mesh.vertexCount, mesh.stride, 3);
        if (mesh.normals) append(normals, mesh.normals, mesh.vertexCount, mesh.stride, 3);
        indices.insert(indices.end(), mesh.indices.begin(), mesh.indices.end());
        sizes.insert(sizes.end(), {uint32_t(mesh.vertexCount), uint32_t(mesh.indices.size()), mesh.normals ? 1u : 0u});
    }
    static_assert(sizeof(UnwrapVertex) == sizeof(unwrap_Point));
    const auto vectors = [](std::vector<float>& list) { return fl_arr_unwrap_Vec{reinterpret_cast<unwrap_Vec*>(list.data()), int64_t(list.size() / 3)}; };
    const ThreadMemory memory;
    int32_t sheet[2] = {};
    // Writes the new indices and the new numbers of vertices over the old ones.
    fl_arr_unwrap_Point placed{};
    if (nemi_fdg_mesh_unwrap(vectors(positions), vectors(normals), view(indices), view(sizes), options.texelsPerUnit,
                             options.resolution, options.padding, options.iterations, {sheet, 2}, &placed))
        return failed(nemi_fdg_error());
    result.width = sheet[0];
    result.height = sheet[1];
    const unwrap_Point* vertex = placed.ptr;
    const uint32_t* index = indices.data();
    for (size_t i = 0; i < meshes.size(); ++i) {
        UnwrapPart& part = result.parts.emplace_back();
        part.vertices.resize(sizes[i * 3]);
        if (!part.vertices.empty()) std::memcpy(part.vertices.data(), vertex, part.vertices.size() * sizeof(unwrap_Point));
        vertex += part.vertices.size();
        part.indices.assign(index, index + meshes[i].indices.size());
        index += meshes[i].indices.size();
    }
    return result;
}

} // namespace nemi::fledge

#include "LightmapUnwrap.h"
#include <algorithm>
#include <cmath>
#include "engine/fledge/MeshUnwrap.h"

namespace nemi::bake {

int unwrapLightmapUvs(render::Model& m, float texelsPerUnit, int padding, std::string& sidecar, std::string& error) {
    sidecar.clear();
    if (m.vertices.empty()) { error = m.path + ": no CPU geometry to unwrap"; return 0; }
    const uint64_t sourceHash = render::lightmapSourceHash(m);
    std::vector<render::LightmapUvMesh> out;
    for (size_t mi = 0; mi < m.meshes.size(); ++mi) {
        const auto& mesh = m.meshes[mi];
        if (mesh.primitives.empty() || render::meshHasLightmapUv(m, int(mi))) continue;
        bool skinned = false;
        for (const auto& p : mesh.primitives) skinned |= !p.jointPalette.empty();
        if (skinned) continue;   // skinned meshes are lit by probes
        std::vector<fledge::UnwrapInput> input;
        double area = 0;
        std::vector<std::vector<uint32_t>> local(mesh.primitives.size());
        for (size_t pi = 0; pi < mesh.primitives.size(); ++pi) {
            const auto& p = mesh.primitives[pi];
            uint32_t first = 0, count = 0;
            render::primitiveVertexRange(m, p, first, count);
            auto& li = local[pi];
            li.reserve(p.indexCount);
            for (uint32_t i = 0; i < p.indexCount; ++i) li.push_back(m.indices[p.firstIndex + i] - first);
            for (size_t t = 0; t + 2 < li.size(); t += 3) {
                const auto& a = m.vertices[first + li[t]].pos, &b = m.vertices[first + li[t + 1]].pos, &c = m.vertices[first + li[t + 2]].pos;
                area += 0.5 * double(render::length(render::cross(b - a, c - a)));
            }
            if (count == 0 || li.empty()) { error = m.path + ": mesh '" + mesh.name + "': empty primitive"; return -1; }
            input.push_back({.indices = li, .positions = &m.vertices[first].pos.x, .normals = &m.vertices[first].nrm.x,
                             .vertexCount = count, .stride = sizeof(render::ModelVertex)});
        }
        if (area <= 0) continue;
        // one sheet sized for the expected lightmap density (padding then means texels in the bake)
        const auto flat = fledge::unwrapMeshes(input, {.texelsPerUnit = std::max(0.05f, texelsPerUnit),
                                                       .padding = std::clamp(padding, 1, 8), .iterations = 2});
        if (!flat.failure.empty()) { error = m.path + ": mesh '" + mesh.name + "': " + flat.failure; return -1; }
        const float dim = float(std::max(flat.width, flat.height));
        if (dim <= 0) continue;
        render::LightmapUvMesh lm;
        lm.mesh = int(mi);
        lm.prims.resize(mesh.primitives.size());
        for (size_t pi = 0; pi < mesh.primitives.size(); ++pi) {
            const fledge::UnwrapPart& part = flat.parts[pi];
            auto& lp = lm.prims[pi];
            lp.xref.reserve(part.vertices.size()); lp.uv.reserve(part.vertices.size() * 2);
            for (const fledge::UnwrapVertex& v : part.vertices) {
                lp.xref.push_back(v.source);
                for (float texel : {v.x, v.y}) lp.uv.push_back(uint16_t(std::clamp(texel / dim, 0.0f, 1.0f) * 65535.0f + 0.5f));
            }
            lp.indices.assign(part.indices.begin(), part.indices.end());
        }
        out.push_back(std::move(lm));
    }
    if (out.empty()) return 0;
    sidecar = render::encodeLightmapUvs(sourceHash, out);
    render::applyLightmapUvMeshes(m, out);
    return int(out.size());
}

} // namespace nemi::bake

#include "HumanMouth.h"

#include "engine/fledge/Call.h"
#include <set>

namespace nemi::vivid {
using namespace fledge::detail;

int occludeHumanMouth(render::Model& m, const std::function<bool(const render::Material&)>& isMouth, const HumanMouthSettings& s) {
    if (m.vertices.empty() || m.vertices.size() > kMost || m.bindWorld.size() != m.nodes.size() || !(s.depthMeters > 0) || !(s.unitsPerMeter > 0)) return 0;
    std::set<int> materials;
    for (std::size_t i = 0; i < m.materials.size(); ++i) if (isMouth(m.materials[i])) materials.insert(int(i));
    if (materials.empty()) return 0;
    std::vector<MouthPart> parts;
    for (std::size_t n = 0; n < m.nodes.size(); ++n) {
        const auto& node = m.nodes[n];
        if (node.mesh < 0 || std::size_t(node.mesh) >= m.meshes.size()) continue;
        const auto& w = m.bindWorld[n].m;
        for (const auto& p : m.meshes[std::size_t(node.mesh)].primitives)
            if (materials.count(p.material) && p.vertexCount > 0 && std::size_t(p.firstVertex) + p.vertexCount <= m.vertices.size())
                parts.push_back({int(p.firstVertex), int(p.vertexCount), w[2], w[6], w[10], w[14]});
    }
    const ThreadMemory memory;
    const int done = nemi_fdg_mouth_shade(items(std::span(m.vertices)), items(std::span(parts)), {s.frontOcclusion, s.backOcclusion, s.depthMeters * s.unitsPerMeter});
    if (done == 0) return 0;
    for (int i : materials) {
        auto& mat = m.materials[std::size_t(i)];
        mat.vertexOcclusion = true;
        mat.vertexColors = true;   // RGB: sqrt(occlusion) on all light, alpha: occlusion of ambient
        mat.baseColor = {mat.baseColor.x * s.ivory.x, mat.baseColor.y * s.ivory.y, mat.baseColor.z * s.ivory.z, mat.baseColor.w};
        mat.roughness = std::max(mat.roughness, s.minRoughness);
    }
    return done;
}

} // namespace nemi::vivid

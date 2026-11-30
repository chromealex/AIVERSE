#pragma once
// VIVID mouth occlusion for imported heads (MetaHuman teeth / gums / tongue): the mouth interior is seen
// through a narrow opening, so it receives a fraction of the room's light. Without that term the teeth glow
// white through parted lips. MetaHuman's own shader uses a mouth-occlusion map; exports do not carry it, so
// VIVID bakes a cavity occlusion into COLOR_0 alpha (Material::vertexOcclusion): darkest at the back of the
// mouth, brightest - still shaded - at the front incisors, by depth behind the most forward tooth vertex
// along the head's forward axis (+Z of the model, the renderbench / glTF facing). Teeth are tinted ivory and
// rougher (no wet plastic glint). Deterministic, CPU, before upload; presentation only.
#include "engine/render/Model.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <set>
#include <vector>

namespace aiverse::vivid {

struct HumanMouthSettings {
    float frontOcclusion = 0.55f;   // AO at the front incisors (lips and cheeks still shade them)
    float backOcclusion = 0.08f;    // AO at the back of the mouth
    float depthMeters = 0.045f;     // depth over which AO falls from front to back
    float unitsPerMeter = 1.0f;     // model units per metre (centimetre exports: 100)
    render::float3 ivory{0.93f, 0.88f, 0.79f};
    float minRoughness = 0.45f;
};

// Returns the number of vertices whose occlusion was baked. Requires the CPU vertices and bindWorld.
inline int occludeHumanMouth(render::Model& m, const std::function<bool(const render::Material&)>& isMouth,
                             const HumanMouthSettings& s = {}) {
    if (m.vertices.empty() || m.bindWorld.size() != m.nodes.size() || !(s.depthMeters > 0) || !(s.unitsPerMeter > 0)) return 0;
    std::set<int> materials;
    for (std::size_t i = 0; i < m.materials.size(); ++i) if (isMouth(m.materials[i])) materials.insert(int(i));
    if (materials.empty()) return 0;
    struct Span { std::uint32_t first, count; render::mat4 world; };
    std::vector<Span> spans;
    for (std::size_t n = 0; n < m.nodes.size(); ++n) {
        const auto& node = m.nodes[n];
        if (node.mesh < 0 || std::size_t(node.mesh) >= m.meshes.size()) continue;
        for (const auto& p : m.meshes[std::size_t(node.mesh)].primitives)
            if (materials.count(p.material) && p.vertexCount > 0 && std::size_t(p.firstVertex) + p.vertexCount <= m.vertices.size())
                spans.push_back({p.firstVertex, p.vertexCount, m.bindWorld[n]});
    }
    const auto worldZ = [](const render::mat4& w, render::float3 p) { return w.m[2] * p.x + w.m[6] * p.y + w.m[10] * p.z + w.m[14]; };
    float front = -1e30f;
    for (const auto& sp : spans)
        for (std::uint32_t v = sp.first; v < sp.first + sp.count; ++v) front = std::max(front, worldZ(sp.world, m.vertices[v].pos));
    if (!(front > -1e29f)) return 0;
    std::set<std::uint32_t> done;
    for (const auto& sp : spans)
        for (std::uint32_t v = sp.first; v < sp.first + sp.count; ++v) {
            if (!done.insert(v).second) continue;
            const float behind = (front - worldZ(sp.world, m.vertices[v].pos)) / (s.depthMeters * s.unitsPerMeter);
            const float t = std::clamp(1.0f - behind, 0.0f, 1.0f);
            const float ao = s.backOcclusion + (s.frontOcclusion - s.backOcclusion) * t * t;
            const auto a = std::uint32_t(std::lround(std::clamp(ao, 0.0f, 1.0f) * 255.0f));
            // RGB darkens the direct light too (point lights reach no further into the mouth than the sky);
            // alpha (vertexOcclusion) darkens ambient and indirect.
            const auto g = std::uint32_t(std::lround(std::sqrt(std::clamp(ao, 0.0f, 1.0f)) * 255.0f));
            m.vertices[v].color = g | (g << 8) | (g << 16) | (a << 24);
        }
    for (int i : materials) {
        auto& mat = m.materials[std::size_t(i)];
        mat.vertexOcclusion = true;
        mat.vertexColors = true;   // RGB: sqrt(occlusion) on all light, alpha: occlusion of ambient
        mat.baseColor = {mat.baseColor.x * s.ivory.x, mat.baseColor.y * s.ivory.y, mat.baseColor.z * s.ivory.z, mat.baseColor.w};
        mat.roughness = std::max(mat.roughness, s.minRoughness);
    }
    return int(done.size());
}

} // namespace aiverse::vivid

// Two meshes with parts of several materials, for the tests of what the GPU draws to find a triangle.
#pragma once
#include "People.h"
#include "engine/character/vivid/SkinnedWeightPick.h"
#include <cmath>

namespace people_tests {
using namespace nemi::vivid;

struct Scene {
    render::Model m;
    SkinnedWeightSurface surface;
    std::vector<render::mat4> world;
    std::vector<uint32_t> ids;
};
inline render::mat4 placed(Random& r) {
    return render::mat4::trs({number(r, 2), number(r, 2), number(r, 2)}, render::quat::axisAngle({number(r, 1), 1.1f, number(r, 1)}, number(r, 3)),
                             {1 + number(r, 0.2f), 1, 1 + number(r, 0.2f)});
}
// Two meshes, the first with several parts; `odd` puts in a mistake now and then.
inline Scene scene(uint32_t seed, int vertices, int triangles, bool odd) {
    using namespace render;
    Random r(seed);
    Scene s;
    Model& m = s.m;
    const bool skinned = seed % 3 != 0;
    const int masks = int(seed % 4); // 0 all solid, 1 mixed, 2 one with holes, 3 no materials
    for (int i = 0; i < vertices; ++i) {
        ModelVertex v;
        v.pos = {number(r, 1), number(r, 1), number(r, 1)}, v.uv = {number(r, 2), number(r, 2)}, v.color = uint32_t(r.below(1 << 16)) << 16 | 7;
        for (int k = 0; k < 4; ++k) v.joints[k] = uint8_t(r.below(6)), v.weights[k] = uint8_t(r.below(3) ? r.below(256) : 0);
        v.weights[2] |= 1;
        m.vertices.push_back(v);
        s.surface.world.push_back({number(r, 3), number(r, 3), number(r, 3)});
        s.surface.included.push_back(1);
        s.ids.push_back(uint32_t(r.below(uint32_t(vertices))));
    }
    s.surface.ready = true;
    m.images.resize(2);
    for (uint32_t i = 0; i < 2; ++i) m.images[i].tex.id = 11 + i;
    for (int i = 0; i < 4 && masks != 3; ++i) {
        Material material;
        material.baseColor.w = i == 3 ? 0.5f : 1.0f;
        material.uvOffset = {number(r, 1), number(r, 1)}, material.uvScale = {number(r, 3), number(r, 3)}, material.uvRotation = number(r, 1);
        material.vertexColors = r.below(2) != 0;
        if (masks == 2 || (masks == 1 && i > 0)) material.alpha = AlphaMode::Mask, material.baseTex = i == 2 ? -1 : i % 2, material.alphaCutoff = 0.4f;
        m.materials.push_back(material);
    }
    m.meshes.resize(2);
    m.skins.resize(1);
    for (int j = 0; j < 12; ++j) m.skins[0].joints.push_back(int(r.below(5))), m.skins[0].inverseBind.push_back(placed(r));
    std::vector<uint16_t> palette;
    for (int j = 0; j < 6; ++j) palette.push_back(uint16_t(r.below(12)));
    const int parts = 1 + int(r.below(4));
    for (int p = 0; p < parts; ++p) {
        Primitive part;
        part.firstIndex = uint32_t(m.indices.size()), part.indexCount = uint32_t(triangles / parts * 3);
        part.material = masks == 2 ? 0 : masks == 1 ? int(r.below(4)) : int(r.below(8)) == 0 ? 3 : int(r.below(3));
        part.jointPalette = palette;
        for (uint32_t i = 0; i < part.indexCount; ++i) m.indices.push_back(r.below(uint32_t(vertices)));
        m.meshes[size_t(p == 3 ? 1 : 0)].primitives.push_back(part);
    }
    for (int i = 0; i < 5; ++i) {
        Node n;
        n.mesh = i == 2 ? 0 : i == 4 ? 1 : -1, n.skin = skinned && i == 2 ? 0 : -1;
        m.nodes.push_back(n), s.world.push_back(placed(r));
    }
    if (!odd) return s;
    auto& part = m.meshes[0].primitives[0];
    switch (r.below(16)) {
        case 0: part.indexCount += 1; break;
        case 1: part.indexCount += 3000; break;
        case 2: m.indices[r.below(uint32_t(m.indices.size()))] = uint32_t(vertices); break;
        case 3: s.surface.world[r.below(uint32_t(vertices))].y = NAN; break;
        case 4: s.surface.included[r.below(uint32_t(vertices))] = 0; break;
        case 5: m.vertices[r.below(uint32_t(vertices))].uv.x = INFINITY; break;
        case 6: part.jointPalette[2] = 12; break;
        case 7: part.jointPalette.resize(5); break;
        case 8: s.world[r.below(5)].m[7] = NAN; break;
        case 9: m.nodes[0].mesh = 0; break;
        case 10: part.material = 9; break;
        case 11: for (auto& w : m.vertices[r.below(uint32_t(vertices))].weights) w = 0; break;
        case 12: s.ids.pop_back(); break;
        default: break;
    }
    return s;
}
} // namespace people_tests

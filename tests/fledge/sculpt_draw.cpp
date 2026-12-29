// What the GPU draws to find the triangle of a person that an author points at (engine/fledge/sculpt_draw.fdg behind
// engine/character/vivid/SculptDraw.cpp). The digests are those of the C++ before. Prints times with an argument.
#include "People.h"
#include "engine/character/vivid/SculptGpuRendererView.h"
#include "engine/character/vivid/SculptGpuVertexSource.h"
#include <chrono>
#include <cstdio>

using namespace people_tests;
using namespace nemi::vivid;
namespace {
struct Scene {
    render::Model m;
    SkinnedWeightSurface surface;
    std::vector<render::mat4> world;
    std::vector<uint32_t> ids;
};
render::mat4 placed(Random& r) {
    return render::mat4::trs({number(r, 2), number(r, 2), number(r, 2)}, render::quat::axisAngle({number(r, 1), 1.1f, number(r, 1)}, number(r, 3)),
                             {1 + number(r, 0.2f), 1, 1 + number(r, 0.2f)});
}
// Two meshes, the first with several parts; `odd` puts in a mistake now and then.
Scene scene(uint32_t seed, int vertices, int triangles, bool odd) {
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
void add(Digest& d, const std::vector<SculptGpuIdVertex>& list) {
    d.add(int(list.size()));
    for (const auto& v : list) d.add(v.world), d.add(int(v.rgba[0] | v.rgba[1] << 8 | v.rgba[2] << 16 | v.rgba[3] << 24));
}
void add(Digest& d, const SculptGpuMaskUniform& u) {
    for (int k = 0; k < 4; ++k) d.add(u.alpha[k]), d.add(u.uv0[k]), d.add(u.uv1[k]);
}
void add(Digest& d, const SculptGpuVertexSource& s) {
    d.add(int(s.maskedSelection)), d.add(int(s.maskBaseTexture.id)), d.add(int(s.actualVertexOverride.id)), d.add(int(s.sourceVertexCount)), add(d, s.maskUniform);
    d.add(int(s.params.count)), d.add(int(s.params.vertices)), d.add(int(s.params.skinned)), d.add(int(s.params.jointMatrices)), d.add(s.params.rigidWorld);
    for (const auto& i : s.indices) d.add(int(i.vertex)), d.add(int(i.triangleId));
    for (const auto& i : s.influences) for (int k = 0; k < 4; ++k) d.add(int(i.joints[k])), d.add(i.weights[k]);
    for (const auto& m : s.jointMatrices) d.add(m);
    for (const auto& i : s.maskInputs) for (float x : i.uvAlpha) d.add(x);
    for (const auto& row : sculptGpuRendererSkinRows(s.jointMatrices)) for (int k = 0; k < 4; ++k) d.add(row.row0[k]), d.add(row.row1[k]), d.add(row.row2[k]);
}
template <class F> void time(const char* name, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 9; ++k) {
        const auto a = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count());
    }
    std::printf("%-34s %10.1f us\n", name, best);
}
const gfx::BufferHandle stream{5}, other{6};
} // namespace
int main(int argc, char**) {
    if (argc > 1) {
        for (uint32_t seed : {8u, 10u}) {
            const auto s = scene(seed, 40000, 80000, false);
            std::vector<SculptGpuIdVertex> out;
            std::vector<SculptGpuMaskBatch> masks;
            SculptGpuVertexSource source;
            std::printf("scene %u\n", seed);
            time("solid corners", [&] { buildSculptGpuIdVertices(s.m, s.surface, s.m.vertices.size(), {}, out); });
            time("corners by material", [&] { out.clear(), masks.clear(), appendSculptGpuMaterialGeometry(s.m, s.surface, 40000, s.ids, true, out, masks); });
            time("corners of the scene", [&] { out.clear(), appendSculptGpuWorldOccluder(std::span(s.m.vertices), s.m.indices, s.world[0], out); });
            time("skin for the GPU", [&] { prepareSculptGpuVertexSource(s.m, 0, s.world, s.world[2], stream, 40000, s.ids, 40000, source); });
            time("skin for the GPU, looked over", [&] { sculptGpuMaskedOccluderInputsValid(source, other); });
        }
        return 0;
    }
    Digest corners, holes, sources, views;
    int good[5]{};
    for (uint32_t seed = 1; seed <= 400; ++seed) {
        Random r(seed * 7);
        const auto s = scene(seed, 40 + int(seed % 50), 30 + int(seed % 40), seed % 2);
        const auto ids = r.below(2) ? std::span<const uint32_t>(s.ids) : std::span<const uint32_t>();
        const size_t some = 1 + r.below(uint32_t(s.m.vertices.size()));
        std::vector<SculptGpuIdVertex> out;
        good[0] += buildSculptGpuIdVertices(s.m, s.surface, some, ids, out);
        add(corners, out);
        const size_t before = out.size();
        const bool mesh = appendSculptGpuMeshOccluder(s.m, s.surface, out, 40 + r.below(200));
        if (!mesh) out.resize(before);
        const bool ground = appendSculptGpuWorldOccluder(std::span<const render::float3>(s.surface.world), s.m.indices, s.world[1], out);
        if (!ground) out.resize(before);
        good[1] += mesh + ground;
        if (appendSculptGpuWorldOccluder(std::span<const render::ModelVertex>(s.m.vertices), s.m.indices, s.world[0], out, 2000)) ++good[1];
        else out.resize(before);
        add(corners, out);
        std::vector<SculptGpuMaskBatch> masks(r.below(5) ? 0 : 255);
        out.clear();
        const bool material = appendSculptGpuMaterialGeometry(s.m, s.surface, some, ids, r.below(4) != 0, out, masks);
        good[2] += material;
        if (material) {
            add(holes, out);
            for (const auto& mask : masks) {
                holes.add(int(mask.baseTexture.id)), add(holes, mask.uniform);
                for (const auto& v : mask.vertices) {
                    holes.add(v.world), holes.add(int(v.rgba[0] | v.rgba[1] << 8 | v.rgba[2] << 16 | v.rgba[3] << 24));
                    for (float x : v.uvAlpha) holes.add(x);
                }
            }
        }
        SculptGpuVertexSource source;
        const bool made = prepareSculptGpuVertexSource(s.m, 0, s.world, s.world[2], stream, uint32_t(s.m.vertices.size()), ids, some, source);
        good[3] += made;
        sources.add(int(made));
        if (made) {
            add(sources, source);
            sources.add(int(sculptGpuMaskedOccluderInputsValid(source, other)));
            switch (r.below(8)) {
                case 0: source.indices[3].vertex = source.sourceVertexCount; break;
                case 1: if (!source.influences.empty()) source.influences[2].weights[1] = 1.5f; break;
                case 2: if (!source.influences.empty()) source.influences[2].weights[1] = 0.5f, source.influences[2].joints[1] = 77; break;
                case 3: source.params.rigidWorld.m[3] = NAN; break;
                case 4: source.maskUniform.uv1[3] = INFINITY; break;
                case 5: source.maskUniform.alpha[1] = 1.1f; break;
                case 6: source.maskInputs.resize(4); break;
                default: break;
            }
            const bool still = sculptGpuMaskedOccluderInputsValid(source, other);
            const SculptGpuVertexSource* twice[]{&source, &source};
            sources.add(int(still) + 2 * int(sculptGpuMaskSourceSetValid(std::span(twice).first(1), other)) + 4 * int(sculptGpuMaskSourceSetValid(twice, other)));
        }
        // What the renderer says it has drawn, with a mistake now and then.
        render::Renderer3D::ModelViewProvenance view;
        view.frameSerial = 9, view.hasModel = true, view.complete = r.below(20) != 0;
        for (uint32_t n = 0; n < s.m.nodes.size(); ++n) {
            if (s.m.nodes[n].mesh < 0) continue;
            const auto& parts = s.m.meshes[size_t(s.m.nodes[n].mesh)].primitives;
            for (uint32_t i = 0; i < parts.size(); ++i) {
                render::Renderer3D::ModelViewPrimitive p;
                p.model = &s.m, p.nodeIndex = n, p.meshIndex = uint32_t(s.m.nodes[n].mesh), p.primitiveIndex = i, p.drawInvocation = 3;
                p.firstIndex = parts[i].firstIndex, p.indexCount = parts[i].indexCount, p.visible = p.colourCandidate = true;
                p.customGpuStream = seed % 5 == 0, p.vertexOverride = stream, p.vertexOverrideCount = 4;
                view.primitives.push_back(p);
            }
        }
        if (!view.primitives.empty()) {
            auto& p = view.primitives[r.below(uint32_t(view.primitives.size()))];
            switch (r.below(20)) {
                case 0: p.model = nullptr; break;
                case 1: p.nodeIndex = 50; break;
                case 2: p.meshIndex = 1; break;
                case 3: p.lodFade = true; break;
                case 4: p.drawInvocation = 4; break;
                case 5: p.firstIndex += 3; break;
                case 6: p.primitiveIndex = 20; break;
                case 7: view.primitives.push_back(p); break;
                case 8: view.primitives.pop_back(); break;
                case 9: p.vertexOverrideCount = 0; break;
                case 10: p.indexCount = 0; break;
                case 11: view.frameSerial = 8; break;
                default: break;
            }
        }
        const auto seen = validateSculptGpuRendererView(view, s.m, r.below(9) ? 0 : 1, 9);
        good[4] += seen.canRenderDiagnostic;
        views.add(int(seen.reason) * 4 + int(seen.canRenderDiagnostic) * 2 + int(seen.gpuVertexOverridePresent)), views.add(int(seen.selectedNode));
        for (uint32_t x : seen.otherVisibleMeshes) views.add(int(x));
    }
    std::printf("good %d %d %d %d %d\ncorners %016llx\nholes %016llx\nsources %016llx\nviews %016llx\n", good[0], good[1], good[2], good[3], good[4],
                (unsigned long long)corners.h, (unsigned long long)holes.h, (unsigned long long)sources.h, (unsigned long long)views.h);
    return corners.h == 0x200b8f51715060f2 && holes.h == 0xe372063b994eb87a && sources.h == 0x5a9b652172efb468 && views.h == 0x15fd8ecbf08a3b95 ? 0 : 1;   // of the C++ before
}

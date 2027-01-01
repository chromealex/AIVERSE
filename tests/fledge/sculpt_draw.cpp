// What the GPU draws to find the triangle of a person that an author points at (engine/fledge/sculpt_draw.fdg behind
// engine/character/vivid/SculptDraw.cpp). The digests are those of the C++ before. Prints times with an argument.
#include "by_order.h"
#include "SculptScene.h"
#include "engine/character/vivid/SculptGpuRendererView.h"
#include "engine/character/vivid/SculptGpuVertexSource.h"
#include <chrono>
#include <cstdio>

using namespace people_tests;
using namespace nemi::vivid;
namespace {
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
    return corners.h == BY_ORDER(0x200b8f51715060f2, 0xbfae96eac86f4064) && holes.h == 0xe372063b994eb87a && sources.h == BY_ORDER(0x5a9b652172efb468, 0xa02321d628f83a18) && views.h == 0x15fd8ecbf08a3b95 ? 0 : 1;   // of the C++ before
}

// Whether what the graphics card found is what the author sees (engine/fledge/sculpt_sent.fdg behind engine/character/vivid/SculptSent.cpp): the
// commands of a view, pixels, questions, vertices of the author. The digests are those of the C++ before. Prints times with an argument.
#include "by_order.h"
#include "People.h"
#include "engine/character/vivid/DeformedSculptPick.h"
#include "engine/character/vivid/SculptGpuColorPixelOracle.h"
#include "engine/character/vivid/SculptGpuPickContract.h"
#include "engine/character/vivid/SculptGpuPickEligibility.h"
#include "engine/character/vivid/SculptGpuRendererMaskSources.h"
#include <chrono>
#include <cstdio>

using namespace people_tests;
using namespace nemi::vivid;
using render::Renderer3D;
namespace {
struct View {
    render::Model m;
    std::vector<render::mat4> world;
    Renderer3D::ModelViewProvenance staged;
    Renderer3D::ModelSubmissionProvenance sent;
};
render::mat4 placed(Random& r) { return render::mat4::translate({number(r, 2), number(r, 2), number(r, 2)}); }

// A model of two meshes and what a view did with it; `odd` changes one thing.
void fill(View& s, uint32_t seed, int parts, bool odd) {
    using namespace render;
    Random r(seed);
    Model& m = s.m;
    const bool holes = seed % 3 != 0, skinned = seed % 4 == 0;
    m.vertices.resize(30);
    for (auto& v : m.vertices) v.pos = {number(r, 1), number(r, 1), number(r, 1)}, v.uv = {number(r, 1), number(r, 1)}, v.weights[0] = 255;
    m.images.resize(1), m.images[0].tex.id = 9;
    Material material;
    if (holes) material.alpha = AlphaMode::Mask, material.baseTex = 0;
    material.uvOffset = {number(r, 1), 0.5f}, material.uvScale = {2, number(r, 2)}, material.uvRotation = number(r, 1), material.alphaCutoff = 0.3f;
    m.materials.push_back(material);
    m.meshes.resize(2), m.nodes.resize(3), m.skins.resize(1);
    m.skins[0].joints = {0}, m.skins[0].inverseBind.resize(1);
    m.nodes[1].mesh = 0, m.nodes[2].mesh = 1;
    if (skinned) m.nodes[1].skin = 0;
    for (int i = 0; i < 3; ++i) s.world.push_back(placed(r));
    s.staged.frameSerial = s.sent.frameSerial = 40;
    s.staged.hasModel = s.staged.complete = s.sent.mainPassEncoded = true;
    const mat4 at[2] = {placed(r), placed(r)};
    for (int i = 0; i < parts; ++i) {
        const uint32_t mesh = i > 0 && i % 4 == 0;
        Primitive p;
        p.firstIndex = uint32_t(m.indices.size()), p.indexCount = 6, p.material = 0;
        if (skinned) p.jointPalette = {0};
        for (int k = 0; k < 6; ++k) m.indices.push_back(r.below(30));
        Renderer3D::ModelViewPrimitive v;
        v.model = &m, v.nodeIndex = mesh + 1, v.meshIndex = mesh, v.primitiveIndex = uint32_t(m.meshes[mesh].primitives.size());
        v.drawInvocation = 3, v.firstIndex = p.firstIndex, v.indexCount = 6, v.vertexOverride = {70 + mesh}, v.vertexOverrideCount = 30;
        v.visible = v.colourCandidate = v.customGpuStream = true, v.skinning = skinned && !mesh;
        v.maskedMaterial = holes, v.maskVertexColors = holes && material.vertexColors, v.world = at[mesh];
        if (holes) v.maskBaseTexture = {9}, v.maskAlpha = 1, v.maskCutoff = 0.3f, v.maskUvOffset = material.uvOffset, v.maskUvScale = material.uvScale, v.maskUvRotation = material.uvRotation;
        m.meshes[mesh].primitives.push_back(p);
        s.staged.primitives.push_back(v);
        Renderer3D::ModelSubmittedPrimitive c;
        c.source = v, c.phase = 1, c.pipeline = {4};
        s.sent.commands.push_back(c);
    }
    for (size_t i = s.sent.commands.size(); i > 1; --i) std::swap(s.sent.commands[i - 1], s.sent.commands[r.below(uint32_t(i))]);
    if (!odd) return;
    auto& v = s.staged.primitives[r.below(uint32_t(parts))];
    auto& c = s.sent.commands[r.below(uint32_t(parts))];
    auto& q = c.source;
    switch (r.below(40)) {
        case 0: v.visible = false; break;
        case 1: v.drawInvocation = 0; break;
        case 2: v.colourCandidate = false; break;
        case 3: v.model = nullptr; break;
        case 4: v.indexCount = 0; break;
        case 5: c.phase = 2; break;
        case 6: c.kind = Renderer3D::ModelSubmissionKind::GpuIcb; break;
        case 7: c.pipeline = {}; break;
        case 8: q.model = nullptr; break;
        case 9: q.firstIndex += 3; break;
        case 10: q.vertexOverrideCount--; break;
        case 11: q.skinning = !q.skinning; break;
        case 12: q.baked = true; break;
        case 13: q.customGpuStream = false; break;
        case 14: q.maskedMaterial = !q.maskedMaterial; break;
        case 15: q.maskBaseTexture.id++; break;
        case 16: q.maskAlpha = 0.5f; break;
        case 17: q.maskUvScale.y = NAN; break;
        case 18: q.maskVertexColors = !q.maskVertexColors; break;
        case 19: q.batched = true; break;
        case 20: q.gpuLodConditional = true; break;
        case 21: q.lodFade = true; break;
        case 22: q.shaderVertexOffset = true; break;
        case 23: q.translucent = true; break;
        case 24: q.world.m[r.below(16)] += 1; break;
        case 25: q.nodeIndex = 7; break;
        case 26: q.primitiveIndex ^= 1; break;
        case 27: s.sent.commands.pop_back(); break;
        case 28: s.sent.truncated = true; break;
        case 29: s.staged.complete = false; break;
        case 30: s.sent.frameSerial++; break;
        case 31: s.sent.mainPassEncoded = false; break;
        case 32: v.vertexOverride.id = q.vertexOverride.id = 77; break;
        case 33: m.meshes[0].lods.resize(1); break;
        case 34: m.nodes[0].mesh = 0; break;
        case 35: m.nodes[0].mesh = 5; break;
        case 36: m.materials[0].alphaCutoff = 0.4f; break;
        case 37: m.materials[0].uvRotation += 1; break;
        default: break;
    }
}
template <class F> void time(const char* name, int times, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 9; ++k) {
        const auto a = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count() / times);
    }
    std::printf("%-34s %10.3f us\n", name, best);
}
} // namespace
int main(int argc, char**) {
    if (argc > 1) {
        for (int parts : {8, 400}) {
            View s;
            fill(s, 5, parts, false);
            std::printf("%d parts\n", parts);
            time("view was sent", 20, [&] { validateSculptGpuSubmittedView(s.staged, s.sent, s.m, 0, 40); });
            SculptGpuVertexSource made;
            time("mesh with holes in front", 20, [&] { prepareSculptGpuRendererMaskOccluder(s.staged, s.sent, {&s.m, 0, s.world}, 40, {99}, made); });
        }
        uint32_t triangle = 0;
        SculptGpuPickProtocol protocol;
        time("a question and its answer", 1000, [&] {
            const auto q = protocol.begin(1, 2, 0, 640, 480, 5, 6);
            protocol.consume(q, {packSculptTriangleId(41), 0.5f, true}, 1, 2, 640, 480, triangle);
        });
        std::vector<uint32_t> map;
        std::vector<SkinSeamSplit::Clone> clones;
        for (uint32_t i = 0; i < 5000; ++i) clones.push_back({i * 3, 90000 + i});
        time("vertices of the author, 100000", 5, [&] { buildSculptSourceVertexMap(100000, 90000, clones, map); });
        return 0;
    }
    Digest views, pixels, vertices;
    int good[4]{};
    for (uint32_t seed = 1; seed <= 3000; ++seed) {
        Random r(seed * 5);
        View a, b;
        fill(a, seed, 1 + int(r.below(12)), seed % 3), fill(b, seed + 1, 1 + int(r.below(6)), false);
        const size_t mesh = r.below(8) == 0 ? r.below(4) : 0;
        const auto checked = validateSculptGpuSubmittedView(a.staged, a.sent, a.m, mesh, r.below(20) ? 40 : 41);
        views.add(int(checked.reason)), views.add(int(checked.accepted)), views.add(int(checked.checkedPrimitives));
        views.add(std::string(sculptGpuSubmittedViewReasonText(checked.reason)));
        good[0] += checked.accepted;
        if (r.below(2)) for (auto& p : b.staged.primitives) p.vertexOverride.id += 10;
        if (r.below(8)) for (auto& c : b.sent.commands) c.source.vertexOverride = b.staged.primitives[0].vertexOverride;
        const bool paired = sculptGpuPairedRendererViewsAccepted(a.staged, a.sent, a.m, 0, b.staged, b.sent, b.m, 0, 40);
        views.add(int(paired)), good[1] += paired;
        SculptGpuVertexSource made;
        const bool front = prepareSculptGpuRendererMaskOccluder(a.staged, a.sent, {&a.m, 0, a.world}, 40, {r.below(6) ? 99u : 70u}, made);
        views.add(int(front)), views.add(int(made.indices.size())), views.add(made.maskUniform.uv0[3]), good[2] += front;
        const auto as = sculptGpuPickEligibility(a.m, mesh);
        views.add(int(as)), views.add(std::string(sculptGpuPickEligibilityReason(as)));

        const auto colour = [&] { return std::array<uint8_t, 4>{uint8_t(r.below(3) * 90), uint8_t(r.below(256)), uint8_t(r.below(2) * 9), uint8_t(r.below(2))}; };
        const auto screen = colour(), id = r.below(2) ? colour() : std::array<uint8_t, 4>{};
        const auto c = compareSculptGpuColorIdCoverage(screen, id, {screen[0], uint8_t(r.below(256)), 0}, r.below(6) ? int(r.below(300)) : int(r.below(900)) - 60);
        pixels.add(int(c.verdict)), pixels.add(c.distanceFromClear), pixels.add(int(c.triangleIdVisible));
        const float odd[] = {NAN, INFINITY, -0.1f, 1, 0};
        const auto depth = [&] { return r.below(9) ? std::abs(number(r, 1)) * 0.02f + 0.4f : odd[r.below(5)]; };
        const auto d = compareSculptGpuDepthPixels(depth(), depth(), r.below(3) ? 0.003f : depth());
        pixels.add(int(d.samplesValid)), pixels.add(int(d.matching)), pixels.add(d.absoluteDifference);
        uint32_t triangle = 12345;
        pixels.add(int(unpackSculptTriangleId(id, triangle))), pixels.add(int(triangle));
        const auto packed = packSculptTriangleId(r.below(4) ? r.below(1000002) : ~0u - r.below(3));
        for (uint8_t x : packed) pixels.add(int(x));
        SculptGpuPickProtocol protocol;
        const auto asked = protocol.begin(r.below(9), 5, mesh, 64, 1 + r.below(64), r.below(66), r.below(20));
        pixels.add(int(asked.valid())), pixels.add(int(protocol.pending()));
        auto other = asked;
        if (r.below(9) == 0) other.y ^= 1;
        const float at = depth();
        const bool answered = protocol.consume(other, {r.below(2) ? packed : id, at, r.below(2) != 0}, asked.modelRevision + (r.below(9) == 0), 4 + r.below(5), 64, asked.height, triangle);
        pixels.add(int(answered)), pixels.add(int(triangle)), pixels.add(int(protocol.pending())), good[3] += answered;

        std::vector<uint32_t> map{7};
        std::vector<SkinSeamSplit::Clone> clones;
        const uint32_t all = 20 + r.below(20), mine = r.below(all + 2);
        for (uint32_t i = mine; i < all; ++i) if (r.below(2)) clones.push_back({r.below(all + (r.below(20) == 0)), r.below(40) ? i : r.below(all + 1)});
        vertices.add(int(buildSculptSourceVertexMap(all, mine, clones, map)));
        for (uint32_t x : map) vertices.add(int(x));
    }
    std::printf("good %d %d %d %d\nviews %016llx\npixels %016llx\nvertices %016llx\n", good[0], good[1], good[2], good[3], (unsigned long long)views.h,
                (unsigned long long)pixels.h, (unsigned long long)vertices.h);
    return views.h == 0x933511383232faad && pixels.h == BY_ORDER(0xde89aba77fa3e6c4, 0x57c4f65f39a0731e) && vertices.h == BY_ORDER(0xd03de3ca3c35cb2e, 0xa867c3865de0968e) ? 0 : 1;   // of the C++ before
}

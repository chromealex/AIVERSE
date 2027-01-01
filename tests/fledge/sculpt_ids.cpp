// The pass that finds the triangle under the pointer (engine/fledge/sculpt_ids.fdg behind engine/character/vivid/SculptIds.cpp) on a card that
// only writes down what it is told: what each kernel and each draw sees, what is refused, what stays when the card fails. The digests are
// those of the C++ before. Prints times with an argument.
#include "by_order.h"
#include "Card.h"
#include "SculptScene.h"
#include "engine/character/vivid/SculptGpuIdPass.h"
#include <chrono>
#include <cstdio>

using namespace people_tests;
namespace {
struct Ask {
    Scene person, other;
    SculptGpuVertexSource source;
    std::vector<SculptGpuVertexSource> others;
    std::vector<SculptGpuIdVertex> solid;
    std::vector<SculptGpuMaskBatch> holes;
    SculptGpuPickRequest request;
    render::mat4 view;
    size_t some = 0;
    bool stream = false, depth = false, single = false;
};
Ask ask(uint32_t seed, int vertices, int triangles, uint64_t frame) {
    Random r(seed * 31);
    Ask a;
    a.person = scene(seed, vertices, triangles, seed % 9 == 0);
    a.other = scene(4 * (seed % 97) + 2, 50, 30, false);
    a.some = r.below(4) ? a.person.m.vertices.size() : 1 + r.below(uint32_t(a.person.m.vertices.size()));
    a.stream = r.below(3) != 0 && prepareSculptGpuVertexSource(a.person.m, 0, a.person.world, a.person.world[2], {900}, uint32_t(vertices),
                                                               a.person.ids, a.some, a.source);
    if (a.stream && r.below(2))
        for (uint32_t i = 0, n = r.below(6); i < n; ++i) {
            SculptGpuVertexSource s;
            if (prepareSculptGpuVertexSource(a.other.m, 0, a.other.world, a.other.world[i % 5], {901 + i}, 50, {}, 50, s)) a.others.push_back(s);
        }
    if (r.below(2)) appendSculptGpuWorldOccluder(std::span(a.other.m.vertices), a.other.m.indices, a.other.world[1], a.solid);
    if (r.below(2)) {
        std::vector<SculptGpuIdVertex> rest;
        appendSculptGpuMaterialGeometry(a.other.m, a.other.surface, 50, {}, false, rest, a.holes);
    }
    a.request.generation = 1, a.request.modelRevision = 2, a.request.frameSerial = frame, a.request.meshId = 0;
    a.request.width = 64 + 64 * r.below(2), a.request.height = 64, a.request.x = r.below(64), a.request.y = r.below(64);
    a.view = placed(r), a.depth = r.below(2) != 0, a.single = r.below(2) != 0;
    if (r.below(3)) return a;
    const auto any = [&](auto& list) -> auto& { return list[r.below(uint32_t(list.size()))]; };
    auto& s = a.others.empty() || r.below(2) ? a.source : any(a.others);
    switch (r.below(30)) {
        case 0: a.request.frameSerial++; break;
        case 1: a.request.width = 4097; break;
        case 2: a.request.x = a.request.width; break;
        case 3: a.request.meshId = 1; break;
        case 4: a.view.m[r.below(16)] = NAN; break;
        case 5: if (!a.solid.empty()) any(a.solid).rgba[r.below(4)] = 1; break;
        case 6: if (!a.solid.empty()) any(a.solid).world.y = INFINITY; break;
        case 7: if (!a.holes.empty()) any(any(a.holes).vertices).rgba[r.below(4)] = 1; break;
        case 8: if (!a.holes.empty()) any(any(a.holes).vertices).uvAlpha[r.below(4)] = NAN; break;
        case 9: if (!a.holes.empty()) any(a.holes).vertices.pop_back(); break;
        case 10: if (!a.holes.empty()) any(a.holes).baseTexture = {}; break;
        case 11: if (!a.holes.empty()) any(a.holes).uniform.uv1[r.below(4)] = NAN; break;
        case 12: if (!a.holes.empty()) a.holes.resize(257, a.holes[0]); break;
        case 13: if (!a.holes.empty()) any(a.holes).vertices.clear(); break;
        case 14: if (!s.indices.empty()) any(s.indices).triangleId ^= 1u << r.below(32); break;
        case 15: if (!s.indices.empty()) any(s.indices).vertex = r.below(60); break;
        case 16: if (!s.influences.empty()) any(s.influences).weights[r.below(4)] = r.below(2) ? 1.25f : NAN; break;
        case 17: if (!s.jointMatrices.empty()) any(s.jointMatrices).m[r.below(16)] = INFINITY; break;
        case 18: if (!s.maskInputs.empty()) any(s.maskInputs).uvAlpha[r.below(4)] = r.below(2) ? 0.5f : NAN; break;
        case 19: s.params.count += 3; break;
        case 20: s.params.vertices--; break;
        case 21: s.params.skinned ^= 1; break;
        case 22: s.sourceVertexCount++; break;
        case 23: s.maskUniform.uv0[r.below(4)] += 1; break;
        case 24: s.maskBaseTexture.id++; break;
        case 25: s.actualVertexOverride = {r.below(2) ? 901u : 0u}; break;
        case 26: s.maskedSelection = !s.maskedSelection; break;
        case 27: if (!s.influences.empty()) s.influences.pop_back(); break;
        case 28: s.params.jointMatrices++; break;
        default: if (!s.indices.empty()) s.indices.pop_back(); break;
    }
    return a;
}
bool record(SculptGpuIdPass& pass, const Ask& a) {
    const bool one = a.single && !a.others.empty();
    return pass.record(a.person.m, a.person.surface, a.some, a.person.ids, a.view, a.request, a.solid, a.holes, a.stream ? &a.source : nullptr, a.depth,
                       one ? &a.others[0] : nullptr, std::span(a.others).subspan(one ? 1 : 0));
}
template <class F> void time(const char* name, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 15; ++k) {
        const auto a = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count());
    }
    std::printf("%-34s %10.1f us\n", name, best);
}
} // namespace
int main(int argc, char**) {
    if (argc > 1) {
        for (uint32_t seed : {8u, 10u}) {
            Card card;
            card.about.backend = gfx::Backend::Metal, card.writes = false;
            SculptGpuIdPass pass;
            pass.initialize(card);
            Ask a = ask(1, 50, 30, 1);
            a.person = scene(seed, 40000, 80000, false), a.some = 40000, a.others.clear(), a.solid.clear(), a.holes.clear(), a.view = {};
            a.request.width = a.request.height = 64, a.request.x = a.request.y = 5, a.request.frameSerial = 1, a.request.meshId = 0;
            const bool moved = prepareSculptGpuVertexSource(a.person.m, 0, a.person.world, a.person.world[2], {900}, 40000, a.person.ids, 40000, a.source);
            SculptGpuIdPass::Completed done;
            for (int k = 0; k < 1 + moved; ++k) {
                a.stream = k == 1;
                bool ok = true;
                time(k ? "a look, corners from the card" : "a look, corners from the processor", [&] {
                    ok = record(pass, a) && ok;
                    if (card.pixel) card.pixel({1, 0, 0, 0});
                    if (a.depth && card.depth) card.depth(true, 0.5f);
                    ok = pass.takeCompleted(done) && ok;
                });
                if (!ok) std::puts("refused");
            }
        }
        return 0;
    }
    Digest all;
    int good = 0, wrong = 0, draws = 0, kernels = 0, lost = 0;
    for (uint32_t seed = 1; seed <= 6000; ++seed) {
        Random r(seed * 13);
        Card card;
        card.about.backend = gfx::Backend(r.below(4) ? 0 : r.below(5));
        SculptGpuIdPass pass;
        if (r.below(10) == 0) card.fails = int(r.below(6));
        const bool open = pass.initialize(card);
        card.fails = -1;
        const auto state = [&] {
            for (bool b : {pass.supported(), pass.supportsActualGpuVertexStream(), pass.supportsActualGpuMaskedStream(), pass.pending(), pass.hasTargets()}) all.add(int(b));
            all.add(int(card.buffers.size())), all.add(int(card.things.size()));
        };
        all.add(int(open) + 2 * int(pass.initialize(card) && open)), state();
        for (int step = 0; step < 3; ++step) {
            card.beginFrame(64, 64);
            const Ask a = ask(seed * 3 + uint32_t(step), 40 + int(seed % 20), 30 + int(seed % 20), card.frame);
            if (r.below(6) == 0) card.fails = int(r.below(30));
            card.healthy = r.below(50) != 0;
            card.pixel = nullptr, card.depth = nullptr;
            const bool ok = record(pass, a);
            card.fails = -1, card.healthy = true;
            good += ok, wrong += !ok, lost += open && !pass.supported();
            all.add(int(ok)), state();
            if (r.below(8) == 0) all.add(int(record(pass, a))); // one at a time
            SculptGpuIdPass::Completed out;
            all.add(int(pass.takeCompleted(out)));
            const bool valid = r.below(5) != 0;
            const auto color = r.below(9) ? std::vector<uint8_t>{uint8_t(r.below(256)), 2, 3, uint8_t(seed)} : std::vector<uint8_t>{};
            if (card.pixel) card.pixel(color);
            if (ok && a.depth) {
                all.add(int(pass.takeCompleted(out)));
                if (r.below(12)) card.depth(valid, valid ? 0.25f : 7.0f);
            }
            all.add(int(pass.takeCompleted(out)));
            all.add(int(out.rgba.size())), all.add(int(out.actualOverride)), all.add(int(out.depthValid)), all.add(out.depth01), all.add(int(out.request == a.request));
            for (uint8_t b : out.rgba) all.add(int(b));
            state();
        }
        if (r.below(4) == 0) card.fails = 0, all.add(int(pass.shutdownAfterIdle())), state(), card.fails = -1;
        all.add(int(pass.shutdownAfterIdle())), state();
        all.add(std::to_string(card.seen.h)), all.add(card.strange);
        draws += card.draws, kernels += card.kernels;
    }
    std::printf("%016llx, %d good, %d refused, %d lost, %d draws, %d kernels\n", (unsigned long long)all.h, good, wrong, lost, draws, kernels);
    return all.h == BY_ORDER(0x90a27d6f76d00dc7, 0x3400881b8ac8ce3a) ? 0 : 1;
}

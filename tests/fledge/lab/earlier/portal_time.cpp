#define main other_main
#include "portals.cpp"
#undef main
#include <chrono>
template <class F> void timed(const char* name, int n, F f) {
    double best = 1e9;
    for (int k = 0; k < 7; ++k) { const auto a = std::chrono::steady_clock::now(); for (int i = 0; i < n; ++i) f(i); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / n); }
    std::printf("%s %.0f\n", name, best);
}
int main() {
    volatile int64_t sink = 0;
    PortalSet set; for (int i = 0; i < 8; ++i) { Portal p; p.id = i + 1, p.link = (i ^ 1) + 1, p.center = {Real::fromInt(10 * i), {}, {}}; set[p.id] = p; }
    std::vector<PortalBody> was, now; for (int i = 0; i < 64; ++i) { PortalBody b{i + 1, {Real::fromInt(10 * (i % 8)), {}, Real::fromInt(i % 5 ? 3 : 1)}, {{}, {}, -1_fx}}; auto c = b; c.position.z -= 2_fx; was.push_back(b), now.push_back(c); }
    timed("cross 64 bodies 8 doors", 3000, [&](int i) { PortalCooldowns cd; sink += int64_t(crossPortals(set, cd, 1, was, now)->size()); });
    timed("cross 1 body", 30000, [&](int i) { PortalCooldowns cd; sink += int64_t(crossPortals(set, cd, 1, std::span(was).first(1), std::span(now).first(1))->size()); });
    timed("point through", 300000, [&](int i) { sink += portalTransformPoint(set[1], set[2], {Real::fromInt(i & 7), {}, {}}).x.bits(); });
    timed("map fold", 100000, [&](int i) { sink += mapFoldPoint(set, 1, {Real::fromRatio(i & 7, 9), {}, {}})->world.x.bits(); });
    timed("fold body", 100000, [&](int i) { FoldBudget b; PortalBody x{1, {{}, {}, -1_fx}, {{}, {}, -2_fx}, {{}, {}, -1_fx}}; Vec3 up{{}, 1_fx, {}}; sink += foldBody(set, 1, {{}, {}, 1_fx}, x, up, {}, 1, b)->end.x.bits(); });
    { RewindConfig c; RewindHistory h; uint32_t t = 0; std::string s(64, 'x'); timed("record", 100000, [&](int) { sink += recordRewind(c, h, ++t, s); }); }
    { CarryableDef prop; prop.id = 7; ParallaxView v; CarryObjectPose pose{7, {{}, {}, 4_fx}}; timed("preview", 200000, [&](int i) { sink += previewParallax(prop, pose, v, v, Real::fromInt(5 + (i & 3)))->scale.bits(); });
      world::SpatialWorld space; space.add({11, physBox(pose.position, prop.half)}); prop.collider = 11; space.add({2, {{-9_fx, -2_fx, 5_fx}, {9_fx, Real::fromRatio(-1, 2), 11_fx}}}); timed("review", 50000, [&](int) { sink += int(checkParallaxPlacement(space, space.colliderGeneration(11), prop, pose, v, v, 8_fx).reason); }); }
    { World w; const auto a = w.create(), b = w.create(); ChronosClip c{a, 1, 60}; uint32_t t = 0; Command cmd; cmd.player = 1, cmd.type = 3, cmd.units = {a}; timed("chronos record", 200000, [&](int) { cmd.tick = t; sink += recordChronos(c, w, t++, &cmd); });
      startChronos(c, w, b, t); timed("chronos step", 200000, [&](int) { c.cursor = 5; sink += int(stepChronos(c, w, c.startTick + 5).step); }); timed("chronos valid 1800", 2000, [&](int) { sink += valid(c); }); }
    { using namespace nemi::lib::systems; World w; const auto a = w.create(); GlyphBook book{1, 1}; w.add<GlyphBook>(a, book); GlyphVocabulary v{1}; for (int i = 0; i < 32; ++i) v.meanings[i] = 1u << i; uint64_t ev = 0; timed("glyph observe", 200000, [&](int i) { sink += observeGlyph(w, a, v, ++ev, uint8_t(1 + (i & 31)), v.meanings[i & 31] | 3); }); }
    { StructureConfig config; World w; const auto o = w.create(); auto& s = w.add<StructureState>(o); StructurePiece p{2, {{}, {1_fx, 1_fx, 1_fx}}}; addPiece(s, p); PalimpsestHistory h(o, 2, 600); uint32_t t = 0; timed("piece record", 100000, [&](int) { sink += h.record(w, o, ++t); }); timed("piece consistent 600", 2000, [&](int) { sink += h.consistent(); }); }
}

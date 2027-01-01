// Doors that lead into one another, seams, turning time back, things as large as they look, doubles and signs in Fledge (engine/fledge/portals.fdg, rewind.fdg,
// parallax.fdg, chronos.fdg, sign_glyphs.fdg) against numbers that the C++ gave before.
#include "engine/core/Random.h"
#include <nemilib/mechanics/Parallax.h>
#include <nemilib/mechanics/portals-rewind/Chronos.h>
#include <nemilib/mechanics/portals-rewind/Fold.h>
#include <nemilib/mechanics/portals-rewind/Palimpsest.h>
#include <nemilib/systems/Glyph.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>
using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;

namespace {
struct Sum {
    uint64_t h = 1469598103934665603ull;
    int good = 0; // how many of the answers were not refusals
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull, h ^= h >> 29; }
    void add(Real v) {
        if (v == Real{}) v = Real{}; // -0
        uint64_t n;
        std::memcpy(&n, &v, 8);
        add(n);
    }
    void add(Vec3 v) { add(v.x), add(v.y), add(v.z); }
    void yes(bool b) { add(uint64_t(b)), good += b; }
};
struct Dice {
    Random& g;
    uint32_t below(uint32_t n) { return g.below(n); }
    bool rare(uint32_t n) { return g.below(n) == 0; }
    Real some(int most) { return Real::fromRatio(int(g.below(uint32_t(2 * most * 64 + 1))) - most * 64, 64); }
    Vec3 place(int most) {
        const Real x = some(most), y = some(most), z = some(most);
        return {x, y, z};
    }
};
// A place near a door, a bit before or behind it.
Vec3 beside(Dice& d, const Portal& p, Real wide) {
    const Real x = d.some(1) * wide, y = d.some(1) * wide;
    return p.center + fxCross(p.up, p.normal) * x + p.up * y;
}
Vec3 before(Dice& d, const Portal& p, Vec3 on, int most, int per) { return on + p.normal * Real::fromRatio(int(d.below(uint32_t(most))), per); }
Vec3 behind(Dice& d, const Portal& p, Vec3 on, int most, int per) {
    const Vec3 to = on - p.normal * Real::fromRatio(int(d.below(uint32_t(most))), per);
    return to + d.place(1) * Real::fromRatio(1, 8);
}
Vec3 heading(Real yaw) { return {fxSinTurns(yaw), {}, fxCosTurns(yaw)}; }

Portal door(Dice& d, int64_t id, int64_t link) {
    Portal p;
    p.id = id, p.link = link, p.center = d.place(20), p.normal = heading(d.some(1));
    if (d.rare(3)) p.normal = {{}, 1_fx, {}}, p.up = heading(d.some(1));
    if (d.rare(4)) p.halfWidth = Real::fromRatio(1 + int(d.below(30)), 10);
    if (d.rare(4)) p.speedScale = Real::fromRatio(1 + int(d.below(30)), 10);
    if (d.rare(12)) p.open = false;
    if (d.rare(80)) p.up = p.normal;
    if (d.rare(80)) p.halfHeight = {};
    if (d.rare(80)) p.center.x = 100001_fx;
    if (d.rare(80)) p.id = 77;
    return p;
}

void doors(Dice& d, Sum& s) {
    PortalSet set;
    const int pairs = 1 + int(d.below(4));
    for (int i = 0; i < pairs; ++i) {
        const int64_t a = 10 * i + 1 + int64_t(d.below(5)), b = d.rare(30) ? a : 10 * i + 6 + int64_t(d.below(4));
        set[a] = door(d, a, b), set[b] = door(d, b, d.rare(60) ? 3 : a);
    }
    s.yes(valid(set));
    for (const auto& [id, p] : set) s.yes(valid(p));
    if (set.size() < 2) return;
    const auto& [first, p] = *set.begin();
    const auto& q = std::next(set.begin())->second;
    s.add(toPortalLocal(p, d.place(5))), s.add(fromPortalLocal(p, d.place(5))), s.add(portalTransformPoint(p, q, d.place(20))), s.add(portalTransformDirection(p, q, d.place(5)));
    PortalCooldowns cd;
    if (d.rare(2)) cd.until[int64_t(1 + d.below(12))] = d.below(12), cd.until[int64_t(1 + d.below(12))] = d.below(12);
    std::vector<PortalBody> now, was;
    int64_t id = 0;
    for (uint32_t i = d.below(8); i; --i) {
        id += d.rare(200) ? 0 : 1 + int64_t(d.below(3));
        auto at = set.begin();
        std::advance(at, d.below(uint32_t(set.size())));
        const auto& near = at->second;
        const Vec3 on = beside(d, near, 1_fx);
        PortalBody b{id, before(d, near, on, 40, 20), d.place(5), heading(d.some(1))}, c = b;
        c.position = behind(d, near, on, 40, 20);
        if (auto hit = portalPlaneHit(near, b.position, c.position)) s.add(*hit), s.yes(true);
        was.push_back(b), now.push_back(c);
    }
    for (uint32_t tick = d.below(3); tick < 14; tick += d.below(3) + (d.rare(20) ? 0 : 1)) {
        const auto out = crossPortals(set, cd, tick, was, now, d.below(5));
        s.yes(out.has_value());
        if (out)
            for (const auto& c : *out) s.add(uint64_t(c.body)), s.add(uint64_t(c.from)), s.add(uint64_t(c.to)), s.add(c.position), s.add(c.velocity), s.add(c.facing), ++s.good;
        for (const auto& [k, v] : cd.until) s.add(uint64_t(k)), s.add(uint64_t(v));
        if (d.rare(3)) std::swap(now, was);
    }
}

void seams(Dice& d, Sum& s) {
    Portal a = door(d, 3, 8), b = door(d, 8, 3);
    if (!d.rare(10)) a.halfWidth = b.halfWidth, a.speedScale = b.speedScale = 1_fx;
    PortalSet set{{3, a}, {8, b}};
    if (d.rare(30)) set.erase(8);
    const int64_t from = d.rare(20) ? 4 : d.rare(2) ? 3 : 8;
    Vec3 local{d.some(1), d.some(1), {}};
    if (d.rare(20)) local.z = d.some(1);
    if (const auto p = mapFoldPoint(set, from, local)) s.add(uint64_t(p->surface)), s.add(p->local), s.add(p->world), s.yes(true);
    const auto& in = from == 3 ? a : b;
    const Vec3 on = beside(d, in, Real::fromRatio(1, 2));
    const FoldSegment way{before(d, in, on, 20, 10), behind(d, in, on, 40, 10)};
    FoldBudget budget{d.below(12), uint8_t(d.below(10))};
    const auto show = [&](const std::optional<FoldSegment>& r) {
        s.yes(r.has_value());
        if (r) s.add(r->start), s.add(r->end);
        s.add(uint64_t(budget.tick)), s.add(uint64_t(budget.used));
    };
    show(foldRay(set, from, way, d.below(14), budget));
    PortalBody body{d.rare(30) ? 0 : 1, way.end, d.place(8), heading(d.some(1))};
    Vec3 up{{}, 1_fx, {}};
    if (d.rare(30)) up = body.facing;
    const Real radius = Real::fromRatio(int(d.below(40)), 64);
    auto traveller = body;
    auto over = up;
    show(foldBody(set, from, way.start, traveller, over, radius, 14, budget));
    s.add(traveller.position), s.add(traveller.velocity), s.add(traveller.facing), s.add(over);
    ProjectileState shot{way.end, d.place(30), d.below(20), 0, !d.rare(30)};
    ProjectileConfig config;
    config.radius = radius;
    show(foldProjectile(set, from, way.start, shot, config, 15, budget));
    s.add(shot.position), s.add(shot.velocity);
    const Real edge = d.some(30);
    const bool all = !d.rare(4);
    const auto resident = [&](Vec3 p) { return all || p.x <= edge; };
    nav::NavLink link{d.rare(30) ? 0 : 42};
    if (d.rare(20)) link.cost = d.some(3);
    if (d.rare(20)) link.traverseTicks = 40000;
    const auto linked = [&] { s.yes(link.enabled), s.add(link.from), s.add(link.to), s.add(uint64_t(link.kind)), s.add(uint64_t(link.bidirectional)); };
    s.yes(refreshFoldLink(set, from, link, resident));
    linked();
    if (const auto seen = visibleFoldPoint(set, from, link, local, resident)) s.add(uint64_t(seen->surface)), s.add(seen->local), s.add(seen->world), s.yes(true);
    const FoldRequest request{1, from, d.rare(20) ? 5 : 1, 16, budget, way};
    show(confirmFoldBody(set, from, link, resident, d.rare(20) ? 2 : 1, request, 16, way.start, body, up, radius, budget));
    linked();
    s.add(body.position), s.add(body.velocity), s.add(body.facing), s.add(up);
}

void rewinds(Dice& d, Sum& s) {
    RewindConfig c{1 + d.below(30), d.below(20), d.below(4), 20 + d.below(300)};
    if (d.rare(30)) c.capacityTicks = 0;
    if (d.rare(30)) c.maxBytes = ~size_t(0);
    s.yes(valid(c));
    RewindHistory h;
    uint32_t tick = d.below(5);
    for (int i = 0; i < 40; ++i) {
        if (d.rare(6)) {
            const auto r = rewindTo(h, tick - std::min(tick, d.below(12)));
            s.yes(r.has_value());
            if (r) s.add(uint64_t(r->tick)), s.add(uint64_t(r->spent)), s.add(uint64_t(r->snapshot.size())), tick = r->tick;
        } else {
            tick += d.rare(12) ? 0 : 1 + d.below(3);
            s.yes(recordRewind(c, h, tick, std::string(d.rare(30) ? 0 : 1 + d.below(40), 'x')));
        }
        s.add(uint64_t(h.energy)), s.add(uint64_t(h.lastTick)), s.add(uint64_t(h.bytes)), s.add(uint64_t(h.snapshots.size())), s.yes(valid(h));
    }
}

void pieces(Dice& d, Sum& s) {
    World world;
    const Entity owner = world.create();
    auto& state = world.add<StructureState>(owner);
    for (int i = 0; i < 3; ++i) {
        StructurePiece p;
        p.id = i + 1, p.box = {{Real::fromInt(i), {}, {}}, {Real::fromInt(i + 1), 1_fx, 1_fx}}, p.health = 1 + d.below(200), p.armor = d.below(5), p.anchored = i == 0 || d.rare(3);
        addPiece(state, p);
    }
    const auto original = state.pieces.at(2);
    const uint32_t window = d.rare(30) ? 0 : 1 + d.below(40);
    auto& history = world.add<PalimpsestHistory>(owner, owner, int64_t(2), window);
    const uint32_t gone = 5 + d.below(8);
    for (uint32_t t = 1; t < 16; ++t) {
        if (t == gone) {
            state.pieces.erase(2);
            DebrisBody body;
            body.id = d.rare(12) ? 9 : 1, body.piece = 2, body.box = original.box, body.spawnTick = t;
            state.debris[1] = body, state.nextDebris = 2, state.lastTick = t;
            if (d.rare(12)) body.id = 2, state.debris[2] = body, state.nextDebris = 3;
        } else if (state.pieces.contains(2)) state.pieces.at(2).health = 1 + d.below(200);
        s.yes(history.record(world, owner, t + (d.rare(20) ? 0 : d.below(2))));
    }
    s.yes(history.consistent());
    const uint32_t at = d.below(18);
    const auto sample = history.at(world, owner, 2, at);
    s.yes(sample.has_value());
    if (sample) s.yes(sample->present), s.add(uint64_t(sample->health)), s.add(uint64_t(sample->armor));
    s.yes(history.inWindow(at, 15));
    std::string bytes = palimpsest::encode(PalimpsestSample{true, int64_t(d.below(300)), int64_t(d.below(9)), d.rare(2)});
    if (d.rare(3)) {
        char& c = bytes[d.below(18)];
        c = char(d.below(4));
    }
    const auto back = palimpsest::decode(bytes);
    for (const char c : bytes) s.add(uint64_t(uint8_t(c)));
    s.yes(back.has_value());
    struct Walls {
        bool full;
        std::vector<uint32_t> overlapping(const world::Bounds&, std::span<const uint32_t>) const { return full ? std::vector<uint32_t>{4} : std::vector<uint32_t>{}; }
    };
    StructureConfig config;
    if (d.rare(20)) config.maxPieces = 2;
    if (d.rare(5)) config.collapseUnsupported = false;
    auto given = original;
    if (d.rare(20)) given.fractureX = 65;
    if (d.rare(8)) state.pieces.erase(1);
    if (d.rare(30)) state.pieces[2] = original;
    const bool may = !d.rare(10);
    const auto check = checkPalimpsestRestore(world, owner, at, given, config, Walls{d.rare(10)}, [&](const World&, Entity, const DebrisBody& b) { return may && b.piece == 2; });
    s.yes(check.allowed()), s.add(uint64_t(check.reason)), s.add(uint64_t(check.debris));
    const auto saved = save(history);
    for (const char c : saved) s.add(uint64_t(uint8_t(c)));
}

void sizes(Dice& d, Sum& s) {
    CarryableDef prop;
    prop.id = 7, prop.collider = 11, prop.half = {Real::fromRatio(1 + int(d.below(20)), 16), Real::fromRatio(1 + int(d.below(20)), 16), Real::fromRatio(1 + int(d.below(20)), 16)};
    prop.mass = Real::fromInt(1 + int(d.below(40)));
    ParallaxView from, to;
    from.eye = d.place(1), from.yaw = d.some(1) / 16, from.pitch = d.some(1) / 16;
    to.eye = d.rare(2) ? from.eye : d.place(2), to.yaw = d.rare(2) ? from.yaw : d.some(1), to.pitch = d.some(1) / 8, to.verticalFov = Real::fromRatio(1 + int(d.below(50)), 100);
    const Vec3 ahead = from.eye + physForward(from.yaw, from.pitch) * Real::fromRatio(8 + int(d.below(60)), 8);
    CarryObjectPose pose{d.rare(40) ? 8 : 7, ahead + d.place(1) * Real::fromRatio(1, 4)};
    ParallaxLimits limits;
    if (d.rare(10)) limits.minScale = d.some(2), limits.maxDepth = d.some(20);
    const Real depth = Real::fromRatio(1 + int(d.below(200)), 10);
    s.yes(valid(from)), s.yes(valid(to)), s.yes(valid(limits));
    const auto show = [&](const std::optional<ParallaxPlacement>& p) {
        s.yes(p.has_value());
        if (p) s.add(uint64_t(p->object)), s.add(p->center), s.add(p->half), s.add(p->scale);
    };
    const auto plan = previewParallax(prop, pose, from, to, depth, limits);
    show(plan);
    world::SpatialWorld space;
    space.add({prop.collider, physBox(pose.position, prop.half)});
    if (plan) {
        const Real floor = plan->center.y - plan->half.y;
        if (!d.rare(8)) space.add({2, {{-40_fx, floor - 1_fx, -40_fx}, {40_fx, floor - (d.rare(3) ? Real::fromRatio(1, 200) : Real{}), 40_fx}}});
        if (d.rare(4)) space.add({3, physBox(d.place(4), {1_fx, 1_fx, 1_fx})});
    }
    const auto generation = space.colliderGeneration(prop.collider);
    if (d.rare(20)) pose.position.x += 1_fx;
    const auto r = checkParallaxPlacement(space, d.rare(20) ? 0 : generation, prop, pose, from, to, depth, limits);
    s.add(uint64_t(r.reason)), s.add(uint64_t(r.support)), s.add(uint64_t(r.supportGeneration)), show(r.placement);
    World ecs;
    const auto e = ecs.create();
    ecs.add<CarryableDef>(e, prop), ecs.add<CarryObjectPose>(e, pose);
    nav::NavLink link{5};
    const auto done = confirmParallaxPlacement(ecs, space, {e, generation, r.support, r.supportGeneration, depth}, from, to, limits, d.rare(2) ? ParallaxMass::KeepMass : ParallaxMass::KeepDensity, link,
                                               [](const World&, Entity) { return true; });
    s.add(uint64_t(done.reason)), show(done.placement), s.add(ecs.get<CarryableDef>(e).mass), s.add(ecs.get<CarryableDef>(e).half), s.add(ecs.get<CarryObjectPose>(e).position), s.add(link.from), s.add(link.to);
}

void doubles(Dice& d, Sum& s) {
    World world;
    std::vector<Entity> all;
    for (int i = 0; i < 6; ++i) all.push_back(world.create());
    ChronosClip clip;
    clip.source = all[0], clip.player = uint8_t(d.rare(30) ? 0 : 1), clip.tickRate = d.rare(30) ? d.below(2) * 121 : 1 + d.below(2), clip.firstTick = d.rare(12) ? 0xFFFFFFE0u : d.below(50);
    if (d.rare(30)) clip.oldest = d.below(3);
    s.yes(valid(clip));
    const auto show = [&] { s.add(uint64_t(clip.firstTick)), s.add(uint64_t(clip.oldest)), s.add(uint64_t(clip.frames.size())), s.add(uint64_t(clip.startTick)), s.add(uint64_t(clip.cursor)), s.add(clip.actor.packed()); };
    uint32_t tick = clip.firstTick;
    for (uint32_t n = d.below(90); n; --n) {
        Command c;
        c.tick = tick, c.player = 1, c.type = uint16_t(d.rare(40) ? 0x7FFE + d.below(2) : d.below(5)), c.flags = uint8_t(d.rare(20) ? d.below(16) : d.below(2) * 5), c.units = {all[0]};
        c.point = d.rare(60) ? Vec3{200000_fx, {}, {}} : d.place(9), c.param = int64_t(d.below(9)) - 4;
        if (d.rare(2)) c.target = all[d.below(6)];
        if (d.rare(60)) c.args = {1};
        const bool ok = recordChronos(clip, world, tick, d.rare(3) ? nullptr : &c);
        s.yes(ok), show();
        if (ok) ++tick;
        else if (d.rare(2) && recordChronos(clip, world, tick, nullptr)) ++tick;
    }
    if (d.rare(3)) world.destroy(all[2]);
    if (!clip.frames.empty() && d.rare(30)) clip.frames[d.below(uint32_t(clip.frames.size()))].flags = 64;
    s.yes(valid(clip));
    const uint32_t begin = tick + d.below(3) - (d.rare(20) ? 1 : 0);
    s.yes(startChronos(clip, world, all[d.rare(20) ? 0 : 1], begin)), show();
    tick = begin;
    for (int i = 0; i < 70; ++i) {
        const auto r = stepChronos(clip, world, tick);
        s.add(uint64_t(r.step)), s.add(uint64_t(clip.cursor));
        if (r.proposal) s.add(uint64_t(r.proposal->type)), s.add(uint64_t(r.proposal->flags)), s.add(r.proposal->target.packed()), s.add(r.proposal->point), s.add(uint64_t(r.proposal->param)), ++s.good;
        if (!d.rare(40)) ++tick;
    }
}

void signs(Dice& d, Sum& s) {
    using namespace nemi::lib::systems;
    World world;
    const Entity one = world.create(), two = world.create(), gate = world.create();
    GlyphVocabulary words{uint32_t(d.rare(30) ? 0 : 1)};
    for (int i = 0; i < 32; ++i)
        if (!d.rare(5)) words.meanings[size_t(i)] = 1u << d.below(32);
    if (d.rare(40)) words.meanings[3] = 6;
    GlyphBook book;
    book.revision = 1, book.player = 1;
    if (d.rare(20)) {
        auto& entry = book.entries[d.below(32)];
        entry.possible = d.below(4), entry.refuted = d.below(4), book.lastObservation = d.below(2);
    }
    world.add<GlyphBook>(one, book), world.add<GlyphBook>(two, book);
    const auto bits = [&] {
        const uint32_t high = d.below(65536);
        return high << 16 | d.below(65536);
    };
    uint64_t event = 1;
    for (int i = 0; i < 40; ++i) {
        const auto sign = uint8_t(d.rare(20) ? d.below(256) : 1 + d.below(6));
        uint32_t context = bits();
        if (!d.rare(4) && sign && sign <= 32) context |= words.meanings[sign - 1];
        if (d.rare(3)) context &= bits();
        s.yes(observeGlyph(world, one, words, event, sign, context));
        const auto told = uint8_t(1 + d.below(6));
        s.yes(shareGlyph(world, one, two, words, event, told, !d.rare(9)));
        const GlyphPhrase phrase{uint8_t(1 + d.below(6)), uint8_t(d.rare(30) ? 40 : 1 + d.below(6))};
        GlyphRule rule{phrase.verb ? words.meanings[phrase.verb - 1] : 0, phrase.object && phrase.object <= 32 ? words.meanings[phrase.object - 1] : 0};
        if (d.rare(20)) rule.object = d.below(8);
        rule.lockMode = uint8_t(d.below(4));
        const auto command = glyphCommand(world, d.rare(2) ? one : two, 1, words, phrase, rule, gate, gate, [](Entity, const Command&) { return true; });
        s.yes(command.has_value());
        event += d.rare(20) ? 0 : 1;
        for (const auto e : {one, two}) {
            auto copy = world.get<GlyphBook>(e);
            s.yes(validGlyphBook(copy, words));
            for (const auto& h : copy.entries) s.add(uint64_t(h.possible)), s.add(uint64_t(h.refuted));
        }
    }
    std::string bytes;
    Archive out(&bytes);
    io(out, world.get<GlyphBook>(one));
    if (d.rare(3)) {
        char& c = bytes[d.below(uint32_t(bytes.size()))];
        c = char(c ^ (1 << d.below(8)));
    }
    Archive in(bytes);
    GlyphBook read;
    io(in, read);
    s.yes(in.ok()), s.add(uint64_t(read.revision)), s.add(read.lastObservation);
    for (const auto& h : read.entries) s.add(uint64_t(h.possible)), s.add(uint64_t(h.refuted));
}
} // namespace

int main(int argc, char** argv) {
    using Part = void (*)(Dice&, Sum&);
    const std::pair<const char*, Part> parts[]{{"doors", doors}, {"seams", seams}, {"rewinds", rewinds}, {"pieces", pieces}, {"sizes", sizes}, {"doubles", doubles}, {"signs", signs}};
    const bool fixed = std::is_same_v<Real, Fixed>;
    static constexpr uint64_t known[7][2]{{0xa85111dbf7f6af86ull, 0x7047da2b70ba1407ull}, {0x79945309c454e6f6ull, 0xdb8e3008c7ec2f67ull}, {0xb64f1f1ec699c6c6ull, 0xb64f1f1ec699c6c6ull}, {0x11ea5b04c0886ee6ull, 0x11ea5b04c0886ee6ull}, {0xde5f8845370926c0ull, 0xd3333880e7941802ull}, {0xd23f1b1797744b24ull, 0x5e5ced53474753d0ull}, {0x880104fea1737a61ull, 0x880104fea1737a61ull}};
    const int runs = argc > 1 ? std::atoi(argv[1]) : 300;
    const uint64_t seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    bool ok = true;
    for (size_t k = 0; k < std::size(parts); ++k) {
        Sum all;
        for (int i = 0; i < runs; ++i) {
            Random g(seed * 1000003 + uint64_t(i) * 7 + k);
            Dice d{g};
            Sum s;
            parts[k].second(d, s);
            if (argc > 2) std::printf("%s %d %d %016llx\n", parts[k].first, i, s.good, (unsigned long long)s.h);
            all.add(s.h), all.good += s.good;
        }
        if (argc < 3) std::printf("%s 0x%016llxull, %d answers\n", parts[k].first, (unsigned long long)all.h, all.good);
        if (argc == 1 && all.h != known[k][fixed ? 0 : 1]) ok = false, std::printf("  is not what the C++ gave\n");
    }
    return ok ? 0 : 1;
}

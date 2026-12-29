#include "GamePlanetGroundFx.h"
#include "GameView.h"
#include "../../game/GameCore.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstddef>
#include <string>
#include <utility>

namespace nemi::game {

using namespace render;

namespace {
constexpr float kLaneLift = 0.1f;
static_assert(sizeof(fledge::MarkVertex) == sizeof(MeshVertex) && offsetof(fledge::MarkVertex, rgba) == offsetof(MeshVertex, rgba));
void freeMesh(gfx::Device& dev, Mesh& m) { dev.destroyBuffer(m.vb); dev.destroyBuffer(m.ib); m = {}; }
void setMesh(gfx::Device& dev, Mesh& m, const fledge::MarkMesh& made) {
    freeMesh(dev, m);
    if (!made.corners.empty()) m = uploadMesh(dev, {reinterpret_cast<const MeshVertex*>(made.points.data()), made.points.size()}, made.corners);
}
float3 toLocal(const Vec3& p, int body) {
    const Vec3 l = p - Surface::anchor(body);
    return {float(l.x.toDouble()), float(l.y.toDouble()), float(l.z.toDouble())};
}
} // namespace

void GamePlanetGroundFx::shutdown(gfx::Device& dev) {
    for (auto& t : tiles_) for (Mesh* m : {&t.fill, &t.border, &t.road, &t.rock, &t.veins, &t.gems, &t.marks}) freeMesh(dev, *m);
    for (auto& b : bodies_) freeMesh(dev, b.lanes);
    bodies_.clear(); tiles_.clear(); again_.clear(); rows_.clear();
    memT_.clear(); memR_.clear(); memD_.clear(); memM_.clear(); memP_.clear();
    S_ = nullptr;
    init_ = false;
    laneSig_ = ~0u; laneCount_ = ~size_t(0);
}

void GamePlanetGroundFx::setUp(const PlanetRenderer& planets, const MapGrid& g) {
    const size_t n = g.flags.size();
    bodies_.assign(planets.world().bodies.size(), Body{});
    rows_.assign(size_t(S_->H), {});
    int tiles = 0;
    for (size_t bi = 0; bi < bodies_.size(); ++bi) {
        const PlanetSurface* ps = planets.surface(int(bi));
        if (!ps) continue;
        Body& b = bodies_[bi];
        b.n = ps->faceSize();
        b.tn = (b.n + kTile - 1) / kTile;
        b.first = tiles;
        if (bi < S_->bodies.size())
            for (int y = 0; y < 6 * b.n; ++y) rows_[size_t(S_->bodies[bi].rowBase + y)] = {tiles, b.n, y / b.n, y % b.n};
        tiles += 6 * b.tn * b.tn;
    }
    tiles_.assign(size_t(tiles), Tile{});
    again_.assign(size_t(tiles), fledge::kMarkAll);
    memT_.assign(n, 0); memR_.assign(n, 0); memM_.assign(n, 0); memP_.assign(n, 0);
    memD_.assign(g.dig.begin(), g.dig.begin() + std::ptrdiff_t(std::min(n, g.dig.size())));   // rock is known from the start, like the map
    memD_.resize(n, 0);
    init_ = true;
    nextScan_ = -1;
}

void GamePlanetGroundFx::buildTile(gfx::Device& dev, size_t tile, uint8_t again, int bi, int f, int tx, int ty, const PlanetRenderer& planets, const GameGroundFx& looks) {
    const PlanetSurface& s = *planets.surface(bi);
    const int n = s.faceSize();
    const fledge::ViewArea area{tx * kTile, ty * kTile, std::min(n, (tx + 1) * kTile), std::min(n, (ty + 1) * kTile)};
    const fledge::MarkFace face{s.drawnGround(), f, S_->gridCell(bi, f, 0, 0), S_->W, S_->tab->nb};
    Tile& t = tiles_[tile];
    const auto& tl = looks.territoryLook();
    const auto& dl = looks.digLook();
    fledge::MarkColours colours;
    if (again & fledge::kMarkLand)
        for (size_t i = 0; i < colours.size(); ++i) {
            const float4 c = GameView::playerColor(int(i));
            colours[i] = i && i <= tl.colors.size() ? tl.colors[i - 1] : float3{c.x, c.y, c.z};
        }
    if (again & fledge::kMarkLand) {
        const fledge::MarkLand land = fledge::marksLand(face, memT_, memD_, {tl.fill, tl.border, 0, 0, hi_}, colours, area);
        setMesh(dev, t.fill, land.fill);
        setMesh(dev, t.border, land.border);
    }
    if ((again & fledge::kMarkRock) && !dl.kinds.empty()) {
        std::vector<fledge::MarkRockLook> kinds;
        for (const auto& k : dl.kinds) kinds.push_back({k.rock, k.vein, fledge::MarkRock(k.style)});
        const fledge::MarkRocks rocks = fledge::marksRock(face, kinds, memD_, dl.height, hi_, area);
        setMesh(dev, t.rock, rocks.rock);
        setMesh(dev, t.veins, rocks.veins);
        setMesh(dev, t.gems, rocks.gems);
    }
    if (again & fledge::kMarkWanted) {
        const std::vector<uint8_t> none(dl.progress ? 0 : memP_.size());
        setMesh(dev, t.marks, fledge::marksWanted(face, memD_, memM_, dl.progress ? memP_ : none, dl.mark, dl.height, area));
    }
    if (again & fledge::kMarkRoads) {
        const auto& rl = looks.roadLook();
        setMesh(dev, t.road, fledge::marksRoads(face, memR_, {rl.color, rl.edge, rl.width, rl.alpha, hi_}, area));
    }
}

// ------------------------------------------------------------------ lanes and map roads

void GamePlanetGroundFx::buildLanes(gfx::Device& dev, const PlanetRenderer& planets, const GameScene& s, const GameGroundFx& looks, const Rules& rules) {
    const auto& ll = looks.laneLook();
    struct Ways {
        std::vector<fledge::MarkPath> rows;
        std::vector<fledge::MarkBlock> blocks;
        std::vector<float3> places, ends;
    };
    std::vector<Ways> all(bodies_.size());
    for (const SceneObject& o : s.objects)
        if (o.garrison >= 0 && o.body >= 0 && size_t(o.body) < all.size() && o.type < rules.types.size()) {
            const UnitType& t = rules.types[o.type];
            all[size_t(o.body)].blocks.push_back({int64_t(o.entity.packed()), o.pos, std::max(0.8f, float(std::max(t.footprintW, t.footprintH)) * 0.5f)});
        }
    if (s.lanes && rules.lanes.enabled)
        for (const Lane& l : *s.lanes) {
            const int body = l.points.empty() || !S_ ? -1 : S_->bodyAt(l.points.front());
            if (body < 0 || size_t(body) >= all.size()) continue;
            Ways& w = all[size_t(body)];
            w.rows.push_back({int64_t(l.a.packed()), int64_t(l.b.packed()), int32_t(w.places.size()), int32_t(l.points.size()), l.offset});
            for (const Vec3& p : l.points) w.places.push_back(toLocal(p, body));
        }
    for (const auto& [a, b] : s.roads) { // hand-made map roads between buildings (ends in sim space)
        if (!onSphereF(a) || bodyAtF(a) != bodyAtF(b) || size_t(bodyAtF(a)) >= all.size()) continue;
        const int body = bodyAtF(a);
        all[size_t(body)].ends.insert(all[size_t(body)].ends.end(), {a - anchorF(body), b - anchorF(body)});
    }
    const LaneRules& lr = rules.lanes;
    const float apart = float(lr.spacing.toDouble());
    const fledge::MarkPathLook look{ll.color, ll.edge, ll.alpha, ll.width, float(lr.left + lr.right) * apart * 0.6f + 0.6f,
                                    (float(lr.right) - float(lr.left)) * 0.5f * apart, hi_ && ll.sideLanes, ll.all};
    for (size_t bi = 0; bi < bodies_.size(); ++bi) {
        const PlanetSurface* ps = planets.surface(int(bi));
        const Ways& w = all[bi];
        setMesh(dev, bodies_[bi].lanes, ps ? fledge::marksPaths(ps->drawnGround(), kLaneLift, {w.rows, w.places, w.blocks, w.ends}, look) : fledge::MarkMesh{});
    }
}

// ------------------------------------------------------------------ frame

bool GamePlanetGroundFx::draw(gfx::Device& dev, Renderer3D& r, const PlanetRenderer& planets, const render::SphereViewFrame& frame, const GameScene& s,
                             double time, const std::vector<uint8_t>* vision, const MapGrid& g, const GameGroundFx& looks, const Rules& rules) {
    const PlanetWorld& W = planets.world();
    const Surface* S = W.sim.get();
    if (!S || g.surf.get() != S) return false;
    bool hi = r.materialQuality() != MaterialQuality::Low;
    if (const char* q = std::getenv("NEMI_GROUNDFX")) hi = std::string(q) != "low";
    const size_t n = g.flags.size();
    if (!init_ || S_ != S || bodies_.size() != W.bodies.size() || memR_.size() != n || hi != hi_) {
        shutdown(dev);
        S_ = S;
        hi_ = hi;
        setUp(planets, g);
    }
    const std::vector<uint8_t>* terr = &g.territory;
    const bool useT = looks.showsTerritory() && (rules.territory.enabled || !rules.rooms.empty()) && terr->size() == n;
    const auto& dl = looks.digLook();
    const bool useD = dl.on && !rules.diggables.empty() && g.dig.size() == n;
    bool rockChanged = false;
    if (time >= nextScan_) { // fog-of-war memory: territory and rock learned by seeing them, roads and own marks known
        nextScan_ = time + 0.25;
        const uint8_t bit = s.viewer >= 1 && s.viewer <= 8 ? uint8_t(1u << (s.viewer - 1)) : 0xff;
        std::vector<Real> hard;
        for (const DiggableDef& d : rules.diggables) hard.push_back(d.hardness);
        rockChanged = fledge::marksScan(S_->W, rows_, S_->tab->nb, {g.flags, g.territory, g.dig, g.digMark, {}, {}, {}},
                                        vision ? std::span<const uint8_t>(*vision) : std::span<const uint8_t>{}, seen(), {memP_, g.digHp, hard}, bit, useT, useD, again_);
    }
    // lanes / map roads: rebuilt when the lane set or the roads change
    if (looks.laneLook().on) {
        uint32_t sig = s.lanes ? s.laneSignature : 0u;
        const size_t count = (s.lanes ? s.lanes->size() : 0) * 131 + s.roads.size();
        for (auto& [a, b] : s.roads) sig = sig * 31u + uint32_t(int(a.x * 4) * 7 + int(a.z * 4) * 13 + int(b.x * 4) * 17 + int(b.z * 4) * 19);
        if (sig != laneSig_ || count != laneCount_) { laneSig_ = sig; laneCount_ = count; buildLanes(dev, planets, s, looks, rules); }
    }
    quads_ = 0;
    const float pulse = hi && looks.territoryLook().pulse ? 0.85f + 0.15f * float(std::sin(time * 2.6)) : 1.0f;
    float gemGlow = 0.0f;
    for (auto& k : dl.kinds) gemGlow = std::max(gemGlow, k.glow);
    gemGlow *= hi ? 0.85f + 0.15f * float(std::sin(time * 2.0)) : 1.0f;
    const uint8_t shown = uint8_t((useT ? fledge::kMarkLand : 0) | (useD ? fledge::kMarkRock | fledge::kMarkWanted : 0) | (looks.roadLook().on ? fledge::kMarkRoads : 0));
    for (size_t bi = 0; bi < W.bodies.size(); ++bi) {
        Body& B = bodies_[bi];
        if (!planets.surface(int(bi)) || B.tn <= 0) continue;
        const mat4 model = frame.matrix() * mat4::translate(W.center(int(bi), s.seconds));   // body-local -> view world
        for (int f = 0; f < 6; ++f)
            for (int ty = 0; ty < B.tn; ++ty)
                for (int tx = 0; tx < B.tn; ++tx) {
                    const size_t index = size_t(B.first + (f * B.tn + ty) * B.tn + tx);
                    if (const uint8_t again = std::exchange(again_[index], uint8_t(0)) & shown) buildTile(dev, index, again, int(bi), f, tx, ty, planets, looks);
                    const Tile& t = tiles_[index];
                    if (t.rock.indexCount) r.drawMesh(t.rock, model, {1, 1, 1, 1}, 0, 0.12f);
                    if (t.veins.indexCount) r.drawMesh(t.veins, model, {1, 1, 1, 1}, kDrawNoCastShadow, 0.9f, 0.25f);
                    if (t.gems.indexCount) r.drawMesh(t.gems, model, {1, 1, 1, 1}, kDrawNoCastShadow, 1.0f, gemGlow);
                    if (t.road.indexCount) r.drawMesh(t.road, model, {1, 1, 1, 0.98f}, kDrawNoCastShadow, 0.08f);
                    if (t.fill.indexCount) r.drawMesh(t.fill, model, {1, 1, 1, 0.98f}, kDrawNoCastShadow, 0.05f, 0.05f);
                    if (t.border.indexCount) r.drawMesh(t.border, model, {1, 1, 1, 0.98f}, kDrawNoCastShadow, 0.1f, looks.territoryLook().glow * pulse);
                    if (t.marks.indexCount) r.drawMesh(t.marks, model, {1, 1, 1, 0.98f}, kDrawNoCastShadow, 0.1f, hi ? 0.4f : 0.2f);
                    quads_ += int((t.fill.indexCount + t.border.indexCount + t.road.indexCount + t.rock.indexCount + t.marks.indexCount) / 6);
                }
        if (B.lanes.indexCount) { r.drawMesh(B.lanes, model, {1, 1, 1, 0.98f}, kDrawNoCastShadow, 0.06f); quads_ += int(B.lanes.indexCount / 6); }
    }
    return rockChanged;
}

} // namespace nemi::game

// Minimap on planet maps: an orthographic globe of the focused body centred on the camera focus (screen up =
// camera forward), lit by the star, with fog of war, units and the view footprint; at system zoom the
// panel shows the star system from above (orbits, bodies; a click focuses a body). The picture is
// drawn in Fledge (engine/fledge/PlanetMap.h); the cell lookup per pixel is cached while the camera does not turn.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <vector>

#include "GameClient.h"
#include "engine/fledge/PlanetMap.h"
#include "engine/view/game/GamePlanetRender.h"
#include "ClientMinimap.h"
#include "engine/view/game/GameView.h"

namespace nemi::client {

namespace {
constexpr int kSide = fledge::kPlanetMapSide;
int32_t color(int r, int g, int b) { return int32_t(uint32_t(r) | uint32_t(g) << 8 | uint32_t(b) << 16 | 255u << 24); }
fledge::MapGlobe globeOf(const PlanetCamera& pc) { return {pc.dir(), pc.forward()}; }

std::vector<fledge::PlanetMapBody> bodiesOf(const PlanetWorld& world, double seconds) {
    using Body = fledge::PlanetMapBody;
    std::vector<Body> out;
    out.reserve(world.bodies.size());
    for (size_t i = 0; i < world.bodies.size(); ++i) {
        const PlanetBody& b = world.bodies[i];
        const auto look = b.star() ? Body::Star : b.kind == PlanetBody::Kind::Moon ? Body::Moon : b.atmosphere ? Body::Air : Body::Rock;
        out.push_back({world.center(int(i), seconds), b.radius, b.orbitRadius, b.parent, look, b.surface() ? 1 : 0});
    }
    return out;
}

std::vector<uint32_t> groundOf(const PlanetSurface& s, const PlanetBody& body) {
    const int N = s.faceSize();
    std::vector<float> heights;
    std::vector<uint8_t> flags;
    heights.reserve(size_t(6 * N * N));
    flags.reserve(size_t(6 * N * N));
    for (int f = 0; f < 6; ++f)
        for (int y = 0; y < N; ++y)
            for (int x = 0; x < N; ++x) {
                heights.push_back(0.25f * (s.cornerHeight(f, x, y) + s.cornerHeight(f, x + 1, y) + s.cornerHeight(f, x, y + 1) + s.cornerHeight(f, x + 1, y + 1)));
                flags.push_back(s.cellFlags(f, x, y));
            }
    return fledge::mapGround(heights, flags, s.minHeight(), s.maxHeight(), body.seaLevel, body.kind == PlanetBody::Kind::Moon);
}

int32_t cellAt(void* surface, float x, float y, float z) {
    const auto& s = *static_cast<const PlanetSurface*>(surface);
    const int N = s.faceSize();
    int f; float a, b;
    s.faceFromDir({x, y, z}, f, a, b);
    return (f * N + std::min(int(b), N - 1)) * N + std::min(int(a), N - 1);
}
} // namespace

static void dumpMinimap(const std::vector<uint32_t>& p, int w, int h);

void Minimap::buildPlanet(gfx::Device& dev, const GameView& view) {
    release(dev);
    w_ = h_ = kSide;
    gridW_ = gridH_ = 0;
    pixels_.assign(size_t(kSide * kSide), 0u);
    base_ = pixels_;
    body_ = -1;
    pixelCell_.clear();
    gfx::TextureDesc td;
    td.width = w_; td.height = h_; td.filter = gfx::Filter::Linear; td.data = pixels_.data(); td.label = "minimap";
    tex_ = dev.createTexture(td);
    (void)view;
}

void Minimap::updatePlanet(gfx::Device& dev, const GameView& view, const GameScene& scene, const Rules& rules, bool fog) {
    if (!tex_.valid()) return;
    const PlanetCamera& pc = view.planetCamera();
    const PlanetWorld& W = view.planets().world();
    const double t = view.planetSeconds();
    system_ = pc.systemBlend() > 0.5f;
    const int body = pc.body();
    const PlanetSurface* s = view.planets().surface(body);
    if (system_ || !s) { // without a ground: empty space
        const auto bodies = system_ ? bodiesOf(W, t) : std::vector<fledge::PlanetMapBody>{};
        fledge::systemMap(pixels_, bodies, body);
        dev.updateTexture(tex_, 0, 0, w_, h_, pixels_.data(), w_ * 4);
        if (system_) dumpMinimap(pixels_, w_, h_);
        return;
    }
    const PlanetBody& pb = W.bodies[size_t(body)];
    const int N = s->faceSize();
    if (body != body_) {
        body_ = body;
        cellColor_ = groundOf(*s, pb);
        pixelCell_.clear();
    }
    const auto globe = globeOf(pc);
    if (pixelCell_.empty() || dot(globe.d, lastDir_) < 0.99999f || dot(globe.f, lastFwd_) < 0.99999f) {
        lastDir_ = globe.d; lastFwd_ = globe.f;
        const int star = W.starOf(body);
        const float3 sun = star >= 0 && star != body ? normalize(W.center(star, t) - W.center(body, t)) : float3{0, 1, 0};
        pixelCell_.resize(size_t(w_ * h_));
        pixelShade_.resize(size_t(w_ * h_));
        fledge::mapGlobe(pixelCell_, pixelShade_, globe, sun, {cellAt, const_cast<PlanetSurface*>(s)});
    }
    std::vector<fledge::MapDot> dots;
    for (auto& o : scene.objects) {
        if (!o.visible || o.isProjectile || o.type >= rules.types.size()) continue;
        int b; float3 local;
        if (!view.objectOnBody(o, b, local) || b != body) continue;
        const UnitType& ut = rules.types[o.type];
        if (!ut.view.getBool("minimap", true)) continue;
        const bool node = o.owner == 0 && ut.resourceNode >= 0;
        if (!ut.view.has("minimap") && node && ut.footprintW <= 1) continue; // trees: too many dots
        const float4 c = GameView::playerColor(o.owner);
        dots.push_back({local, ut.structure ? 2.0f : 1.2f, node ? color(255, 216, 50) : color(int(c.x * 255), int(c.y * 255), int(c.z * 255))});
    }
    const std::vector<uint8_t>& vis = view.planetVision(body);
    const bool useFog = fog && vis.size() == size_t(6 * N * N);
    // the frame of the view is a square around the focus, sized by the camera distance
    const float frame = pc.distance * 0.6f / std::max(pb.radius, 1.0f) * (kSide * 0.48f);
    fledge::planetMap(pixels_, cellColor_, pixelCell_, pixelShade_, useFog ? std::span<const uint8_t>(vis) : std::span<const uint8_t>{}, globe, dots, frame);
    dev.updateTexture(tex_, 0, 0, w_, h_, pixels_.data(), w_ * 4);
    dumpMinimap(pixels_, w_, h_);
}

// NEMI_MINIMAP_DUMP=file.ppm: writes the planet minimap image every 60 updates (headless checks: the HUD is not in screenshots)
static void dumpMinimap(const std::vector<uint32_t>& p, int w, int h) {
    static const char* path = std::getenv("NEMI_MINIMAP_DUMP");
    static int n = 0;
    if (!path || ++n % 60) return;
    if (FILE* f = std::fopen(path, "wb")) {
        std::fprintf(f, "P6\n%d %d\n255\n", w, h);
        for (uint32_t c : p) { const unsigned char rgb[3] = {uint8_t(c), uint8_t(c >> 8), uint8_t(c >> 16)}; std::fwrite(rgb, 1, 3, f); }
        std::fclose(f);
    }
}

bool Minimap::planetPointer(GameView& view, float u, float v) const {
    PlanetCamera& pc = view.planetCamera();
    const PlanetWorld& W = view.planets().world();
    if (system_) { // nearest body with a surface
        const int best = fledge::systemMapAt(bodiesOf(W, view.planetSeconds()), u, v);
        if (best < 0) return false;
        pc.focus(best);
        pc.distance = std::min(pc.distance, W.bodies[size_t(best)].radius * 3.0f);
        return true;
    }
    float3 way;
    if (!fledge::planetMapAt(globeOf(pc), u, v, way)) return false;
    pc.setDir(way);
    return true;
}

} // namespace nemi::client

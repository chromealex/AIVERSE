#pragma once
// Planar minimap raster shared by the game client HUD (apps/client/Minimap.cpp) and the Studio overlay
// preview (apps/studio-native/StudioOverlayPlan.h). One owner for authored bounds, terrain colours,
// background blending, fog, unit dots, overlay marks and the camera frame, so both hosts draw the same image.
#include "engine/nav/MapGrid.h"
#include "engine/game/RoutesData.h"
#include "engine/view/MapProjection.h"
#include "engine/fledge/MapPicture.h"
#include "GameOverlays.h"
#include "GameView.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace nemi::game::minimap {

constexpr int kTargetSide = 192;  // image pixels on the longer map side

constexpr uint32_t rgba(int r, int g, int b, int a = 255) {
    return uint32_t(r) | uint32_t(g) << 8 | uint32_t(b) << 16 | uint32_t(a) << 24; // bytes in memory: R G B A
}
// Map "minimap" over game.json "minimap": "bounds" (camera | [left, top, right, bottom]) and
// "cameraFrame" (frustum | rectangle). Throws with an author-facing message on invalid data.
struct Layout {
    ::nemi::view::MapProjection bounds;
    bool rectangle = false;
};
inline Layout resolveLayout(const Json& map, const Json& manifest, int gridW, int gridH) {
    if (gridW <= 0 || gridH <= 0) throw std::runtime_error("minimap requires a non-empty map");
    Layout layout;
    layout.bounds.set(0, 0, float(gridW), float(gridH));
    const auto grid = layout.bounds;
    auto option = [&](const char* name) -> const Json& {
        return map["minimap"].has(name) ? map["minimap"][name] : manifest["minimap"][name];
    };
    const auto& authored = option("bounds");
    if (authored.isString() && authored.str() == "camera") {
        const auto screen = parseScreen(map["screen"], gridW, gridH);
        if (!screen.enabled) throw std::runtime_error("minimap.bounds camera requires map screen");
        if (!layout.bounds.set(float((screen.center.x - screen.size.x / 2 - screen.left).toDouble()),
                               float((screen.center.y - screen.size.y / 2 - screen.top).toDouble()),
                               float((screen.center.x + screen.size.x / 2 + screen.right).toDouble()),
                               float((screen.center.y + screen.size.y / 2 + screen.bottom).toDouble())))
            throw std::runtime_error("minimap camera bounds must be a finite positive rectangle");
    } else if (!authored.isNull()) {
        if (!authored.isArray() || authored.size() != 4) throw std::runtime_error("minimap.bounds must be camera or [left,top,right,bottom]");
        for (const auto& value : authored.items()) if (!value.isNumber()) throw std::runtime_error("minimap.bounds requires numbers");
        if (!layout.bounds.set(float(authored[0].toDouble()), float(authored[1].toDouble()), float(authored[2].toDouble()), float(authored[3].toDouble())))
            throw std::runtime_error("minimap.bounds must be a finite positive rectangle");
    }
    if (!layout.bounds.clipTo(grid)) throw std::runtime_error("minimap.bounds does not intersect the map");
    const auto& frame = option("cameraFrame");
    if (!frame.isNull() && (!frame.isString() || (frame.str() != "frustum" && frame.str() != "rectangle")))
        throw std::runtime_error("minimap.cameraFrame must be frustum or rectangle");
    layout.rectangle = frame.isString() && frame.str() == "rectangle";
    return layout;
}

// Static part of the image: terrain kinds blended with the optional painted background (RGBA8, may be empty).
struct Raster {
    int width = 0, height = 0, gridW = 0, gridH = 0;
    float cellsPerPixel = 1;
    ::nemi::view::MapProjection bounds;
    bool rectangle = false;
    std::vector<uint32_t> base;
};
inline fledge::MapPart mapPart(const Raster& r) {
    return {{r.bounds.left, r.bounds.top, r.bounds.right, r.bounds.bottom}, {r.width, r.height, r.gridW, r.gridH}};
}
inline Raster build(const MapGrid& grid, const Layout& layout, const std::vector<uint8_t>& image, int iw, int ih) {
    if (grid.w <= 0 || grid.h <= 0) throw std::runtime_error("minimap requires a non-empty map");
    Raster out;
    out.gridW = grid.w; out.gridH = grid.h;
    out.bounds = layout.bounds; out.rectangle = layout.rectangle;
    const auto& bounds = out.bounds;
    const int side = std::max(1, int(std::ceil(std::max(bounds.width(), bounds.height()))));
    const float pxPerCell = side <= kTargetSide ? float(std::max(1, kTargetSide / side)) : float(kTargetSide) / float(side);
    out.cellsPerPixel = 1.0f / pxPerCell;
    out.width = std::max(1, int(std::ceil(bounds.width() * pxPerCell)));
    out.height = std::max(1, int(std::ceil(bounds.height() * pxPerCell)));
    const bool painted = iw > 0 && ih > 0 && image.size() >= size_t(iw) * size_t(ih) * 4;
    out.base.assign(size_t(out.width) * size_t(out.height), 0);
    fledge::mapGround(mapPart(out), grid.flags, painted ? std::span(image) : std::span<const uint8_t>{}, iw, ih, out.base);
    return out;
}

// Dynamic part: fog (vision per cell, 0 unseen / 1 explored), unit dots, overlay marks and the camera frame.
// viewQuad: camera footprint on the ground (nullptr: none).
inline void rasterize(const Raster& raster, const MapGrid& grid, const Rules& rules, const GameScene& scene,
                      const std::vector<uint8_t>* vision, const std::vector<OverlayMinimapMark>* marks,
                      const render::float3 (*viewQuad)[4], std::vector<uint32_t>& pixels) {
    pixels = raster.base;
    if (grid.w != raster.gridW || grid.h != raster.gridH || raster.base.size() != size_t(raster.width) * size_t(raster.height)) return;
    const auto part = mapPart(raster);
    if (vision && vision->size() == grid.flags.size()) fledge::mapFog(part, *vision, pixels);
    std::vector<fledge::MapDisc> dots;
    std::vector<uint32_t> colours;
    for (auto& o : scene.objects) {
        if (!o.visible || o.isProjectile || o.type >= rules.types.size()) continue;
        const UnitType& t = rules.types[o.type];
        if (!t.view.getBool("minimap", true)) continue;
        const bool node = o.owner == 0 && t.resourceNode >= 0;
        if (!t.view.has("minimap") && node && t.footprintW <= 1) continue; // trees: too many dots
        const render::float4 pc = GameView::playerColor(o.owner);
        const uint32_t c = node ? rgba(255, 216, 50) : rgba(int(pc.x * 255), int(pc.y * 255), int(pc.z * 255));
        const float r = t.structure ? std::max(1.0f, float(std::max(t.footprintW, t.footprintH)) * 0.5f) : 0.6f;
        dots.push_back({o.pos.x, o.pos.z, std::max(r, raster.cellsPerPixel * 0.75f)});
        colours.push_back(c);
    }
    fledge::mapDots(part, dots, colours, pixels);
    if (marks && !marks->empty()) { // overlays with style.space "minimap" (pings, alerts): rings / discs blended over the image
        dots.clear(); colours.clear();
        std::vector<uint8_t> rings;
        for (auto& m : *marks) {
            dots.push_back({m.x, m.z, m.radius});
            colours.push_back(m.rgba);
            rings.push_back(m.ring);
        }
        fledge::mapMarks(part, dots, colours, rings, pixels);
    }
    if (viewQuad) { // camera footprint in the same projection as pointer input
        const auto& q = *viewQuad;
        fledge::mapFrame(part, std::array{q[0].x, q[0].z, q[1].x, q[1].z, q[2].x, q[2].z, q[3].x, q[3].z}, raster.rectangle, pixels);
    }
}

} // namespace nemi::game::minimap

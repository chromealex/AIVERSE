// Calls of field_sheet.fdg: fields of a map as a sheet over its ground.
#include "engine/view/game/GameFieldView.h"
#include "engine/view/game/GameView.h"
#include "engine/view/fledge/DocumentRows.h"

#include <cstddef>

namespace nemi::game {
using namespace fledge::detail;

using FieldRow = GameFieldView::FieldRow;
static_assert(sizeof(FieldRow) == sizeof(::MapFieldLook) && offsetof(FieldRow, particleAbove) == offsetof(::MapFieldLook, hot) &&
              offsetof(FieldRow, particleEvery) == offsetof(::MapFieldLook, every) && offsetof(FieldRow, particleMax) == offsetof(::MapFieldLook, most) &&
              offsetof(FieldRow, cells) == offsetof(::MapFieldLook, has_cells));

namespace {
std::span<const uint8_t> sight(const std::vector<uint8_t>* vision) { return vision ? std::span(*vision) : std::span<const uint8_t>{}; }
::MapFieldGrid gridOf(const FieldSceneLayer& L, const MapGrid& g) { return {L.w, L.h, L.res, L.layers, g.w, g.h}; }
fl_arr_int numbers(const FieldSceneLayer& L) { return {const_cast<int32_t*>(L.v), int64_t(L.w) * L.h * L.layers}; }
} // namespace

GameFieldView::Look GameFieldView::parseLook(const GridFieldDef& d) {
    Look look;
    const DocumentRows doc(d.view);
    const ThreadMemory memory;
    ::MapFieldKind kind{};
    kind.has_ends = d.max != INT32_MAX && d.min != INT32_MIN;
    if (kind.has_ends) { kind.low = d.min; kind.high = d.max; }
    kind.usual = d.def; kind.is_fixed = d.fixed; kind.has_owners = d.perPlayer;
    const fl_fn_str__void tell{[](void* to, fl_str name) { *static_cast<std::string*>(to) = text(name); }, &look.particle};
    static_cast<FieldRow&>(look) = value(nemi_fdg_view_field_look(doc.texts(), doc.spots(), kind, {&look.stops[0].at, 20}, tell));
    return look;
}

void GameFieldView::sheet(const MapGrid& g, const GameView& view, std::vector<float>& points, std::vector<uint32_t>& corners) {
    const ThreadMemory memory;
    const int step = nemi_fdg_view_field_step(g.w, g.h), wide = (g.w + step - 1) / step, high = (g.h + step - 1) / step;
    points.resize(size_t(wide + 1) * size_t(high + 1) * 3);
    corners.resize(size_t(wide) * size_t(high) * 6);
    struct Ground { const MapGrid& g; const GameView& view; } ground{g, view};
    const fl_fn_f32_f32__f32 height{[](void* self, float x, float z) { auto& at = *static_cast<Ground*>(self); return at.view.heightAt(at.g, x, z); }, &ground};
    nemi_fdg_view_field_sheet(g.w, g.h, height, items(std::span(points)), items(std::span(corners)));
}

void GameFieldView::picture(const FieldSceneLayer& L, const Look& look, const std::vector<uint8_t>* vision, const MapGrid& g, int coarse,
                            std::vector<uint8_t>& out) const {
    std::vector<uint8_t> owners;
    if (L.layers > 1)
        for (int i = 0; i < L.layers; ++i) {
            const render::float4 c = GameView::playerColor(i);
            for (const float part : {c.x, c.y, c.z}) owners.push_back(uint8_t(part * 255.0f));
        }
    const SmallMemory memory;
    nemi_fdg_view_field_picture(gridOf(L, g), value(static_cast<const FieldRow&>(look)), unitScale_, numbers(L), items(sight(vision)), items(std::span(owners)), coarse,
                           items(std::span(out)));
}

std::vector<int32_t> GameFieldView::sparks(const FieldSceneLayer& L, const Look& look, const std::vector<uint8_t>* vision, const MapGrid& g, int start) const {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_view_field_sparks(gridOf(L, g), value(static_cast<const FieldRow&>(look)), unitScale_, numbers(L), items(sight(vision)), start));
}

} // namespace nemi::game

#include "OverlayShapes.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;
using namespace game;

static_assert(int(OvPred::TerritoryEdge) == 14 && int(OvAnchor::Area) == 5 && int(OvAnchor::Screen) == 7 && int(OvSpace::Minimap) == 3);
static_assert(kCellGround == 1 && kCellWater == 2 && kCellNoBuild == 4 && kCellRock == 16 && kCellRoad == 32 && kRelEnemy == 4);
static_assert(sizeof(Real) == sizeof(int64_t)); // more than nothing is more than zero as a whole number too

namespace {
template <class T> Items all(const T& list) { return items(std::span(list)); }

fl_arr_OverlayTint players() {
    static_assert(sizeof(render::float4) == sizeof(OverlayTint));
    return items(overlayPlayerColors());
}

// What every call about cells takes after its own things.
template <class Call> decltype(auto) withCells(const OverlayCells& c, Call&& call) {
    static const MapGrid none;
    const MapGrid& map = c.map ? *c.map : none;
    const PlaceRules rules{.reach = c.place.reach, .size = c.place.size, .needs = c.place.needs, .own_ground = c.place.ownGround, .player = c.place.player,
                           .slope = map.hf ? map.buildLimit : -1, .w = c.map ? map.w : 0, .h = c.map ? map.h : 0};
    return call(rules, all(map.flags), all(map.blocked), all(map.slope), all(map.fieldRes), items(std::span(reinterpret_cast<const int64_t*>(map.fieldAmt.data()), map.fieldAmt.size())),
                all(map.creep), all(map.territory), all(map.region), items(c.seen), items(c.bases), items(c.kin));
}

template <class To, class List> std::span<const To> seen(const List& list) {
    static_assert(sizeof(To) == sizeof(*list.ptr) && std::is_trivially_copyable_v<To>);
    return {reinterpret_cast<const To*>(list.ptr), size_t(list.len)};
}
} // namespace

void OverlayRows::set(const std::vector<OverlayDef>& defs) {
    rows.assign(defs.begin(), defs.end());
    styles.clear(); events.clear(); stops.clear();
    stopsFrom.assign(1, 0);
    uv.assign(defs.size() * 4, 0.0f);
    for (const OverlayDef& d : defs) {
        styles.push_back(d.style);
        events.push_back(d.event);
        for (const auto& [from, colour] : d.style.stops) stops.push_back({from, colour});
        stopsFrom.push_back(int32_t(stops.size()));
    }
}

void overlayWorld(const OverlayRows& d, const OverlayFrame& f, const OverlayCells& cells, std::span<const OverlayMark> marks, std::span<const render::float3> ways,
                  OverlayGround ground, const std::function<void(size_t, std::span<const OverlayCorner>)>& take) {
    if (marks.empty()) return;
    const SmallMemory memory;
    const auto height = ground.height ? ground.height : [](void*, float, float) { return 0.0f; };
    ShapeFrame frame{};
    static_assert(sizeof f + sizeof(int32_t) == sizeof frame);
    std::memcpy(&frame, &f, sizeof f);
    frame.ground = ground.height != nullptr;
    static_assert(sizeof(OverlayCorner) == sizeof(ShapeCorner));
    ShapeCorner corners[768]; // a multiple of 6
    struct Room {
        const std::function<void(size_t, std::span<const OverlayCorner>)>& take;
        const OverlayCorner* corners;
    } room{take, reinterpret_cast<const OverlayCorner*>(corners)};
    const fl_fn_int_int__void pass{[](void* self, int32_t mark, int32_t count) {
        const Room& r = *static_cast<Room*>(self);
        r.take(size_t(mark), {r.corners, size_t(count)});
    }, &room};
    withCells(cells, [&](const auto&... c) {
        nemi_fdg_overlay_world(all(d.rows), all(d.styles), all(d.events), players(), frame, c..., items(marks), items(ways), all(d.uv), all(corners), pass,
                               {height, ground.of});
    });
}

bool overlayCell(const OverlayCells& cells, OvPred what, int x, int y) {
    const SmallMemory memory;
    return withCells(cells, [&](const auto&... c) { return nemi_fdg_overlay_cell(int32_t(what), x, y, c...); });
}

void overlayScreen(const OverlayRows& d, float time, std::span<const OverlayMark> marks, const std::function<void(std::span<const OverlayPiece>)>& take) {
    if (marks.empty()) return;
    const SmallMemory memory;
    take(seen<OverlayPiece>(nemi_fdg_overlay_screen(all(d.rows), all(d.styles), all(d.events), players(), all(d.stops), all(d.stopsFrom), time, items(marks))));
}

Json overlayPlan(const OverlayRows& d, float time, std::span<const OverlayMark> marks, const std::vector<std::string>& texts, const std::vector<std::string>& images) {
    const ThreadMemory memory;
    GivenTexts words(texts), pictures(images);
    return Json::parse(text(nemi_fdg_overlay_plan(all(d.rows), all(d.styles), all(d.events), players(), all(d.stops), all(d.stopsFrom), time, items(marks), words, pictures)));
}

} // namespace nemi::fledge

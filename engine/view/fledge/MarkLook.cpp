// Calls of mark_look.fdg: how the marks on the ground look.
#include "engine/view/game/GameGroundFx.h"
#include "DocumentRows.h"

namespace nemi::game {
using namespace fledge::detail;

namespace {
struct ToRow {
    template <class A, class B> void operator()(const A& from, B& to) const { to = B(from); }
    void operator()(const render::float3& from, ::Rgb& to) const { to = {from.x, from.y, from.z}; }
};
struct FromRow {
    template <class A, class B> void operator()(A& to, const B& from) const { to = A(from); }
    void operator()(render::float3& to, const ::Rgb& from) const { to = {from.r, from.g, from.b}; }
};
} // namespace

void GameGroundFx::parseLook(const Json& terrain) {
    if (!terrain.isObject()) return;
    ::MarkRow row{};
    const auto numbers = [&](const auto& pass) {
        const auto texture = [&](Tex& t, auto& r) { pass(t.scale, r.scale); pass(t.strength, r.strength); };
        ::TerritoryRow& t = row.territory;
        pass(terr_.on, t.on); pass(terr_.fill, t.fill); pass(terr_.border, t.border); pass(terr_.glow, t.glow); pass(terr_.pulse, t.pulse); pass(terr_.smooth, t.smooth);
        pass(terr_.transition, t.transition); pass(terr_.lift, t.lift); pass(terr_.roomFill, t.room_fill); texture(terr_.tex, t);
        pass(dig_.on, row.dig.on); pass(dig_.height, row.dig.height); pass(dig_.mark, row.dig.mark); pass(dig_.progress, row.dig.progress);
        ::LaneRow& l = row.lanes;
        pass(lane_.on, l.on); pass(lane_.color, l.colour); pass(lane_.edge, l.edge); pass(lane_.alpha, l.alpha); pass(lane_.width, l.width);
        pass(lane_.sideLanes, l.side_lanes); pass(lane_.all, l.all); texture(lane_.tex, l);
        ::RoadRow& r = row.roads;
        pass(road_.on, r.on); pass(road_.color, r.colour); pass(road_.edge, r.edge); pass(road_.width, r.width); pass(road_.alpha, r.alpha);
        pass(road_.cobbles, r.cobbles); texture(road_.tex, r);
        ::ConcreteRow& c = row.concrete;
        pass(conc_.on, c.on); pass(conc_.color, c.colour); pass(conc_.seam, c.seam); pass(conc_.alpha, c.alpha); texture(conc_.tex, c);
    };
    numbers(ToRow{});
    std::string letters;
    if (rules_) for (const auto& d : rules_->diggables) letters += d.ch;
    std::vector<::DigKind> kinds(dig_.kinds.size());
    for (size_t i = 0; i < kinds.size(); ++i) {
        const DigKind& k = dig_.kinds[i];
        kinds[i] = {{k.rock.x, k.rock.y, k.rock.z}, {k.vein.x, k.vein.y, k.vein.z}, k.style, k.glow};
    }
    std::string* const paths[] = {&terr_.tex.path, &lane_.tex.path, &road_.tex.path, &conc_.tex.path};
    fl_str known[std::size(paths)];
    for (size_t i = 0; i < std::size(paths); ++i) known[i] = given(*paths[i]);
    const auto colour = [](void* to, int32_t what, fl_str name, float r, float g, float b) {
        TerritoryLook& look = *static_cast<TerritoryLook*>(to);
        if (what == 0) look.colors.clear();
        else if (what == 1) look.colors.push_back({r, g, b});
        else look.rooms[text(name)] = {r, g, b};
    };
    const DocumentRows doc(terrain);
    const ThreadMemory memory;
    std::vector<std::string> now = texts(nemi_fdg_look_marks({&row, 1}, items(std::span(kinds)), given(letters), items(std::span(known)), doc.texts(), doc.spots(),
                                                              std::is_same_v<Real, Fixed>, {colour, &terr_}));
    numbers(FromRow{});
    for (size_t i = 0; i < std::size(paths); ++i) *paths[i] = std::move(now[i]);
    for (size_t i = 0; i < kinds.size(); ++i) {
        const ::DigKind& k = kinds[i];
        dig_.kinds[i] = {{k.rock.r, k.rock.g, k.rock.b}, {k.vein.r, k.vein.g, k.vein.b}, k.style, k.glow};
    }
}

} // namespace nemi::game

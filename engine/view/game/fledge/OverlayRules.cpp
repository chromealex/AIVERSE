// Calls of overlay_rules.fdg.
#include "OverlayRules.h"
#include "engine/fledge/Call.h"
#include "engine/game/Components.h"
#include "engine/platform/Platform.h"

#include <bit>
#include <cstddef>

namespace nemi::fledge {
using namespace detail;
using namespace game;

static_assert(sizeof(OverlayKind) == sizeof(::OverlayKind) && offsetof(OverlayKind, flags) == offsetof(::OverlayKind, flags));
static_assert(sizeof(OverlayThing) == sizeof(::OverlayThing) && offsetof(OverlayThing, statuses) == offsetof(::OverlayThing, statuses));
static_assert(sizeof(OverlayTestRow) == sizeof(::OverlayTest) && offsetof(OverlayTestRow, high) == offsetof(::OverlayTest, high) &&
              offsetof(OverlayTestRow, kind) == offsetof(::OverlayTest, kind));
static_assert(sizeof(OverlayParts) == sizeof(::OverlayParts) && offsetof(OverlayParts, events) == offsetof(::OverlayParts, events));
static_assert(sizeof(OverlayNow) == sizeof(::OverlayNow) && offsetof(OverlayNow, quality) == offsetof(::OverlayNow, quality) &&
              offsetof(OverlayNow, zoom) == offsetof(::OverlayNow, zoom));
static_assert(sizeof(OverlayFade) == sizeof(::OverlayFade) && sizeof(OverlaySpot) == sizeof(::OverlaySpot) && offsetof(OverlaySpot, way) == offsetof(::OverlaySpot, way));
static_assert(sizeof(OverlayPopup) == sizeof(::OverlayPopup) && offsetof(OverlayPopup, critical) == offsetof(::OverlayPopup, critical));
static_assert(sizeof(OverlayBounty) == sizeof(::OverlayBounty) && sizeof(OverlayNews) == sizeof(::OverlayNews) &&
              offsetof(OverlayNews, salt) == offsetof(::OverlayNews, salt));
static_assert(sizeof(OverlayFacts) == sizeof(::OverlayFacts) && offsetof(OverlayFacts, live) == offsetof(::OverlayFacts, live));
static_assert(kEvDied == 2 && kEvHit == 4 && kEvGathered == 9 && kEvBounty == 110 && kViewEventOrder == 1001);
static_assert(int(platform::Key::LeftShift) == 52 && int(platform::Key::RightSuper) == 59 && kOvKeyShift == 1000 && kOvKeySuper == 1003);
static_assert(kOvStructure == 1 && kOvConstructing == 4 && kOvIdle == 128 && kOvCarrying == 4096 && kOvAttacking == 8192 && kRelOwn == 1 && kRelNeutral == 8);
static_assert(int(OvAnchor::Markers) == 11);

namespace {
template <class T> Items all(const T& list) { return items(std::span(list)); }

template <class Call> decltype(auto) withScene(const OverlayTests& t, const OverlayScene& s, Call&& call) {
    return call(all(t.rows), all(t.lists), all(t.values), items(s.keys), items(s.kinds), all(s.things), all(s.statuses), all(s.selected), std::bit_cast<::OverlayNow>(s.now));
}

template <class T, class List> std::span<const T> seenAs(const List& list) {
    static_assert(sizeof(T) == sizeof(*list.ptr));
    return {reinterpret_cast<const T*>(list.ptr), size_t(list.len)};
}
} // namespace

OverlayFilterRow OverlayTests::add(const OvFilter& f) {
    OverlayFilterRow row{.tags = f.tags, .kindsFrom = int32_t(lists.size()), .kinds = int32_t(f.types.size()), .statuses = int32_t(f.statuses.size()),
                         .relations = f.relations, .on = int32_t(f.flagsOn), .off = int32_t(f.flagsOff), .hpMin = f.hpMin, .hpMax = f.hpMax};
    lists.insert(lists.end(), f.types.begin(), f.types.end());
    row.statusesFrom = int32_t(lists.size());
    lists.insert(lists.end(), f.statuses.begin(), f.statuses.end());
    statuses |= !f.statuses.empty();
    return row;
}

int32_t OverlayTests::add(const OvCondition& c) {
    const size_t at = rows.size();
    rows.push_back({.filter = add(c.filter), .kind = c.kind, .want = c.want, .keysFrom = int32_t(lists.size()), .keys = int32_t(c.keys.size()),
                    .namesFrom = int32_t(names.size()), .names = int32_t(c.names.size()), .states = c.states, .compare = c.cmp, .amount = c.value, .low = c.lo, .high = c.hi});
    lists.insert(lists.end(), c.keys.begin(), c.keys.end());
    for (const std::string& name : c.names) names.emplace_back(name, c.kind == OvCondition::Var);
    for (const OvCondition& kid : c.kids) add(kid);
    rows[at].after = int32_t(rows.size());
    return int32_t(at);
}

OverlayParts OverlayTests::add(const OverlayDef& d) {
    OverlayParts parts{.of = add(d.anchorFilter), .event = add(d.event.types), .when = add(d.when)};
    parts.eventsFrom = int32_t(lists.size());
    parts.events = int32_t(d.event.kinds.size());
    lists.insert(lists.end(), d.event.kinds.begin(), d.event.kinds.end());
    return parts;
}

int overlayKin(int player, int owner, bool allied) {
    const SmallMemory memory;
    return nemi_fdg_overlay_kin(player, owner, allied);
}

void overlayAround(OverlayScene& s, std::vector<render::float3>& bases) {
    const SmallMemory memory;
    s.selected.resize(s.things.size());
    bases.resize(s.things.size());
    const auto found = nemi_fdg_overlay_around(items(s.kinds), all(s.things), s.now.player, all(s.selected), all(bases));
    s.selected.resize(size_t(found.selected));
    bases.resize(size_t(found.bases));
    s.now.hovered = found.hovered;
}

bool overlayHolds(const OverlayTests& t, const OverlayScene& s, int at, int thing) {
    const SmallMemory memory;
    return withScene(t, s, [&](const auto&... c) { return nemi_fdg_overlay_holds(c..., at, thing); });
}

void overlaySpots(const OverlayTests& t, const OverlayScene& s, const OverlayRows& d, const OverlayParts& parts, size_t at, bool shown, std::span<OverlayFade> fades,
                  std::span<const OverlayPopup> popups, std::span<const render::float3> markers, std::span<const float> area, std::vector<OverlaySpot>& to) {
    const SmallMemory memory;
    const OvAnchor anchor = d.rows[at].anchor;
    to.resize(anchor == OvAnchor::Event ? popups.size() : anchor == OvAnchor::Markers ? markers.size() : anchor == OvAnchor::Hovered ? 1
              : anchor == OvAnchor::Entities || (anchor == OvAnchor::Selected && shown) ? s.things.size() : std::max<size_t>(s.selected.size(), 1));
    const int count = withScene(t, s, [&](const auto&... c) {
        return nemi_fdg_overlay_spots(c..., std::bit_cast<::OverlayRow>(d.rows[at]), std::bit_cast<::OverlayStyle>(d.styles[at]), std::bit_cast<::OverlayEvent>(d.events[at]),
                                      std::bit_cast<::OverlayParts>(parts), int32_t(at), shown, items(fades), items(popups), items(markers), items(area), all(to));
    });
    to.resize(size_t(count));
}

size_t overlayMost(bool builtin, int quality) {
    const SmallMemory memory;
    return size_t(nemi_fdg_overlay_most(builtin, quality));
}

void overlayOnUnits(const OverlayTests& t, const OverlayScene& s, const OverlayRows& d, std::span<const OverlayParts> parts, std::span<const int32_t> which,
                    std::span<const uint8_t> shown, const std::function<void(size_t, size_t)>& visit) {
    const ThreadMemory memory;
    const auto found = withScene(t, s, [&](const auto&... c) { return copiedAs<int32_t>(nemi_fdg_overlay_on_units(c..., all(d.rows), items(parts), items(which), items(shown))); });
    for (size_t i = 0; i + 1 < found.size(); i += 2) visit(size_t(found[i]), size_t(found[i + 1]));
}

void overlayExpire(const OverlayRows& d, double time, std::vector<OverlayPopup>& popups, std::vector<OverlayBounty>& bounties) {
    if (popups.empty()) return;
    const SmallMemory memory;
    const auto left = nemi_fdg_overlay_expire(all(d.events), time, all(popups), all(bounties));
    popups.resize(size_t(left.popups));
    bounties.resize(size_t(left.bounties));
}

void overlayHappened(const OverlayTests& t, const OverlayScene& s, const OverlayRows& d, std::span<const OverlayParts> parts, std::span<const OverlayNews> news, int w, int h,
                     const std::vector<uint8_t>* seen, std::span<const uint8_t> shown, std::vector<OverlayPopup>& popups, std::vector<OverlayBounty>& bounties) {
    if (news.empty() && shown.empty()) return;
    const ThreadMemory memory;
    const fl_fn_int_int_long__void gave{[](void* to, int32_t popup, int32_t resource, int64_t amount) {
        static_cast<std::vector<OverlayBounty>*>(to)->push_back({amount, resource, popup});
    }, &bounties};
    const auto added = withScene(t, s, [&](const auto&... c) {
        return nemi_fdg_overlay_happened(c..., all(d.rows), all(d.events), items(parts), items(news), w, h, seen ? all(*seen) : items(std::span<const uint8_t>()), seen != nullptr,
                                         all(popups), items(shown), gave);
    });
    const auto rows = seenAs<OverlayPopup>(added);
    popups.insert(popups.end(), rows.begin(), rows.end());
}

std::string overlaySaid(const std::string& said, const OverlayFacts& facts, const JsonRows& words, std::span<const OverlayBounty> bounties,
                        const std::function<double(const std::string&)>& variable) {
    const ThreadMemory memory;
    const fl_fn_str__f64 ask{[](void* of, fl_str name) { return (*static_cast<const std::function<double(const std::string&)>*>(of))(text(name)); },
                             const_cast<std::function<double(const std::string&)>*>(&variable)};
    return text(nemi_fdg_overlay_said(given(said), std::bit_cast<::OverlayFacts>(facts), items(std::span(reinterpret_cast<const uint8_t*>(words.texts.data()), words.texts.size())),
                                      items(std::span(words.rows.data(), words.rows.size())), items(bounties), ask));
}

} // namespace nemi::fledge

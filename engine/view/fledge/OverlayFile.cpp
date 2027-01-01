// Calls of overlay_look.fdg: descriptions of the elements that help a player. No GPU and no view: the editor core reads them too.
#include "engine/view/game/GameOverlayData.h"
#include "engine/game/GameCore.h"
#include "engine/platform/Platform.h"
#include "DocumentRows.h"

#include <algorithm>
#include <cstddef>

namespace nemi::game {
using namespace fledge::detail;
using platform::Key;

static_assert(kEvHit == 4 && kEvDied == 2 && kEvBounty == 110 && kEvAttackReleased == 115 && kEvAlert == 50 && kEvAreaStart == 41 && kEvMessage == 23 &&
              kEvCastStart == 47 && kEvImpact == 45 && kEvDelivered == 36 && kEvRegionClaimed == 19 && kEvUpgraded == 22);
static_assert(int(Key::A) == 1 && int(Key::Num0) == 27 && int(Key::Escape) == 37 && int(Key::Space) == 43 && int(Key::Left) == 44 && int(Key::RightAlt) == 57 &&
              int(Key::F1) == 60 && int(Key::GraveAccent) == 82);
static_assert(int(OvCondition::Mode) == 14 && int(OvAnchor::Event) == 13 && int(OvShape::Bar) == 11 && int(OvPred::Unexplored) == 18 && int(OvRadius::Leash) == 11);

namespace {
template <class Row> Items one(Row& row) { return items(std::span<Row, 1>(&row, 1)); }

struct Asked {
    const Rules* rules;
    static int64_t answer(void* self, int32_t what, fl_str name) {
        const Rules& rules = *static_cast<Asked*>(self)->rules;
        const std::string id = text(name);
        return what == 0 ? int64_t(rules.tagMask(id)) : what == 1 ? rules.findType(id) : what == 2 ? rules.findStatus(id) : rules.findResource(id);
    }
    fl_fn_int_str__long call() { return {&answer, this}; }
};

// The lists of a description, one after another (`read` of overlay_look.fdg).
struct Lists {
    const double* at;
    std::vector<std::string>& names;
    size_t name = 0;

    double number() { return *at++; }
    template <class T> void whole(T& to) { to = T(number()); }
    template <class T> void list(std::vector<T>& to) {
        to.resize(size_t(number()));
        for (T& x : to) whole(x);
    }
    void filter(OvFilter& f) {
        if (number() == 0) return;
        const auto high = uint64_t(number());
        f.tags = high << 32 | uint64_t(number());
        whole(f.relations); whole(f.flagsOn); whole(f.flagsOff); whole(f.hpMin); whole(f.hpMax);
        list(f.types); list(f.statuses);
    }
    void condition(OvCondition& c) {
        c.kind = OvCondition::Kind(int(number()));
        c.want = number() != 0;
        whole(c.states); whole(c.cmp); whole(c.value); whole(c.lo); whole(c.hi);
        filter(c.filter);
        list(c.keys);
        c.names.resize(size_t(number()));
        for (std::string& n : c.names) n = std::move(names[name++]);
        c.kids.resize(size_t(number()));
        for (OvCondition& kid : c.kids) condition(kid);
    }
};

struct Heard {
    OverlayDef& def;
    std::vector<std::string> names;
    static void hear(void* self, int32_t what, fl_str said) {
        Heard& h = *static_cast<Heard*>(self);
        std::string* const to[] = {&h.def.id, &h.def.areaName, &h.def.text, &h.def.image};
        if (what < 4) *to[what] = text(said);
        else h.names.push_back(text(said));
    }
};

// `at`: what way_back of overlay_look.fdg gives.
Json documentOf(const DocumentRows& doc, const int32_t*& at) {
    Json to;
    JsonRows::read(to, at, [&] {
        const int32_t from = *at++, end = *at++;
        return std::string(doc.rows.texts.data() + from, size_t(end - from));
    });
    return to;
}

OverlayDef defOf(const Rules& rules, const DocumentRows& doc, fl_arr_TextSpot spots, int32_t row) {
    OverlayDef d;
    static_assert(sizeof(OverlayRow) == sizeof(::OverlayRow) && offsetof(OverlayRow, hasEvent) == offsetof(::OverlayRow, has_event) &&
                  offsetof(OverlayRow, radius) == offsetof(::OverlayRow, radius) && offsetof(OverlayRow, to) == offsetof(::OverlayRow, to));
    static_assert(sizeof(OvStyleRow) == sizeof(::OverlayStyle) && offsetof(OvStyleRow, hasColor) == offsetof(::OverlayStyle, has_colour) &&
                  offsetof(OvStyleRow, lift) == offsetof(::OverlayStyle, lift) && offsetof(OvStyleRow, ground) == offsetof(::OverlayStyle, ground));
    static_assert(sizeof(OvEventRow) == sizeof(::OverlayEvent) && offsetof(OvEventRow, bountyResource) == offsetof(::OverlayEvent, bounty));
    Asked asked{&rules};
    Heard heard{d, {}};
    fl_arr_f64 out;
    orThrow(nemi_fdg_overlay_read(doc.texts(), spots, row, one<OverlayRow>(d), one<OvStyleRow>(d.style),
                                  one<OvEventRow>(d.event), asked.call(), {&Heard::hear, &heard}, &out));
    Lists lists{out.ptr, heard.names};
    lists.filter(d.anchorFilter);
    lists.list(d.event.kinds);
    lists.filter(d.event.types);
    d.style.stops.resize(size_t(lists.number()));
    for (auto& [from, c] : d.style.stops) { lists.whole(from); lists.whole(c.x); lists.whole(c.y); lists.whole(c.z); lists.whole(c.w); }
    lists.condition(d.when);
    return d;
}

const Json& usual() {
    static const Json all = [] { const ThreadMemory memory; return Json::parse(text(nemi_fdg_overlays_usual())); }();
    return all;
}

render::float4 gPlayerColors[9];
bool gPlayerColorsSaid = false;
} // namespace

bool OvCondition::entityScoped() const {
    if (kind == Selected || kind == Hovered || kind == Entity) return true;
    return std::any_of(kids.begin(), kids.end(), [](const OvCondition& kid) { return kid.entityScoped(); });
}

Json builtinOverlays() { return usual(); }

Json overlayTemplates() {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_overlays_templates()));
}

OverlayDef parseOverlay(const Rules& rules, const Json& entry) {
    const DocumentRows doc(entry);
    const ThreadMemory memory;
    OverlayDef d = defOf(rules, doc, doc.spots(), 0);
    d.source = entry;
    return d;
}

void mergeOverlayEntries(Json& list, const Json& more) {
    DocumentRows doc;
    doc.rows.list(2);
    doc.rows.add(list);
    doc.rows.add(more);
    const ThreadMemory memory;
    const fl_arr_int all = nemi_fdg_overlays_changes(doc.texts(), doc.spots());
    Json to = Json::array();
    for (const int32_t *at = all.ptr, *end = all.ptr + all.len; at < end;) {
        const int32_t from = *at++;
        if (from < 0) to.push(documentOf(doc, at));
        else if (from == 0) to.push(std::move(list.at(size_t(*at++))));
        else to.push(more.items()[size_t(*at++)]);
    }
    list = std::move(to);
}

OverlaySet loadOverlaySet(const Rules& rules, const Json& rulesOverlays, const Json& gameOverlays) {
    OverlaySet out;
    if (!rulesOverlays.isNull() && !rulesOverlays.isArray()) out.warnings.push_back("rules.json overlays: expected a list");
    if (!gameOverlays.isNull() && !gameOverlays.isArray()) out.warnings.push_back("game.json overlays: expected a list");
    DocumentRows doc;
    doc.rows.list(3);
    for (const Json* list : {&usual(), &rulesOverlays, &gameOverlays}) doc.rows.add(*list);
    const ThreadMemory memory;
    const fl_arr_TextSpot all = nemi_fdg_overlays_merged(doc.texts(), doc.spots());
    nemi_fdg_keep(); // for the calls below
    int32_t row = 1;
    for (int32_t i = 0; i < all.ptr[0].count; ++i) {
        try {
            out.defs.push_back(defOf(rules, doc, all, row));
            const int32_t* back = nemi_fdg_overlays_way_back(all, row).ptr;
            out.defs.back().source = documentOf(doc, back);
        } catch (const std::exception& e) { out.warnings.push_back(e.what()); }
        row = all.ptr[row].kind >= int32_t(Json::Type::Array) ? all.ptr[row].to : row + 1;
    }
    std::stable_sort(out.defs.begin(), out.defs.end(), [](const OverlayDef& a, const OverlayDef& b) { return a.order < b.order; });
    return out;
}

void validateOverlays(const Rules& rules, const Json& list) {
    DocumentRows doc;
    doc.rows.list(2);
    doc.rows.add(usual());
    doc.rows.add(list);
    Asked asked{&rules};
    const ThreadMemory memory;
    if (const std::string wrong = text(nemi_fdg_overlays_fault(doc.texts(), doc.spots(), asked.call())); !wrong.empty()) throw std::runtime_error(wrong);
}

std::string configurePlayerColors(const Json& list) {
    const DocumentRows doc(list);
    const ThreadMemory memory;
    gPlayerColorsSaid = true;
    return text(nemi_fdg_overlay_players(doc.texts(), doc.spots(), items(std::span(gPlayerColors))));
}

std::span<const render::float4, 9> overlayPlayerColors() {
    if (!gPlayerColorsSaid) [[unlikely]] configurePlayerColors({});
    return gPlayerColors;
}

render::float4 overlayPlayerColor(int player) { return overlayPlayerColors()[player >= 0 && player < 9 ? player : 0]; }

uint16_t overlayEventKind(const std::string& name) {
    const ThreadMemory memory;
    return uint16_t(nemi_fdg_overlay_event_kind(given(name)));
}
const char* overlayEventName(uint16_t kind) {
    static thread_local std::string name;
    const ThreadMemory memory;
    name = text(nemi_fdg_overlay_event_name(kind));
    return name.c_str();
}

} // namespace nemi::game

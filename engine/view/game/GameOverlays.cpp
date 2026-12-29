#include "engine/game/MapZone.h"
#include "GameOverlays.h"
#include "GameView.h"   // SceneObject / GameScene (data only: nothing here links the renderer)
#include "../../game/GameCore.h"
#include "../../platform/Platform.h"

#include <algorithm>
#include <cstdlib>

namespace nemi::game {

using namespace render;

namespace {
float3 toF(const Vec3& v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }
GameCore* moduleOf(Simulation* sim) { return sim ? sim->module().getIf<GameCore>() : nullptr; }
} // namespace

// ------------------------------------------------------------------ setup

void GameOverlays::init(const Rules& rules, const Json& rulesOverlays, const Json& gameOverlays, const std::string& contentBase) {
    initPrepared(rules,loadOverlaySet(rules,rulesOverlays,gameOverlays),contentBase);
}

void GameOverlays::initPrepared(const Rules& rules, OverlaySet prepared, const std::string& contentBase) {
    rules_ = &rules;
    base_ = contentBase;
    set_ = std::move(prepared);
    outlineSelected_ = outlineHovered_ = false;
    for (const OverlayDef& d : set_.defs) {
        if (d.id == "selection") outlineSelected_ = d.enabled;
        else if (d.id == "hover") outlineHovered_ = d.enabled;
    }
    fades_.assign(set_.defs.size(), {});
    popups_.clear();
    bounties_.clear();
    lastTick_ = ~0u;
    worldDefs_.clear(); screenEntityDefs_.clear(); screenOtherDefs_.clear();
    for (size_t i = 0; i < set_.defs.size(); ++i) {
        const OverlayDef& d = set_.defs[i];
        const bool ent = d.anchor == OvAnchor::Selected || d.anchor == OvAnchor::Hovered || d.anchor == OvAnchor::Entities;
        if (d.style.space != OvSpace::Screen) worldDefs_.push_back(uint16_t(i));
        else if (ent) screenEntityDefs_.push_back(int32_t(i));
        else screenOtherDefs_.push_back(uint16_t(i));
    }
    if (const char* q = std::getenv("NEMI_OVERLAYS")) {
        std::string s = q;
        if (s == "low") setQuality(OverlayQuality::Low);
        else if (s == "medium") setQuality(OverlayQuality::Medium);
        else if (s == "high") setQuality(OverlayQuality::High);
    }
    images_.assign(set_.defs.size(), {});
    rows_.set(set_.defs);
    tests_ = {};
    parts_.clear();
    for (const OverlayDef& d : set_.defs) parts_.push_back(tests_.add(d));
    setGame();
}

// What the elements need of the rules: the kinds of units, and the words of labels.
void GameOverlays::setGame() {
    kinds_.clear();
    for (const UnitType& t : rules_->types) {
        uint32_t f = t.structure ? kOvStructure : kOvUnit;
        if (t.hero) f |= kOvHero;
        if (t.worker) f |= kOvWorker;
        if (t.invulnerable) f |= kOvInvulnerable;
        if (t.layer & kLayerAir) f |= kOvAir;
        if (t.resourceNode >= 0) f |= kOvResource;
        if (t.maxEnergy > Real{}) f |= kOvEnergy;
        if (std::any_of(t.weapons.begin(), t.weapons.end(), [](const auto& w) { return w.range > Real::fromRatio(3, 2); })) f |= kOvRanged;
        if (std::any_of(t.abilities.begin(), t.abilities.end(), [](const auto& a) { return a.aura; })) f |= kOvAura;
        const bool base = rules_->buildRadius > 0 && t.structure && t.extendsBase;
        kinds_.push_back({t.tags, base ? float(rules_->buildRadius) + float(t.radius.toDouble()) : -1.0f, int32_t(f)});
    }
    words_ = {};
    words_.list(3);
    words_.list(rules_->resources.size());
    for (const auto& r : rules_->resources) words_.add(std::string_view(r.name));
    words_.list(rules_->resources.size());
    for (const auto& r : rules_->resources) words_.add(std::string_view(r.id));
    words_.list(rules_->types.size());
    for (const UnitType& t : rules_->types) words_.add(std::string_view(t.name));
}

// ------------------------------------------------------------------ frame state

void GameOverlays::prepare(const GameScene& s, double time, const std::vector<uint8_t>* vision, const MapGrid& grid, float zoom) {
    scene_ = &s; grid_ = &grid; vision_ = vision; time_ = time; zoom_ = zoom;
    refresh();
    setThings(tests_.statuses);
    fledge::overlayAround(eyes_, bases_);
    processEvents(s);
}

uint8_t GameOverlays::relation(uint8_t owner) const {
    const bool allied = ctx_.player != 0 && owner != kHostileNeutral && ctx_.sim && ctx_.sim->allied(owner, ctx_.player);
    return uint8_t(fledge::overlayKin(ctx_.player, owner, allied));
}

// The input of the player, the time and the values of the names, as they are now.
void GameOverlays::refresh() {
    fledge::OverlayNow& now = eyes_.now;
    eyes_.kinds = kinds_;
    eyes_.keys = {reinterpret_cast<const uint8_t*>(ctx_.keys), ctx_.keys ? size_t(ctx_.keyCount) : 0};
    now.time = time_; now.zoom = zoom_; now.player = ctx_.player;
    now.place = ctx_.placeType >= 0 && size_t(ctx_.placeType) < kinds_.size() ? ctx_.placeType : -1;
    now.placeTags = now.place >= 0 ? kinds_[size_t(now.place)].tags : 0;
    now.placeAt = ctx_.placeAt; now.placeOk = ctx_.placeOk;
    now.hasCursor = ctx_.hasCursor; now.cursor = ctx_.cursor;
    now.camera = camTarget_;
    now.middle = grid_ ? float3{grid_->w * 0.5f, 0, grid_->h * 0.5f} : float3{};
    now.state = ctx_.over ? 4 : ctx_.paused ? 2 : 1;
    now.kinds = int32_t(kinds_.size()); now.resources = int32_t(rules_->resources.size());
    now.quality = int32_t(quality_);
    shown_.clear();
    if (ctx_.preview && !ctx_.preview->empty())
        for (const OverlayDef& d : set_.defs) shown_.push_back(std::find(ctx_.preview->begin(), ctx_.preview->end(), d.id) != ctx_.preview->end());
    setNames(tests_);
}

double GameOverlays::variable(const std::string& name) const {
    if (!moduleOf(ctx_.sim)) return 0;
    const auto& vars = game::triggerState(ctx_.sim->world()).vars;
    const auto it = vars.find(name);
    return it != vars.end() ? it->second.toDouble() : 0;
}

void GameOverlays::setNames(fledge::OverlayTests& tests) const {
    tests.values.clear();
    for (const auto& [name, isVariable] : tests.names) tests.values.push_back(isVariable ? variable(name) : name == (ctx_.mode ? ctx_.mode : "normal"));
}

void GameOverlays::setThings(bool statuses) {
    using Thing = fledge::OverlayThing;
    eyes_.things.clear(); eyes_.statuses.clear();
    std::array<uint8_t, 256> kin{};
    for (const SceneObject& o : scene_->objects) {
        if (!kin[o.owner]) kin[o.owner] = relation(o.owner);
        Thing t{.pos = o.pos, .hp = o.hp, .build = o.build, .carry = o.carry, .garrison = o.garrison, .kind = o.type < kinds_.size() ? o.type : -1, .owner = o.owner,
                .kin = kin[o.owner]};
        t.bits = (o.moving ? Thing::Moving : 0) | (o.producing ? Thing::Producing : 0) | (o.order ? Thing::Ordered : 0) | (o.hasTarget ? Thing::Aiming : 0) |
                 (o.visible && !o.isProjectile ? Thing::Seen : 0) | (o.selected ? Thing::Selected : 0) | (o.hovered ? Thing::Hovered : 0);
        t.statusesFrom = int32_t(eyes_.statuses.size());
        if (statuses && ctx_.sim && o.entity.valid())
            if (const auto* list = ctx_.sim->world().tryGet<Statuses>(o.entity))
                for (const auto& status : list->list) eyes_.statuses.push_back(int32_t(status.def));
        t.statuses = int32_t(eyes_.statuses.size()) - t.statusesFrom;
        eyes_.things.push_back(t);
    }
}

bool GameOverlays::test(const OvCondition& c, const SceneObject* o) {
    fledge::OverlayTests tests;
    tests.add(c);
    refresh();
    setNames(tests);
    if (scene_) setThings(tests.statuses || tests_.statuses);
    int thing = -1;
    for (size_t i = 0; o && i < scene_->objects.size(); ++i) if (&scene_->objects[i] == o) thing = int(i);
    return fledge::overlayHolds(tests, eyes_, 0, thing);
}

// ------------------------------------------------------------------ events -> popups

void GameOverlays::processEvents(const GameScene& s) {
    fledge::overlayExpire(rows_, time_, popups_, bounties_);
    news_.clear();
    World* const w = ctx_.sim ? &ctx_.sim->world() : nullptr;
    auto tell = [&](const SimEvent& ev, uint32_t salt) {
        fledge::OverlayNews n{.value = ev.value, .subject = ev.subjectKey, .pos = {}, .event = ev.type, .player = ev.player, .owner = ev.player, .salt = int32_t(salt)};
        Vec3 pos = ev.pos;
        if (w && ev.a.valid()) {
            if (auto* ow = w->tryGet<Owner>(ev.a)) n.owner = ow->player;
            if (auto* u = w->tryGet<Unit>(ev.a)) n.kind = u->type;
            if (ev.type != kViewEventOrder && pos.x == Real{} && pos.z == Real{}) if (auto* tr = w->tryGet<Transform>(ev.a)) pos = tr->pos;
        }
        if (ev.subjectType < rules_->types.size()) n.kind = ev.subjectType;
        if (ev.subjectOwner <= UINT8_MAX) n.owner = uint8_t(ev.subjectOwner);
        if (ev.resource < rules_->resources.size()) n.resource = ev.resource;
        n.playerKin = relation(uint8_t(n.player)); n.ownerKin = relation(uint8_t(n.owner));
        n.critical = (ev.flags & kHitCritical) != 0;
        n.pos = toF(pos); n.cellX = int(pos.x.floorInt()); n.cellZ = int(pos.z.floorInt());
        if (ev.type == kEvGathered) if (const auto* amount = carry_.find(ev.a.packed())) n.carried = *amount;
        news_.push_back(n);
    };
    if (s.tick != lastTick_) {
        lastTick_ = s.tick;
        for (size_t i = 0; i < s.events.size(); ++i) tell(s.events[i], s.tick * 977u + uint32_t(i));
    }
    const uint32_t now = uint32_t(time_ * 1000);
    if (ctx_.orders) for (size_t i = 0; i < ctx_.orders->size(); ++i) tell((*ctx_.orders)[i], now + uint32_t(i));
    if (ctx_.pings)
        for (size_t i = 0; i < ctx_.pings->size(); ++i) {
            const OverlayPing& ping = (*ctx_.pings)[i];
            const Vec3 pos{Real::fromRatio(int64_t(ping.pos.x * 256), 256), Real{}, Real::fromRatio(int64_t(ping.pos.z * 256), 256)};
            tell(SimEvent{kOvEventPing, ping.player, kNullEntity, kNullEntity, 0, pos}, now + uint32_t(i));
        }
    fledge::overlayHappened(tests_, eyes_, rows_, parts_, news_, grid_ ? grid_->w : 0, grid_ ? grid_->h : 0, grid_ && ctx_.player ? vision_ : nullptr, shown_, popups_, bounties_);
    carry_.clear();
    for (auto& o : s.objects) if (o.entity.valid() && o.carry > 0) carry_.replace(o.entity.packed(), float(o.carry));
}

// ------------------------------------------------------------------ anchors

// The rectangle of a named area of the map, or of the element itself.
bool GameOverlays::areaOf(const OverlayDef& d, float (&r)[4]) const {
    std::copy(std::begin(d.rect), std::end(d.rect), r);
    if (d.areaName.empty()) return true;
    if (moduleOf(ctx_.sim)) {
        const int at = triggerSet(ctx_.sim->world()).findArea(d.areaName);
        if (at < 0) return false;
        const TrigArea& a = mapZone(ctx_.sim->world(), size_t(at)).bounds;
        const Real from[4] = {a.x, a.z, a.w, a.h};
        for (int i = 0; i < 4; ++i) r[i] = float(from[i].toDouble());
        return true;
    }
    if (!ctx_.areas) return false;
    const Json& a = (*ctx_.areas)[d.areaName];
    if (!a.isArray() || a.size() < 2) return false;
    for (size_t i = 0; i < 4; ++i) r[i] = i < a.size() ? float(i < 2 ? a[i].toDouble() : a[i].toDouble(1)) : 1.0f;
    return true;
}

// Where the unit of `in` goes: its orders, the rest of its way, or the place where new units gather.
void GameOverlays::wayOf(OvAnchor anchor, Entity e, std::vector<float3>& to) const {
    World& w = ctx_.sim->world();
    auto place = [&](Vec3 p, Entity target) {
        if (target.valid()) if (auto* tt = w.tryGet<Transform>(target)) p = tt->pos;
        return p;
    };
    if (anchor == OvAnchor::Orders) {
        if (auto* od = w.tryGet<Orders>(e))
            for (auto& order : od->queue)
                if (const Vec3 p = place(order.point, order.target); p.x != Real{} || p.z != Real{}) to.push_back(toF(p));
    } else if (anchor == OvAnchor::Route) {
        if (auto* mb = w.tryGet<Mobile>(e); mb && mb->moving)
            for (size_t k = mb->pathPos; k < mb->path.size(); ++k) to.push_back(toF(mb->path[k]));
    } else if (auto* pr = w.tryGet<Production>(e); pr && pr->hasRally) to.push_back(toF(place(pr->rally, pr->rallyTarget)));
}

// The places of an element go to spots_, and the ways of units to pathPts_.
bool GameOverlays::gather(const OverlayDef& d, size_t di) {
    spots_.clear();
    pathPts_.clear();
    if (!scene_ || !rules_) return false;
    refresh();
    float area[4];
    const bool known = d.anchor == OvAnchor::Area && areaOf(d, area);
    fledge::overlaySpots(tests_, eyes_, rows_, parts_[di], di, di < shown_.size() && shown_[di], fades_, popups_, scene_->moveMarkers,
                         known ? std::span<const float>(area) : std::span<const float>(), spots_);
    if (d.anchor != OvAnchor::Orders && d.anchor != OvAnchor::Route && d.anchor != OvAnchor::Rally) return !spots_.empty();
    size_t count = 0;
    const size_t most = fledge::overlayMost(d.builtin, int(quality_));
    for (const fledge::OverlaySpot& from : spots_) {
        const Entity e = scene_->objects[size_t(from.thing)].entity;
        if (count >= most || !ctx_.sim || !e.valid() || !ctx_.sim->world().alive(e)) continue;
        fledge::OverlaySpot in = from;
        in.wayFrom = int32_t(pathPts_.size());
        pathPts_.push_back(in.pos);
        wayOf(d.anchor, e, pathPts_);
        in.way = int32_t(pathPts_.size()) - in.wayFrom;
        if (in.way >= 2) spots_[count++] = in;
        else pathPts_.resize(size_t(in.wayFrom));
    }
    spots_.resize(count);
    return count > 0;
}

float GameOverlays::valueOf(const OverlayDef& d, const SceneObject& o) const {
    const UnitType& t = rules_->types[o.type];
    World* w = ctx_.sim ? &ctx_.sim->world() : nullptr;
    switch (d.value) {
    case OvValue::Hp: return o.hp;
    case OvValue::Build: return o.build;
    case OvValue::Garrison: return t.garrisonMax > 0 && o.garrison >= 0 ? float(o.garrison) / float(t.garrisonMax) : 0;
    case OvValue::Energy:
        if (w && o.entity.valid() && t.maxEnergy > Real{}) if (auto* u = w->tryGet<Unit>(o.entity)) return float((u->energy / t.maxEnergy).toDouble());
        return 0;
    case OvValue::Production:
        if (w && o.entity.valid()) if (auto* pr = w->tryGet<Production>(o.entity); pr && !pr->queue.empty()) return float(pr->queue.front().progress.toDouble());
        return 0;
    case OvValue::Carry: {
        float cap = 0;
        for (auto& g : t.gathers) cap = std::max(cap, float(g.carry.toDouble()));
        return cap > 0 ? o.carry / cap : 0;
    }
    case OvValue::Capture:
        if (w && o.entity.valid()) if (auto* cp = w->tryGet<Capture>(o.entity)) return float(cp->progress.toDouble());
        return 0;
    }
    return 0;
}

std::string GameOverlays::format(const OverlayDef& d, const fledge::OverlaySpot& in) const {
    const SceneObject* o = in.thing >= 0 && scene_ ? &scene_->objects[size_t(in.thing)] : nullptr;
    const fledge::OverlayPopup* p = in.popup >= 0 ? &popups_[size_t(in.popup)] : nullptr;
    fledge::OverlayFacts f{.selected = int32_t(eyes_.selected.size()), .owner = in.owner, .player = ctx_.player, .kind = in.kind};
    if (size_t(in.kind) < rules_->types.size()) f.mostHp = rules_->types[size_t(in.kind)].maxHp.toDouble();
    if (o) {
        f.thing = true;
        f.hp = o->hp; f.garrison = o->garrison; f.build = o->build * 100; f.carry = o->carry; f.resource = o->carryRes;
        if (ctx_.sim && o->entity.valid()) if (auto* u = ctx_.sim->world().tryGet<Unit>(o->entity)) f.live = true, f.energy = u->energy.toDouble();
    }
    std::span<const fledge::OverlayBounty> gifts;
    if (p) {
        f.event = p->event; f.value = p->value; f.amount = p->amount; f.resource = p->resource; f.critical = p->critical;
        const auto of = std::equal_range(bounties_.begin(), bounties_.end(), fledge::OverlayBounty{.popup = in.popup}, [](const auto& a, const auto& b) { return a.popup < b.popup; });
        gifts = {of.first, of.second};
    }
    return fledge::overlaySaid(d.text, f, words_, gifts, [&](const std::string& name) { return variable(name); });
}

} // namespace nemi::game

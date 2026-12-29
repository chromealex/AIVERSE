// Calls of scene_lights.fdg: lamps of types and maps, day and night, clouds and storms. No GPU and no view: linked into nemi_tests.
#include "engine/view/game/GameLights.h"
#include "engine/game/AbilityData.h"
#include "DocumentRows.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace nemi::game {
using namespace fledge::detail;

namespace {
constexpr bool kFixed = std::is_same_v<Real, Fixed>;
template <class T> Items one(const T& x) { return items(std::span<const T, 1>(&x, 1)); }
// A row of Fledge in the struct that has the same fields.
template <class To, class From> To same(const From& from) {
    static_assert(sizeof(To) == sizeof(From) && std::is_trivially_copyable_v<To>);
    To to;
    std::memcpy(static_cast<void*>(&to), &from, sizeof(To));
    return to;
}
template <class To, class Rows> std::vector<To> all(const Rows& rows) {
    static_assert(sizeof(To) == sizeof(*rows.ptr) && std::is_trivially_copyable_v<To>);
    std::vector<To> to(size_t(rows.len));
    if (!to.empty()) std::memcpy(static_cast<void*>(to.data()), rows.ptr, to.size() * sizeof(To));
    return to;
}
static_assert(int(EffectKind::Damage) == 0 && int(EffectKind::Blink) == 5 && int(EffectKind::Status) == 6 && int(EffectKind::Teleport) == 9 &&
              int(EffectKind::EnergyBurn) == 11 && int(EffectKind::Kill) == 13 && int(EffectKind::Area) == 14 && int(EffectKind::Cast) == 17);
// The renderer's light begins with the fields of a lamp.
static_assert(offsetof(render::PointLight, dir) == offsetof(::Lamp, dir) && offsetof(render::PointLight, rank) == offsetof(::Lamp, rank));
render::PointLight lightOf(const ::Lamp& lamp) {
    render::PointLight l;
    std::memcpy(static_cast<void*>(&l), &lamp, sizeof lamp);
    return l;
}
float fromOutside(const char* name) {
    const char* said = std::getenv(name);
    return said ? float(std::atof(said)) : std::numeric_limits<float>::quiet_NaN();
}
} // namespace

void GameLights::init(const Rules& rules) {
    rules_ = &rules;
    active_.clear();
    const size_t count = rules.types.size();
    std::vector<::LitType> facts(count);
    std::vector<fl_str> names;
    std::vector<int32_t> counts;
    std::vector<::AbilityEffect> effects;
    DocumentRows doc;
    doc.rows.list(count);
    for (size_t i = 0; i < count; ++i) {
        const UnitType& t = rules.types[i];
        ::LitType& f = facts[i];
        f.structure = t.structure;
        f.box = t.structure && t.resourceNode < 0 && t.footprintW * t.footprintH > 1;
        for (const WeaponDef& w : t.weapons) {
            f.ranged |= w.projectileSpeed > Real{} || w.range > Real::fromInt(2);
            f.splash |= w.splash > Real{};
        }
        f.size = t.structure ? float(std::max(t.footprintW, t.footprintH)) : 0.0f;
        f.abilities = int32_t(t.abilities.size());
        for (const AbilityDef& a : t.abilities) {
            names.push_back(given(a.id));
            counts.push_back(int32_t(a.effects.size()));
            for (const EffectDef& e : a.effects) effects.push_back({int32_t(e.kind), float(e.radius.toDouble())});
        }
        const size_t object = doc.rows.object();
        for (const char* word : {"light", "contactShadow", "contactShape", "attackLight", "projectileLight", "hitLight", "deathLight", "abilityLights"})
            if (const Json& said = t.view[word]; !said.isNull()) {
                doc.rows.member(object, word);
                doc.rows.add(said);
            }
    }
    std::vector<::TypeLights> rows(count);
    std::vector<Flash> flashes(names.size());
    {
        const ThreadMemory memory;
        typeGlows_ = all<Glow>(nemi_fdg_lights_types(doc.texts(), doc.spots(), items(std::span(facts)), items(std::span(names)), items(std::span(counts)),
                                                     items(std::span(effects)), items(std::span(rows)), items(std::span(flashes)), kFixed));
    }
    types_.assign(count, {});
    auto next = flashes.begin();
    for (size_t i = 0; i < count; ++i) {
        const ::TypeLights& from = rows[i];
        TypeLights& to = types_[i];
        to.glows.assign(typeGlows_.begin() + from.first, typeGlows_.begin() + from.first + from.count);
        to.firstGlow = from.first;
        to.scale = float(rules.types[i].view.getFx("scale", Real::fromInt(1)).toDouble());
        to.contact = from.contact;
        to.contactBox = from.contact_box;
        to.attack = same<Flash>(from.attack);
        to.projectile = same<Flash>(from.projectile);
        to.hit = same<Flash>(from.hit);
        to.death = same<Flash>(from.death);
        to.abilities.assign(next, next + facts[i].abilities);
        next += facts[i].abilities;
    }
    configure(Json{}, Json{});
}

GameLights::Glow GameLights::parseGlow(const Json& j) {
    const DocumentRows doc(j);
    const ThreadMemory memory;
    Glow g;
    nemi_fdg_lights_glow(doc.texts(), doc.spots(), kFixed, one(g));
    return g;
}

float GameLights::glowLevel(const Glow& g, float t, float phase, float hp, bool powered, float night) {
    return nemi_fdg_lights_level(one(g), t, phase, hp, powered, night);
}

render::PointLight GameLights::glowLight(const Glow& g, render::float3 ground, float yaw, float scale, float t, float phase) {
    ::Lamp lamp;
    nemi_fdg_lights_lamp(one(g), {ground.x, ground.y, ground.z}, yaw, scale, t, phase, one(lamp));
    return lightOf(lamp);
}

void GameLights::addLamps(render::LightSystem& to, const std::vector<Glow>& glows, const std::vector<LampPlace>& places, float time, float night, const SkyMood& mood,
                          bool ofMap) {
    if (places.empty()) return;
    static thread_local std::vector<::Lamp> lamps;
    if (lamps.size() < places.size()) lamps.resize(places.size());
    nemi_fdg_lights_lamps(items(std::span(glows)), items(std::span(places)), items(std::span(lamps).first(places.size())), time, night, one(mood), ofMap);
    for (size_t i = 0; i < places.size(); ++i)
        if (lamps[i].key) to.add(lightOf(lamps[i]));
}

World GameLights::parseLightWorld(const Json& lights, size_t limit) {
    World out;
    if (lights.size() == 0) return out;
    const DocumentRows doc(lights);
    const ThreadMemory memory;
    const auto rows = nemi_fdg_lights_of_map(doc.texts(), doc.spots(), int32_t(std::min<size_t>(limit, INT32_MAX)), kFixed);
    for (int64_t i = 0; i < rows.len; ++i) out.add<Light>(out.create(), same<Light>(rows.ptr[i]));
    return out;
}

namespace {
std::vector<GameLights::MapLight> exportLights(const World& world) {
    std::vector<GameLights::MapLight> out;
    world.eachExistingConst<GameLights::Light>([&](Entity, const auto& m) { out.push_back(m); });
    return out;
}
} // namespace

std::vector<GameLights::MapLight> GameLights::parseMapLights(const Json& lights) { return exportLights(parseLightWorld(lights)); }

std::vector<GameLights::MapLight> GameLights::mapLights() const { return mapLights_ ? exportLights(*mapLights_) : std::vector<MapLight>{}; }

void GameLights::configure(const Json& game, const Json& mapBlock) { configure(game, mapBlock, Json{}); }

void GameLights::configure(const Json& game, const Json& map, const Json& lights) {
    mapLights_ = std::make_shared<const World>(parseLightWorld(lights));
    DocumentRows doc;
    doc.rows.list(2);
    doc.rows.add(game);
    doc.rows.add(map);
    const float said[] = {fromOutside("NEMI_CLOUDS"), fromOutside("NEMI_STORM"), fromOutside("NEMI_TIME_OF_DAY"), fromOutside("NEMI_NIGHT")};
    const SkyLight base = now_.haveBase ? base_ : skyLightOf({});
    const ThreadMemory memory;
    preset_ = text(nemi_fdg_lights_rules(doc.texts(), doc.spots(), one(base), items(std::span(said)), kFixed, one(rulesOfSky_)));
}

float GameLights::lightningAt(double seconds, float storm) { return nemi_fdg_lights_lightning(seconds, storm); }

render::float3 GameLights::sunDirection(render::float3 noon, float time) {
    const ::vec3 v = nemi_fdg_lights_sun({noon.x, noon.y, noon.z}, time);
    return {v.x, v.y, v.z};
}

GameLights::SkyLight GameLights::skyLightOf(const render::Lighting& l) {
    return {l.sunDir, l.sunIntensity, l.sunColor, l.skyColor, l.groundColor, l.fogColor, l.fogDensity, l.shadowSoftness, l.zenithColor, l.zenithHeight,
            l.sunGlowColor, l.sunGlow, l.snowCoat, l.tonemap, l.srgbModels, l.skyDome, l.sunDisc};
}

void GameLights::updateSky(render::Lighting& l, double seconds, float cycle) {
    static const SkyLight usual = skyLightOf({});
    SkyLight light[] = {skyLightOf(l), base_, usual};
    nemi_fdg_lights_sky(one(rulesOfSky_), one(now_), items(std::span(light)), one(preview_), seconds, cycle);
    base_ = light[1];
    const SkyLight& now = light[0];
    l.sunDir = now.sunDir;
    l.sunIntensity = now.sunIntensity;
    l.sunColor = now.sun;
    l.skyColor = now.sky;
    l.groundColor = now.ground;
    l.fogColor = now.fog;
    l.fogDensity = now.fogDensity;
    l.shadowSoftness = now.shadowSoftness;
    l.zenithColor = now.zenith;
    l.zenithHeight = now.zenithHeight;
    l.sunGlowColor = now.glow;
    l.sunGlow = now.glowStrength;
    l.tonemap = now.tonemap;
    l.srgbModels = now.srgbModels;
    l.skyDome = now.dome;
    l.sunDisc = now.disc;
}

GameLights::SkyMood GameLights::mood(double seconds, double time, float cycle) const {
    SkyMood m;
    nemi_fdg_lights_mood(one(rulesOfSky_), one(now_), one(preview_), seconds, time, cycle, one(m));
    return m;
}

} // namespace nemi::game

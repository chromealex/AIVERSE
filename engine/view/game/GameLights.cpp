#include "GameLights.h"
#include "GameView.h"
#include "../../game/GameCore.h"

#include <algorithm>
#include <cmath>

namespace nemi::game {

using namespace render;

namespace {
float3 toF(const Vec3& v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }
} // namespace

void GameLights::consumeEvents(const GameScene& s, double time, const std::vector<uint8_t>* vision, const MapGrid& grid, const GameView& view) {
    if (s.tick == lastTick_) return; // the scene is rebuilt every frame, events change once per tick
    lastTick_ = s.tick;
    if (s.events.empty() || !rulesOfSky_.combatFlashes) return;   // particle effects with "light" modules light combat instead
    const EventObjects objects(s.objects, EventObjects::Duplicate::Last);
    auto type = [&](Entity e) -> int {
        const auto* object = objects.find(e.packed());
        return object ? int(object->type) : -1;
    };
    auto seen = [&](float3 p) {
        if (!vision || vision->empty()) return true;
        int x = int(std::floor(p.x)), y = int(std::floor(p.z));
        return grid.inside(x, y) && (*vision)[size_t(grid.index(x, y))] == 2;
    };
    auto spawn = [&](const Flash& f, float3 p, float height) {
        if (!f.on || f.radius <= 0 || !seen(p)) return;
        p.y = view.heightAt(grid, p.x, p.z) + height;
        active_.spawn({p, f.color, f.radius, f.intensity, float(time), std::max(f.time, 0.03f), std::max(f.halo, 0.0f)});
    };
    for (const SimEvent& e : s.events) {
        const float3 p = toF(e.pos);
        switch (weaponCueEventType(e.type, e.flags)) {
        case kEvAttack: if (int t = type(e.a); t >= 0) {
            const auto& weapons=rules_->types[size_t(t)].weapons;
            const bool muzzleFx=std::any_of(weapons.begin(),weapons.end(),[](const auto& w){return !w.attackLight;});
            if(muzzleFx)break;
            float3 at, dir;
            if (view.muzzleOf(e.a, at, dir)) {   // the model's muzzle: the flash lights the gun, not the body
                const Flash& f = types_[size_t(t)].attack;
                if (f.on && f.radius > 0 && seen(at)) active_.spawn({at, f.color, f.radius, f.intensity, float(time), std::max(f.time, 0.03f), std::max(f.halo, 0.0f)});
            } else spawn(types_[size_t(t)].attack,p,0.8f);
        } break;
        case kEvHit:    if (int t = type(e.b); t >= 0) spawn(types_[size_t(t)].hit, p, 0.5f); break;
        case kEvDied:
            if (e.value >= 0 && size_t(e.value) < types_.size()) spawn(types_[size_t(e.value)].death, p, 0.9f);
            break;
        case kEvAbility: {
            const int t = type(e.a);
            const auto* list = t >= 0 ? &types_[size_t(t)].abilities : nullptr;
            if (list && e.value >= 0 && size_t(e.value) < list->size()) spawn((*list)[size_t(e.value)], p, 1.0f);
            else spawn({true, {0.55f, 0.75f, 1.0f}, 3.0f, 2.2f, 0.4f, 0.8f}, p, 1.0f);
            break;
        }
        default: break;
        }
    }
}

void GameLights::addContactShadows(Renderer3D& r, const GameScene& s, const MapGrid& grid, const GameView& view) {
    LightSystem& ls = r.lights;
    if (!ls.contactShadows()) return;
    // Real sun shadows already ground the units on Medium/High; without them (Off/Low) a soft blob
    // does that job. Buildings always get an AO skirt: shadow maps don't give ambient occlusion.
    const ShadowQuality sq = r.shadowQuality();
    const float unitK = sq == ShadowQuality::Off ? 0.5f : sq == ShadowQuality::Low ? 0.38f : 0.2f;
    const float buildK = sq == ShadowQuality::Off ? 0.45f : 0.3f;
    for (const SceneObject& o : s.objects) {
        if (!o.visible || o.isProjectile || o.type >= types_.size()) continue;
        const UnitType& t = rules_->types[o.type];
        if (t.layer & kLayerAir) continue; // flyers have their own height blob
        if (view.isSprite(o.type)) continue; // sprites: projected blobs / cast shadows (Rts2DView); a flat decal would z-fight on slopes
        const float c = types_[o.type].contact;
        if (c == 0) continue;
        const float scale = types_[o.type].scale;
        const float3 g{o.pos.x, view.heightAt(grid, o.pos.x, o.pos.z), o.pos.z};
        if (t.structure) {
            const float k = (c < 0 ? buildK : c) * std::clamp(o.build, 0.3f, 1.0f);
            const bool box = types_[o.type].contactBox;
            const float pad = box ? 0.35f : 0.55f;   // an ellipse needs more room to cover the corners
            ls.addContactShadow(g, float(t.footprintW) * 0.5f * scale + pad, float(t.footprintH) * 0.5f * scale + pad, k, box, 0.45f);
        } else {
            const float rad = std::max(float(t.radius.toDouble()) * 1.3f, 0.22f) * scale;
            ls.addContactShadow(g, rad, rad, c < 0 ? unitK : c);
        }
    }
}

void GameLights::draw(Renderer3D& r, const GameScene& s, double time, const std::vector<uint8_t>* vision, const MapGrid& grid, const GameView& view) {
    if (types_.empty()) return;
    updateSky(r.lighting, s.seconds, s.cycle);
    LightSystem& ls = r.lights;
    addContactShadows(r, s, grid, view);
    const SkyMood m = mood(s.seconds, time, s.cycle);
    ls.setNightGlow(m.nightGlow);
    ls.setWaterReflections(rulesOfSky_.waterReflections);
    ls.setUnlitTint(m.tint);   // 2D sprites; the lit 3D scene gets this from the sun / sky
    ls.setClouds(m.cover, m.cloudStrength, m.cloudScale, m.driftX, m.driftZ);
    if (ls.quality() == LightQuality::Off) { active_.clear(); lastTick_ = s.tick; return; }
    consumeEvents(s, time, vision, grid, view);
    const float tt = float(time);
    const float night = std::max(now_.night, now_.dusk);
    places_.clear();
    for (size_t oi = 0; oi < s.objects.size(); ++oi) {
        const SceneObject& o = s.objects[oi];
        if (!o.visible) continue;
        if (o.isProjectile) {
            if (o.firerType >= types_.size()) continue;
            const Flash& f = types_[o.firerType].projectile;
            if (!f.on) continue;
            float3 point = o.pos;
            view.projectileDrawPoint(o.entity, point);
            PointLight l{point, f.radius, f.color, f.intensity, 0.5f};
            l.halo = std::max(f.halo, 0.0f);
            l.haloAlpha = 0.8f;
            ls.add(l);
            continue;
        }
        if (o.type >= types_.size()) continue;
        const TypeLights& L = types_[o.type];
        if (L.glows.empty()) continue;
        const UnitType& t = rules_->types[o.type];
        const float3 ground{o.pos.x, view.heightAt(grid, o.pos.x, o.pos.z) + ((t.layer & kLayerAir) ? 2.4f : 0.0f), o.pos.z};
        const float yaw = std::atan2(o.facing.z, o.facing.x), ph = o.pos.x * 1.7f + o.pos.z * 2.3f;
        const uint32_t base = (o.entity.valid() ? o.entity.index : uint32_t(oi)) * 8u + 1u;   // stable per object
        for (size_t gi = 0; gi < L.glows.size(); ++gi) {
            const Glow& g = L.glows[gi];
            if (o.build < 1.0f && !g.whileBuilding) continue;
            places_.push_back({ground, yaw, L.scale, ph, float(gi), o.hp, L.firstGlow + int32_t(gi), !o.unpowered, base + uint32_t(gi), 0});
        }
    }
    addLamps(ls, typeGlows_, places_, tt, night, m, false);
    places_.clear();
    mapGlows_.clear();
    uint32_t nextKey = 0x40000000u;
    if (mapLights_) mapLights_->eachExistingConst<Light>([&](Entity, const Light& l) {
        const auto key = nextKey++;
        if (vision && !vision->empty()) {
            int x = int(std::floor(l.x)), y = int(std::floor(l.z));
            if (!grid.inside(x, y) || (*vision)[size_t(grid.index(x, y))] == 0) return;
        }
        const bool dark = l.bake == 2 && r.bakedActive();   // in the lightmap already (agent-lightbake)
        places_.push_back({{l.x, view.heightAt(grid, l.x, l.z), l.z}, 0, 1, l.x * 1.7f + l.z * 2.3f, 0, 1, int32_t(mapGlows_.size()), 1, key, dark});
        mapGlows_.push_back(l);
    });
    addLamps(ls, mapGlows_, places_, tt, night, m, true);
    active_.emit(float(time), [&](const PointLight& light) { ls.add(light); });
}

} // namespace nemi::game

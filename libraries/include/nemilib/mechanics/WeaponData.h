#pragma once
#include "engine/mechanics/Namespace.h"
// Validated data for Ballistics.h / WeaponMods.h: generated-settings adapters (milli-units -> Fixed)
// and a JSON reader for material tables, weapon frames and attachments with path-qualified errors.
#include "engine/gameplay/Configuration.h"
#include "Ballistics.h"
#include "WeaponMods.h"
#include "engine/data/fledge/RuleRows.h"
namespace nemi::lib::mechanics {
inline Real weaponMilli(int64_t value){return Real::fromRatio(value,1000);}
inline PenetrationConfig penetrationConfig(const gameplay::GameplaySettings& s){const auto& p=s.penetration;return {weaponMilli(p.powerMilli),weaponMilli(p.minDamageMilli),weaponMilli(p.minSpeedMilli),uint32_t(p.maxLayers)};}
inline ExplosionConfig explosionConfig(const gameplay::GameplaySettings& s){const auto& p=s.explosion;return {weaponMilli(p.innerRadiusMilli),weaponMilli(p.outerRadiusMilli),weaponMilli(p.damageMilli),weaponMilli(p.edgeScaleMilli),weaponMilli(p.impulseMilli),uint32_t(p.maxTargets)};}
// ammoFeed.kind: 0 magazine, 1 belt, 2 perShell, 3 energy.
inline FeedConfig feedConfig(const gameplay::GameplaySettings& s){
    const auto& p=s.ammoFeed;
    return {FeedKind(uint8_t(p.kind)),uint32_t(p.capacity),uint32_t(p.ammoPerShot),uint32_t(p.intervalTicks),uint32_t(p.reloadTicks),uint32_t(p.emptyReloadTicks),uint32_t(p.reloadStartTicks),
        uint32_t(p.shellTicks),uint32_t(p.spinupTicks),uint32_t(p.heatPerShot),uint32_t(p.heatCapacity),uint32_t(p.coolPerTick),uint32_t(p.overheatTicks),uint32_t(p.recoverHeat),p.autoReload,p.interruptible};
}
// `tiers` evenly spaced thresholds from minTicks to maxTicks with scales from minScale to maxScale.
inline ChargeConfig chargeConfig(const gameplay::GameplaySettings& s){
    const auto& p=s.charge;ChargeConfig c{uint32_t(p.minTicks),uint32_t(p.maxTicks),uint32_t(p.autoReleaseTicks),p.fireBelowMin,weaponMilli(p.minScaleMilli),{}};
    if(p.tiers==1)c.tiers.push_back({uint32_t(p.maxTicks),weaponMilli(p.maxScaleMilli)});
    for(int64_t i=0;p.tiers>1&&i<p.tiers;++i)c.tiers.push_back({uint32_t(p.minTicks+(p.maxTicks-p.minTicks)*i/(p.tiers-1)),weaponMilli(p.minScaleMilli+(p.maxScaleMilli-p.minScaleMilli)*i/(p.tiers-1))});
    return c;
}
inline AimConfig aimConfig(const gameplay::GameplaySettings& s){const auto& p=s.aimSolver;return {uint32_t(p.maxIterations),weaponMilli(p.toleranceMilli),p.preferHigh};}
// Cross-field rules the generated per-field ranges cannot express. Empty means every adapter is valid.
inline std::vector<std::string> weaponSettingsErrors(const gameplay::GameplaySettings& s){
    std::vector<std::string> e;const auto& f=s.ammoFeed;const auto& c=s.charge;
    bool magazine=f.kind==0||f.kind==2;
    if(magazine&&(f.capacity<1||f.ammoPerShot<1||f.ammoPerShot>f.capacity))e.push_back("ammoFeed.ammoPerShot: must be 1..capacity for magazine and perShell feeds");
    if(f.kind==2&&f.shellTicks<1)e.push_back("ammoFeed.shellTicks: perShell feeds need at least 1 tick per shell");
    if(f.kind==1&&f.ammoPerShot<1)e.push_back("ammoFeed.ammoPerShot: belt feeds draw at least 1 round per shot");
    if(f.heatPerShot&&f.recoverHeat>=f.heatCapacity)e.push_back("ammoFeed.recoverHeat: must be below heatCapacity when heatPerShot > 0");
    if(c.autoReleaseTicks&&c.autoReleaseTicks<std::max<int64_t>(c.minTicks,1))e.push_back("charge.autoReleaseTicks: must be 0 or at least minTicks");
    if(c.tiers>1&&c.maxTicks-c.minTicks<c.tiers-1)e.push_back("charge.tiers: maxTicks - minTicks must be at least tiers - 1");
    if(e.empty()&&(!valid(penetrationConfig(s))||!valid(explosionConfig(s))||!valid(feedConfig(s))||!valid(chargeConfig(s))||!valid(aimConfig(s))))e.push_back("weapon settings: invalid combination");
    return e;
}

struct WeaponDefinitions {MaterialTable materials;WeaponFrame frame;AttachmentSet attachments;};
// {"materials":[{id,resistanceMilli,damageFalloffMilli,velocityFalloffMilli,minThicknessMilli,impenetrable}],
//  "frame":{"slots":[ids],"stats":[{id,baseMilli,minimumMilli,maximumMilli}]},
//  "attachments":[{id,slot,modifiers:[{stat,op:"add"|"mul",valueMilli}]}]}. All sections optional;
// attachments require a frame. Throws JsonError("weapons.<path>: ...") on the first problem.
inline WeaponDefinitions readWeaponDefinitions(const Json& j){
    fledge::RuleRows in(j,fledge::RuleFile::Weapons);WeaponDefinitions d;
    in.each([&]{
        PenetrationMaterial m{};in(m.id);in.milli(m.resistance,m.damageFalloff,m.velocityFalloff,m.minThickness);in(m.impenetrable);d.materials.emplace(m.id,m);
    });
    const bool framed=in.next()!=0;
    if(framed){
        in(d.frame.slots);
        in.each([&]{const auto id=in.next();StatLimit s{};in.milli(s.base,s.minimum,s.maximum);d.frame.stats.emplace(id,s);});
    }
    in.each([&]{
        AttachmentDef a{};in(a.id,a.slot);in.list(a.modifiers,[&](StatModifier& m){in(m.stat,m.op);in.milli(m.value);});d.attachments.emplace(a.id,std::move(a));
    });
    if(!valid(d.materials)||(framed&&!valid(d.frame,d.attachments)))throw JsonError("weapons: invalid definitions");
    return d;
}
}

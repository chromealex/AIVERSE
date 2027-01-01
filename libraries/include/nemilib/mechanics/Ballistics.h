#pragma once
#include "engine/mechanics/Namespace.h"
// Penetration through material layers, radial explosions and ballistic launch/lead solving.
// Composes Weapons.h; damage, health, impulses and ownership stay with the authoritative owner.
// All functions are pure (no hidden state): call them from the owning tick/handler with integer
// ticks and Fixed values. Invalid inputs return std::nullopt without invoking callbacks.
// The rules are in engine/fledge/shots.fdg.
#include "engine/fledge/InPlace.h"
#include "engine/fledge/SmallRows.h"
#include "engine/mechanics/Weapons.h"
#include "engine/mechanics/fledge/Shots.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>
namespace nemi::lib::mechanics {
inline bool weaponBounded(Vec3 p,Real maximum){return fxAbs(p.x)<=maximum&&fxAbs(p.y)<=maximum&&fxAbs(p.z)<=maximum;}

// ---- Penetration ---------------------------------------------------------------------------
// Power is an abstract penetration budget; a layer costs resistance * thickness. Damage and speed
// lose `falloff * thickness` of their current value per layer (multiplicative, floored at zero).
// minThickness lets zero-thickness sheets (triangles) still cost power.
struct PenetrationMaterial {int64_t id=0;Real resistance=1_fx,damageFalloff{},velocityFalloff{},minThickness{};bool impenetrable=false;};
using MaterialTable=std::map<int64_t,PenetrationMaterial>;
struct PenetrationConfig {Real power=1_fx,minDamage{},minSpeed{};uint32_t maxLayers=4;};
// One geometric layer in path order: entry is the fraction of the traced segment.
struct PenetrationLayer {uint32_t collider=0;int64_t material=0;Real entry{},thickness{};Vec3 point{},normal{};};
enum class PenetrationStop:uint8_t {None,Material,Power,Damage,Speed,MaxLayers};
// damageIn is the damage the layer's occupant receives; damageOut/speedOut leave the layer.
struct PenetrationOutcome {uint32_t collider=0;int64_t material=0;Real thickness{},damageIn{},damageOut{},speedOut{},powerOut{};bool passed=false;};
struct PenetrationResult {std::vector<PenetrationOutcome> layers;Real damage{},speed{},power{};PenetrationStop stop=PenetrationStop::None;};

namespace shotDetail {
using Three=std::span<const Real,3>;
static_assert(sizeof(Vec3)==3*sizeof(Real));
inline Three three(const Vec3& v){return fledge::inPlace<const Real,3>(v);}
static_assert(offsetof(PenetrationMaterial,resistance)==8&&offsetof(PenetrationMaterial,minThickness)==8+3*sizeof(Real));
using Rows=fledge::SmallRows<320>;
inline std::span<Real> numbers(Rows& rows,std::size_t n){static_assert(sizeof(Real)==8);return {reinterpret_cast<Real*>(rows.row(n).data()),n};}
struct Table {std::span<const int64_t> ids;std::span<const Real> numbers;};
inline Table put(Rows& rows,const MaterialTable& t){
    const auto ids=rows.row(2*t.size());const auto all=numbers(rows,4*t.size());auto* w=ids.data();auto* n=all.data();
    for(const auto& [id,m]:t){fledge::rowWrite(w,id==m.id?id:0,m.impenetrable);fledge::rowWrite(n,m.resistance,m.damageFalloff,m.velocityFalloff,m.minThickness);}
    return {ids,all};
}
}
inline bool valid(const PenetrationMaterial& m){return fledge::soundShotMaterial<Real>(m.id,fledge::inPlace<const Real,4>(m.resistance));}
inline bool valid(const MaterialTable& t){shotDetail::Rows rows;const auto all=shotDetail::put(rows,t);return fledge::soundShotMaterials<Real>(all.ids,all.numbers);}
inline bool valid(const PenetrationConfig& c){return fledge::soundShot<Real>(fledge::inPlace<const Real,3>(c.power),c.maxLayers);}

// Collects every collider crossed by the segment (box entry/exit via two swept casts), ordered by
// (entry, collider id). materialOf(colliderId)->int64_t maps colliders to the project's table.
// Overlapping colliders are separate layers. At most maxRecords layers are returned.
template<class MaterialOf>
std::optional<std::vector<PenetrationLayer>> traceLayers(const world::SpatialWorld& world,Vec3 start,Vec3 delta,MaterialOf materialOf,uint32_t maxRecords=64){
    if(!weaponBounded(start,100000_fx)||!weaponBounded(delta,100000_fx)||maxRecords==0||maxRecords>256)return {};
    std::vector<PenetrationLayer> layers;auto end=start+delta;auto length=delta.length();if(length==Real{})return layers;
    world::Bounds swept{{fxMin(start.x,end.x),fxMin(start.y,end.y),fxMin(start.z,end.z)},{fxMax(start.x,end.x),fxMax(start.y,end.y),fxMax(start.z,end.z)}};
    for(auto id:world.query(swept)){
        auto in=world.castCollider(id,start,delta);if(!in.hit)continue;
        auto out=world.castCollider(id,end,Vec3{}-delta);auto exit=out.hit?1_fx-out.fraction:1_fx;
        auto thickness=fxMax((exit-in.fraction)*length,Real{});
        layers.push_back({id,int64_t(materialOf(id)),in.fraction,thickness,start+delta*in.fraction,in.normal});
    }
    std::sort(layers.begin(),layers.end(),[](const auto& a,const auto& b){return a.entry!=b.entry?a.entry<b.entry:a.collider<b.collider;});
    if(layers.size()>maxRecords)layers.resize(maxRecords);
    return layers;
}
// Unknown or impenetrable materials stop the shot inside that layer. maxLayers bounds entered layers.
inline std::optional<PenetrationResult> resolvePenetration(const MaterialTable& table,const PenetrationConfig& c,const std::vector<PenetrationLayer>& layers,Real damage,Real speed){
    const auto n=layers.size();if(n>256)return {};
    shotDetail::Rows rows;const auto all=shotDetail::put(rows,table);const auto of=rows.row(n);const auto places=shotDetail::numbers(rows,2*n),out=shotDetail::numbers(rows,5*n);
    auto* w=of.data();auto* p=places.data();for(const auto& l:layers){*w++=l.material;fledge::rowWrite(p,l.entry,l.thickness);}
    std::array<Real,3> shot{damage,speed};std::array<int32_t,257> told;
    const auto many=fledge::shotThrough<Real>(all.ids,all.numbers,fledge::inPlace<const Real,3>(c.power),c.maxLayers,of,places,shot,out,std::span(told).first(n+1));if(many<0)return {};
    std::optional<PenetrationResult> report;auto& r=report.emplace();r.damage=shot[0];r.speed=shot[1];r.power=shot[2];r.stop=PenetrationStop(told[0]);r.layers.reserve(std::size_t(many));
    for(std::size_t i=0;i<std::size_t(many);++i)r.layers.push_back({layers[i].collider,layers[i].material,out[5*i],out[5*i+1],out[5*i+2],out[5*i+3],out[5*i+4],told[i+1]!=0});
    return report;
}

// ---- Explosions ----------------------------------------------------------------------------
// Full effect inside innerRadius, linear falloff to edgeScale at outerRadius, nothing beyond.
// Distance is measured to the target's bounding sphere surface (radius), floored at zero.
struct ExplosionConfig {Real innerRadius=1_fx,outerRadius=5_fx,damage=100_fx,edgeScale{},impulse{};uint32_t maxTargets=64;};
struct ExplosionTarget {int64_t id=0;Vec3 position{};Real radius{};};
struct ExplosionHit {int64_t id=0;Real distance{},falloff{},exposure{},damage{},impulse{};Vec3 direction{};};
inline bool valid(const ExplosionConfig& c){return fledge::soundBlast<Real>(fledge::inPlace<const Real,5>(c.innerRadius),c.maxTargets);}
inline Real explosionFalloff(const ExplosionConfig& c,Real distance){return fledge::blastFelt<Real>(fledge::inPlace<const Real,5>(c.innerRadius),distance);}
// exposure(const ExplosionTarget&)->Fixed is the owner's LOS/cover query: 1 visible, 0 occluded,
// values are clamped to [0,1]. It is called once per in-range target in (distance, id) order,
// stops after maxTargets exposed hits, and is never called for out-of-range targets.
// Fully occluded targets are omitted. Hits are returned in the same deterministic order.
template<class Exposure>
std::optional<std::vector<ExplosionHit>> resolveExplosion(const ExplosionConfig& c,Vec3 center,const std::vector<ExplosionTarget>& targets,Exposure exposure){
    if(targets.size()>65536)return {};
    static_assert(sizeof(ExplosionTarget)==40&&offsetof(ExplosionTarget,position)==8&&offsetof(ExplosionTarget,radius)==32&&sizeof(ExplosionHit)==72&&offsetof(ExplosionHit,distance)==8&&offsetof(ExplosionHit,direction)==48);
    std::optional<std::vector<ExplosionHit>> report;auto& hits=report.emplace(std::min<std::size_t>(targets.size(),std::min(c.maxTargets,4096u)));
    struct Asked {const std::vector<ExplosionTarget>& targets;Exposure& exposure;} asked{targets,exposure};
    const auto many=fledge::blastHits<Real>(fledge::inPlace<const Real,5>(c.innerRadius),c.maxTargets,shotDetail::three(center),{reinterpret_cast<const int64_t*>(targets.data()),5*targets.size()},
        [](void* world,int32_t i){auto& a=*static_cast<Asked*>(world);return Real(a.exposure(a.targets[std::size_t(i)]));},&asked,{reinterpret_cast<int64_t*>(hits.data()),9*hits.size()});
    if(many<0)return {};
    hits.resize(std::size_t(many));return report;
}

// ---- Ballistic aiming ----------------------------------------------------------------------
// Gravity pulls along -Y (as ProjectileConfig). The solver works with flight time T: for
// u=T*T, (g^2/4)u^2 + (h*g - v^2)u + |delta|^2 = 0. Velocity is then (delta + up*g*u/2)/T, so the
// analytic trajectory passes through the target exactly up to Fixed rounding and |velocity| ~= speed.
struct LaunchSolution {Vec3 velocity{};Real elevation{},time{};}; // elevation in turns above the horizon
struct LaunchSolutions {uint32_t count=0;LaunchSolution low{},high{};};    // count==1 -> high==low
static_assert(sizeof(LaunchSolution)==5*sizeof(Real));
inline constexpr Real kMaxFlightTime=10000_fx;
inline LaunchSolution launchFrom(Vec3 delta,Real gravity,Real u){
    LaunchSolution out;fledge::throwOf<Real>(shotDetail::three(delta),gravity,u,fledge::inPlace<Real,5>(out.velocity));return out;
}
// speed in (0,1000], gravity in [0,1000], |delta| components <= 100000. No solution -> count 0.
inline std::optional<LaunchSolutions> solveLaunch(Vec3 delta,Real speed,Real gravity){
    LaunchSolutions r;const auto many=fledge::throwsTo<Real>(shotDetail::three(delta),speed,gravity,fledge::inPlace<Real,10>(r.low.velocity));
    if(many<0)return {};
    r.count=uint32_t(many);return r;
}
struct AimConfig {uint32_t maxIterations=8;Real tolerance=Real::fromRatio(1,100);bool preferHigh=false;}; // tolerance in seconds
struct InterceptSolution {bool found=false,converged=false;uint32_t iterations=0;Vec3 aimPoint{};LaunchSolution launch{};};
static_assert(offsetof(InterceptSolution,launch)==offsetof(InterceptSolution,aimPoint)+3*sizeof(Real));
inline bool valid(const AimConfig& c){return fledge::soundLead<Real>(c.maxIterations,c.tolerance);}
// Fixed-point lead iteration for a constant-velocity target, bounded by maxIterations solves.
// converged==true when consecutive flight times differ by <= tolerance (or the target is static).
inline std::optional<InterceptSolution> solveIntercept(const AimConfig& c,Vec3 origin,Vec3 target,Vec3 targetVelocity,Real speed,Real gravity){
    const std::array<Real,9> places{origin.x,origin.y,origin.z,target.x,target.y,target.z,targetVelocity.x,targetVelocity.y,targetVelocity.z};
    InterceptSolution r;const auto done=fledge::leadTo<Real>(c.maxIterations,c.tolerance,c.preferHigh,places,speed,gravity,fledge::inPlace<Real,8>(r.aimPoint));if(done<0)return {};
    r.found=done>=128;r.converged=done>=256;r.iterations=uint32_t(done&127);return r;
}
}

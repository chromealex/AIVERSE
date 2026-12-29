#pragma once
#include "engine/mechanics/Namespace.h"
// structure-destruction: destructible structures made of box pieces (walls, floors, pillars, bridges, voxel-free
// buildings from BuildingGen). Area damage with falloff, per-piece health, fracture of a large piece into a grid of
// smaller pieces on its first heavy hit, structural support from anchored pieces through face contacts (unsupported
// pieces collapse), and authoritative debris: each removed piece becomes a debris body integrated with gravity to a
// ground height and put to rest, so every client sees the same debris (replicate DebrisBody records or the state).
// Each step reports the removed collision boxes, the added fracture boxes and one dirty region (union of changed
// boxes) for the owner to update collision, navmesh and visibility. Fixed math; ids ascending; record kind 202.
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include "engine/fledge/Harm.h"
#include "engine/fledge/InPlace.h"
#include "engine/fledge/Perks.h"
#include <array>
#include <cstddef>
#include <cstring>
namespace nemi::lib::mechanics {
struct StructurePiece {int64_t id=0;world::Bounds box{};int64_t health=100,armor=0;bool anchored=false;
    int32_t fractureX=1,fractureY=1,fractureZ=1;int64_t fractureThreshold=0;};   // fracture grid used once when one hit >= threshold (0 = never)
struct StructureConfig {Real gravity=Real::fromRatio(98,10),groundY{},contactTolerance=Real::fromRatio(1,20),debrisRestSpeed=Real::fromRatio(1,2),
    bounce=Real::fromRatio(1,5);uint32_t debrisLifetime=1800;std::size_t maxPieces=8192,maxDebris=2048;
    // Existing callers keep the original support-collapse policy.
    bool collapseUnsupported=true;};
struct DebrisBody {int64_t id=0,piece=0;world::Bounds box{};Vec3 velocity{};uint32_t spawnTick=0;bool resting=false;};
struct StructureState {std::map<int64_t,StructurePiece> pieces;std::map<int64_t,DebrisBody> debris;int64_t nextId=1,nextDebris=1;uint32_t lastTick=0;bool initialized=false;};
struct StructureDamage {int64_t id=0;Vec3 center{};Real radius=1_fx;int64_t amount=0;Vec3 impulse{};};   // falloff: full at centre, 0 at radius
enum class StructureEventKind:uint8_t {Damaged,Fractured,Destroyed,Collapsed,DebrisSpawned,DebrisRested,DebrisExpired};
struct StructureEvent {StructureEventKind kind{};int64_t piece=0,value=0;};
struct StructureReport {std::vector<world::Bounds> removed,added;std::optional<world::Bounds> dirty;std::vector<StructureEvent> events;std::vector<DebrisBody> spawned;
    // Every allocated child, including fragments destroyed in the same tick.
    // Presentation owners use this to preserve material and semantic identity.
    std::vector<std::pair<int64_t,int64_t>> fractureChildren; // child,parent
};

// Fledge works on these in place.
static_assert(sizeof(StructurePiece)==96&&offsetof(StructurePiece,health)==56&&offsetof(StructurePiece,anchored)==72&&offsetof(StructurePiece,fractureX)==76&&offsetof(StructurePiece,fractureThreshold)==88);
static_assert(sizeof(DebrisBody)==96&&offsetof(DebrisBody,velocity)==64&&offsetof(DebrisBody,spawnTick)==88&&offsetof(DebrisBody,resting)==92);
static_assert(sizeof(StructureDamage)==72&&offsetof(StructureDamage,amount)==40);
namespace structureDetail {
inline std::span<const Real,6> numbers(const world::Bounds& b){return fledge::inPlace<const Real,6>(b.min.x);}
template<class T> std::span<T> copied(std::vector<int64_t>& row,const std::map<int64_t,T>& from,bool& named){
    row.resize(from.size()*(sizeof(T)/8));auto* to=reinterpret_cast<T*>(row.data());
    for(const auto& [id,x]:from){named&=id==x.id;std::memcpy(static_cast<void*>(to++),&x,sizeof(T));}
    return {reinterpret_cast<T*>(row.data()),from.size()};
}
inline std::array<Real,5> rules(const StructureConfig& c){return {c.gravity,c.groundY,c.contactTolerance,c.debrisRestSpeed,c.bounce};}
}

inline bool validBox(const world::Bounds& b){return fledge::soundBox<Real>(structureDetail::numbers(b));}
inline bool valid(const StructurePiece& p){return fledge::soundPiece<Real>(fledge::memoryOf(std::span(&p,1)));}
inline bool valid(const StructureConfig& c){return fledge::soundBuildingRules<Real>(structureDetail::rules(c),int64_t(std::min<std::size_t>(c.maxPieces,1)),int64_t(std::min<std::size_t>(c.maxDebris,1)));}
inline bool valid(const StructureState& s){
    fledge::PerkRoom room;bool named=true;const auto pieces=structureDetail::copied(room.row(),s.pieces,named);const auto debris=structureDetail::copied(room.row(),s.debris,named);
    return named&&fledge::soundBuilding<Real>(fledge::memoryOf(pieces),fledge::memoryOf(debris),s.nextId,s.nextDebris);
}
inline bool addPiece(StructureState& s,StructurePiece p){if(p.id==0)p.id=s.nextId;if(!valid(p)||s.pieces.contains(p.id))return false;s.nextId=std::max(s.nextId,p.id+1);s.pieces.emplace(p.id,p);return true;}
// Whether two boxes share a face area, not only an edge.
inline bool touching(const world::Bounds& a,const world::Bounds& b,Real tol){return fledge::boxesTouch<Real>(structureDetail::numbers(a),structureDetail::numbers(b),tol);}
inline Real boxDistance(const world::Bounds& b,Vec3 p){return fledge::boxGap<Real>(structureDetail::numbers(b),fledge::inPlace<const Real,3>(p.x));}
inline void grow(std::optional<world::Bounds>& d,const world::Bounds& b){if(!d){d=b;return;}
    d->min={fxMin(d->min.x,b.min.x),fxMin(d->min.y,b.min.y),fxMin(d->min.z,b.min.z)};d->max={fxMax(d->max.x,b.max.x),fxMax(d->max.y,b.max.y),fxMax(d->max.z,b.max.z)};}
// Generic support traversal: a terminal piece can be supported without
// transmitting support. Contact and load-bearing classification belong to
// the caller; the original all-pieces policy remains the default.
template<class Transmits,class Contact>
inline std::set<int64_t> supportedPieces(const StructureState& s,Real tol,Transmits transmits,Contact contact){
    struct Asked {std::vector<const StructurePiece*> list;Real tol;Contact& contact;};
    Asked asked{{},tol,contact};asked.list.reserve(s.pieces.size());std::vector<uint8_t> sources,marks(s.pieces.size());sources.reserve(s.pieces.size());
    for(const auto& [id,p]:s.pieces){(void)id;asked.list.push_back(&p);const bool on=transmits(p);sources.push_back(uint8_t(on*2+(on&&p.anchored)));}
    fledge::heldPieces(sources,&asked,[](void* at,int32_t a,int32_t b){auto& q=*static_cast<Asked*>(at);return bool(q.contact(*q.list[std::size_t(a)],*q.list[std::size_t(b)],q.tol));},marks);
    std::set<int64_t> out;for(std::size_t i=0;i<marks.size();++i)if(marks[i])out.insert(out.end(),asked.list[i]->id);
    return out;
}
namespace structureDetail {
// 1 for each piece in the order of the ids that has support.
inline std::vector<uint8_t> held(const StructureState& s,Real tol){
    fledge::PerkRoom room;bool named=true;const auto pieces=copied(room.row(),s.pieces,named);std::vector<uint8_t> marks(pieces.size());
    fledge::heldPieces<Real>(fledge::memoryOf(pieces),tol,marks);return marks;
}
}
inline std::set<int64_t> supportedPieces(const StructureState& s,Real tol){
    const auto marks=structureDetail::held(s,tol);std::set<int64_t> out;auto mark=marks.begin();
    for(const auto& [id,p]:s.pieces){(void)p;if(*mark++)out.insert(out.end(),id);}
    return out;
}

namespace structureDetail {
// `fallen` gives the ids of the pieces that have no support.
template<class Fallen>
inline std::optional<StructureReport> step(const StructureConfig& c,StructureState& s,uint32_t tick,Real dt,std::span<const StructureDamage> damage,Fallen fallen){
    std::optional<StructureReport> out;
    if(!valid(c)||!policyDtOk(dt)||!policyTickOk(s.initialized,s.lastTick,tick)||damage.size()>kPolicyMaxCommands)return out;
    fledge::PerkRoom room;bool named=true;auto& rubble=room.row();const auto pieces=copied(room.row(),s.pieces,named);auto debris=copied(rubble,s.debris,named);
    if(!named||!fledge::soundBuilding<Real>(fledge::memoryOf(pieces),fledge::memoryOf(debris),s.nextId,s.nextDebris))return out;
    constexpr auto most=std::uint64_t(1)<<62;auto& told=room.row();
    fledge::strikeBuilding<Real>(fledge::memoryOf(pieces),fledge::memoryOf(damage),{s.nextId,s.nextDebris,int64_t(s.debris.size()),int64_t(std::min<std::uint64_t>(c.maxPieces,most)),int64_t(std::min<std::uint64_t>(c.maxDebris,most))},told);
    if(told.empty())return out;
    auto& r=out.emplace();s.initialized=true;s.lastTick=tick;
    using K=StructureEventKind;
    auto spawn=[&](int64_t piece,const world::Bounds& box,Vec3 impulse){
        const DebrisBody d{s.nextDebris++,piece,box,impulse,tick,false};s.debris.emplace_hint(s.debris.end(),d.id,d);r.spawned.push_back(d);r.events.push_back({K::DebrisSpawned,piece,d.id});
    };
    Vec3 impulse{};world::Bounds last{};
    for(std::size_t i=1;i<told.size();i+=3){
        const auto code=told[i],id=told[i+1],v=told[i+2];
        if(code==20){impulse=damage[std::size_t(id)].impulse;continue;}
        if(code==int64_t(K::DebrisSpawned)){spawn(id,last,impulse);continue;}
        const auto it=s.pieces.find(id);r.events.push_back({K(code),id,v});
        if(code==int64_t(K::Damaged)){it->second.health-=v;continue;}
        const StructurePiece old=it->second;last=old.box;s.pieces.erase(it);r.removed.push_back(old.box);grow(r.dirty,old.box);
        if(code!=int64_t(K::Fractured))continue;
        const std::array<int32_t,3> of{old.fractureX,old.fractureY,old.fractureZ};std::array<int32_t,3> at{};
        for(int64_t k=0;k<v;++k){
            i+=3;StructurePiece q;q.id=told[i+1];q.health=told[i+2];q.armor=old.armor;q.anchored=old.anchored&&at[1]==0;s.nextId=q.id+1;
            fledge::partOfBox<Real>(numbers(old.box),at,of,fledge::inPlace<Real,6>(q.box.min.x));
            for(std::size_t w=0;w<3&&++at[w]==of[w];++w)at[w]=0;
            r.fractureChildren.emplace_back(q.id,id);
            if(q.health>0){s.pieces.emplace_hint(s.pieces.end(),q.id,q);r.added.push_back(q.box);continue;}
            i+=3;r.events.push_back({K::Destroyed,q.id,0});grow(r.dirty,q.box);
            if(i+3<told.size()&&told[i+3]==int64_t(K::DebrisSpawned)){i+=3;spawn(q.id,q.box,impulse);}
        }
    }
    if(c.collapseUnsupported&&!r.removed.empty())for(const auto id:fallen(s,c.contactTolerance,r)){
        const auto it=s.pieces.find(id);const auto box=it->second.box;s.pieces.erase(it);r.removed.push_back(box);grow(r.dirty,box);r.events.push_back({K::Collapsed,id,0});
        if(s.debris.size()<c.maxDebris)spawn(id,box,{});
    }
    if(s.debris.empty())return out;
    if(!r.spawned.empty())debris=copied(rubble,s.debris,named);
    fledge::rubbleFalls<Real>(rules(c),dt,tick,c.debrisLifetime,fledge::memoryOf(debris),told);
    std::size_t i=0;for(auto& [id,d]:s.debris){(void)id;d=debris[i++];}
    const auto rests=std::size_t(told[0]);
    for(i=0;i+1<told.size();++i){
        const auto& d=debris[std::size_t(told[i+1])];r.events.push_back({i<rests?K::DebrisRested:K::DebrisExpired,d.piece,d.id});
        if(i>=rests)s.debris.erase(d.id);
    }
    return out;
}
}
template<class Support>
inline std::optional<StructureReport> stepStructureWithSupport(const StructureConfig& c,StructureState& state,uint32_t tick,Real dt,std::span<const StructureDamage> damage,Support support){
    return structureDetail::step(c,state,tick,dt,damage,[&](const StructureState& s,Real tol,const StructureReport& r){
        const auto keep=support(s,tol,r);std::vector<int64_t> fall;for(const auto& [id,p]:s.pieces){(void)p;if(!keep.contains(id))fall.push_back(id);}return fall;});
}
inline std::optional<StructureReport> stepStructure(const StructureConfig& c,StructureState& state,uint32_t tick,Real dt,std::span<const StructureDamage> damage){
    return structureDetail::step(c,state,tick,dt,damage,[](const StructureState& s,Real tol,const StructureReport&){
        const auto marks=structureDetail::held(s,tol);auto mark=marks.begin();std::vector<int64_t> fall;for(const auto& [id,p]:s.pieces){(void)p;if(!*mark++)fall.push_back(id);}return fall;});
}
inline void io(Archive& a,StructurePiece& p){a(p.id,p.box.min,p.box.max,p.health,p.armor,p.anchored,p.fractureX,p.fractureY,p.fractureZ,p.fractureThreshold);}
inline void io(Archive& a,DebrisBody& d){a(d.id,d.piece,d.box.min,d.box.max,d.velocity,d.spawnTick,d.resting);}
inline void io(Archive& a,StructureState& s){a(s.pieces,s.debris,s.nextId,s.nextDebris,s.lastTick,s.initialized);}
inline uint16_t stateKind(const StructureState&){return 202;}
}

#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: shared types for the kinematic interaction policies (carry/throw, push/pull,
// ropes, doors, moving platforms, breakables). These policies are the authoritative gameplay state:
// Fixed math, integer ticks, ascending-ID order. Collision comes from the owner through a Collision
// object with two pure queries (WorldCollision adapts engine/world SpatialWorld):
//   InteractionHit sweep(Vec3 start,Vec3 delta,Vec3 halfExtent,std::span<const uint32_t> ignore) const;
//   std::vector<uint32_t> overlapping(const world::Bounds& box,std::span<const uint32_t> ignore) const; // ascending ids
// A Box3D world (engine/physics) may render debris from DebrisRequest events; it is presentation-only.
#include "engine/core/Fixed.h"
#include "engine/core/FixedMath.h"
#include "engine/mechanics/fledge/Hands.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr Real kPhysCoordLimit=Real::fromInt(100000),kPhysMaxSpeed=Real::fromInt(1000),kPhysMaxMass=Real::fromInt(100000),
    kPhysMaxExtent=Real::fromInt(1000),kPhysMaxForce=Real::fromInt(10000000);
inline constexpr std::size_t kPhysMaxObjects=4096,kPhysMaxCommands=4096,kPhysMaxWaypoints=256,kPhysMaxSegments=64,kPhysMaxStages=16,
    kPhysMaxDebris=16,kPhysMaxRules=64,kPhysMaxKeys=64;
inline constexpr uint32_t kPhysMaxTicks=1000000,kPhysMaxPhaseTicks=3600;
inline constexpr int64_t kPhysMaxHealth=1000000000000ll;

enum class InteractionEventKind:uint8_t {
    None,
    PickedUp,PickupRefused,Dropped,DroppedBlocked,Thrown,Landed,FlightExpired,         // carry / throw
    PushStarted,PushStopped,PushBlocked,PushResisted,PushArrived,                        // push / pull
    RopeAttached,RopeDetached,RopeBroken,                                                // ropes
    DoorOpening,DoorOpened,DoorClosing,DoorClosed,DoorBlocked,DoorReversed,DoorRefused,DoorUnlocked,DoorLocked, // doors
    PlatformDeparted,PlatformArrived,RiderBoarded,RiderLeft,                            // platforms
    Damaged,DamageIgnored,StageReached,Broken                                            // breakables
};
// value: reason code (refusals), impulse/tension/damage in milli-units, stage id, ...; collider: hit/blocking collider.
struct InteractionEvent {InteractionEventKind kind=InteractionEventKind::None;int64_t object=0,actor=0,value=0;uint32_t collider=0;Vec3 position{};
    bool operator==(const InteractionEvent&)const=default;};
// Reason codes in InteractionEvent::value for PickupRefused / PushResisted / DoorRefused / DamageIgnored.
enum InteractionReason:int64_t {
    ReasonTooHeavy=1,ReasonOutOfReach=2,ReasonBusy=3,ReasonNotThrowable=4,ReasonNotPullable=5,ReasonTooWeak=6,
    ReasonLocked=7,ReasonWrongSide=8,ReasonNoKey=9,ReasonDuplicate=10,ReasonAlreadyBroken=11,ReasonBelowThreshold=12,ReasonImmune=13
};
// What Fledge tells: five words and a place for each event.
inline void physEvents(std::vector<InteractionEvent>& out,const fledge::HandTold<Real>& told){
    out.reserve(told.many);
    for(std::size_t i=0;i<told.many;++i){const int64_t* w=told.words.data()+5*i;const Real* p=told.places.data()+3*i;out.push_back({InteractionEventKind(w[0]),w[1],w[2],w[3],uint32_t(w[4]),{p[0],p[1],p[2]}});}
}
struct InteractionHit {bool hit=false;uint32_t id=0;Real fraction=1_fx;Vec3 normal{};};

inline world::Bounds physBox(Vec3 center,Vec3 half){return {center-half,center+half};}
inline bool physBounded(Vec3 p,Real m=kPhysCoordLimit){return p.x>= -m&&p.x<=m&&p.y>= -m&&p.y<=m&&p.z>= -m&&p.z<=m;}
inline bool physHalf(Vec3 h){return h.x>Real{}&&h.y>Real{}&&h.z>Real{}&&h.x<=kPhysMaxExtent&&h.y<=kPhysMaxExtent&&h.z<=kPhysMaxExtent;}
inline bool physTickOk(bool initialized,uint32_t lastTick,uint32_t tick){return !initialized||tick>lastTick;}
inline bool physDtOk(Real dt){return dt>Real{}&&dt<=1_fx;}
// Touching faces do not overlap (resting bodies are not blocking).
inline bool physStrictOverlap(const world::Bounds& a,const world::Bounds& b){
    return a.min.x<b.max.x&&a.max.x>b.min.x&&a.min.y<b.max.y&&a.max.y>b.min.y&&a.min.z<b.max.z&&a.max.z>b.min.z;
}
inline bool physIgnored(std::span<const uint32_t> ignore,uint32_t id){return id==0||std::find(ignore.begin(),ignore.end(),id)!=ignore.end();}
// yaw in turns around +Y (yaw 0 faces +Z), pitch in turns (positive looks up).
inline Vec3 physForward(Real yaw,Real pitch){auto c=fxCosTurns(pitch);return {fxSinTurns(yaw)*c,fxSinTurns(pitch),fxCosTurns(yaw)*c};}

// Collision adapter over engine/world SpatialWorld boxes (and triangles for sweeps). Deterministic:
// candidates come from the sorted query, ties on equal fraction go to the smaller collider id.
class WorldCollision {
public:
    explicit WorldCollision(const world::SpatialWorld& world):world_(&world){}
    InteractionHit sweep(Vec3 start,Vec3 delta,Vec3 half,std::span<const uint32_t> ignore)const{
        auto end=start+delta;world::Bounds swept{{fxMin(start.x,end.x)-half.x,fxMin(start.y,end.y)-half.y,fxMin(start.z,end.z)-half.z},
            {fxMax(start.x,end.x)+half.x,fxMax(start.y,end.y)+half.y,fxMax(start.z,end.z)+half.z}};
        InteractionHit best;
        for(auto id:world_->query(swept)){
            if(physIgnored(ignore,id))continue;
            auto h=world_->castCollider(id,start,delta,half);
            if(h.hit&&(!best.hit||h.fraction<best.fraction))best={true,h.id?h.id:id,h.fraction,h.normal};
        }
        return best;
    }
    std::vector<uint32_t> overlapping(const world::Bounds& box,std::span<const uint32_t> ignore)const{
        std::vector<uint32_t> out;
        for(auto id:world_->query(box))if(!physIgnored(ignore,id)&&physStrictOverlap(world_->colliders().at(id).bounds,box))out.push_back(id);
        return out;
    }
private:
    const world::SpatialWorld* world_;
};

// The collision of the owner as Fledge asks it (engine/fledge/handling.fdg).
template<class Collision> struct PhysWorld:fledge::HandWorld<Real> {
    explicit PhysWorld(const Collision& c,bool stands=false):collision(&c){this->world=this;this->look=stands?&PhysWorld::standing:&PhysWorld::moving;}
    PhysWorld(const PhysWorld&)=delete;PhysWorld& operator=(const PhysWorld&)=delete;
    const Collision* collision;
private:
    static int64_t moving(void* self,int64_t first,int64_t second){
        auto& w=*static_cast<PhysWorld*>(self);auto& a=w.ask;const uint32_t ignore[2]{uint32_t(first),uint32_t(second)};
        const InteractionHit hit=w.collision->sweep(Vec3{a[0],a[1],a[2]},Vec3{a[3],a[4],a[5]},Vec3{a[6],a[7],a[8]},std::span<const uint32_t>(ignore,second<0?1:2));
        a[9]=hit.fraction;a[10]=hit.normal.x;a[11]=hit.normal.y;a[12]=hit.normal.z;return hit.hit?int64_t(hit.id):-1;
    }
    static int64_t standing(void* self,int64_t first,int64_t){
        auto& w=*static_cast<PhysWorld*>(self);auto& a=w.ask;const uint32_t ignore[1]{uint32_t(first)};
        const auto hits=w.collision->overlapping(world::Bounds{{a[0],a[1],a[2]},{a[3],a[4],a[5]}},ignore);return hits.empty()?0:int64_t(hits.front());
    }
};
using PhysRoom=fledge::HandRoom<Real>;
using PhysPlaces=std::vector<Real>;
// Room for `many` more numbers at the end of a row, to write one after the other.
template<class T> inline T* physEnd(std::vector<T>& out,std::size_t many){const auto from=out.size();out.resize(from+many);return out.data()+from;}
template<class T,class... V> inline void physWrite(T*& to,const V&... v){T* p=to;((*p++=T(v)),...);to=p;}
template<class T,class... V> inline void physAdd(std::vector<T>& out,const V&... v){auto* to=physEnd(out,sizeof...(v));physWrite(to,v...);}
template<class... V> inline void physWriteAt(Real*& to,const V&... v){(physWrite(to,v.x,v.y,v.z),...);}
inline void physPut(PhysPlaces& out,Vec3 v){physAdd(out,v.x,v.y,v.z);}
inline Vec3 physAt(const Real* n){return {n[0],n[1],n[2]};}
template<class T> bool physSortedUnique(const std::vector<T>& v){for(std::size_t i=1;i<v.size();++i)if(!(v[i-1]<v[i]))return false;return true;}
}

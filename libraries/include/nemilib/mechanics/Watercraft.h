#pragma once
#include "engine/mechanics/Namespace.h"
// watercraft: boats, ships and aircraft flight models next to vehicle-controllers (ground vehicles) and NEREID water.
// - Hulls are assembled from blocks (mass, displaced volume, position): assembleHull gives total mass, centre of mass,
//   inertia estimate and buoyancy sample points, so built ships (Stormworks / From the Depths style) and authored boats
//   use the same model. A damaged block can be removed and the hull reassembled.
// - Boat step: each sample point asks the owner for the water surface height and current there (NEREID query); the
//   submerged depth gives buoyancy, water drag acts against the relative velocity, thrust and rudder act at the stern
//   (rudder effect grows with speed), heave/pitch/roll come from the point imbalance with damping. Capsized and sunk
//   states are reported.
// - Aircraft step: lift and drag from angle of attack with a stall curve, control surfaces (elevator, aileron,
//   rudder), thrust, gravity; integrates pitch, roll, yaw and velocity. Arcade aircraft stay in vehicle-controllers.
// Fixed math, fixed dt; record kinds 220 (BoatState) and 221 (AircraftState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Hands.h"
namespace nemi::lib::mechanics {
struct HullBlock {int64_t id=0;Vec3 position{};Real mass=100_fx,volume=Real::fromRatio(1,4);};   // volume in m^3 of displacement
struct Hull {Real mass{};Vec3 centerOfMass{};Real inertia{};std::vector<Vec3> points{};std::vector<Real> pointVolume{};};
// The rules are in engine/fledge/boats.fdg.
inline std::optional<Hull> assembleHull(std::span<const HullBlock> blocks){
    if(blocks.empty()||blocks.size()>4096)return std::nullopt;
    fledge::HandRoom<Real> room;auto &rows=room.places(),&points=room.places();rows.reserve(5*blocks.size());points.resize(4*blocks.size());
    for(const auto& b:blocks)fledge::rowAdd(rows,b.position.x,b.position.y,b.position.z,b.mass,b.volume);
    std::array<Real,5> n{};const int many=fledge::hullOf<Real>(rows,n,points);if(many<0)return std::nullopt;
    Hull h{n[0],{n[1],n[2],n[3]},n[4]};h.points.reserve(many);h.pointVolume.reserve(many);
    for(int i=0;i<many;++i){const Real* p=points.data()+4*i;h.points.push_back({p[0],p[1],p[2]});h.pointVolume.push_back(p[3]);}
    return h;
}
struct BoatConfig {Real waterDensity=1000_fx,gravity=Real::fromRatio(98,10),linearDrag=Real::fromRatio(1,2),quadDrag=Real::fromRatio(1,10),angularDamping=2_fx,
    maxThrust=20000_fx,rudderTurn=Real::fromRatio(3,10),blockHeight=Real::fromRatio(1,2),capsizeRoll=Real::fromRatio(1,4);};
struct BoatState {Vec3 position{},velocity{};Real yaw{},pitch{},roll{},yawRate{},pitchRate{},rollRate{};uint32_t lastTick=0;bool capsized=false,sunk=false,initialized=false;};
struct BoatInput {Real throttle{},rudder{};};                                           // throttle -1..1, rudder -1..1
struct WaterSample {Real surface{};Vec3 current{};};
struct BoatReport {Real submergedMilli{};Vec3 buoyancy{};bool capsized=false,sunk=false;};
inline Vec3 rotateYPR(Vec3 v,Real yaw,Real pitch,Real roll){std::array<Real,6> n{v.x,v.y,v.z,yaw,pitch,roll};fledge::turnedBy<Real>(n);return {n[0],n[1],n[2]};}
// water(point) -> WaterSample: surface height and current at a world point (NEREID query in the host).
template<class Water> std::optional<BoatReport> stepBoat(const BoatConfig& c,const Hull& hull,BoatState& state,const BoatInput& in,uint32_t tick,Real dt,Water&& water){
    if(!policyTickOk(state.initialized,state.lastTick,tick)||hull.pointVolume.size()<hull.points.size())return std::nullopt;
    struct Asked {std::array<Real,4> ask{};std::remove_reference_t<Water>* water;} asked{{},&water};
    fledge::HandRoom<Real> room;auto& points=room.places();points.reserve(4*hull.points.size());
    for(std::size_t i=0;i<hull.points.size();++i){const auto& p=hull.points[i];fledge::rowAdd(points,p.x,p.y,p.z,hull.pointVolume[i]);}
    const std::array<Real,9> laws{c.waterDensity,c.gravity,c.linearDrag,c.quadDrag,c.angularDamping,c.maxThrust,c.rudderTurn,c.blockHeight,c.capsizeRoll};
    const std::array<Real,5> frame{hull.mass,hull.centerOfMass.x,hull.centerOfMass.y,hull.centerOfMass.z,hull.inertia};auto s=state;
    std::array<Real,12> n{s.position.x,s.position.y,s.position.z,s.velocity.x,s.velocity.y,s.velocity.z,s.yaw,s.pitch,s.roll,s.yawRate,s.pitchRate,s.rollRate};std::array<Real,2> told{};
    const int marks=fledge::stepBoatRows<Real>(laws,frame,points,n,in.throttle,in.rudder,dt,asked.ask,[](void* to,int32_t){
        auto& a=*static_cast<Asked*>(to);const WaterSample w=(*a.water)(Vec3{a.ask[0],a.ask[1],a.ask[2]});a.ask={w.surface,w.current.x,w.current.y,w.current.z};return true;},&asked,told);
    if(marks<0)return std::nullopt;
    state={{n[0],n[1],n[2]},{n[3],n[4],n[5]},n[6],n[7],n[8],n[9],n[10],n[11],tick,(marks&1)!=0,(marks&2)!=0,true};
    return BoatReport{told[0],{{},told[1],{}},state.capsized,state.sunk};
}
inline void io(Archive& a,BoatState& s){a(s.position,s.velocity,s.yaw,s.pitch,s.roll,s.yawRate,s.pitchRate,s.rollRate,s.lastTick,s.capsized,s.sunk,s.initialized);}
inline uint16_t stateKind(const BoatState&){return 220;}
inline bool valid(const BoatState& s){return policyBounded(s.position)&&policyBounded(s.velocity,kPolicyMaxSpeed);}

// ---- Aircraft.
struct AircraftConfig {Real mass=1200_fx,wingArea=16_fx,airDensity=Real::fromRatio(6,5),liftSlope=Real::fromRatio(11,2),stallAlpha=Real::fromRatio(1,24),   // CL per turn^-1 scaled below
    zeroLiftDrag=Real::fromRatio(3,100),inducedDrag=Real::fromRatio(5,100),maxThrust=6000_fx,pitchRate=Real::fromRatio(1,4),rollRate=Real::fromRatio(1,2),yawRate=Real::fromRatio(1,8),
    gravity=Real::fromRatio(98,10),groundY{};};
struct AircraftState {Vec3 position{},velocity{0_fx,{},30_fx};Real yaw{},pitch{},roll{};uint32_t lastTick=0;bool stalled=false,onGround=false,initialized=false;};
struct AircraftInput {Real throttle{},elevator{},aileron{},rudder{};};                  // -1..1 (throttle 0..1)
struct AircraftReport {Real alpha{},lift{},drag{},airspeed{};bool stalled=false,crashed=false;};
inline std::optional<AircraftReport> stepAircraft(const AircraftConfig& c,AircraftState& state,const AircraftInput& in,uint32_t tick,Real dt,Vec3 wind={}){
    if(!policyTickOk(state.initialized,state.lastTick,tick))return std::nullopt;
    const std::array<Real,13> laws{c.mass,c.wingArea,c.airDensity,c.liftSlope,c.stallAlpha,c.zeroLiftDrag,c.inducedDrag,c.maxThrust,c.pitchRate,c.rollRate,c.yawRate,c.gravity,c.groundY};auto& s=state;
    std::array<Real,9> n{s.position.x,s.position.y,s.position.z,s.velocity.x,s.velocity.y,s.velocity.z,s.yaw,s.pitch,s.roll};std::array<Real,4> told{};
    const int marks=fledge::stepAircraftRows<Real>(laws,n,std::array<Real,7>{in.throttle,in.elevator,in.aileron,in.rudder,wind.x,wind.y,wind.z},dt,told);
    if(marks<0)return std::nullopt;
    state={{n[0],n[1],n[2]},{n[3],n[4],n[5]},n[6],n[7],n[8],tick,(marks&1)!=0,(marks&2)!=0,true};
    return AircraftReport{told[0],told[1],told[2],told[3],state.stalled,(marks&4)!=0};
}
inline void io(Archive& a,AircraftState& s){a(s.position,s.velocity,s.yaw,s.pitch,s.roll,s.lastTick,s.stalled,s.onGround,s.initialized);}
inline uint16_t stateKind(const AircraftState&){return 221;}
inline bool valid(const AircraftState& s){return policyBounded(s.position)&&policyBounded(s.velocity,kPolicyMaxSpeed);}
}

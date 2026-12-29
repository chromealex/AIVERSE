#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: deterministic kinematic vehicle controllers (wheeled arcade-sim, tracked, hover, flight).
// Fixed math, integer ticks, no physics backend authority. The collision owner reports ground/wheel contacts
// (VehicleContacts) and resolves collisions after the step (vehicleResolveCollision); the controller integrates
// the pose itself. Determinism/network model: VehicleState is the authoritative record (save/hash it; clients
// predict by running the same step and roll back by restoring it). A Box3D world may only mirror the result.
// Axes: X/Z ground plane, Y up; yaw in turns around +Y (yaw 0 faces +Z, +X is right, positive yaw turns right).
#include "engine/core/Fixed.h"
#include "engine/core/FixedMath.h"
#include "engine/fledge/InPlace.h"
#include "engine/fledge/Vehicle.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <optional>
#include <span>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr Real kVehicleCoordLimit=Real::fromInt(100000),kVehicleMaxSpeed=Real::fromInt(1000),kVehicleMaxMass=Real::fromInt(1000000),
    kVehicleMaxExtent=Real::fromInt(1000),kVehicleTwoPi=Real::fromRatio(6283185,1000000),kVehicleRpmPerRadS=Real::fromRatio(9549297,1000000);
inline constexpr std::size_t kVehicleMaxWheels=16,kVehicleMaxCurve=64,kVehicleMaxGears=16;

enum class VehicleKind:uint8_t{Wheeled,Tracked,Hover,Flight};
enum class VehicleEventKind:uint8_t{
    None,GearChanged,DriftStarted,DriftEnded,Airborne,Landed,Stalled,StallRecovered,WheelSpin,              // controllers
    ZoneDamaged,ZoneDestroyed,ZoneRepaired,Disabled,Repaired,DamageIgnored,                               // damage zones
    SeatEntered,SeatExited,SeatSwitched,EnterRefused,ExitRefused,SwitchRefused,Ejected,Locked,Unlocked    // seats
};
// subject: zone/seat/wheel id; actor: occupant; value: gear, milli speed/impulse, health or reason code.
struct VehicleEvent{VehicleEventKind kind=VehicleEventKind::None;int64_t subject=0,actor=0,value=0;bool operator==(const VehicleEvent&)const=default;};

// Piecewise-linear curve (x ascending), clamped outside: torque over rpm, grip over slip.
struct VehicleCurvePoint{Real x,y;bool operator==(const VehicleCurvePoint&)const=default;};
using VehicleCurve=std::vector<VehicleCurvePoint>;

struct VehicleWheelDef{Vec3 offset{};Real radius=Real::fromRatio(33,100);bool driven=false,steered=false,braked=true,handbrake=false;};
// Per-wheel spring/damper suspension (opt-in: stiffness 0 keeps the quasi-static load transfer of earlier versions and
// leaves the body slots zero, so states, saves and hashes stay byte-identical). The sprung body has heave, pitch and
// roll; each wheel spring carries load = stiffness * compression + damping * compression rate (+ bump stop past
// `travel`, + anti-roll between mirrored wheels of an axle) and that load is the tyre's normal force. The body is
// integrated in fixed sub-steps of at most 1/240 s (more for stiff setups), so 30, 60 and 120 Hz ticks agree.
struct VehicleSuspensionConfig{
    Real stiffness{};                                   // N/m per wheel; 0 = off
    Real damping=Real::fromInt(3000);                  // N*s/m per wheel
    Real travel=Real::fromRatio(2,10);                 // m of compression from full droop to the bump stop
    Real bumpStop=Real::fromInt(10);                   // stiffness multiplier past `travel`
    Real antiRoll{};                                    // N/m between the two wheels of an axle (mirrored x, same z)
    bool enabled()const{return stiffness>Real{};}
};
struct VehicleWheeledConfig{
    Real mass=Real::fromInt(1200),gravity=Real::fromRatio(981,100),cgHeight=Real::fromRatio(45,100);
    VehicleCurve torque{{Real::fromInt(900),Real::fromInt(170)},{Real::fromInt(4500),Real::fromInt(260)},{Real::fromInt(7000),Real::fromInt(200)}}; // rpm -> Nm
    Real idleRpm=Real::fromInt(900),redlineRpm=Real::fromInt(7000),shiftUpRpm=Real::fromInt(6300),shiftDownRpm=Real::fromInt(2600);
    std::vector<Real> gears{Real::fromRatio(32,10),Real::fromRatio(21,10),Real::fromRatio(15,10),Real::fromRatio(115,100),Real::fromRatio(92,100)};
    Real reverseGear=Real::fromRatio(3,1),finalDrive=Real::fromRatio(37,10),efficiency=Real::fromRatio(85,100);
    uint32_t shiftTicks=12;bool automatic=true;
    Real brakeForce=Real::fromInt(14000),handbrakeForce=Real::fromInt(6000),handbrakeGrip=Real::fromRatio(35,100); // N total, lateral grip multiplier
    Real maxSteer=Real::fromRatio(1,10),steerRate=Real::fromRatio(1,2),steerFalloffSpeed=Real::fromInt(40);        // turns, turns/s, m/s
    Real friction=Real::fromRatio(11,10);                                                                            // peak tyre mu
    VehicleCurve longitudinalGrip{{1_fx,1_fx},{2_fx,Real::fromRatio(8,10)}};                                          // demand/limit -> grip
    VehicleCurve lateralGrip{{Real{},Real{}},{Real::fromRatio(2,100),1_fx},{Real::fromRatio(8,100),Real::fromRatio(85,100)}}; // slip turns -> grip
    Real drag=Real::fromRatio(4,10),rolling=Real::fromInt(12);                                                       // N/(m/s)^2, N/(m/s)
    Real driftEnter=Real::fromRatio(3,100),driftExit=Real::fromRatio(15,1000),driftMinSpeed=Real::fromInt(8);       // rear slip turns
    std::vector<VehicleWheelDef> wheels{
        {{-Real::fromRatio(8,10),{},Real::fromRatio(13,10)},Real::fromRatio(33,100),false,true,true,false},
        {{Real::fromRatio(8,10),{},Real::fromRatio(13,10)},Real::fromRatio(33,100),false,true,true,false},
        {{-Real::fromRatio(8,10),{},-Real::fromRatio(13,10)},Real::fromRatio(33,100),true,false,true,true},
        {{Real::fromRatio(8,10),{},-Real::fromRatio(13,10)},Real::fromRatio(33,100),true,false,true,true}};
    VehicleSuspensionConfig suspension;                                                                                 // off by default
};
// Differential steering: each track approaches its target speed (throttle +/- steer); pivot turns at zero throttle.
struct VehicleTrackedConfig{
    Real mass=Real::fromInt(30000),gravity=Real::fromRatio(981,100),maxSpeed=Real::fromInt(15),reverseSpeed=Real::fromInt(6);
    Real acceleration=Real::fromInt(4),braking=Real::fromInt(8),trackWidth=Real::fromRatio(28,10),lateralGrip=Real::fromInt(8),drag=Real::fromRatio(1,10);
    Real pivotSpeed=Real::fromInt(3);   // track speed difference (each side) at full steer, m/s
};
// Altitude hold over the owner-reported ground height, thrust along the heading, lateral drift damping.
struct VehicleHoverConfig{
    Real mass=Real::fromInt(800),gravity=Real::fromRatio(981,100),height=Real::fromRatio(15,10),stiffness=Real::fromInt(30),damping=Real::fromInt(9);
    Real thrust=Real::fromInt(9000),reverseThrust=Real::fromInt(4000),drag=Real::fromRatio(15,10),lateralDamping=Real::fromRatio(15,10);
    Real turnRate=Real::fromRatio(45,100),yawResponse=Real::fromInt(3);          // turns/s, turns/s^2
};
// Arcade flight: thrust/drag airspeed, pitch/roll/yaw rates, banked turns, lift below stallSpeed fades to a sink.
struct VehicleFlightConfig{
    Real mass=Real::fromInt(5000),gravity=Real::fromRatio(981,100),thrust=Real::fromInt(60000),drag=Real::fromRatio(15,10);
    Real stallSpeed=Real::fromInt(35),recoverSpeed=Real::fromInt(42),pitchRate=Real::fromRatio(2,10),rollRate=Real::fromRatio(5,10),yawRate=Real::fromRatio(5,100);
    Real maxPitch=Real::fromRatio(2,10),maxRoll=Real::fromRatio(2,10),bankTurnRate=Real::fromRatio(12,100),levelRate=Real::fromRatio(15,100);
    Real stallAuthority=Real::fromRatio(3,10),stallPitchDrop=Real::fromRatio(8,100),sinkRecovery=Real::fromInt(4),groundFriction=Real::fromInt(2);
};
struct VehicleControllerDef{VehicleKind kind=VehicleKind::Wheeled;VehicleWheeledConfig wheeled;VehicleTrackedConfig tracked;VehicleHoverConfig hover;VehicleFlightConfig flight;};

// Player-equivalent input (bots produce the same struct). throttle/brake 0..1, steer/pitch/roll/yaw -1..1.
// Wheeled automatic: brake at a standstill engages reverse, where brake drives backward and throttle brakes.
struct VehicleInput{Real throttle{},brake{},steer{},pitch{},roll{},yaw{};bool handbrake=false,shiftUp=false,shiftDown=false;};
// Owner-reported contacts for this tick. wheels empty = every wheel follows `grounded`; else one per wheel.
// groundHeight: support height under the vehicle (hover: height below within its sensor range, grounded=false: none).
// Surfaces (VehicleSurfaces.h): grip multiplies the tyre friction limit, rolling the rolling resistance (0..16), surface
// is the host's surface id (telemetry only). height: support height under this wheel relative to groundHeight (m,
// kerbs and bumps; read only with suspension).
struct VehicleWheelContact{bool grounded=true;Real grip=1_fx,rolling=1_fx,height{};int64_t surface=0;};
struct VehicleContacts{bool grounded=true;Real groundHeight{};Vec3 groundNormal{Real{},1_fx,Real{}};Real grip=1_fx,rolling=1_fx;int64_t surface=0;std::vector<VehicleWheelContact> wheels;};
// Multipliers from damage zones (vehiclePerformance) or owner modifiers, each 0..1.
struct VehiclePerformance{Real engine=1_fx,grip=1_fx,steering=1_fx,brakes=1_fx,lift=1_fx;bool operator==(const VehiclePerformance&)const=default;};

struct VehicleState{
    Vec3 position{},velocity{};
    Real yaw,yawRate,pitch,roll,steer,rpm,airspeed,sink,longAccel,trackLeft,trackRight;
    int32_t gear=1;uint32_t shiftUntil=0,slipMask=0,lastTick=0;
    bool grounded=true,drifting=false,stalled=false,initialized=false;
};
// Wheeled vehicles keep their sprung-body motion in slots the other kinds use for their own state (flight pitch/roll/
// sink/airspeed, tracked track speeds), so VehicleState records (kind 88), host saves, hashes and region transfers keep
// their layout: sink = heave (m of compression at the body reference, + = lower), airspeed = heave rate (m/s),
// pitch (turns, + = nose up) / trackLeft = pitch rate (turns/s), roll (turns, + = right side down) / trackRight = roll
// rate. Always zero without suspension. Read and write them only through vehicleBody / setVehicleBody.
struct VehicleBodyMotion{Real heave,heaveRate,pitch,pitchRate,roll,rollRate;bool operator==(const VehicleBodyMotion&)const=default;};
inline VehicleBodyMotion vehicleBody(const VehicleState& s){return {s.sink,s.airspeed,s.pitch,s.trackLeft,s.roll,s.trackRight};}
inline void setVehicleBody(VehicleState& s,const VehicleBodyMotion& b){s.sink=b.heave;s.airspeed=b.heaveRate;s.pitch=b.pitch;s.trackLeft=b.pitchRate;s.roll=b.roll;s.trackRight=b.rollRate;}

// Per-step telemetry (presentation, HUD, tuning, tests; never fed back into the simulation). Wheel values in the
// wheel's own frame: load N (tyre normal force), compression m (suspension, 0 without), longForce / latForce N,
// slip turns (lateral slip angle). braking: the brake pedal acts on this wheel; locked: the brake (or handbrake)
// demand exceeded the tyre limit (a skidding wheel); slipping: any friction-circle limit hit (spin, skid or slide).
struct VehicleWheelTelemetry{Real load,compression,longForce,latForce,slip;int64_t surface=0;bool grounded=false,braking=false,locked=false,slipping=false;
    bool operator==(const VehicleWheelTelemetry&)const=default;};
struct VehicleTelemetry{
    uint32_t wheelCount=0;std::array<VehicleWheelTelemetry,kVehicleMaxWheels> wheels{};
    Real speed,longAccel,latAccel,brakeForce;      // m/s, m/s^2 (vehicle frame), N of applied brake force
    VehicleBodyMotion body{};                       // after the step (zero without suspension)
    bool suspended=false,braking=false,skidding=false,drifting=false;
    bool operator==(const VehicleTelemetry&)const=default;
};
struct VehicleStepResult{std::vector<VehicleEvent> events;Real forwardSpeed,slipAngle;uint32_t slipMask=0;Vec3 from{},to{};VehicleTelemetry telemetry;};

namespace vehicleDetail {
inline bool tickOk(bool initialized,uint32_t last,uint32_t tick){return !initialized||tick>last;}
inline bool vehicleBounded(Vec3 p,Real m){return p.x>= -m&&p.x<=m&&p.y>= -m&&p.y<=m&&p.z>= -m&&p.z<=m;}
inline bool vehiclePositive(Real v,Real hi){return v>Real{}&&v<=hi;}
inline bool vehicleNonneg(Real v,Real hi){return v>=Real{}&&v<=hi;}
inline bool vehicleUnitRange(Real v,bool signedRange){return v<=1_fx&&v>=(signedRange? -1_fx:Real{});}
inline Real wrap(Real t){int64_t r=q16(t)%kQ16One;if(r>kQ16One/2)r-=kQ16One;else if(r<= -kQ16One/2)r+=kQ16One;return fromQ16(r);}
inline Real sign(Real v){return v>Real{}?1_fx:v<Real{}? -1_fx:Real{};}
inline Real toward(Real v,Real target,Real step){if(v<target)return fxMin(target,v+step);return fxMax(target,v-step);}
inline Vec2 forward(Real yaw){return {fxSinTurns(yaw),fxCosTurns(yaw)};}
inline Vec2 rightOf(Vec2 f){return {f.y,-f.x};}
}

namespace vehicleDetail {
// A vehicle as the rows that vehicle.fdg reads. A list that is too long leaves `fits` false.
struct Rows {
    fledge::Room<Real,fledge::kCarNumbers+kVehicleMaxGears+6*kVehicleMaxCurve+4*kVehicleMaxWheels> numbers;
    fledge::Room<int32_t,fledge::kCarCounts+kVehicleMaxWheels> counts;
    std::size_t many=0,whole=0;int32_t kind=0;bool fits=true;

    explicit Rows(const VehicleWheeledConfig& c){
        fits=c.gears.size()<=kVehicleMaxGears&&c.torque.size()<=kVehicleMaxCurve&&c.longitudinalGrip.size()<=kVehicleMaxCurve
            &&c.lateralGrip.size()<=kVehicleMaxCurve&&c.wheels.size()<=kVehicleMaxWheels;
        if(!fits)return;
        const auto& sp=c.suspension;
        for(Real v:{c.mass,c.gravity,c.cgHeight,c.idleRpm,c.redlineRpm,c.shiftUpRpm,c.shiftDownRpm,c.reverseGear,c.finalDrive,c.efficiency,c.brakeForce,
            c.handbrakeForce,c.handbrakeGrip,c.maxSteer,c.steerRate,c.steerFalloffSpeed,c.friction,c.drag,c.rolling,c.driftEnter,c.driftExit,c.driftMinSpeed,
            sp.stiffness,sp.damping,sp.travel,sp.bumpStop,sp.antiRoll})numbers[many++]=v;
        for(Real v:c.gears)numbers[many++]=v;
        for(const auto* list:{&c.torque,&c.longitudinalGrip,&c.lateralGrip})for(const auto& p:*list){numbers[many++]=p.x;numbers[many++]=p.y;}
        for(const auto& w:c.wheels)for(Real v:{w.offset.x,w.offset.y,w.offset.z,w.radius})numbers[many++]=v;
        for(std::size_t v:{c.gears.size(),c.torque.size(),c.longitudinalGrip.size(),c.lateralGrip.size(),c.wheels.size(),
            std::size_t(std::min<uint32_t>(c.shiftTicks,100000)),std::size_t(c.automatic)})counts[whole++]=int32_t(v);
        for(const auto& w:c.wheels)counts[whole++]=w.driven|w.steered<<1|w.braked<<2|w.handbrake<<3;
    }
    explicit Rows(const VehicleTrackedConfig& c):kind(1){all(c);}
    explicit Rows(const VehicleHoverConfig& c):kind(2){all(c);}
    explicit Rows(const VehicleFlightConfig& c):kind(3){all(c);}
    static Rows of(const VehicleControllerDef& d){
        switch(d.kind){
        case VehicleKind::Wheeled:return Rows(d.wheeled);
        case VehicleKind::Tracked:return Rows(d.tracked);
        case VehicleKind::Hover:return Rows(d.hover);
        case VehicleKind::Flight:return Rows(d.flight);
        }
        return Rows();
    }
    fledge::VehicleRows<Real> view()const{return {kind,numbers.first(many),counts.first(whole)};}
private:
    Rows():fits(false){}
    template<class C>void all(const C& c){static_assert(sizeof(C)%sizeof(Real)==0);many=sizeof(C)/sizeof(Real);std::memcpy(static_cast<void*>(numbers.data()),&c,sizeof(C));}
};
// The state in the order of vehicle.fdg.
struct StateRows {
    std::array<Real,17> numbers;std::array<int64_t,8> words;
    explicit StateRows(const VehicleState& s):numbers{s.position.x,s.position.y,s.position.z,s.velocity.x,s.velocity.y,s.velocity.z,s.yaw,s.yawRate,s.pitch,
            s.roll,s.steer,s.rpm,s.airspeed,s.sink,s.longAccel,s.trackLeft,s.trackRight},
        words{s.gear,s.shiftUntil,s.slipMask,s.lastTick,s.grounded,s.drifting,s.stalled,s.initialized}{}
    VehicleState state()const{
        const auto& n=numbers;VehicleState s;
        s.position={n[0],n[1],n[2]};s.velocity={n[3],n[4],n[5]};
        s.yaw=n[6];s.yawRate=n[7];s.pitch=n[8];s.roll=n[9];s.steer=n[10];s.rpm=n[11];s.airspeed=n[12];s.sink=n[13];s.longAccel=n[14];s.trackLeft=n[15];s.trackRight=n[16];
        s.gear=int32_t(words[0]);s.shiftUntil=uint32_t(words[1]);s.slipMask=uint32_t(words[2]);s.lastTick=uint32_t(words[3]);
        s.grounded=words[4]!=0;s.drifting=words[5]!=0;s.stalled=words[6]!=0;s.initialized=words[7]!=0;
        return s;
    }
};
inline bool sound(const Rows& r){return r.fits&&fledge::soundVehicle(r.view());}
}

inline bool valid(const VehicleWheeledConfig& c){return vehicleDetail::sound(vehicleDetail::Rows(c));}
inline bool valid(const VehicleTrackedConfig& c){return vehicleDetail::sound(vehicleDetail::Rows(c));}
inline bool valid(const VehicleHoverConfig& c){return vehicleDetail::sound(vehicleDetail::Rows(c));}
inline bool valid(const VehicleFlightConfig& c){return vehicleDetail::sound(vehicleDetail::Rows(c));}
inline bool valid(const VehicleControllerDef& d){return vehicleDetail::sound(vehicleDetail::Rows::of(d));}
inline bool valid(const VehicleInput& in){return fledge::soundPedals<Real>(std::array<Real,6>{in.throttle,in.brake,in.steer,in.pitch,in.roll,in.yaw});}
inline bool valid(const VehicleState& s){
    const vehicleDetail::StateRows r(s);
    return fledge::soundVehicleState(std::span<const Real,17>(r.numbers),std::span<const int64_t,8>(r.words));
}

// Static compression of every spring on level ground (m): mass * gravity / wheels / stiffness; 0 without suspension.
inline Real vehicleStaticSag(const VehicleWheeledConfig& c){
    return fledge::vehicleSag(c.mass,c.gravity,c.suspension.stiffness,int32_t(c.wheels.size()));
}
// Initial state at a pose (gear 1, idle rpm, grounded; a suspended body rests at its static sag).
inline VehicleState makeVehicleState(const VehicleControllerDef& d,Vec3 position,Real yaw){
    VehicleState s;s.position=position;s.yaw=vehicleDetail::wrap(yaw);s.rpm=d.kind==VehicleKind::Wheeled?d.wheeled.idleRpm:Real{};s.grounded=true;
    if(d.kind==VehicleKind::Wheeled)s.sink=vehicleStaticSag(d.wheeled);
    return s;
}
// Teleport (respawn) keeping gear and initialization: zero motion, idle engine.
inline void respawnVehicle(const VehicleControllerDef& d,VehicleState& s,Vec3 position,Real yaw){
    auto keep=s;s=makeVehicleState(d,position,yaw);s.lastTick=keep.lastTick;s.initialized=keep.initialized;s.gear=keep.gear<1?1:keep.gear;if(d.kind==VehicleKind::Wheeled)s.gear=1;
}
// Collision response after the owner's sweep: place at `position`, remove the velocity into `normal` (unit, pointing
// out of the obstacle) with restitution 0..1. Returns the normal impulse per unit mass (m/s) for damage rules.
inline Real vehicleResolveCollision(VehicleState& s,Vec3 position,Vec3 normal,Real restitution=Real{}){
    s.position=position;auto into=s.velocity.dot(normal);if(into>=Real{})return {};
    auto change=-into*(1_fx+fxClamp(restitution,Real{},1_fx));s.velocity+=normal*change;return change;
}
// Car against car after the owner found the overlap: `normal` is unit, pointing from b to a. Exchanges the closing
// speed along the normal with restitution 0..1, weighted by mass (equal masses: half each way, the grid-map host's
// rule). Positions stay with the owner (it pushes the bodies apart). Returns the velocity change of a along the
// normal (m/s, 0 when separating) for crash damage.
inline Real vehicleResolvePair(VehicleState& a,VehicleState& b,Vec3 normal,Real restitution,Real massA=1_fx,Real massB=1_fx){
    auto vrel=(a.velocity-b.velocity).dot(normal);if(vrel>=Real{})return {};
    auto e=1_fx+fxClamp(restitution,Real{},1_fx);
    if(massA==massB){auto j=-vrel*e/2;a.velocity+=normal*j;b.velocity=b.velocity-normal*j;return j;}
    if(massA<=Real{}||massB<=Real{})return {};
    auto ja=-vrel*e*massB/(massA+massB),jb=-vrel*e*massA/(massA+massB);
    a.velocity+=normal*ja;b.velocity=b.velocity-normal*jb;return ja;
}
inline Real vehicleForwardSpeed(const VehicleState& s){auto f=vehicleDetail::forward(s.yaw);return s.velocity.x*f.x+s.velocity.z*f.y;}

// One authoritative step per vehicle per strictly increasing tick. Invalid def/state/input/contacts, dt outside
// (0,1] or a repeated/backwards tick return nullopt and leave the state untouched.
inline std::optional<VehicleStepResult> stepVehicle(const VehicleControllerDef& d,VehicleState& s,uint32_t tick,Real dt,const VehicleInput& in,
    const VehicleContacts& k,const VehiclePerformance& p={}){
    std::optional<VehicleStepResult> result(std::nullopt); // made in place, and not cleared before: it is long
    const auto rows=vehicleDetail::Rows::of(d);
    if(!rows.fits||k.wheels.size()>kVehicleMaxWheels)return result;
    const std::array<Real,6> pedals{in.throttle,in.brake,in.steer,in.pitch,in.roll,in.yaw},under{k.groundHeight,k.groundNormal.x,k.groundNormal.y,k.groundNormal.z,k.grip,k.rolling};
    const std::array<Real,5> health{p.engine,p.grip,p.steering,p.brakes,p.lift};
    fledge::Room<Real,3*kVehicleMaxWheels> wheels;fledge::Room<int32_t,kVehicleMaxWheels> touch;
    const std::size_t looked=k.wheels.size();
    for(std::size_t i=0;i<looked;++i){const auto& w=k.wheels[i];wheels[3*i]=w.grip;wheels[3*i+1]=w.rolling;wheels[3*i+2]=w.height;touch[i]=w.grounded;}
    // of the wheels that there are; other vehicles have none
    const std::size_t turning=d.kind==VehicleKind::Wheeled?d.wheeled.wheels.size():0;
    fledge::Room<Real,fledge::kVehicleTold+fledge::kVehicleWheelTold*kVehicleMaxWheels> toldRoom;const auto told=toldRoom.first(fledge::kVehicleTold+fledge::kVehicleWheelTold*turning);
    fledge::Room<int32_t,kVehicleMaxWheels+1> marksRoom;const auto marks=marksRoom.first(turning+1);std::array<int64_t,2*fledge::kVehicleEvents> events;
    std::fill(told.begin(),told.end(),Real{});std::fill(marks.begin(),marks.end(),0);
    vehicleDetail::StateRows next(s);
    const int32_t many=fledge::stepVehicle<Real>(rows.view(),next.numbers,next.words,tick,dt,
        {pedals,in.handbrake|in.shiftUp<<1|in.shiftDown<<2,k.grounded,under,std::as_const(wheels).first(3*looked),std::as_const(touch).first(looked),health},
        {told,marks,events});
    if(many<0)return result;
    auto& out=result.emplace();out.from=s.position;s=next.state();out.to=s.position;out.forwardSpeed=told[0];
    for(int32_t i=0;i<many;++i)out.events.push_back({VehicleEventKind(events[2*i]),0,0,events[2*i+1]});
    auto& tel=out.telemetry;tel.speed=told[0];tel.longAccel=told[2];
    if(d.kind!=VehicleKind::Wheeled)return result;
    out.slipAngle=told[1];out.slipMask=s.slipMask;
    tel.wheelCount=uint32_t(d.wheeled.wheels.size());tel.latAccel=told[3];tel.brakeForce=told[4];tel.body=vehicleBody(s);
    tel.suspended=d.wheeled.suspension.enabled();tel.braking=told[4]>Real{};tel.drifting=s.drifting;tel.skidding=marks[tel.wheelCount]!=0;
    for(std::size_t i=0;i<tel.wheelCount;++i){
        const Real* n=&told[fledge::kVehicleTold+fledge::kVehicleWheelTold*i];const int32_t m=marks[i];
        tel.wheels[i]={n[0],n[1],n[2],n[3],n[4],looked?k.wheels[i].surface:k.surface,(m&1)!=0,(m&2)!=0,(m&4)!=0,(m&8)!=0};
    }
    return result;
}
}

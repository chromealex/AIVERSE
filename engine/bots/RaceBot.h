#pragma once
// Race bot policy (vehicle-controllers): follows an owner-authored racing line (closed loop of points), brakes for
// corners from the line curvature (corner speed sqrt(lateralAccel / curvature), braking distance v^2 = vc^2 + 2ad),
// overtakes slower cars ahead with a lane offset and scales its pace with a rubber-band difficulty knob.
// It only returns a mechanics::VehicleInput (the same struct a player produces); the owner steps the vehicle.
// Fixed math, integer ticks, no randomness.
#include "engine/mechanics/VehicleControllers.h"
#include "engine/fledge/RaceDriver.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::bots {
inline constexpr std::size_t kRaceBotMaxPoints=4096,kRaceBotMaxOpponents=256;
// laneStep: lane offset change per tick (metres).
// Immutable racing line: points (y ignored for steering), cumulative distance, curvature (1/m) per point.
struct RaceLine{std::vector<Vec3> points;std::vector<Real> distance,curvature;Real length{};};
struct RaceBotConfig{
    Real lookahead=Real::fromInt(6),lookaheadTime=Real::fromRatio(35,100);   // metres + seconds * speed
    Real maxSpeed=Real::fromInt(60),cornerAccel=Real::fromInt(9),brakeDecel=Real::fromInt(8),brakeHorizon=Real::fromInt(90),speedMargin=1_fx;
    Real steerGain=Real::fromRatio(15,10),maxSteer=Real::fromRatio(1,10);    // controller maxSteer (turns)
    Real laneOffset=Real::fromRatio(25,10),laneStep=Real::fromRatio(5,100),overtakeDistance=Real::fromInt(14),laneWidth=Real::fromInt(3);
    Real carLength=Real::fromInt(5),carWidth=Real::fromInt(2),followDistance=Real::fromInt(10);   // traffic awareness
    Real handbrakeAngle{},handbrakeSpeed=Real::fromInt(15);                    // heading error (turns) for a handbrake turn; 0 = never
    int64_t skillMilli=1000,rubberBandMilli=0;                                   // pace scale; +/- pace from last place to leader
};
struct RaceBotState{uint32_t segment=0,lastTick=0;Real lane{},laneTarget{};int64_t overtaking=0;bool initialized=false;};
struct RaceBotOpponent{int64_t id=0;Vec3 position{},velocity{};};
struct RaceBotView{Vec3 position{},velocity{};Real yaw{};uint32_t place=1,racers=1;std::span<const RaceBotOpponent> opponents;};
struct RaceBotOutput{mechanics::VehicleInput input;Vec3 target{};Real targetSpeed{};int64_t overtaking=0;};

// Fledge reads these in place.
static_assert(sizeof(RaceBotConfig)==160&&offsetof(RaceBotConfig,skillMilli)==144&&sizeof(RaceBotOpponent)==56&&sizeof(Vec3)==24);
namespace raceBotDetail {
inline std::span<const Real> numbers(std::span<const Vec3> points){return {reinterpret_cast<const Real*>(points.data()),3*points.size()};}
inline fledge::RaceDriverRules<Real> rules(const RaceBotConfig& c){return {fledge::inPlace<const Real,18>(c.lookahead),c.skillMilli,c.rubberBandMilli};}
inline fledge::RaceTrack<Real> track(const RaceLine& l){return {numbers(l.points),l.distance,l.curvature,l.length};}
}
inline bool valid(const RaceBotConfig& c){return fledge::soundRaceDriver<Real>(raceBotDetail::rules(c));}
inline bool valid(const RaceLine& l){return l.points.size()>=3&&l.points.size()<=kRaceBotMaxPoints&&l.distance.size()==l.points.size()&&l.curvature.size()==l.points.size()&&l.length>Real{};}
inline bool valid(const RaceBotState& s){return mechanics::vehicleDetail::vehicleNonneg(fxAbs(s.lane),Real::fromInt(100))&&fxAbs(s.laneTarget)<=Real::fromInt(100)&&s.overtaking>=0;}
// Closed loop of at least 3 distinct consecutive points; nullopt otherwise.
inline std::optional<RaceLine> makeRaceLine(std::span<const Vec3> points){
    if(points.size()<3||points.size()>kRaceBotMaxPoints)return {};
    RaceLine l;l.distance.resize(points.size());l.curvature.resize(points.size());
    if(!fledge::measureTrack<Real>(raceBotDetail::numbers(points),l.distance,l.curvature,std::span<Real,1>(&l.length,1)))return {};
    l.points.assign(points.begin(),points.end());return l;
}
// Distance along the line of the point nearest to p, searching segments from `hint` (wrapping) within `window`.
inline Real raceLineProgress(const RaceLine& l,Vec3 p,uint32_t& hint,std::size_t window=0){
    auto part=int32_t(hint);const auto far=fledge::alongTrack<Real>(raceBotDetail::track(l),p.x,p.z,part,int32_t(std::min<std::size_t>(window,l.points.size())));hint=uint32_t(part);return far;
}
// Point at distance s along the loop plus the right-hand normal of its segment.
inline std::pair<Vec3,Vec2> raceLinePoint(const RaceLine& l,Real s){
    std::array<Real,5> at;fledge::placeOnTrack<Real>(raceBotDetail::track(l),s,at);return {{at[0],at[1],at[2]},{at[3],at[4]}};
}

// One decision per bot per strictly increasing tick. Returns nullopt (state untouched) for invalid input.
inline std::optional<RaceBotOutput> stepRaceBot(const RaceBotConfig& c,const RaceLine& line,RaceBotState& s,uint32_t tick,const RaceBotView& view){
    if(s.initialized&&tick<=s.lastTick)return {};
    std::array<int64_t,3> words{s.segment,s.overtaking,s.initialized};std::array<Real,2> lane{s.lane,s.laneTarget};fledge::Room<Real,7> told;
    const std::array<Real,7> car{view.position.x,view.position.y,view.position.z,view.velocity.x,view.velocity.y,view.velocity.z,view.yaw};
    const auto did=fledge::driveRace<Real>(raceBotDetail::rules(c),raceBotDetail::track(line),words,lane,{car,view.place,view.racers,fledge::memoryOf(view.opponents)},std::span<Real,7>(told.data(),7));
    if(!did)return {};
    s={uint32_t(words[0]),tick,lane[0],lane[1],words[1],true};
    RaceBotOutput out;out.input.throttle=told[0];out.input.brake=told[1];out.input.steer=told[2];out.input.handbrake=did==3;
    out.target={told[3],told[4],told[5]};out.targetSpeed=told[6];out.overtaking=s.overtaking;return out;
}
}

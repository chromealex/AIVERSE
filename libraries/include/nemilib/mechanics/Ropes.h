#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: ropes/chains as particle chains solved with XPBD distance constraints and a fixed
// iteration count (InteractionConfig::ropeIterations), Gauss-Seidel from end A to end B. Segments only resist
// stretching (slack ropes fold freely). Tension = max segment constraint force (lambda/dt^2) in newtons;
// above breakForce the rope breaks. Ends: Free particle, Point (fixed world point), Body (follows an owner
// body pose each tick; the owner applies the reported pull), Load (a hanging mass simulated by the rope).
// No rope-vs-world collision and no rope self-collision.
#include "InteractionConfig.h"
namespace nemi::lib::mechanics {
enum class RopeAnchor:uint8_t {Free,Point,Body,Load};
struct RopeEnd {RopeAnchor anchor=RopeAnchor::Free;Vec3 point{};int64_t body=0;Real mass{};}; // point: Point anchor; mass: Load
struct RopeDef {int64_t id=0;Real length=4_fx;uint32_t segments=8;Real particleMass=Real::fromRatio(1,5),compliance{},breakForce{};RopeEnd a,b;}; // breakForce 0 = unbreakable
using RopeDefs=std::map<int64_t,RopeDef>;
inline bool valid(const RopeEnd& e){
    if(uint8_t(e.anchor)>uint8_t(RopeAnchor::Load)||!physBounded(e.point))return false;
    if(e.anchor==RopeAnchor::Body&&e.body<=0)return false;
    if(e.anchor==RopeAnchor::Load&&(e.mass<=Real{}||e.mass>kPhysMaxMass))return false;
    return true;
}
namespace detail_ropes {
inline std::array<int64_t,7> words(int64_t key,const RopeDef& d){return {key,d.segments,int64_t(d.a.anchor),int64_t(d.b.anchor),d.a.body,d.b.body,key!=d.id};}
inline std::array<Real,12> numbers(const RopeDef& d){return {d.length,d.particleMass,d.compliance,d.breakForce,d.a.point.x,d.a.point.y,d.a.point.z,d.a.mass,d.b.point.x,d.b.point.y,d.b.point.z,d.b.mass};}
}
inline bool valid(const RopeDef& d){return fledge::soundRope<Real>(detail_ropes::words(d.id,d),detail_ropes::numbers(d));}
inline bool valid(const RopeDefs& defs){if(defs.size()>kPhysMaxObjects)return false;for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;return true;}

struct RopeInstance {std::vector<Vec3> points,velocities;RopeEnd a,b;Real tension{};bool broken=false;};
struct RopeState {std::map<int64_t,RopeInstance> ropes;uint32_t lastTick=0;bool initialized=false;};
enum class RopeAction:uint8_t {Attach,Detach};
// end: 0 = A, 1 = B. Attach replaces the end anchor (Point/Body snap the end particle to the anchor, Load keeps it).
struct RopeCommand {int64_t rope=0;uint8_t end=0;RopeAction action=RopeAction::Attach;RopeEnd anchor{};};
struct RopeBodyPose {int64_t body=0;Vec3 position{};};
struct RopeInput {std::vector<RopeBodyPose> bodies;std::vector<RopeCommand> commands;};
// pull: force on the attached body at that end (tension along the first segment toward the rope).
struct RopeStatus {int64_t rope=0;Real tension{};Vec3 endA{},endB{},pullA{},pullB{};bool broken=false;};
struct RopeReport {std::vector<RopeStatus> ropes;std::vector<InteractionEvent> events;};

// Points interpolated from a to b (the solver straightens or slackens them from the first tick).
inline std::optional<RopeInstance> makeRope(const RopeDef& d,Vec3 a,Vec3 b){
    if(d.segments>kPhysMaxSegments)return std::nullopt;
    RopeInstance r;r.a=d.a;r.b=d.b;r.points.resize(d.segments+1);r.velocities.resize(d.segments+1);
    static_assert(sizeof(Vec3)==3*sizeof(Real));
    if(!fledge::hangRope<Real>(detail_ropes::words(d.id,d),detail_ropes::numbers(d),std::array<Real,6>{a.x,a.y,a.z,b.x,b.y,b.z},{&r.points.front().x,3*r.points.size()}))return std::nullopt;
    return r;
}

// One tick: commands (ascending rope, end; input order kept per end), then each intact rope in ascending id.
// dt must be at least 1/1000 s. A Body end whose pose is missing keeps its last position. Broken ropes stop simulating (owner removes them).
// The rules are in engine/fledge/ropes.fdg.
inline std::optional<RopeReport> stepRopes(const InteractionConfig& c,const RopeDefs& defs,RopeState& state,uint32_t tick,Real dt,const RopeInput& input){
    std::optional<RopeReport> out;
    if(!physTickOk(state.initialized,state.lastTick,tick)||input.bodies.size()>kPhysMaxObjects||input.commands.size()>kPhysMaxCommands)return out;
    PhysRoom room;const auto ropes=room.rows(),now=room.rows(),who=room.rows(),change=room.rows();auto &beads=room.places(),&speeds=room.places(),&shown=room.places();
    {auto* w=fledge::rowEnd(ropes.words,7*defs.size());auto* n=fledge::rowEnd(ropes.numbers,12*defs.size());
    for(const auto& [id,d]:defs){w=std::ranges::copy(detail_ropes::words(id,d),w).out;n=std::ranges::copy(detail_ropes::numbers(d),n).out;}}
    const auto end=[](PhysPlaces& to,const RopeEnd& e){fledge::rowAdd(to,e.point.x,e.point.y,e.point.z,e.mass);};
    for(const auto& [id,r]:state.ropes){
        const auto from=int64_t(beads.size()/3);const bool odd=r.points.size()!=r.velocities.size();
        if(!odd&&!r.points.empty()){const Real *p=&r.points.front().x,*v=&r.velocities.front().x;beads.insert(beads.end(),p,p+3*r.points.size());speeds.insert(speeds.end(),v,v+3*r.points.size());}
        fledge::rowAdd(now.words,id,int64_t(r.a.anchor),int64_t(r.b.anchor),r.a.body,r.b.body,r.broken,from,int64_t(beads.size()/3),odd);end(now.numbers,r.a);end(now.numbers,r.b);now.numbers.push_back(r.tension);
    }
    std::vector<const RopeBodyPose*> poses;poses.reserve(input.bodies.size());for(const auto& p:input.bodies)poses.push_back(&p);
    std::sort(poses.begin(),poses.end(),[](const auto* a,const auto* b){return a->body<b->body;});
    for(const auto* p:poses){who.words.push_back(p->body);physPut(who.numbers,p->position);}
    std::vector<const RopeCommand*> order;order.reserve(input.commands.size());for(const auto& x:input.commands)order.push_back(&x);
    std::stable_sort(order.begin(),order.end(),[](const auto* a,const auto* b){return a->rope!=b->rope?a->rope<b->rope:a->end<b->end;});
    for(const auto* x:order){fledge::rowAdd(change.words,x->rope,x->end,int64_t(x->action),int64_t(x->anchor.anchor),x->anchor.body);end(change.numbers,x->anchor);}
    shown.resize(13*state.ropes.size());fledge::HandTold<Real> told{room.row(),room.places()};told.room(order.size()+state.ropes.size());
    if(!fledge::stepRopeRows(interactionLaws(c),ropes,now,beads,speeds,dt,who,change,shown,told))return out;
    auto& report=out.emplace();physEvents(report.events,told);report.ropes.reserve(state.ropes.size());
    const int64_t* w=now.words.data();const Real *n=now.numbers.data(),*t=shown.data();
    for(auto& [id,r]:state.ropes){
        r.a={RopeAnchor(w[1]),physAt(n),w[3],n[3]};r.b={RopeAnchor(w[2]),physAt(n+4),w[4],n[7]};r.tension=n[8];r.broken=w[5]!=0;
        std::copy_n(beads.data()+3*w[6],3*r.points.size(),&r.points.front().x);std::copy_n(speeds.data()+3*w[6],3*r.points.size(),&r.velocities.front().x);
        report.ropes.push_back({id,t[0],physAt(t+1),physAt(t+4),physAt(t+7),physAt(t+10),r.broken});w+=9;n+=9;t+=13;
    }
    state.lastTick=tick;state.initialized=true;return out;
}
}

// Programmed shots of a match (homing, splits, jumps, through walls and people), over Projectile entities. A shot flies in engine/fledge/flights.fdg;
// here is what it asks: who can be hit, the world of boxes, wounds and new shots.
#include "ActorModule.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <array>
#include <exception>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::actor {
namespace {
using namespace fledge::detail;
// The lists as flights.fdg has them.
constexpr size_t kMostChanges=16;
struct FlightNumbers {
    Vec3 pos,way;Real left,life,age,wide,scale,pull,rise,speed;   // what a new shot takes over
    Real hard,limit,head,limb;Vec3 by;Real thick,part,wall;
};
struct FlightWords {
    int64_t next=0,used=0,room=0,curved=0,counts[kMostChanges]{};
    int64_t damage=0,through=0,homing=0,walls=0,parts=0,targets=0;
};
struct FlightTarget { Vec3 middle;world::Bounds box;Real feet,tall; };
struct FlightTargetWords { int64_t name=0,aimed=0; };
static_assert(sizeof(FlightNumbers)==24*sizeof(Real)&&sizeof(FlightWords)==26*sizeof(int64_t)&&sizeof(FlightTarget)==11*sizeof(Real));
constexpr size_t kStateNumbers=14,kStateWords=4+kMostChanges;
enum FlightAsk : int32_t { FlightTargets=1,FlightWall,FlightClear,FlightNew,FlightHit,FlightHurt,FlightWallHit };
template<class T,class S> Items lent(S& s){return items(std::span(reinterpret_cast<T*>(&s),sizeof(S)/sizeof(T)));}

void give(FlightNumbers& n,FlightWords& w,const projectile::State& s,Real speed) {
    n.way=s.direction;n.left=s.distanceLeft;n.life=s.lifetimeLeft;n.age=s.age;n.wide=s.radius;n.scale=s.damageScale;n.pull=s.gravity;n.rise=s.verticalSpeed;n.speed=speed;
    w.next=s.cursor;w.used=s.consumed;w.room=s.splitBudget;w.curved=s.ballistic;
    std::copy(s.remaining.begin(),s.remaining.end(),w.counts);
}
void take(projectile::State& s,Real& speed,const FlightNumbers& n,const FlightWords& w) {
    s.direction=n.way;s.distanceLeft=n.left;s.lifetimeLeft=n.life;s.age=n.age;s.radius=n.wide;s.damageScale=n.scale;s.gravity=n.pull;s.verticalSpeed=n.rise;speed=n.speed;
    s.cursor=uint16_t(w.next);s.consumed=uint16_t(w.used);s.splitBudget=uint16_t(w.room);
    std::copy_n(w.counts,s.remaining.size(),s.remaining.begin());
}
Vec3 velocityOf(const Projectile& p){return p.program.direction*p.programSpeed+Vec3{Real{},p.program.verticalSpeed,Real{}};}
}

// All direct effects (wounds, shields, loot, events) happen at the original time, before the next shot moves.
bool ActorHost::stepProgrammedProjectile(Simulation& sim,Projectile& p,std::vector<Projectile>& children,std::size_t liveCount) {
    auto& all=state(sim);const auto& weapon=config_.weapons[p.weapon];const auto& flight=weapon.flight;auto& s=p.program;
    if(flight.modifiers.size()>kMostChanges||s.remaining.size()!=flight.modifiers.size())throw std::logic_error("actor: shot of another program");
    std::vector<Real> changes;std::vector<int64_t> changes4;
    for(const auto& m:flight.modifiers) {
        changes.insert(changes.end(),{m.factor,m.radius,m.angle,m.after});
        changes4.insert(changes4.end(),{int64_t(m.kind),int64_t(m.count),int64_t(m.timed)});
    }
    FlightNumbers n{},other{};FlightWords w,otherWords;
    n.pos=p.pos;n.hard=p.penetration;n.limit=config_.worldLimit;n.head=weapon.headMultiplier;n.limb=weapon.limbMultiplier;
    w.damage=p.damage;w.homing=flight.homing;w.walls=flight.blockTerrain;w.parts=config_.systems.enabled;
    give(n,w,s,p.programSpeed);

    struct Who { Entity key,grid; };
    std::vector<Who> who;std::vector<FlightTarget> targets;std::vector<FlightTargetWords> names;
    size_t most=characterCount(sim)+vehicles(sim).size();
    forEachGridBody(sim,[&](Entity,const GridBody&){++most;});
    targets.resize(most);names.resize(most);   // nobody joins while a shot flies
    Who struck;uint32_t wall=0;
    auto ask=[&](int32_t kind,int32_t a,int32_t b)->bool {
        const auto taken=[&]{p.pos=n.pos;p.damage=int32_t(w.damage);p.penetration=n.hard;};
        const Vec3 extent{n.thick,n.thick,n.thick};
        switch(kind) {
            case FlightTargets: {
                who.clear();
                const auto add=[&](Entity key,Vec3 middle,world::Bounds box,Real feet,Real tall,Entity grid) {
                    if(projectile::seen(s,key))return;
                    if(who.size()>=most)throw std::logic_error("actor: a new body in the way of a shot");
                    targets[who.size()]={middle,box,feet,tall};names[who.size()]={int64_t(key.index),key==p.programTarget};
                    who.push_back({key,grid});
                };
                const auto poses=livePoses(sim);const uint8_t team=poses[p.owner-1].team;
                for(const auto& actor:poses) {
                    if(actor.slot==p.owner||actor.health<=0||(!config_.friendlyFire&&actor.team==team))continue;
                    const auto box=actorBounds(actor,config_.motor);
                    add({actor.slot,actor.life},(box.min+box.max)/2_fx,box,actor.pos.y,stanceHeight(actor,config_.motor),{});
                }
                for(const auto& v:vehicles(sim))if(v.health>0&&v.driver!=p.owner)
                    add({201u+v.id,0},v.pos+Vec3{Real{},1_fx,Real{}},{v.pos-Vec3{1_fx,Real{},2_fx},v.pos+Vec3{1_fx,2_fx,2_fx}},{},{},{});
                forEachGridBody(sim,[&](Entity e,const GridBody& body) {
                    if(body.structure&&flight.blockTerrain)return;   // a collider: a wall
                    if(!body.hostileTo(team)&&!(config_.friendlyFire&&body.team))return;
                    add({kGridTargetBit|e.index,e.gen+1},(body.min+body.max)/2_fx,{body.min,body.max},{},{},e);
                });
                w.targets=int64_t(who.size());return true;
            }
            case FlightWall: {
                const Vec3 end=n.pos+n.by;wall=0;
                world::Bounds bounds{{fxMin(n.pos.x,end.x),fxMin(n.pos.y,end.y),fxMin(n.pos.z,end.z)},{fxMax(n.pos.x,end.x),fxMax(n.pos.y,end.y),fxMax(n.pos.z,end.z)}};
                bounds.min=bounds.min-extent;bounds.max+=extent;
                for(const auto id:collision_.query(bounds)) {
                    if(std::find(p.pierced,p.pierced+p.piercedCount,id)!=p.pierced+p.piercedCount)continue;
                    const auto hit=collision_.castCollider(id,n.pos,n.by,extent);
                    if(hit.hit&&hit.fraction<=n.part&&(!wall||hit.fraction<n.part||id<wall)) { n.part=hit.fraction;wall=id; }
                }
                if(!wall)return false;
                const auto material=penetrable_.find(wall);
                w.through=material!=penetrable_.end()&&n.hard>=material->second&&p.piercedCount<8;
                if(w.through) { n.wall=material->second;p.pierced[p.piercedCount++]=wall; }
                return true;
            }
            case FlightClear: return !collision_.cast(n.pos,n.by,extent).hit;
            case FlightNew: {
                if(liveCount+children.size()>=256)return false;
                taken();
                Projectile child=p;child.id=all.nextObject++;child.program.origin=projectile::FlightOrigin(a);
                take(child.program,child.programSpeed,other,otherWords);
                child.programTarget=b<0?Entity{}:who[size_t(b)].key;child.velocity=velocityOf(child);child.remaining=child.program.distanceLeft;
                children.push_back(std::move(child));return true;
            }
            case FlightHit:
                if(s.hit.size()>=256)return false;
                struck=who[size_t(a)];s.hit.push_back(struck.key);return true;
            case FlightHurt:
                taken();
                if(struck.grid.valid())hitGrid(sim,p.owner,struck.grid,a,p.weapon);
                else if(struck.key.gen)damage(sim,p.owner,character(sim,uint8_t(struck.key.index)),a,b!=0);
                else damageVehicle(sim,p.owner,struck.key.index-201u,a);
                sim.emit({hostEventType(sim.world(),1),p.owner,{},{},struck.grid.valid()?0:int32_t(struck.key.index),p.pos});return true;
            case FlightWallHit:
                if(const auto building=gridColliders_.find(wall);building!=gridColliders_.end())hitGrid(sim,p.owner,building->second,a,p.weapon);
                return true;
        }
        return false;
    };
    std::exception_ptr failure;
    auto safe=[&](int32_t kind,int32_t a,int32_t b) {
        if(failure)return false;
        try { return ask(kind,a,b); } catch(...) { failure=std::current_exception();return false; }
    };
    bool alive=false;
    {
        const ThreadMemory memory;
        alive=pick<Real>(nemi_fdg_flight,nemi_fdg_flight_float)(lent<Real>(n),lent<int64_t>(w),items(std::span(changes)),items(std::span(changes4)),
            items(std::span(reinterpret_cast<Real*>(&other),kStateNumbers)),items(std::span(reinterpret_cast<int64_t*>(&otherWords),kStateWords)),
            items(std::span(reinterpret_cast<Real*>(targets.data()),11*most)),items(std::span(reinterpret_cast<int64_t*>(names.data()),2*most)),value(sim.dt()),
            {[](void* f,int32_t kind,int32_t a,int32_t b){return (*static_cast<decltype(safe)*>(f))(kind,a,b);},&safe});
    }
    if(failure)std::rethrow_exception(failure);
    p.pos=n.pos;p.damage=int32_t(w.damage);p.penetration=n.hard;
    take(s,p.programSpeed,n,w);
    p.velocity=velocityOf(p);p.remaining=s.distanceLeft;
    return alive;
}

void ActorHost::tickProjectilePrograms(Simulation& sim) {
    // Ascending id (creation order). A projectile that ends is removed after the pass (no other projectile is
    // read meanwhile); branches spawned this tick are appended after all existing ones, in spawn order.
    World& world=sim.world();
    std::vector<Projectile> children;
    const auto ordered=projectileEntities(sim);
    std::size_t liveCount=ordered.size();
    std::vector<Entity> expired;
    for(const Entity e:ordered) {
        auto* p=world.tryGet<Projectile>(e);
        if(!p||!p->program.enabled)continue;
        if(!stepProgrammedProjectile(sim,*p,children,liveCount)) {
            sim.emit(SimEvent::motionFinished(e,p->pos,p->owner));
            expired.push_back(e);
            --liveCount;   // the removed shot no longer counts against the limit for later branches
        }
    }
    for(const Entity e:expired)world.destroy(e);
    for(auto& child:children)spawnProjectile(sim,std::move(child));
}
}

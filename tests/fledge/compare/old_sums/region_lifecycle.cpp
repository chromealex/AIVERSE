// Baseline for region_lifecycle_test.fdg. Use the native Simulation scheduler.
#include "engine/mechanics/world/RegionLifecycleRuntime.h"
#include <iostream>

using namespace nemi;
using namespace nemi::world;
using Life=RegionLifecycleRuntime;
constexpr Cell home{0,-1,2};
constexpr Cell other{0,-1,3};
struct Brain { uint32_t tick=0; };
void io(Archive& a,Brain& v){a(v.tick);}
struct Links { std::vector<Entity> all; };

struct Host {
    Entity member, stranger;
    bool wake=false;
    std::string name()const{return "region-lifecycle";}
    void setup(Simulation& sim,const Json&,const Json&) {
        RegionDormancyController c;
        if(!c.registerComponent<Brain>("clock"))throw std::runtime_error("codec");
        Life::GuardedPolicy p;
        p.plan.addElapsed<Brain>("clock",&Brain::tick,[](Brain&,uint64_t,uint64_t){return true;});
        p.mayPark=[](const Simulation&,Cell,std::span<const Entity>){return true;};
        p.mayWake=[this](const Simulation&,Cell,std::span<const Entity>){return wake;};
        p.references.addComponent<Links>([](const Links& v,auto report){for(auto e:v.all)report(e);});
        Life::installGuarded(sim,std::move(c),std::move(p),1);
        auto& w=sim.world();
        member=w.create();
        stranger=w.create();
        w.add<Transform>(member,Transform{});
        w.add<Brain>(member,Brain{});
        w.add<Links>(stranger,Links{{member}});
        if(!RegionEcsBridge::bindNew(w,*w.resource<RegionEntityLedger>(),member,101,home))
            throw std::runtime_error("bind");
    }
    void applyCommand(Simulation&,const Command&){}
    void hashState(Simulation&,Hasher&){}
    bool serializeState(Simulation&,Archive&){return true;}
    int result(Simulation&){return 0;}
};
static void show(Simulation& sim) {
    auto q=*sim.world().resourceConst<RegionActivationQueue>();
    auto e=sim.module().as<Host>().member;
    auto b=sim.world().tryGetConst<Brain>(e);
    std::string bytes;
    Archive a(&bytes);
    io(a,q);
    if(!a.ok())throw std::runtime_error("queue");
    std::cout << q.pending.size() << ' ' << q.applied << ' ' << (b?int(b->tick):-1)
              << ' ' << bytes.size() << ' ' << fnv1a64(bytes,kFnv64Offset) << '\n';
}
static unsigned shared(const World& a,const World& b) {
    return unsigned(a.resourceConst<RegionActivationQueue>()==b.resourceConst<RegionActivationQueue>())
        +unsigned(a.resourceConst<RegionEntityLedger>()==b.resourceConst<RegionEntityLedger>())
        +unsigned(a.resourceConst<RegionColdStore>()==b.resourceConst<RegionColdStore>());
}
static int run(bool cow){
    Simulation sim(SimConfig{},std::make_unique<Host>());
    sim.setup(Json::object(),Json::object());
    auto& h=sim.module().as<Host>();
    Life::request(sim,other,true);
    Life::request(sim,home,true);
    Life::request(sim,home,false);
    Life::request(sim,home,false);
    show(sim);
    sim.step();
    show(sim);
    sim.world().destroy(h.stranger);
    sim.step();
    show(sim);
    // The failed tick left the live component behind. Synchronize before retry.
    sim.world().get<Brain>(h.member).tick=sim.tick();
    sim.step();
    show(sim);
    Life::request(sim,home,true);
    sim.step();
    show(sim);
    sim.world().enableCowSnapshots(cow);
    SimSnapshot snap;
    sim.saveState(snap);
    std::cout << "captured " << shared(sim.world(),snap.world) << '\n';
    Life::request(sim,home,true);
    Life::cancel(sim,{42,0,0});
    std::cout << "repeated " << shared(sim.world(),snap.world) << '\n';
    h.wake=true;
    sim.step();
    show(sim);
    std::cout << "woken " << shared(sim.world(),snap.world) << '\n';
    sim.loadState(snap);
    show(sim);
    sim.step();
    show(sim);
    if(!Life::cancel(sim,other)||!Life::cancel(sim,other))return 1;
    show(sim);
    SimSnapshot idle;
    sim.saveState(idle);
    sim.step();
    std::cout << "idle " << shared(sim.world(),idle.world) << '\n';
    return 0;
}
int main(){return run(false)||run(true);}

// Reference for tests/fledge/modules/region_dormancy_test.fdg.
#include "engine/mechanics/world/RegionColdStore.h"
#include "engine/sim/PersistentEcs.h"
#include <iostream>

using namespace nemi;
using namespace nemi::world;
struct Brain { int32_t n=0; uint32_t tick=0; };
struct Engine { int32_t wear=0; };
void io(Archive& a,Brain& b){a(b.n,b.tick);}
void io(Archive& a,Engine& e){a(e.wear);}
static void show(RegionColdStore& store) {
    std::string bytes;
    Archive w(&bytes);
    io(w,store);
    if(!w.ok()) throw std::runtime_error("archive");
    std::cout << store.size() << ' ' << bytes.size() << ' ' << fnv1a64(bytes,kFnv64Offset) << '\n';
}
// Exercise the actual template with the engine's save registry, without
// a full Simulation and unrelated game systems.
struct Host {
    World w;
    PersistentEcsRegistry parts;
    template<class T> void registerPersistentResource(std::string id,uint32_t version) {
        parts.registerResource<T>(id,version);
    }
    template<class T> void registerPersistentComponent(std::string id,uint32_t version) {
        parts.registerComponent<T>(w,id,version);
    }
    void addPersistentLoadValidator(std::string name,PersistentEcsRegistry::LoadValidator check) {
        parts.addLoadValidator(name,check);
    }
    std::string save() {
        std::string bytes;
        Archive a(&bytes);
        if(!parts.serialize(a,w))throw std::runtime_error("invalid persistent data");
        std::cout << bytes.size() << ' ' << fnv1a64(bytes,kFnv64Offset) << '\n';
        return bytes;
    }
};
static bool persistence(bool anchors) {
    Host h;
    registerRegionColdState(h,regionTransformPosition,anchors);
    auto absent=h.save();
    auto& w=h.w;
    auto e=w.create();
    RegionEntityLedger b;
    Cell cell{0,1,-2};
    if(!b.spawn(101,cell))return false;
    w.setResource<RegionEntityLedger>(b);
    w.add<RegionStableIdentity>(e,RegionStableIdentity{101});
    Transform t{};
    t.pos.x=Real::fromInt(1);
    w.add<Transform>(e,t);
    w.add<Brain>(e,Brain{20,3});
    RegionDormancyController c;
    RegionColdStore s;
    if(anchors)c.enableDormantAnchors();
    if(!c.registerComponent<Brain>("brain",2)||!c.parkGroup(w,b,s,std::span(&e,1),cell))return false;
    w.setResource<RegionColdStore>(s);
    const auto parked=h.save();
    w.get<RegionDormant>(e).marker=2;
    const auto invalid=h.save();
    Archive read(parked);
    if(!h.parts.serialize(read,w))return false;
    std::string why;
    Archive bad(invalid);
    if(h.parts.serialize(bad,w,&why)||w.get<RegionDormant>(e).marker!=1)return false;
    std::cout << why << '\n';
    Archive empty(absent);
    return h.parts.serialize(empty,w)&&!w.resourceConst<RegionColdStore>()&&!w.has<RegionDormant>(e);
}
int main() {
    if(!persistence(false)||!persistence(true))return 9;
    World w;
    RegionEntityLedger ledger;
    RegionColdStore store;
    RegionDormancyController c;
    RegionDormancyController::ColdAdvancePlan plan;
    c.enableDormantAnchors();
    Cell cell{0,1,-2};
    Entity members[2];
    for(int i=0;i<2;++i) {
        auto e=members[i]=w.create();
        auto id=uint64_t(101-i);
        if(!ledger.spawn(id,cell))return 1;
        w.add<RegionStableIdentity>(e,RegionStableIdentity{id});
        w.add<Transform>(e,Transform{});
        w.add<Brain>(e,Brain{20+i,3});
        if(!i)w.add<Engine>(e,Engine{7});
    }
    auto yes=[](const World&,Cell,std::span<const Entity>){return true;};
    auto no=[](const World&,Cell,std::span<const Entity>){return false;};
    bool refuse=false;
    std::vector<uint64_t> trace;
    if(!c.registerComponent<Brain>("brain",2)||!c.registerComponent<Engine>("engine")||
       !plan.addPaused<Engine>("engine")||
       !plan.addElapsed<Brain>("brain",&Brain::tick,[&](Brain& b,uint64_t id,uint64_t elapsed){
           trace.push_back(id);
           b.n+=int32_t(elapsed);
           return !refuse||id!=101;
       }))return 2;
    std::string error;
    if(!c.parkGroupGuarded(w,ledger,store,members,cell,3,plan,yes,&error))return 3;
    show(store);
    if(c.advanceAndWakeGroup(w,ledger,store,members,cell,5,plan,no,&error)||!trace.empty())return 4;
    std::cout << error << '\n';
    refuse=true;
    if(c.advanceGroup(w,ledger,store,members,cell,8,plan,&error))return 5;
    std::cout << error << ' ' << trace.at(0) << ' ' << trace.at(1) << '\n';
    show(store);
    refuse=false;
    if(!c.advanceGroup(w,ledger,store,members,cell,8,plan,&error))return 6;
    show(store);
    if(!c.setRegionActiveGuarded(w,ledger,store,cell,true,10,plan,yes,yes,&error))return 7;
    std::cout << w.get<Brain>(members[0]).n << ' ' << w.get<Brain>(members[1]).n << ' '
              << w.get<Brain>(members[1]).tick << ' ' << w.get<Engine>(members[0]).wear << ' '
              << w.countExisting<RegionDormantAnchor>() << ' ' << store.size() << '\n';
    if(!c.setRegionActive(w,ledger,store,cell,false,&error)||
       !c.retireDormant(w,ledger,store,members[0],cell,&error))return 8;
    show(store);
    std::cout << ledger.lastRevision() << ' ' << ledger.isRetired(101) << ' ' << w.alive(members[0]) << '\n';
}

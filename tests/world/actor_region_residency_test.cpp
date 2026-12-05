// W1.40: real ActorHost region residency. Regions without an observer park
// their loot and resting arcade vehicles through the shared guarded region
// lifecycle and restore them before an observer arrives. The gameplay
// projection (characters, every loot item and vehicle, resident or parked)
// must match an all-resident reference run tick by tick.
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/world/RegionLifecycleRuntime.h"
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>

using namespace aiverse;
namespace wd=aiverse::world;

namespace {
Json baseMap() {
    // Flat floor along +z; a car next to player 1; loot and a second car
    // along and beyond the route; player 2 stays near the origin.
    return Json::parse(R"({"players":[{"team":1},{"team":2}],
        "spawns":[[4,2,4],[-60,2,-60]],
        "colliders":[{"id":1,"min":[-100,-2,-100],"max":[100,0,2000]}],
        "loot":[{"type":2,"pos":[30,1,200]},{"type":9,"count":3,"pos":[30,1,500]},
                {"type":2,"pos":[-30,1,900]},{"type":9,"count":5,"pos":[30,1,1300]},
                {"type":2,"pos":[-60,1,-40]}],
        "vehicles":[{"pos":[6,2,4],"speed":50},{"pos":[60,2,1500],"speed":20}]})");
}
Json rulesFor(bool residency,const char* mode="deathmatch") {
    Json rules=Json::parse(R"({"actor":{"tickRate":60,"maxPlayers":2,"mechanics":{"enabled":true},
        "weapon":{"range":20}}})");
    rules.member("actor").set("mode",Json::string(mode));
    rules.set("regionOwnership",residency?
        Json::parse(R"({"residency":{"radius":2,"maxTransitionsPerTick":4}})"):Json::object());
    return rules;
}
std::unique_ptr<Simulation> make(bool residency) {
    auto sim=std::make_unique<Simulation>(SimConfig{71,60,0,true},std::make_unique<game::GameCore>());
    sim->setup(rulesFor(residency),baseMap());
    return sim;
}
template<class T> std::string bytesOf(T value) {
    std::string bytes;
    Archive a(&bytes);
    io(a,value);
    AIVERSE_TEST_CHECK(a.ok());
    return bytes;
}
// Canonical gameplay projection by semantic id; parked payloads are read
// from the persisted cold store with the same component codec.
std::string projection(const Simulation& sim) {
    const World& w=sim.world();
    std::map<uint32_t,std::string> loot,cars;
    w.eachExistingConst<actor::Loot>([&](Entity,const actor::Loot& l){loot[l.id]=bytesOf(l);});
    w.eachExistingConst<actor::Vehicle>([&](Entity,const actor::Vehicle& v){cars[v.id]=bytesOf(v);});
    if(const auto* cold=w.resourceConst<wd::RegionColdStore>())
        w.eachExistingConst<wd::RegionDormant>([&](Entity e,const wd::RegionDormant&) {
            const auto* tag=w.tryGetConst<wd::RegionStableIdentity>(e);
            AIVERSE_TEST_CHECK(tag);
            const auto* record=cold->find(tag->id);
            AIVERSE_TEST_CHECK(record && record->components.size()==1);
            for(const auto& [name,blob]:record->components) {
                Archive a(blob.bytes);
                if(name=="aiverse.actor.loot"){actor::Loot l;io(a,l);AIVERSE_TEST_CHECK(a.ok());loot[l.id]=blob.bytes;}
                else if(name=="aiverse.actor.vehicle"){actor::Vehicle v;io(a,v);AIVERSE_TEST_CHECK(a.ok());cars[v.id]=blob.bytes;}
                else AIVERSE_TEST_CHECK(false);
            }
        });
    std::string out;
    for(const auto& c:actor::host(sim).snapshots(sim))out+=bytesOf(c);
    for(const auto& [id,b]:loot)out+="L"+std::to_string(id)+b;
    for(const auto& [id,b]:cars)out+="V"+std::to_string(id)+b;
    const auto& s=actor::host(sim).state(sim);
    out+=std::to_string(s.nextObject)+"/"+std::to_string(s.winner);
    return out;
}
size_t dormantCount(const Simulation& sim) {
    size_t n=0;
    sim.world().eachExistingConst<wd::RegionDormant>([&](Entity,const wd::RegionDormant&){++n;});
    return n;
}
void send(Simulation& sim,uint32_t seq,int32_t forward,actor::Action action=actor::Action::None) {
    actor::Input in;
    in.forward=forward;in.sequence=seq;in.viewTick=sim.tick();in.action=action;
    auto cmd=actor::command(1,in);
    cmd.tick=sim.tick();
    sim.inject(cmd);
}
void stepChecked(Simulation& sim) {
    const auto before=sim.tick();
    sim.step();
    AIVERSE_TEST_CHECK(sim.tick()==before+1);   // no refused (paused) tick
}

void testParkSaveRestore() {
    auto res=make(true),ref=make(false);
    AIVERSE_TEST_CHECK(actor::host(*res).residencyRadius()==2);
    AIVERSE_TEST_CHECK(projection(*res)==projection(*ref));
    stepChecked(*res);stepChecked(*ref);
    stepChecked(*res);stepChecked(*ref);
    // Four far loot items and the far car are parked, the near ones are not.
    AIVERSE_TEST_CHECK(dormantCount(*res)==5);
    AIVERSE_TEST_CHECK(res->world().countExisting<actor::Loot>()==1);
    AIVERSE_TEST_CHECK(res->world().countExisting<actor::Vehicle>()==1);
    const auto* cold=res->world().resourceConst<wd::RegionColdStore>();
    AIVERSE_TEST_CHECK(cold && cold->size()==5);
    const auto* ledger=res->world().resourceConst<wd::RegionEntityLedger>();
    AIVERSE_TEST_CHECK(ledger && ledger->liveCount()==2+5+2);
    res->world().eachExistingConst<wd::RegionDormant>([&](Entity e,const wd::RegionDormant&) {
        AIVERSE_TEST_CHECK(res->world().has<wd::RegionDormantAnchor>(e));
        AIVERSE_TEST_CHECK(actor::ActorHost::regionPositionReader()(res->world(),e).has_value());
    });
    AIVERSE_TEST_CHECK(projection(*res)==projection(*ref));
    // Server restart: a fresh process loads the native save and keeps
    // the parked payloads, identities and owners.
    auto restarted=make(true);
    std::string error;
    AIVERSE_TEST_CHECK(restarted->deserialize(res->serialize(),&error));
    AIVERSE_TEST_CHECK(restarted->checksum()==res->checksum());
    AIVERSE_TEST_CHECK(dormantCount(*restarted)==5);
    AIVERSE_TEST_CHECK(projection(*restarted)==projection(*ref));
    // Teleport player 1 next to the far car: the next tick wakes its region
    // and the neighbouring loot before gameplay, with unchanged values.
    for(auto* sim:{restarted.get(),ref.get()}) {
        auto p=actor::host(*sim).character(*sim,1);
        p.pos={40_fx,2_fx,1480_fx};
    }
    restarted->world().enableCowSnapshots();
    SimSnapshot snapshot;
    restarted->saveState(snapshot);
    stepChecked(*restarted);stepChecked(*ref);
    AIVERSE_TEST_CHECK(actor::host(*restarted).residencyDiagnostics().wakes>=1);
    AIVERSE_TEST_CHECK(restarted->world().countExisting<actor::Vehicle>()==2);
    AIVERSE_TEST_CHECK(projection(*restarted)==projection(*ref));
    const auto afterWake=restarted->checksum();
    restarted->loadState(snapshot);
    stepChecked(*restarted);
    AIVERSE_TEST_CHECK(restarted->checksum()==afterWake);
    AIVERSE_TEST_CHECK(projection(*restarted)==projection(*ref));
}

// A player drives a car through ~47 regions. Regions behind are parked,
// regions ahead woken before arrival; no tick is refused and the projection
// equals the all-resident reference on every tick, across a native
// save/restart in the middle and a snapshot rollback.
void testSeamlessDrive() {
    auto res=make(true),ref=make(false);
    uint32_t seq=1;
    send(*res,seq,0,actor::Action::Interact);send(*ref,seq,0,actor::Action::Interact);++seq;
    stepChecked(*res);stepChecked(*ref);
    AIVERSE_TEST_CHECK(actor::host(*res).character(*res,1).vehicle!=0);
    uint32_t maxDormant=0,wakes=0,parks=0;
    SimSnapshot snapshot;
    for(int i=0;i<1800;++i) {
        if(i==600){res->world().enableCowSnapshots();res->saveState(snapshot);}
        if(i==650) {
            // Roll back 50 ticks and replay the same inputs.
            const auto expected=res->checksum();
            res->loadState(snapshot);
            for(uint32_t r=0;r<50;++r){send(*res,seq-50+r,1000);stepChecked(*res);}
            AIVERSE_TEST_CHECK(res->checksum()==expected);
        }
        if(i==900) {
            auto restarted=make(true);
            std::string error;
            AIVERSE_TEST_CHECK(restarted->deserialize(res->serialize(),&error));
            AIVERSE_TEST_CHECK(restarted->checksum()==res->checksum());
            res=std::move(restarted);
        }
        send(*res,seq,1000);send(*ref,seq,1000);++seq;
        stepChecked(*res);stepChecked(*ref);
        AIVERSE_TEST_CHECK(projection(*res)==projection(*ref));
        const auto& d=actor::host(*res).residencyDiagnostics();
        maxDormant=std::max<uint32_t>(maxDormant,d.dormant);
        wakes+=d.wakes;parks+=d.parkRequests;
        AIVERSE_TEST_CHECK(d.cancelled==0);
    }
    const auto car=actor::host(*res).character(*res,1);
    AIVERSE_TEST_CHECK(car.vehicle!=0 && car.pos.z>1400_fx);
    AIVERSE_TEST_CHECK(maxDormant>=4 && wakes>=3 && parks>=3);
    std::cout<<"seamless drive: max parked "<<maxDormant<<", region wakes "<<wakes
             <<", park requests "<<parks<<", final z "<<car.pos.z.toInt()<<"\n";
}

void testConfiguration() {
    auto bad=[](Json rules,const char* mode) {
        try {
            Simulation sim(SimConfig{71,60,0,true},std::make_unique<game::GameCore>());
            rules.member("actor").set("mode",Json::string(mode));
            sim.setup(rules,baseMap());
        } catch(const std::exception&) {return true;}
        return false;
    };
    AIVERSE_TEST_CHECK(bad(rulesFor(true),"bomb"));
    Json unknown=rulesFor(false);
    unknown.set("regionOwnership",Json::parse(R"({"residency":{"radius":2,"speed":1}})"));
    AIVERSE_TEST_CHECK(bad(unknown,"deathmatch"));
    Json zero=rulesFor(false);
    zero.set("regionOwnership",Json::parse(R"({"residency":{"radius":0}})"));
    AIVERSE_TEST_CHECK(bad(zero,"deathmatch"));
    // The plain opt-in block is unchanged: no cold store, no queue.
    auto plain=make(false);
    AIVERSE_TEST_CHECK(plain->world().resourceConst<wd::RegionEntityLedger>());
    AIVERSE_TEST_CHECK(!plain->world().resourceConst<wd::RegionColdStore>());
    AIVERSE_TEST_CHECK(actor::host(*plain).residencyRadius()==0);
}
} // namespace

int main() {
    testConfiguration();
    testParkSaveRestore();
    testSeamlessDrive();
    std::cout<<"actor_region_residency_test passed\n";
    return 0;
}

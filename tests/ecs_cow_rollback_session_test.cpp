// Real RollbackSession parity with incremental COW snapshots OFF and ON.
// Build via tests/run_ecs_experiment_suite.sh.
#include "engine/net/Rollback.h"
#include "tests/AlwaysCheck.h"
#include <cstdint>
#include <iostream>
#include <memory>
#include <vector>
using namespace aiverse;
using namespace aiverse::net;
struct Position {int64_t x=0;};
struct Velocity {int64_t v=1;};
struct Score {int64_t points=0;};
class Toy : public GameModule {
public:
    std::string name() const override{return "cow-rollback";}
    void setup(Simulation& sim,const Json&,const Json&) override {
        for(uint32_t i=0;i<1024;++i) {
            auto e=sim.world().create();
            sim.world().add<Position>(e,Position{int64_t(i)});
            sim.world().add<Velocity>(e,Velocity{int64_t(i%4+1)});
        }
        sim.world().setResource<Score>();
        sim.addSystem("update",[](Simulation& sim){
            auto& w=sim.world();
            w.each<Position,Velocity>([](Entity,Position& p,Velocity& v){p.x+=v.v;});
            w.resource<Score>()->points+=1;
        });
    }
    void applyCommand(Simulation& sim,const Command& cmd) override {
        sim.world().resource<Score>()->points+=cmd.param;
    }
    void hashState(Simulation& sim,Hasher& h) override {
        sim.world().each<Position,Velocity>([&](Entity e,Position& p,Velocity& v){
            h.u64(e.packed());h.i64(p.x);h.i64(v.v);
        });
        h.i64(sim.world().resource<Score>()->points);
    }
    int result(Simulation&) override{return 0;}
};
struct Result {uint64_t hash;uint32_t tick,rollbacks;};
static Result run(bool incremental) {
    Simulation sim({99,20,1,true},std::make_unique<Toy>());
    sim.setup(Json::object(),Json::object());
    SessionConfig cfg;
    cfg.rollbackWindow=8;
    cfg.inputDelay=1;
    cfg.incrementalWorldSnapshots=incremental;
    {
        RollbackSession session(sim,cfg,{1},
            [](uint32_t,const std::vector<Command>&){},
            [](uint32_t,uint64_t){});
        AIVERSE_TEST_CHECK(sim.world().cowSnapshotsEnabled()==incremental);
        for(int i=0;i<5;++i)session.update(0.05,uint64_t(i*50));
        AIVERSE_TEST_CHECK(sim.tick()==5);
        Command delayed;
        delayed.tick=2;delayed.player=2;delayed.seq=1;delayed.type=1;delayed.param=37;
        session.confirm(0,3,{delayed});
        // Update with zero seconds still applies correction and replay.
        session.update(0.0,250);
        AIVERSE_TEST_CHECK(session.stats().rollbacks>=1);
        for(int i=5;i<8;++i)session.update(0.05,uint64_t(i*50));
        return {sim.checksum(),sim.tick(),session.stats().rollbacks};
    }
}
static void sessionRoleChecks() {
    Simulation sim({},std::make_unique<Toy>());
    sim.setup(Json::object(),Json::object());
    Command input;
    input.player=1;input.seq=1;input.type=1;input.param=35;
    auto receive=[](uint32_t,const std::vector<Command>&){};
    auto checksum=[](uint32_t,uint64_t){};
    {
        RollbackSession session(sim,{}, {1}, receive,checksum);
        AIVERSE_TEST_CHECK(sim.role()==WorldRole::LockstepPeer && !sim.hasLocalAuthority());
        auto other=input;other.player=2;
        AIVERSE_TEST_CHECK(sim.submit(other)==0);
        sim.inject(input); // caller cannot bypass the lockstep buffer
        session.confirm(0,1,{input});
        session.update(.05,0);
        AIVERSE_TEST_CHECK(sim.tick()==1 && sim.executedCommands().size()==1);
        AIVERSE_TEST_CHECK(sim.world().resource<Score>()->points==36);
    }
    const auto tick=sim.tick();
    sim.step();
    AIVERSE_TEST_CHECK(sim.tick()==tick && !sim.hasLocalAuthority() && sim.submit(input)==0);
    AIVERSE_TEST_CHECK(!sim.canAttachSession(WorldRole::Mirror));
    for(auto role:{WorldRole::Authority,WorldRole::Offline,WorldRole::Mirror,WorldRole::Replay,WorldRole::ReplicaClient}){
        SimConfig cfg;cfg.role=role;
        Simulation incompatible(cfg,std::make_unique<Toy>());
        bool refused=false;
        try { RollbackSession session(incompatible,{}, {1},receive,checksum); }
        catch(const std::invalid_argument&) { refused=true; }
        AIVERSE_TEST_CHECK(refused && incompatible.role()==role && !incompatible.hasCommandSink());
    }
}

static void checkpointRecovery() {
    SimConfig conf{99,20,1,true};
    Simulation source(conf,std::make_unique<Toy>()), restored(conf,std::make_unique<Toy>());
    source.setup(Json::object(),Json::object());
    restored.setup(Json::object(),Json::object());
    SessionConfig cfg;
    cfg.checksumInterval=2;
    cfg.retainCheckpoints=true;
    auto frame=[](uint32_t,const std::vector<Command>&){};
    auto checksum=[](uint32_t,uint64_t){};
    RollbackSession a(source,cfg,{1},frame,checksum);
    a.update(.1,100);
    AIVERSE_TEST_CHECK(!a.checkpoint(2,source.checksum()));
    Command c;
    c.player=1;c.seq=1;c.tick=1;c.type=1;c.param=41;
    a.confirm(0,2,{c});
    a.update(0,100);
    const auto hash=source.checksum();
    AIVERSE_TEST_CHECK(!a.checkpoint(2,hash^1));
    auto state=a.checkpoint(2,hash);
    AIVERSE_TEST_CHECK(state && state->tick==2);
    restored.loadState(*state);
    RollbackSession b(restored,cfg,{1},frame,checksum);
    AIVERSE_TEST_CHECK(restored.checksum()==hash && b.confirmedNext()==2);
    a.confirm(2,4,{});
    b.confirm(0,6,{c});
    a.update(.2,300);
    b.update(.2,300);
    AIVERSE_TEST_CHECK(source.tick()==6 && restored.tick()==6 && restored.checksum()==source.checksum());
    std::cout<<"PASS confirmed ECS checkpoint after correction and exact continuation\n";
}

int main(){
    checkpointRecovery();
    sessionRoleChecks();
    const auto deep=run(false),cow=run(true);
    AIVERSE_TEST_CHECK(deep.hash==cow.hash);
    AIVERSE_TEST_CHECK(deep.tick==cow.tick && deep.rollbacks==cow.rollbacks);
    std::cout<<"PASS RollbackSession deep-vs-incremental COW parity including late confirmations\n";
}

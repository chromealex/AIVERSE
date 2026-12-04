// Identical AI policy and persistent component schemas in two unrelated hosts.
#include <aiverselib/BehaviorEcs.h>
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <memory>

using namespace aiverse;
using namespace aiverse::lib;
struct ExplorerTag {std::uint32_t marker{1};};
struct WorkerTag {std::uint32_t marker{1};};
inline void io(Archive& a,ExplorerTag& tag){a(tag.marker);}
inline void io(Archive& a,WorkerTag& tag){a(tag.marker);}
template<class Tag>
class Host final: public GameModule {
public:
    Entity agent=kNullEntity;
    std::string name() const override { return "shared-ai-planning-test"; }
    void setup(Simulation& sim,const Json&,const Json&) override {
        registerAiPlanningComponents(sim);
        sim.registerPersistentComponent<Tag>("test.role",1);
        auto& world=sim.world();
        agent=world.create();
        world.add<Tag>(agent);
        world.add<AiPlanningInputComponent>(agent,AiPlanningInputComponent{7,0,{4,0}});
        world.add<AiPlanningIntentComponent>(agent);
        world.add<AiDispatchComponent>(agent);
        sim.addSystem("test.observe",[](Simulation& current) {
            auto* inputs=current.world().prepareExistingWrite<AiPlanningInputComponent>();
            if (!inputs) return;
            for (std::size_t i=0;i<inputs->size();++i) inputs->dataAt(i).sampleTick=current.tick();
        });
        const std::vector<AiAction> actions{{1,1,{},1,0},{2,1,{1,0},2,1},{3,1,{2,0},4,0}};
        addAiPlanningSystem(sim,"ai.plan",{{7,actions,32,128}});
        // A separate command owner commits the action to the same facts owner.
        // No plan evaluator mutates world facts or executes a gameplay action.
        sim.addSystem("test.commit",[](Simulation& current) {
            World& w=current.world();
            const World& read=w;
            std::vector<Entity> actors;
            read.eachExistingConst<AiPlanningInputComponent>([&](Entity e,const auto&){actors.push_back(e);});
            for (const auto e:actors) {
                const auto* intent=read.tryGetConst<AiPlanningIntentComponent>(e);
                if (!intent || !intent->action || intent->tick!=current.tick()) continue;
                const auto commit=[&](Entity actor,std::uint32_t action) {
                    auto* input=w.tryGet<AiPlanningInputComponent>(actor);
                    if (!input) return false;
                    switch(action) {
                    case 1: input->facts|=1;break;
                    case 2: if (!(input->facts&1)) return false;
                        input->facts=(input->facts|2)&~AiFacts{1};break;
                    case 3: if (!(input->facts&2)) return false;
                        input->facts|=4;break;
                    default:return false;
                    }
                    ++input->revision;
                    return true;
                };
                AIVERSE_TEST_CHECK(dispatchAiIntent(w,e,current.tick(),commit)==AiDispatchStatus::Accepted);
                AIVERSE_TEST_CHECK(dispatchAiIntent(w,e,current.tick(),commit)==AiDispatchStatus::Stale);
            }
        });
    }
    void applyCommand(Simulation&,const Command&) override {}
    void hashState(Simulation&,Hasher&) override {}
    bool serializeState(Simulation&,Archive&) override { return true; }
    int result(Simulation&) override { return 0; }
};
template<class Tag>
std::uint64_t exercise(bool cow) {
    auto owner=std::make_unique<Host<Tag>>();
    auto* host=owner.get();
    Simulation sim(SimConfig{73,20,0,true},std::move(owner));
    sim.setup(Json::object(),Json::object());
    if (cow) sim.world().enableCowSnapshots(true);
    sim.step();
    const auto& read=static_cast<const World&>(sim.world());
    const auto* initial=read.tryGetConst<AiPlanningInputComponent>(host->agent);
    AIVERSE_TEST_CHECK(initial && initial->facts==1);
    SimSnapshot snap;sim.saveState(snap);
    const auto serialized=sim.serialize();
    const auto checksum=sim.checksum();
    AIVERSE_TEST_CHECK(!serialized.empty());
    const auto finish=[&]() {
        sim.step();sim.step();sim.step();
        const auto* input=read.tryGetConst<AiPlanningInputComponent>(host->agent);
        const auto* result=read.tryGetConst<AiPlanningIntentComponent>(host->agent);
        AIVERSE_TEST_CHECK(input && input->facts==6);
        const auto* tag=read.tryGetConst<Tag>(host->agent);
        AIVERSE_TEST_CHECK(tag && tag->marker==1);
        AIVERSE_TEST_CHECK(result && result->status==AiPlanStatus::Found && result->action==0);
        return sim.checksum();
    };
    const auto expected=finish();
    sim.loadState(snap);
    AIVERSE_TEST_CHECK(sim.checksum()==checksum);
    AIVERSE_TEST_CHECK(finish()==expected);
    std::string error;
    AIVERSE_TEST_CHECK(sim.deserialize(serialized,&error));
    AIVERSE_TEST_CHECK(sim.checksum()==checksum);
    AIVERSE_TEST_CHECK(finish()==expected);
    return expected;
}
int main() {
    const auto baseline=exercise<ExplorerTag>(false);
    AIVERSE_TEST_CHECK(exercise<WorkerTag>(false)==baseline);
    AIVERSE_TEST_CHECK(exercise<ExplorerTag>(true)==baseline);
    AIVERSE_TEST_CHECK(exercise<WorkerTag>(true)==baseline);
    std::cout<<"PASS shared AI planning ECS save/restore and COW replay\n";
}

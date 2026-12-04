#include "WaypointModule.h"
#include "engine/game/GameCore.h"
#include <aiverselib/BehaviorAuthoredEcs.h>
#include <aiverselib/BehaviorGameOrders.h>
#include <array>
#include <set>

namespace {
using namespace aiverse;
using namespace aiverse::lib;
namespace g=aiverse::game;
using ai_waypoint_demo::RouteProgress;

struct Binding {
    Entity actor{};
    std::uint8_t owner{};
    std::uint32_t definition{};
    std::array<Vec3,2> points{};
};

bool eligible(g::GameCore& game,Simulation& sim,const Binding& b) {
    return aiGameOrderActor(game,sim,b.actor,b.owner);
}

class Waypoints final:public g::NativeModule {
public:
    void setup(g::GameCore& game,Simulation& sim,g::NativeState&,const Json& config) const override {
        using namespace ai_data;
        keys(config,"waypoints",{"planning","actors","authorizeCapture"});
        if (game.systems() || !game.rules().scriptedAI)
            throw std::invalid_argument("Waypoint demo requires the existing order capability and exclusive scripted AI seats");
        auto authored=readAiPlanning(required(config,"waypoints","planning"));
        if (!authored.sharedBudget)
            throw std::invalid_argument("Waypoint demo requires a shared budget");
        if(config.has("authorizeCapture")&&config["authorizeCapture"].type()!=Json::Type::Bool)
            throw std::invalid_argument("authorizeCapture must be boolean");
        const bool capture=config.getBool("authorizeCapture");
        if(bool(authored.capture)!=capture||(capture&&authored.capture->labels!=std::vector<std::uint32_t>{1,2}))
            throw std::invalid_argument("Waypoint capture requires explicit authorization and labels 1,2");
        // Project-owned action vocabulary. Validate all three planners against
        // actual route milestone semantics, not just syntax.
        for (const auto& d:authored.definitions) {
            if (d.actions.size()!=2 || d.actions[0].id!=1 || d.actions[1].id!=2)
                throw std::invalid_argument("Waypoint demo uses actions 1 and 2");
            for (const auto facts:{AiFacts{0},AiFacts{1},AiFacts{3}}) {
                const auto decision=evaluateAiDefinition(d,facts,{3,0},{});
                if (decision.status!=AiPlanStatus::Found || decision.action!=(facts==0?1u:facts==1?2u:0u))
                    throw std::invalid_argument("Waypoint planner must select the next actual milestone");
            }
        }
        const auto& grid=game.state(sim).grid;
        if (grid.surf) throw std::invalid_argument("Waypoint sample uses planar authored cells");
        std::vector<Binding> bindings;
        std::set<std::uint64_t> seen;
        const auto& rows=array(required(config,"waypoints","actors"),"waypoints.actors",256);
        if (rows.empty()) throw std::invalid_argument("No waypoint actors");
        for (std::size_t i=0;i<rows.size();++i) {
            const auto& row=rows[i];const auto p=at("waypoints.actors",i);
            keys(row,p,{"placedIndex","owner","definition","points"});
            const auto index=field(row,p,"placedIndex",0,65535);
            if (index>=game.mapPlaced().size()) fail(p,"missing placed entity");
            Binding b{game.mapPlaced()[index],static_cast<std::uint8_t>(field(row,p,"owner",1,255)),field(row,p,"definition"),{}};
            if (!eligible(game,sim,b) || !seen.insert(b.actor.packed()).second ||
                std::none_of(authored.definitions.begin(),authored.definitions.end(),[&](const auto& d){return d.id==b.definition;}))
                fail(p,"ineligible actor or unknown definition");
            const auto& points=array(required(row,p,"points"),p+".points",2);
            if (points.size()!=2) fail(p,"two destination cells required");
            for (std::size_t k=0;k<2;++k) {
                const auto q=at(p+".points",k);
                const auto& xy=array(points[k],q,2);
                if (xy.size()!=2) fail(q,"expected x,z cell");
                const auto x=u32(xy[0],q+".x",0,static_cast<std::uint32_t>(grid.w-1));
                const auto z=u32(xy[1],q+".z",0,static_cast<std::uint32_t>(grid.h-1));
                b.points[k]=grid.cellCenter(static_cast<int>(x),static_cast<int>(z));
                const auto* u=static_cast<const World&>(sim.world()).tryGetConst<g::Unit>(b.actor);
                if (!grid.passableAt(b.points[k],game.rules().types[u->type].pathLayer))
                    fail(q,"destination is blocked");
            }
            if (b.points[0]==b.points[1]) fail(p,"distinct destinations required");
            bindings.push_back(b);
        }
        std::sort(bindings.begin(),bindings.end(),[](auto a,auto b){return a.actor.packed()<b.actor.packed();});
        sim.registerPersistentComponent<RouteProgress>("demo.ai.route-progress",1);
        // All bindings are immutable, reconstructed from mapPlaced at setup;
        // native module config participates in GameCore's save/hash identity.
        sim.addSystem("demo.ai.observe",[bindings,&game](Simulation& current){
            auto& w=current.world();const World& read=w;
            for (const auto& b:bindings) {
                auto* progress=w.tryGet<RouteProgress>(b.actor);
                auto* input=w.tryGet<AiPlanningInputComponent>(b.actor);
                auto* participant=w.tryGet<AiBudgetParticipant>(b.actor);
                if (!progress||!input||!participant) continue;
                input->sampleTick=UINT32_MAX;participant->sampleTick=UINT32_MAX;
                if (!eligible(game,current,b)) continue;
                const auto* orders=read.tryGetConst<g::Orders>(b.actor);
                const auto* mobile=read.tryGetConst<g::Mobile>(b.actor);
                const auto* tr=read.tryGetConst<Transform>(b.actor);
                const bool idle=orders->queue.empty()&&!mobile->moving;
                auto& p=progress->progress;
                const bool arrived=p.visited<2 &&
                    (tr->pos-b.points[p.visited]).xz().length()<=Fixed::fromRatio(3,4);
                const auto* stamp=read.tryGetConst<AiDispatchComponent>(b.actor);
                const bool consumed=stamp&&stamp->stamp.consumed&&stamp->stamp.revision==p.revision;
                if (!ai_waypoint_demo::observe(p,true,idle,arrived,current.tick(),consumed)) continue;
                input->facts=ai_waypoint_demo::facts(p);
                input->revision=p.revision;input->sampleTick=current.tick();
                participant->revision=p.revision;participant->sampleTick=current.tick();
            }
        });
        installAiAuthoredRuntime(sim,std::move(authored),capture);
        for (const auto& b:bindings) {
            auto& w=sim.world();
            w.add<RouteProgress>(b.actor);
            w.add<AiBudgetParticipant>(b.actor,AiBudgetParticipant{aiChannelBit(AiChannel::Planning)});
            w.add<AiPlanningInputComponent>(b.actor,AiPlanningInputComponent{b.definition,0,{3,0}});
            w.add<AiPlanningIntentComponent>(b.actor);
            w.add<AiDispatchComponent>(b.actor);
        }
        sim.addSystem("demo.ai.command",[bindings,&game,capture](Simulation& current){
            for (std::size_t index=0;index<bindings.size();++index) {
                const auto& b=bindings[index];
                if (!eligible(game,current,b)) continue;
                auto& w=current.world();const World& read=w;
                const auto* progress=read.tryGetConst<RouteProgress>(b.actor);
                const auto* orders=read.tryGetConst<g::Orders>(b.actor);
                const auto* mobile=read.tryGetConst<g::Mobile>(b.actor);
                if (!progress||progress->progress.visited>=2||!orders->queue.empty()||mobile->moving) continue;
                // Pre-action features derived solely from this authorized
                // autonomous actor's task state, never from hidden opponents.
                const auto visited=progress->progress.visited;
                const auto desired=ai_waypoint_demo::desiredAction(progress->progress);
                const AiFeatures features{visited==0?1000:0,visited==1?1000:0,0,0,0,0,0,0};
                const auto delivery=dispatchAiGameOrder(game,current,b.actor,b.owner,
                    [&](const World&,Entity actor,std::uint32_t action)->std::optional<AiGameOrder>{
                        if(actor!=b.actor||action!=desired||action<1||action>2)return {};
                        return AiGameOrder{AiGameOrderKind::Move,b.points[action-1],kNullEntity};
                    },
                    [&](const World&,Entity actor,std::uint32_t action,const AiGameOrder& command){
                        return actor==b.actor&&action==desired&&command.kind==AiGameOrderKind::Move;
                    });
                const auto status=delivery.status;
                if(capture&&delivery.receipt){
                    // Exclusive demo capture owner. Sorted immutable binding
                    // ordinal plus tick gives strictly increasing IDs; no
                    // player ID, entity handle or personal data in samples.
                    const AiTrainingSample sample{(std::uint64_t(current.tick())+1)*256+index,
                        features,delivery.receipt->action};
                    (void)recordCommittedAiSample(current,b.actor,current.tick(),sample,
                        [&](const World& world,Entity actor,std::uint32_t tick,const AiTrainingSample& row){
                            return row.demonstrated==delivery.receipt->action&&row.features==features&&
                                verifyAiGameOrderReceipt(world,actor,tick,*delivery.receipt);
                        });
                }
                if (status==AiDispatchStatus::Accepted||status==AiDispatchStatus::Refused) {
                    auto* updated=w.tryGet<RouteProgress>(b.actor);
                    if (!updated) continue;
                    ai_waypoint_demo::attempted(updated->progress,current.tick());
                    if (status==AiDispatchStatus::Accepted && updated->accepted!=UINT32_MAX) ++updated->accepted;
                }
            }
        });
    }
};
}
std::unique_ptr<aiverse::game::NativeModule> createAiWaypoints() {
    return std::make_unique<Waypoints>();
}

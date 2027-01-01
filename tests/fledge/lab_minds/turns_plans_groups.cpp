#include <nemilib/BehaviorEcs.h>
#include <nemilib/BehaviorOrganizationEcs.h>
#include "lab.h"
Lab L; std::vector<std::string> ids; Simulation::DiagnosticReader reader_; std::vector<AiPlanningDefinition> defs;
static std::string oneLine(const Json& j){return j.dump(-1);}
static bool ops(Simulation& sim){ // until 0
    World& w=sim.world();const World& r=w;const u32 now=sim.tick();
    for(;;){
        if(!L.more()){L.ended=true;return false;}
        int op=L.op=(int)L.i();
        auto at=[&]{return (u32)(i64(now)+L.i());};
        switch(op){
        case 0:return true;
        case 1:{auto e=w.create();L.all.push_back(e);L.head();L.say(e.packed());break;}
        case 2:{auto e=L.e();if(w.alive(e))w.destroy(e);break;}
        case 3:{auto e=L.e();AiBudgetParticipant p;p.channels=L.u();p.sampleTick=at();p.revision=L.u();put(w,e,p);break;}
        case 4:{auto e=L.e();int k=L.i();switch(k){case 0:drop<AiBudgetParticipant>(w,e);break;case 1:drop<AiDecisionLodComponent>(w,e);break;case 2:drop<AiPlanningInputComponent>(w,e);break;
            case 3:drop<AiPlanningIntentComponent>(w,e);break;case 4:drop<AiDispatchComponent>(w,e);break;case 5:drop<AiBlackboardComponent>(w,e);break;case 6:drop<AiBlackboardRefComponent>(w,e);break;
            case 7:drop<AiGroupPlanComponent>(w,e);break;case 8:drop<AiOrganizationComponent>(w,e);break;}break;}
        case 5:{auto e=L.e();AiDecisionLodComponent c;c.cadence.tier=(world::SimulationLodTier)L.u();c.cadence.period=L.u();c.cadence.sampleTick=L.u();c.cadence.lastGrantTick=L.u();c.cadence.sampled=L.i();c.cadence.granted=L.i();c.cadence.promoted=L.i();put(w,e,c);break;}
        case 6:{auto e=L.e();world::SimulationLodConfig c;c.enabled=L.i();c.hotCells=L.u();c.warmCells=L.u();c.warmTicks=L.u();c.coldTicks=L.u();bool known=L.i();u64 d=L.u(),id=L.u();bool cr=L.i();
            bool ok=sampleAiDecisionLod(sim,e,c,known?std::optional<u64>(d):std::nullopt,id,cr);L.head();L.say(ok);break;}
        case 7:{auto e=L.e();AiPlanningInputComponent c;c.definition=L.u();c.facts=L.u();c.goal.yes=L.u();c.goal.no=L.u();c.sampleTick=at();c.revision=L.u();int n=L.i();for(int k=0;k<n;++k){AiFeedback f;f.action=L.u();f.status=(AiActionFeedback)L.u();c.feedback.push_back(f);}put(w,e,c);break;}
        case 8:{auto e=L.e();AiPlanningIntentComponent c;if(L.i()){c.tick=at();c.definition=L.u();c.action=L.u();c.status=(AiPlanStatus)L.u();c.cost=L.u();c.revision=L.u();c.waiting=L.i();}put(w,e,c);break;}
        case 9:{auto e=L.e();AiDispatchComponent c;if(L.i()){c.stamp.tick=at();c.stamp.revision=L.u();c.stamp.consumed=L.i();}put(w,e,c);break;}
        case 10:{auto e=L.e();int ch=L.i();u32 cr=L.u();bool ok=consumeAiChannel(w,e,now,(AiChannel)ch,cr);L.head();L.say(ok);break;}
        case 11:{auto e=L.e();int ch=L.i();L.head();L.say(evaluatedAiChannel(w,e,now,(AiChannel)ch));break;}
        case 12:{auto e=L.e();bool ret=L.i();i64 did=-1;auto s=dispatchAiIntent(sim,e,[&](Entity,u32 a){did=a;return ret;});L.head();L.say((int)s,did);break;}
        case 13:{auto e=L.e();int ch=L.i();u64 a=L.u(),rev=L.u();bool ret=L.i();auto* g=w.tryGet<AiDispatchComponent>(e);if(!g)break;
            auto s=admitAiChannelProposal(g->stamp,{(AiChannel)ch,a,{now,rev}},{now,rev},[&](AiChannel,u64){return ret;});L.head();L.say((int)s);break;}
        case 20:{auto e=L.e();AiBlackboardComponent b;b.board.revision=L.u();int n=L.i();for(int k=0;k<n;++k){u32 key=L.u();AiBlackboardValue v;v.value=L.i();v.expiresAt=L.u();b.board.values[key]=v;}put(w,e,b);break;}
        case 21:{auto e=L.e();auto to=L.e();put(w,e,AiBlackboardRefComponent{to});break;}
        case 22:{auto e=L.e();auto* b=resolveBlackboard(w,e);u64 rev=(b?b->revision:0)+L.i();u32 key=L.u();AiBlackboardValue v;v.value=L.i();v.expiresAt=L.u();bool may=L.i();
            bool ok=writeSharedBlackboard(w,e,rev,key,v,now,[&](Entity,Entity,u32){return may;});L.head();L.say(ok);break;}
        case 23:{auto e=L.e();u32 key=L.u();auto* b=resolveBlackboard(w,e);L.head();if(!b){L.say("none");break;}auto v=readBlackboard(*b,key,now);if(v)L.say(*v);else L.say("nothing");break;}
        case 24:{auto e=L.e();i64 d=L.i();u32 key=L.u();auto* c=w.tryGet<AiBlackboardComponent>(e);if(!c)break;bool ok=eraseBlackboard(c->board,c->board.revision+d,key);L.head();L.say(ok);break;}
        case 30:{auto e=L.e();put(w,e,AiGroupPlanComponent{});break;}
        case 31:{auto e=L.e();i64 d=L.i();u64 goal=L.u(),ttl=L.u();auto* c=r.tryGetConst<AiGroupPlanComponent>(e);u64 rev=(c?c->plan.revision:0)+d;
            int nm=L.i(),nr=L.i();std::vector<AiGroupMember> ms(nm);for(auto& m:ms){m.id=L.e().packed();m.leadership=L.i();m.leaderEligible=L.i();m.eligibleRoles=L.u();for(int k=0;k<nr&&k<16;++k)m.suitability[k]=L.i();}
            std::vector<AiGroupRole> rs(nr);for(auto& q:rs){q.task=L.u();q.priority=L.i();}int margin=L.i();u32 budget=L.u();bool may=L.i();
            auto s=updateAiGroupPlan(sim,e,rev,goal,ttl,ms,rs,margin,budget,[&](auto&&...){return may;});L.head();L.say((int)s);break;}
        case 32:{auto e=L.e();auto p=readAiGroupPlan(sim,e);L.head();if(p)L.say("plan",p->revision,p->leader,p->assignments.size());else L.say("none");break;}
        case 33:{auto e=L.e();i64 d=L.i();bool may=L.i();auto* c=r.tryGetConst<AiGroupPlanComponent>(e);bool ok=clearAiGroupPlan(sim,e,(c?c->plan.revision:0)+d,[&](auto&&...){return may;});L.head();L.say(ok);break;}
        case 40:{auto e=L.e();AiOrganizationComponent c;int n=L.i();for(int k=0;k<n;++k){AiOffice o;o.id=L.u();o.parent=L.u();o.permissions=L.u();o.delegable=L.u();auto who=L.e();o.filled=L.i();o.occupant=o.filled?who.packed():0;c.organization.offices.push_back(o);}put(w,e,c);break;}
        case 41:{auto e=L.e();auto* c=r.tryGetConst<AiOrganizationComponent>(e);u64 rev=(c?c->organization.revision:0)+L.i();u32 o=L.u();bool some=L.i();auto m=L.e();bool may=L.i();
            bool ok=setAiOrganizationOffice(sim,e,rev,o,some?std::optional<Entity>(m):std::nullopt,[&](auto&&...){return may;});L.head();L.say(ok);break;}
        case 42:{auto e=L.e();auto iss=L.e();auto* c=r.tryGetConst<AiOrganizationComponent>(e);u64 rev=(c?c->organization.revision:0)+L.i();u32 f=L.u(),t=L.u();u64 rights=L.u(),ttl=L.u();bool may=L.i();
            bool ok=setAiOrganizationDelegation(sim,e,iss,rev,f,t,rights,ttl,[&](auto&&...){return may;});L.head();L.say(ok);break;}
        case 43:{auto e=L.e();auto* c=r.tryGetConst<AiOrganizationComponent>(e);u64 rev=(c?c->organization.revision:0)+L.i();u32 f=L.u(),t=L.u();bool may=L.i();
            bool ok=clearAiOrganizationDelegation(sim,e,rev,f,t,[&](auto&&...){return may;});L.head();L.say(ok);break;}
        case 44:{auto e=L.e();u64 obs=L.u();u32 o=L.u();int n=L.i();std::vector<AiOfficeCandidate> cs(n);for(auto& c:cs){c.member=L.e().packed();c.suitability=L.i();c.eligible=L.i();}int margin=L.i();u32 budget=L.u();bool may=L.i();
            auto s=evaluateAiOrganization(sim,e,obs,o,cs,margin,budget,[&](auto&&...){return may;});L.head();L.say((int)s);break;}
        case 45:{auto e=L.e();bool may=L.i();i64 m=-1;auto s=dispatchAiOrganization(sim,e,[&](const World&,Entity,const AiOfficeProposal& p){m=p.office;return may;});L.head();L.say((int)s,m);break;}
        case 46:{auto e=L.e();auto a=L.e();u64 p=L.u();L.head();L.say(hasAiOrganizationAuthority(w,e,a,p,now));break;}
        case 47:{auto e=L.e();auto a=L.e();auto b=L.e();u64 t=L.u(),p=L.u();L.head();L.say(aiOrganizationTaskAdvice(sim,e,a,b,t,p));break;}
        case 50:damage(L,sim,ids);break;
        case 51:{int v=L.i();Chunk c;L.head();if(!sim.capturePersistentSchema("ai.budget.shared",c)||c.bytes.empty()||!c.bytes[0]){L.say("unsaved");break;}int n=v==1?7:v+7;c.bytes.erase(1+8+4*n,4*(19-n));c.version=v;
            World staged=w;if(!sim.restorePersistentSchemas(staged,{c})){L.say("broken");break;}World keep=w;sim.world()=staged;Chunk d;bool ok=sim.capturePersistentSchema(c.id,d);sim.world()=keep;if(!ok)L.say("unsaved again");else show(L,"old",d.bytes);break;}
        case 52:{int k=L.i();u32 v=L.u();if(k==0){if(auto* s=w.resource<AiPlanningSchedule>())s->definitionHash+=v;}else if(k==1){if(auto* s=w.resource<AiSharedBudget>())s->config.caps[3]+=v;}else if(k==2){if(auto* s=w.resource<AiPlanningSchedule>())s->desiredPeriod+=v;}break;}
        case 60:{std::string j;int n=L.i();for(int k=0;k<n;++k){if(k)j+=" ";j+=L.word();}for(auto& d:defs){auto a="@"+std::to_string(d.id)+"@";auto q=j.find(a);if(q!=j.npos)j.replace(q,a.size(),std::to_string(aiDefinitionHash(std::span<const AiPlanningDefinition>(&d,1))));}L.head();try{reader_=sim.openDiagnosticSource("ai.planning.trace",Json::parse(j));L.say(reader_?"watch":"no");}catch(const std::exception& x){reader_={};L.say(x.what());}break;}
        case 61:{auto e=L.e();if(!reader_)break;L.head();L.say(oneLine(reader_(e.packed())));break;}
        case 62:{L.head();L.say(sim.consumeDiagnosticPause());break;}
        default:std::cout<<"?? "<<op<<"\n";exit(1);
        }
    }
}
int main(int c,char** v){
    L.load(v[1]);
    auto h=std::make_unique<LabHost>();
    h->begin=[&](Simulation& sim){
        sim.addSystem("lab.look",[](Simulation& s){ops(s);});
        registerAiDecisionLodComponent(sim);
        if(L.i()){AiSharedBudgetConfig b;b.tickCredits=L.u();b.desiredPeriod=L.u();for(auto& x:b.caps)x=L.u();
            try{installAiSharedBudget(sim,"b",b);ids.push_back("ai.budget.shared");std::cout<<"shared\n";}catch(const std::exception&){std::cout<<"not shared\n";sim.registerPersistentComponent<AiBudgetParticipant>("ai.budget.participant",1);}
        }else sim.registerPersistentComponent<AiBudgetParticipant>("ai.budget.participant",1);
        registerAiPlanningComponents(sim);registerAiBlackboardComponents(sim);registerAiGroupComponent(sim);registerAiOrganizationComponent(sim);
        addAiBlackboardExpirySystem(sim,"x");
        int n=L.i();std::vector<AiPlanningDefinition> ds(n);
        for(auto& d:ds){d.id=L.u();d.kind=(AiPlannerKind)L.u();d.root=L.u();d.stateBudget=L.u();d.workBudget=L.u();
            d.actions.resize(L.i());for(auto& a:d.actions){a.id=L.u();a.cost=L.u();a.requiresFacts.yes=L.u();a.requiresFacts.no=L.u();a.set=L.u();a.clear=L.u();}
            d.methods.resize(L.i());for(auto& m:d.methods){m.id=L.u();m.task=L.u();m.requiresFacts.yes=L.u();m.requiresFacts.no=L.u();m.subtasks.resize(L.i());for(auto& s:m.subtasks)s=L.u();}
            d.nodes.resize(L.i());for(auto& q:d.nodes){q.kind=(AiNodeKind)L.u();q.first=L.u();q.count=L.u();q.intent=L.u();q.condition.yes=L.u();q.condition.no=L.u();}
            d.edges.resize(L.i());for(auto& e:d.edges)e=L.u();}
        u32 tc=L.u(),per=L.u();
        defs=ds;std::cout<<"hash "<<aiDefinitionHash(ds)<<"\n";
        try{addAiPlanningSystem(sim,"p",ds,tc,per);std::cout<<"plans\n";ids.push_back("ai.planning.schedule");}catch(const std::exception&){std::cout<<"no plans\n";}
        for(auto id:{"ai.budget.participant","ai.decision.lod","ai.planning.input","ai.planning.intent","ai.planning.dispatch","ai.blackboard","ai.blackboard.ref","ai.group.plan","ai.organization.governance"})ids.push_back(id);
        sim.addSystem("lab.act",[](Simulation& s){ops(s);showAll(L,s,ids);});
    };
    Simulation sim(SimConfig{1,20,0,true},std::move(h));
    sim.setup(Json::object(),Json::object());
    while(L.more()){
        std::cout<<"tick "<<sim.tick()<<"\n";
        sim.step();
        if(L.i()){SimSnapshot s;sim.saveState(s);sim.loadState(s);}
    }
}

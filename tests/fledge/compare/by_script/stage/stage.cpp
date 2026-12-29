#define main old_main
#include "tests/fledge/pose_graph.cpp"
#undef main
#include "engine/animation/MotionWeave.h"
#include "engine/animation/AnimationBudgetPolicy.h"
#include "engine/animation/MotionWeaveSourceBridge.h"
#include "engine/animation/MotionWeaveTelemetry.h"
#include "log.h"
#include <deque>
using namespace nemi::lib::animation;using nemi::World;using nemi::Entity;
static float au(){return std::fabs(unit());}static bool rar(int k){return !below(k);}
static uint64_t matrices_(const std::vector<mat4>&w){uint64_t h=1469598103934665603ull;for(auto&m:w)for(float x:m.m)h=fold(h,x);return h;}
static void u(uint64_t v){fprintf(R," %llu",(unsigned long long)v);}
struct Look{Model m;std::vector<std::shared_ptr<const AnimationGraph>>graphs;std::vector<int>ids;std::vector<std::shared_ptr<const FacialControlProgram>>faces;std::vector<int>faceIds;std::vector<std::shared_ptr<const MontageDefinition>>montages;std::vector<int>montageIds;};
static int graphs_,faces_,montages_;
static void addGraph(Look&l,int k){for(int t=0;t<12;t++){rare=false;std::string text=settings(l.m,0);std::shared_ptr<const AnimationGraph>g;try{AnimationGraphs none;g=AnimationGraph::compile(l.m,Json::parse(text),operations(),traits(),none);}catch(...){continue;}
 json("J",text);op("graph",k,graphs_);out("work",int(estimateAnimationWork(*g)),workerSafeGraph(*g));l.graphs.push_back(g);l.ids.push_back(graphs_++);return;}}
static void addFace(Look&l,int k){std::string t="{\"version\":1,\"morphs\":[";int n=below(4);std::string a;for(int i=0;i<n;i++){int b=below(int(l.m.nodes.size()));for(int z=0;z<9&&l.m.nodes[b].mesh<0;z++)b=below(int(l.m.nodes.size()));a+=(a.empty()?"":",")+std::string("{\"parameter\":\"")+(rar(20)?"zz":"p"+std::to_string(below(4)))+"\",\"node\":\"b"+std::to_string(b)+"\",\"target\":\"t"+std::to_string(below(8)?below(3):below(5))+"\"";if(below(2)){char s[64];snprintf(s,64,",\"gain\":%.2f,\"bias\":%.2f",unit(),unit()*.1);a+=s;}if(below(2)){char s[64];snprintf(s,64,",\"halfLife\":%.2f",au()*.3);a+=s;}if(below(2))a+=",\"blend\":\"additive\"";a+="}";}
 t+=a+"]";if(!below(3)){t+=",\"rig\":[{\"bone\":\"b"+std::to_string(below(int(l.m.nodes.size())))+"\",\"op\":\"transform\",\"rotationParameter\":\"v"+std::to_string(below(3))+"\""+(below(2)?",\"weightParameter\":\"p1\"":"")+"}]";}t+="}";
 AnimationParameters d;for(int i=0;i<4;i++)d.values["p"+std::to_string(i)]=.5f;for(int i=0;i<3;i++)d.vectors["v"+std::to_string(i)]={.1f,.2f,.3f};
 json("J",t);op("face",k,faces_);std::shared_ptr<const FacialControlProgram>p;try{p=std::make_shared<const FacialControlProgram>(FacialControlRig::compile(l.m,Json::parse(t),d));}catch(std::exception&e){out("noface",std::string(e.what()));}
 if(p){out("face",int(p->bindings().size()),p->hasIk());l.faces.push_back(p);l.faceIds.push_back(faces_);}faces_++;}
static void addMontage(Look&l,int k){MontageDefinition d;d.model=&l.m;d.slot="s"+std::to_string(below(3));d.maskRoot=below(int(l.m.nodes.size())+1)-1;if(rar(20))d.maskRoot=99;d.blendIn=au()*.2f;d.blendOut=au()*.2f;int n=1+below(3);fprintf(S,"montage");s(k);s(montages_);s(d.slot);s(d.maskRoot);s(d.blendIn);s(d.blendOut);s(n);
 for(int i=0;i<n;i++){MontageSection x;x.name="n"+std::to_string(rar(20)?0:i);x.clip=below(int(l.m.clips.size()));float w=l.m.clips[x.clip].duration;x.begin=au()*w*.4f;x.end=x.begin+.05f+au()*(w*.95f-x.begin-.05f);x.next=below(n+1)-1;float t=x.begin;for(int j=below(3);j>0;j--){t+=au()*.1f;if(t>x.end&&!rar(8))break;x.notifies.push_back({t,"m"+std::to_string(j)});}d.sections.push_back(x);s(x.name);s(x.clip);s(x.begin);s(x.end);s(x.next);s(int(x.notifies.size()));for(auto&q:x.notifies){s(q.time);s(q.name);}}fprintf(S,"\n");
 try{auto m=MontageDefinition::compile(d);out("montage",int(m->mask.size()));l.montages.push_back(m);l.montageIds.push_back(montages_);}catch(std::exception&e){out("nomontage",std::string(e.what()));}montages_++;}
static std::shared_ptr<AnimationEnvironment> env(int kind,float x){if(!kind)return{};auto e=std::make_shared<AnimationEnvironment>();e->modelToWorld=mat4::translate({x,0,0});return e;}
static void dump(World&w,const std::vector<Entity>&all){for(size_t i=0;i<all.size();i++){Entity e=all[i];if(!w.alive(e)){out("dead",i);continue;}fprintf(R,"e");r(i);auto*p=w.tryGet<AnimationPoseComponent>(e);if(p){r(p->valid);r(p->local);u(matrices_(p->matrices));}auto*t=w.tryGet<AnimationDiagnosticsComponent>(e);if(t){r(t->state);r(t->error);r(t->healthy);u(t->updates);u(t->evaluations);}auto*a=w.tryGet<AnimationPlayerComponent>(e);if(a){r(bool(a->instance));r(a->restart);r(bool(a->pendingPlayback));u(a->playbackRestoreAttempts);u(a->playbackRestoreAccepted);u(a->playbackRestoreDeclined);u(a->graphPublicationSerial);}
 if(auto*b=w.tryGet<AnimationBudgetComponent>(e)){r(b->interval);r(b->elapsed);r(b->visible);}if(auto*n=w.tryGet<AnimationGraphNotifiesComponent>(e))for(auto&k:n->events){r(k.node);r(k.name);r(k.framePhase);u(k.cycle);}
 if(auto*n=w.tryGet<AnimationMontageSlotsComponent>(e)){r(n->players.size());for(auto&k:n->players){r(MontagePlayer::section(k));r(MontagePlayer::slot(k));r(MontagePlayer::time(k));r(MontagePlayer::error(k));}for(auto&k:n->events){r(k.name);r(k.absoluteTime);u(k.cycle);r(k.keyIndex);}}
 if(auto*n=w.tryGet<AnimationRecoveryComponent>(e)){r(n->requested);r(n->inertializer.time_);r(n->inertializer.duration_);r(n->from.size());}if(auto*n=w.tryGet<AnimationFacialControlComponent>(e)){r(n->state.initialized);r(n->state.smoothed);}if(auto*n=w.tryGet<AnimationPhaseSeedComponent>(e))r(n->normalized);fprintf(R,"\n");}}
int main(int c,char**v){open("stage");int N=atoi(v[1]);modeldigest::state=88172645463325252ull;
 for(int i=0;i<N;i++){fprintf(S,"new stage\n");fprintf(R,"new %d\n",i);graphs_=faces_=montages_=0;std::deque<Look>looks;int L=1+below(3);
  for(int k=0;k<L;k++){auto&l=looks.emplace_back();op("skel",k);const Look*same=k&&below(2)?&looks[0]:nullptr;if(same){l.m=same->m;for(auto&n:l.m.nodes)n.t.x+=.1f;}else{l.m=random(3+below(8),1+below(3),below(9),false);
   for(size_t j=0;j<l.m.nodes.size();++j)l.m.nodes[j].name="b"+std::to_string(j);for(size_t j=0;j<l.m.clips.size();++j){l.m.clips[j].name="c"+std::to_string(j);l.m.clips[j].duration=std::max(l.m.clips[j].duration,.25f);}
   l.m.meshes.clear();for(int q=0;q<2;q++){MeshDef h;int n=below(20)?2+below(4):0;Primitive p{};p.morphTargets=n;h.primitives.push_back(p);for(int j=0;j<n;j++)h.morphTargetNames.push_back("t"+std::to_string(j));l.m.meshes.push_back(h);}for(auto&n:l.m.nodes)n.mesh=below(3)-1;}
   l.m.finalize();packClips(l.m);op("H",int(l.m.meshes[0].primitives[0].morphTargets),int(l.m.meshes[1].primitives[0].morphTargets));model(l.m);op("made");
   for(int g=0;g<2;g++)addGraph(l,k);for(int g=0;g<2;g++)addFace(l,k);for(int g=0;g<3;g++)addMontage(l,k);}
  std::erase_if(looks,[](auto&){return false;});bool any=false;for(auto&l:looks)any|=!l.graphs.empty();if(!any)continue;
  auto choose=[&]()->int{for(;;){int k=below(L);if(!looks[k].graphs.empty())return k;}};
  World w;MotionWeaveSourceBridge br;MotionWeaveScheduler sch(3);std::vector<Entity>all;std::vector<int>of;std::vector<int>gid;
  std::map<uint64_t,AnimationSourceFrame>src;std::map<uint64_t,std::pair<int,int>>srcg;std::map<uint64_t,uint64_t>gen,pub;
  auto extras=[&](int at){Entity e=all[at];auto&l=looks[of[at]];
   if(below(2)){op("notes",at);w.add<AnimationGraphNotifiesComponent>(e);}if(below(2)){op("slots",at);w.add<AnimationMontageSlotsComponent>(e);}if(!below(3)){op("rec",at);w.add<AnimationRecoveryComponent>(e);}if(!below(3)){op("phase",at);w.add<AnimationPhaseSeedComponent>(e);}
   if(!below(3)){op("phys",at);w.add<AnimationPhysicalPoseComponent>(e);}if(below(2)&&!l.faces.empty()){int f=below(int(l.faces.size()));op("facelayer",at,l.faceIds[f]);auto&x=w.add<AnimationFacialControlComponent>(e);x.rig=l.faces[f];}
   if(!below(4)){float m=au()*6;int q=rar(3);op("hint",at,m,q);w.add<AnimationWorkHintComponent>(e)={m,bool(q)};}};
  int F=12+below(20);bool crowd=rar(5);int start=crowd?20:2+below(4);
  auto spawn=[&]{int k=choose();auto&l=looks[k];int g=below(int(l.graphs.size()));Entity e=w.create();auto&a=w.add<AnimationAssetComponent>(e);a.model=&l.m;a.graph=l.graphs[g];w.add<AnimationInputsComponent>(e);w.add<AnimationPlayerComponent>(e);w.add<AnimationPoseComponent>(e);w.add<AnimationBudgetComponent>(e);w.add<AnimationDiagnosticsComponent>(e);op("spawn",l.ids[g]);all.push_back(e);of.push_back(k);gid.push_back(g);extras(int(all.size())-1);};
  for(int k=0;k<start;k++)spawn();
  for(int f=0;f<F;f++){
   for(int q=below(6);q>0;q--){int at=below(int(all.size()));Entity e=all[at];if(!w.alive(e))continue;auto&l=looks[of[at]];switch(below(17)){
    case 0:case 1:case 2:{float x=below(60)?unit():INFINITY;std::string n="p"+std::to_string(below(6));op("in",at,n,x);w.get<AnimationInputsComponent>(e).overrides.values[n]=x;break;}
    case 3:{float3 x{unit(),unit(),unit()};std::string n="v"+std::to_string(below(3));op("aim",at,n,x);w.get<AnimationInputsComponent>(e).overrides.vectors[n]=x;break;}
    case 4:if(auto*p=w.tryGet<AnimationPhaseSeedComponent>(e)){float x=below(9)?unit()*1.2f:INFINITY;op("seed",at,x);p->normalized=x;}break;
    case 5:if(auto*p=w.tryGet<AnimationPhysicalPoseComponent>(e)){p->enabled=below(3);p->weight=rar(20)?2:au();p->local.resize(rar(15)?1:l.m.nodes.size());p->boneWeights.clear();if(below(2))for(size_t j=0;j<l.m.nodes.size();j++)p->boneWeights.push_back(au());fprintf(S,"body");s(at);s(int(p->enabled));s(p->weight);s(int(p->boneWeights.size()));for(float x:p->boneWeights)s(x);s(int(p->local.size()));for(auto&n:p->local){n.t={unit(),unit(),unit()};n.r=turn();n.s={1,1,1};for(float&x:n.w)x=0;s(n.t);s(n.r);}fprintf(S,"\n");}break;
    case 6:if(auto*p=w.tryGet<AnimationRecoveryComponent>(e)){p->requested=true;p->duration=rar(12)?0:au()*.6f;int from=below(2);p->from.clear();fprintf(S,"recover");s(at);s(p->duration);if(from){p->from.resize(l.m.nodes.size());s(int(p->from.size()));for(auto&n:p->from){n.t={unit(),unit(),unit()};n.r=turn();n.s={1,1,1};for(float&x:n.w)x=0;s(n.t);s(n.r);}}else s(0);fprintf(S,"\n");}break;
    case 7:case 8:if(auto*p=w.tryGet<AnimationMontageSlotsComponent>(e))if(!l.montages.empty()){int k=below(int(l.montages.size()));op("mont",at,l.montageIds[k]);out("mont",playAnimationSlot(*p,l.montages[k]));}break;
    case 9:{float x=au()*.2f;int s_=below(5);op("budget",at,x,s_);auto&b=w.get<AnimationBudgetComponent>(e);b.interval=x;b.visible=s_;break;}
    case 10:{AnimationSignificanceComponent x{below(30)?au()*400:INFINITY,below(3)?1.f:au()*4,bool(below(5)),rar(6)};op("matters",at,x.pixels,x.importance,int(x.visible),int(x.alwaysEvaluate));w.add<AnimationSignificanceComponent>(e)=x;break;}
    case 11:{int k=below(3)?of[at]:below(L);auto&o=looks[k];if(o.graphs.empty())break;int g=below(int(o.graphs.size()));op("rebind",at,o.ids[g]);auto z=rebindAnimationPresentationGraph(w,e,o.m,o.graphs[g]);out("rebind",z.replaced,z.playbackCaptured);if(z.replaced)gid[at]=g;break;}
    case 12:{int k=below(2),q=rar(2);float x=unit();op("env",at,k,q,x);auto z=env(q,x);if(k)w.get<AnimationInputsComponent>(e).overrides.environment=z;else if(auto*p=w.tryGet<AnimationFacialControlComponent>(e))p->controls.environment=z;break;}
    case 13:case 14:if(auto*p=w.tryGet<AnimationFacialControlComponent>(e)){for(int j=0;j<4;j++){float x=below(80)?au():NAN;std::string n="p"+std::to_string(j);op("fp",at,n,x);p->controls.values[n]=x;}if(below(3))for(int j=0;j<3;j++){float3 x{unit(),unit(),unit()};std::string n="v"+std::to_string(j);op("fv",at,n,x);p->controls.vectors[n]=x;}p->weight=rar(20)?1.5f:below(2)?1:au();p->enabled=below(8);op("fw",at,p->weight,int(p->enabled));}break;
    case 15:if(rar(3)){op("destroy",at);w.destroy(e);}break;
    case 16:if(rar(3)){op("restart",at);w.get<AnimationPlayerComponent>(e).restart=true;}break;
    }}
   if(rar(6))spawn();
   if(below(3)){ // sources of a game
    std::vector<uint64_t>ids;for(int j=1;j<5;j++)if(below(3))ids.push_back(j);if(rar(30)&&!ids.empty())ids.push_back(ids[0]);if(rar(60))ids.push_back(0);
    if(!below(5)){bool keep=below(2);fprintf(S,"forget");s(int(keep));std::vector<uint64_t>x;for(int j=1;j<5;j++)if(below(2))x.push_back(j);s(int(x.size()));for(auto j:x)s(int(j));fprintf(S,"\n");size_t n=keep?br.forgetForReimport(w,x):br.forget(w,x);out("forgot",n);}
    std::vector<AnimationSourceFrame>list;fprintf(S,"sync");bool rem=below(3);s(int(rem));s(int(ids.size()));
    for(auto id:ids){if(!srcg.count(id)){int k=choose();srcg[id]={k,below(int(looks[k].graphs.size()))};gen[id]=1;pub[id]=below(5);}
     if(!below(6)){int k=choose();if(k!=srcg[id].first&&below(6))pub[id]++;srcg[id]={k,below(int(looks[k].graphs.size()))};}if(rar(15))gen[id]++;if(rar(40))pub[id]++;
     auto[k,g]=srcg[id];AnimationSourceFrame x;x.sourceId=id;x.generation=gen[id];x.modelPublicationGeneration=pub[id];x.model=&looks[k].m;x.graph=looks[k].graphs[g];float p=unit();x.inputs.values["p1"]=p;list.push_back(x);s(int(id));s(int(gen[id]));s(int(pub[id]));s(looks[k].ids[g]);s(p);}
    fprintf(S,"\n");try{auto z=br.sync(w,list,rem);out("sync",z.created,z.updated,z.restarted,z.removed,z.assetEpochRestarts,z.playbackCaptured,z.playbackDeclined,br.size());}catch(std::exception&e){out("nosync",std::string(e.what()));}}
   if(!below(3)){AnimationBudgetPolicy p;p.fullRateSlots=below(4);p.mediumRateSlots=below(4);p.lowInterval=rar(9)?0:.1f;op("paces",int(p.fullRateSlots),int(p.mediumRateSlots),p.lowInterval);auto z=assignAnimationBudgets(w,p);out("paces",z.full,z.medium,z.low,z.hidden,z.forced);}
   float dt=below(30)?float(below(5))*.03f:-1;int mode=below(2);if(mode){MotionWeaveScheduleOptions o;o.minimumParallelActors=below(8);o.minimumParallelCost=below(2)?1:300;o.chunksPerWorker=below(5);o.minChunkActors=below(5);sch.setOptions(o);op("together",dt,int(o.minimumParallelActors),int(o.minimumParallelCost),int(o.chunksPerWorker),int(o.minChunkActors));auto z=MotionWeave::update(w,dt,sch);out("did",z.eligible,z.parallelEntities,z.serialEntities,z.batches,z.workerThreads,z.dispatchedEntities,int(z.estimatedSafeCost),int(z.heaviestBatchCost),z.uniqueGraphs,z.offscreenEntities,z.usedWorkers);}
   else{op("step",dt);MotionWeave::update(w,dt);}
   std::vector<Entity>show=all;for(int j=1;j<5;j++)show.push_back(br.find(j));dump(w,show);
   if(!below(3))for(int j=0;j<5;j++){op("tell",j,f+1);auto z=nemi::motionweave_telemetry::read(w,br,uint64_t(j),7,uint64_t(f+1));fprintf(R,"tell");r(bool(z));if(z){r(z->identity.world);r(z->identity.entity);r(z->identity.program);r(z->value.dump(-1));}fprintf(R,"\n");}
  }}}

#define main old_main
#include "tests/fledge/pose_graph.cpp"
#undef main
#include "engine/render/AnimationMotion.h"
#include "log.h"
static void told_(const AnimationGraphInstance&p){fprintf(R,"s");r(p.state());r(p.stateTime());r(p.healthy());r(p.error());for(auto&n:p.notifies()){r(n.node);r(n.name);r(n.framePhase);r(int(n.cycle));}fprintf(R,"\n");}
static void play(const std::shared_ptr<const AnimationGraph>&made){
 std::optional<AnimationGraphInstance> a;a.emplace();a->reset(made);Pose pose;
 for(int f=0;f<30;f++){
  if(below(2)){const float to=below(40)?unit():INFINITY;std::string n="p"+std::to_string(below(6));a->parameters().values[n]=to;op("p",n,to);}
  if(!below(6)){const float3 to{unit(),unit(),below(40)?unit():INFINITY};std::string n="v"+std::to_string(below(3));a->parameters().vectors[n]=to;op("v",n,to);}
  const float dt=below(30)?float(below(6))*.04f:float(below(5));a->update(dt);op("u",dt);told_(*a);
  if(!below(8)){op("clocks");auto c=a->snapshotPreviewClocks();out("clocks",bool(c));if(c){fprintf(R,"c");for(auto&k:c->clips){r(k.clock);r(k.duration);r(k.nodeId);}r(a->restorePreviewClocks(*c));fprintf(R,"\n");}}
  if(!below(8)){op("keep");auto o=a->snapshotPlayback();fprintf(R,"keep");r(o.state);r(o.stateTime);for(auto&k:o.clips){r(k.node);r(k.clip);r(k.phase);r(k.loop);}r(a->restorePlayback(o));fprintf(R,"\n");}
  if(!below(8)){std::string id="n"+std::to_string(below(4));float t=in(0,7);op("seek",id,t);bool ok=a->seekClipNode(id,t);auto now=a->clipTime(id);out("seek",ok,now?*now:-1.f);}
  if(!below(12)){op("twin");auto t=a->cloneForPreparation();*a=std::move(*t);}
  if(!below(5)){op("ask");auto c=a->contactReport();out("contact",a->hasContacts(),c.supports,c.collisions,c.penetration,c.supported,c.stable);auto w=a->locomotionReport();out("walk",w.active,w.supports);
   for(int i=0;i<6;i++){std::string id="n"+std::to_string(i);auto*x=a->child(id);auto*q=a->motion(id);auto*k=a->controller(id);fprintf(R,"in");r(bool(x));if(x)r(x->stateTime());r(bool(q));if(q){r(q->clip());r(q->time());r(q->cost());}r(bool(k));if(k){r(k->state(0));r(k->normalizedTime(0));}fprintf(R,"\n");}}
  if(!below(3))continue;
  op("r");a->evaluate(pose);out("pose",pose,a->error());
 }}
static std::string rich(std::string t){const std::string a="\"units\":[{\"op\":\"transform\"";const std::string b="\"units\":[{\"op\":\"fullBodyIK\",\"bone\":\"b0\",\"contacts\":{\"feet\":[{\"bone\":\"b2\",\"releaseDistance\":1}],\"capsules\":[{\"bone\":\"b1\"}],\"obstacles\":[{\"kind\":\"plane\"}]},\"effectors\":[{\"bone\":\"b1\",\"target\":\"v0\"}]},{\"op\":\"transform\"";
 size_t at=0;while((at=t.find(a,at))!=std::string::npos){if(below(3))t.replace(at,a.size(),b);at+=a.size();}return t;}
int main(int c,char**v){open("graph");truths=false;int N=atoi(v[1]);modeldigest::state=88172645463325252ull;
 for(int i=0;i<N;i++){rare=i%2;fprintf(S,"new graph\n");fprintf(R,"new %d\n",i);
  Model m=random(3+below(12),1+below(4),below(10),false);
  for(size_t k=0;k<m.nodes.size();++k)m.nodes[k].name="b"+std::to_string(k);
  for(size_t k=0;k<m.clips.size();++k){m.clips[k].name="c"+std::to_string(k);m.clips[k].duration=fault()?0:std::max(m.clips[k].duration,.25f);if(below(3))std::erase_if(m.clips[k].channels,[](const AnimChannel&h){return h.path==AnimChannel::Weights;});}
  m.finalize();model(m);
  AnimationGraphs others;if(below(2)){auto t=rich(settings(m,1));json("G g0",t);others["g0"]=Json::parse(t);}{auto t=rich(settings(m,2));json("G g1",t);others["g1"]=Json::parse(t);}
  std::string text=settings(m,0);
  if(others.size()<2||below(2)){std::string a=settings(m,1),b=settings(m,3);text=text.substr(0,text.size()-1)+",\"graphs\":"+(fault()?"3":"{\"g0\":"+a+",\"g2\":"+b+"}")+"}";}
  text=rich(text);json("J",text);std::shared_ptr<const AnimationGraph> made;
  try{made=AnimationGraph::compile(m,Json::parse(text),operations(),traits(),others);}catch(const std::exception&e){out("refused",std::string(e.what()));continue;}
  out("made",made->hasContacts(),made->morphFree(),made->initial(),int(made->nodes().size()));
  for(auto&n:made->nodes())out("node",n.id,int(n.kind),int(n.traits.size()),int(n.mask.size()),n.weight,n.speed,n.a,n.b,n.clip);
  play(made);}}

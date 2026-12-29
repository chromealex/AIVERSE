#include "tests/fledge/random_model.h"
#include "engine/animation/director/GpuMotionEval.h"
#include "engine/animation/director/ExternalMotionProvider.h"
#include "engine/animation/director/NeuralLocomotionProvider.h"
#include "engine/render/ProceduralHumanoid.h"
#include "log.h"
using namespace modeldigest; namespace ad=nemi::animation::director; using nemi::Json;
static std::string n(float v){char b[32];snprintf(b,32,"%.3f",v);return b;}
static std::string three(float k=1){return "["+n(unit()*k)+","+n(unit()*k)+","+n(unit()*k)+"]";}
static std::string four(){auto q=turn();char b[128];snprintf(b,128,"[%.7f,%.7f,%.7f,%.7f]",q.x,q.y,q.z,q.w);return b;}
static float au(){return std::fabs(unit());}
static bool odd=true;static bool rare(int k){return odd&&!below(k);}
static std::string q(const std::string&x){return "\""+x+"\"";}
static const char*kRoles[]={"Root","Hips","LeftHand","Head","LeftFoot","Spine"};
static std::string bone(const Model&m){if(rare(25))return below(2)?"nobody":"b0/zz";int k=below(int(m.nodes.size()));if(!below(4)){std::string p=m.nodes[k].name;int u=m.nodes[k].parent;while(u>=0){p=m.nodes[u].name+"/"+p;u=m.nodes[u].parent;}return p;}if(!below(5))return kRoles[below(6)];return m.nodes[k].name;}
static std::string clipn(const Model&m){return rare(25)||m.clips.empty()?"c9":m.clips[below(int(m.clips.size()))].name;}
static std::string sequence(const Model&m,bool net){float len=.2f+au()*1.5f,fps=float(8+below(30));if(rare(60))len=0;if(rare(60))fps=0;
 std::string j="{\"version\":"+std::string(rare(60)?"2":"1")+",\"name\":"+q(below(5)?"take":"")+",\"duration\":"+n(len)+",\"fps\":"+n(fps)+",\"provider\":"+q(net?"neural.locomotion":rare(40)?"who":"director.stub");
 std::string w;auto wish=[&](const std::string&x){w+=(w.empty()?"":",")+x;};
 if(!below(4))wish("\"rootBone\":"+q(bone(m)));if(!below(3)){std::string x;for(auto&c:m.clips)if(below(2))x+=(x.empty()?"":",")+q(c.name)+":"+(below(8)?n(au()*3):"\"2\"");wish("\"referenceSpeed\":{"+x+"}");}
 if(net){if(!rare(30))wish("\"model\":"+q(rare(20)?"missing.onnx":"humanoid_locomotion.onnx"));if(below(2))wish("\"speed\":"+n(au()*4));if(below(2))wish("\"phase\":"+n(au()));}
 if(!w.empty()||below(2))j+=",\"providerParams\":{"+w+"}";
 if(below(2)){int k=rare(30)?1:2+below(5);j+=",\"root\":{\"path\":[";float x=0,z=0;for(int i=0;i<k;i++){j+=(i?",[":"[")+n(x)+","+n(unit()*.2f)+","+n(z)+"]";if(!rare(30)){x+=unit()*2;z+=au()*2;}}j+="]";if(below(2))j+=",\"interpolation\":\"linear\"";if(!below(4))j+=",\"closed\":true";
  if(below(2)){j+=",\"timing\":[";float t=0,d=0;for(int i=0;i<1+below(4);i++){j+=(i?",":"")+std::string("{\"t\":")+n(std::min(t,len))+",\"d\":"+n(d)+"}";t+=.05f+au()*.4f*len;d+=au()*.3f;}j+="]";}
  if(int f=below(3))j+=f==1?",\"facing\":\"fixed\",\"yaw\":"+n(unit()*4):",\"facing\":\"lookAt\",\"lookAt\":"+three(4);if(below(2))j+=",\"yawOffset\":"+n(unit());j+="}";}
 if(int e=below(5)){j+=",\"effectors\":[";for(int i=0;i<e;i++){j+=(i?",":"")+std::string("{\"id\":")+q("e"+std::to_string(rare(20)?0:i));if(below(3))j+=",\"bone\":"+q(bone(m));else j+=",\"role\":"+q(kRoles[below(6)]);if(below(2))j+=",\"space\":\"root\"";if(below(2))j+=",\"fade\":"+n(au()*.4f);j+=",\"keys\":[";int k=1+below(4);float t=au()*len*.4f;for(int z=0;z<k;z++){j+=(z?",":"")+std::string("{\"t\":")+n(std::min(t,len))+",\"position\":"+three(1.5f);if(below(2))j+=",\"rotation\":"+four();if(!below(3))j+=",\"weight\":"+n(au());if(!below(4))j+=",\"contact\":true";j+="}";t+=.03f+au()*len*.4f;if(t>len)break;}j+="]}";}j+="]";}
 if(int e=below(4)){j+=",\"keyPoses\":[";float t=au()*len*.3f;for(int i=0;i<e;i++){j+=(i?",":"")+std::string("{\"id\":")+q("k"+std::to_string(i))+",\"t\":"+n(std::min(t,len));float h=below(2)?au()*.2f*len:0;if(h>0)j+=",\"hold\":"+n(h);bool c=!below(3);if(c)j+=",\"sourceClip\":"+q(clipn(m))+",\"sourceTime\":"+n(au());if(!c||below(2)){j+=",\"bones\":[";for(int z=0,y=1+below(4);z<y;z++){j+=(z?",":"")+std::string("{\"bone\":")+q(bone(m))+",\"rotation\":"+four();if(!below(3))j+=",\"translation\":"+three();j+="}";}j+="]";}j+="}";t+=h+.02f+au()*len*.4f;if(t>len)break;}j+="]";}
 if(int e=below(4)){j+=",\"clips\":[";for(int i=0;i<e;i++){j+=(i?",":"")+std::string("{\"clip\":")+q(clipn(m))+",\"start\":"+n(au()*len*.5f)+",\"offset\":"+n(au())+",\"speed\":"+n(au()*2)+",\"weight\":"+n(below(2)?1:au())+",\"loop\":"+(below(2)?"true":"false")+"}";}j+="]";}
 if(below(2))j+=",\"prompts\":[{\"start\":0,\"end\":"+n(len*.5f)+",\"text\":\"walk on\"}]";
 if(below(2))j+=",\"notifies\":[{\"t\":"+n(len*.5f)+",\"name\":\"step\"}]";return j+"}";}
static std::string answer(const Model&m,float len){if(!below(20))return "{\"ok\":fals";if(!below(15))return below(2)?"{\"ok\":false,\"error\":\"no card\"}":"{\"ok\":false}";std::string j="{\"ok\":true,\"clip\":{\"id\":\"x\",\"channels\":[";for(int i=0,k=below(6);i<k;i++){int p=below(3);j+=(i?",":"")+std::string("{\"node\":")+q(below(40)?m.nodes[below(int(m.nodes.size()))].name:"nobody")+",\"path\":"+q(p==0?"translation":p==1?"rotation":"scale");if(below(2))j+=",\"interpolation\":\"step\"";std::string a,b;float t=0;for(int z=0;z<1+below(5)&&t<=len;z++){a+=(z?",":"")+n(t);b+=(z?",":"")+(p==1?four():three());t+=.02f+au()*.3f;}j+=",\"times\":["+a+"],\"values\":["+b+"]}";}j+="]}";if(below(2))j+=",\"notifies\":[{\"t\":0.1,\"name\":\"hop\"}]";return j+"}";}
static void result(const ad::MotionResult&r){fprintf(R,"result");::r(r.ok);::r(r.cancelled);::r(r.error);::r(r.clip.duration);::r(r.clip.sourceFps);::r(r.clip.rootSpeed);::r(r.maxEffectorError);::r(r.maxKeyPoseError);::r(r.maxRootError);if(r.ok)::r(r.clip.name);fprintf(R,"\n");
 for(auto&d:r.diagnostics)out("fault",d.path,d.message);for(auto&k:r.notifies)out("called",k.name,k.time);for(auto&k:r.constraints)out("miss",k.kind=="keyPose"?1:0,k.id,k.time,k.error,k.met);
 for(auto&k:r.clip.channels){fprintf(R,"channel");::r(k.node);::r(int(k.path));::r(int(k.interp));::r(k.times);::r(k.values);fprintf(R,"\n");}}
static void u4(const std::vector<ad::GpuMotionUVec4>&v){uint64_t h=1469598103934665603ull;for(auto&a:v)for(auto x:a)h=(h^x)*1099511628211ull;fprintf(R," %d %llu",int(v.size()*4),(unsigned long long)h);}
int main(int c,char**v){open("director");int N=atoi(v[1]);state=88172645463325252ull;
 ad::MotionProviderRegistry reg;ad::registerBuiltinMotionProviders(reg);nemi::neural::registerNeuralMotionProviders(reg,[](const std::string&p){return std::string(getenv("FIX"))+"/"+p;});
 for(int i=0;i<N;i++){bool net=!(i%6);odd=below(2);fprintf(S,"new director\n");fprintf(R,"new %d\n",i);
 Model m;if(net){humanoid::HumanoidBones b;m=humanoid::makeHumanoid(&b);m.order.clear();m.finalize();m.clips.resize(std::min<size_t>(m.clips.size(),2));if(rare(10))m.nodes[b.spine].name="spin";}
 else{m=random(1+below(14),below(4),below(12),i%2);for(size_t k=0;k<m.nodes.size();++k)m.nodes[k].name="b"+std::to_string(below(6)?k:below(4));for(size_t k=0;k<m.clips.size();++k){m.clips[k].name="c"+std::to_string(k);if(below(2))m.clips[k].rootSpeed=au()*2;}}
 packClips(m);model(m);for(auto&k:m.clips)op("Y",k.rootSpeed);
 std::map<std::string,std::string>roles;if(below(4))for(auto*r:kRoles)if(below(2)){roles[r]=below(20)?m.nodes[below(int(m.nodes.size()))].name:"gone";}
 bool ask=below(2);for(auto&[k,b]:roles)op("B",k,b);op("ask",int(ask));
 std::string js=sequence(m,net);json("J",js);std::vector<ad::SequenceDiagnostic>bad;ad::MotionSequence s;try{s=ad::parseSequence(Json::parse(js),&bad);}catch(std::exception&e){out("unread");continue;}s.root.path.build();
 for(auto&d:bad)out("form",d.path,d.message);
 ad::MotionRequest rq;rq.sequence=&s;rq.skeleton=&m;if(ask)rq.suggestRoles=[&](const Model&){return roles;};else rq.roles=roles;
 int stop=below(8)?-1:below(5);op("stop",stop);struct P:ad::MotionProgress{};ad::MotionProgress p;if(stop==0)p.cancel();
 auto res=ad::generateMotion(rq,&p,reg);result(res);out("part",p.fraction());
 ad::StubMotionProvider stub;{ad::StubPlan plan;ad::MotionResult t;bool ok=stub.plan(rq,plan,t);out("plan",ok,t.error);if(ok){auto g=ad::gpuPackMotionPlan(plan);out("gpu",g.error);if(g.error.empty()){fprintf(R,"pack");u4(g.meta);::r(g.data);std::vector<float>f;for(auto&a:g.plan)for(float x:a)f.push_back(x);::r(f);u4({g.params.info,g.params.counts,g.params.off,g.params.off2});fprintf(R,"\n");}}}
 std::string a=answer(m,s.duration);json("A",a);bool fails=!below(10);op("fails",int(fails));std::string asked;
 ad::ExternalProviderManifest man;man.info.id="my.model";man.info.name="Mine";
 auto e=ad::external_motion::generate(man,[&](const ad::ExternalProviderManifest&,const std::string&x,std::string&y,std::string&er,ad::MotionProgress*){asked=x;y=a;if(fails)er=i%2?"":"timeout";return !fails;},rq,nullptr);
 out("asked",asked);result(e);if(e.ok){bool ok=stub.audit(rq,e);out("audit",ok);result(e);}
 for(float t:{0.f,s.duration*.3f,s.duration}){for(auto*x:ad::promptsAt(s,t))out("said",x->text);}
 }
 // examples to teach
 for(int i=0;i<6;i++){fprintf(S,"new teach\n");fprintf(R,"new t%d\n",i);humanoid::HumanoidBones b;Model m=humanoid::makeHumanoid(&b);m.clips.resize(3);packClips(m);if(i==5)m.clips[1].duration=0;model(m);nemi::neural::LocomotionSpec sp;for(int k=0;k<8;k++)sp.joints.push_back(m.nodes[below(int(m.nodes.size()))].name);sp.translationJoints={m.nodes[b.hips].name};if(i==4)sp.joints[2]="gone";sp.speedScale=3;json("W",sp.toJson().find('\n')==std::string::npos?sp.toJson():Json::parse(sp.toJson()).dump(-1));
  std::vector<nemi::neural::LocomotionClip>cl;for(auto&k:m.clips){float x=au()*3;op("Z",x);cl.push_back({&k,x});}op("teach",20+i);nemi::neural::NeuralDataset d;std::string er;bool ok=nemi::neural::locomotionDataset(m,cl,sp,20+i,d,er);out("teach",ok,er);uint64_t h=1469598103934665603ull;for(auto x:d.bytes())h=(h^x)*1099511628211ull;fprintf(R,"bytes %d %llu\n",int(d.bytes().size()),(unsigned long long)h);}
}

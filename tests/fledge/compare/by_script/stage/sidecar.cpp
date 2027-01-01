#define loadModel labLoad
#include "tests/fledge/random_model.h"
#include "tests/fledge/random_settings.h"
#include "engine/render/ModelClips.cpp"
#include "log.h"
using namespace modeldigest;
static std::map<std::string,Model> files;
namespace nemi::render{std::unique_ptr<Model> loadModel(const std::string&p,const FileReader&,std::vector<std::string>*,std::shared_ptr<ModelTextureCache>){auto i=files.find(p);if(i==files.end())throw std::runtime_error(p+": file not found");return std::make_unique<Model>(i->second);}}
static Model make(){Model m=random(1+below(9),below(4),below(10),rare&&below(2));for(size_t k=0;k<m.nodes.size();++k)m.nodes[k].name="b"+std::to_string(below(4)?k:below(4));for(size_t k=0;k<m.clips.size();++k){m.clips[k].name=(below(2)?"c":"C")+std::to_string(k);if(below(2))m.clips[k].sourceFps=float(24+below(9));if(below(2))m.clips[k].sourceStart=unit();}for(auto&k:m.clips)std::erase_if(k.channels,[&](const AnimChannel&h){return h.node>=int(m.nodes.size());});m.finalize();return m;}
static void more(const Model&m){for(auto&c:m.clips)op("X",c.sourceStart,c.sourceFps);}
static std::string take(){return quoted((below(2)?"c":"C")+std::to_string(below(rare?6:3)));}
static std::string set(){Object o;if(below(2))o.add("keepSource",below(2)?"false":"true");if(fault(20))return below(2)?"[1]":"{\"clips\":3}";if(fault(20))return "{\"clips\":[,]";
 o.add("clips",list(below(5),[&](int){Object c;c.add("name",fault()?"\"\"":quoted("n"+std::to_string(below(4))));if(below(3))c.add("take",take());else{c.add("file",quoted(below(6)?below(2)?"x/a.glb":"./q/../x\\\\b.glb":"../a.glb"));if(below(2))c.add("clip",take());}
  if(below(2))c.add(below(5)?"frames":"seconds",joined({"[",number(unit()*20),",",number(in(0,60)),"]"}));else if(below(2))c.add("seconds",joined({"[",number(unit()),",",number(unit()*2),"]"}));if(!below(4))c.add("fps",number(in(10,60)));
  if(below(2)){Object r;r.add("node",quoted(below(3)?"b"+std::to_string(below(9)):"b1/b"+std::to_string(below(4))));r.some("bakeXZ",truth());r.some("bakeY",truth());r.some("bakeRotation",truth());c.add("rootMotion",fault()?"4":r.done());}return c.done();}));return o.done();}
int main(int c,char**v){open("sidecar");int N=atoi(v[1]);modeldigest::state=88172645463325252ull;for(int i=0;i<N;i++){rare=i%2;files.clear();fprintf(S,"new sidecar\n");fprintf(R,"new %d\n",i);Model m=make();m.path=below(2)?"m/bot.glb":"bot.glb";std::string dir=m.path[0]=='m'?"m/":"";
 for(const char*n:{"x/a.glb","x/b.glb","a.glb"})if(below(5)){std::string p=n==std::string("a.glb")?dir==""?"../a.glb":"a.glb":dir+n;files[p]=make();model(files[p]);more(files[p]);op("F",p);}
 model(m);more(m);op("P",m.path);std::string t=set();json("J",t);std::vector<std::string>w;
 FileReader rd=[&](const std::string&p,std::string&o){if(p!=m.path+".clips.json")return false;o=t;return true;};applyClipSidecar(m,m.path,rd,&w);
 for(auto&x:w)out("warn",x);for(auto&k:m.clips){out("clip",k.name,k.duration,k.sourceStart,k.sourceFps,k.rootSpeed,k.channels.size());for(auto&h:k.channels)out("channel",h.node,int(h.path),int(h.interp),h.times,h.values);}}}

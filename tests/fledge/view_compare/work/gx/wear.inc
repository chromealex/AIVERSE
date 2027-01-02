#include "fake.h"
#include "engine/fx/ParticleSystem.h"
#include <fstream>
namespace nemi{
void part_run(unsigned,std::string& log){
#ifdef NEWSIDE
static const char* W[]={"update","view","draw","light","snap","play","move","all"};
for(int w=0;w<8;++w){Fake d;d.log=&log;fx::ParticleSystem p;p.setQuality(fx::FxQuality::High);p.init(&d);std::vector<std::string> e;fx::EffectDef a,b;
fx::parseEffectText(R"({"emitters":[{"shape":"cone","rate":400,"loop":true,"life":[0.5,1.5],"speed":[2,4],"size":0.2,"gravity":[0,-3,0],"blend":"alpha","trail":{"time":0.2},"light":{"radius":2},"subEmitters":[{"on":"death","effect":"b"}]}]})","a",a,e);
fx::parseEffectText(R"({"emitters":[{"shape":"sphere","burst":4,"life":0.4,"speed":2,"size":0.1,"blend":"additive"}]})","b",b,e);int j=p.define("b",b);int i=p.define("a",a);fx::FxHandle h;for(int k=0;k<5;++k)h=p.play(i,{float(k),0,0});
fx::SpectraFxView v;v.eye={0,1,12};v.forward={0,0,-1};v.up={0,1,0};v.right={1,0,0};v.viewProj.m[0]=v.viewProj.m[5]=1;v.viewProj.m[11]=-1;v.viewProj.m[10]=-1;v.viewProj.m[15]=12;v.viewProj.m[14]=11;v.width=v.height=600;
auto rss=[]{std::ifstream f("/proc/self/statm");long a,b;f>>a>>b;return b*4;};d.frame=true;p.setView(v);
auto one=[&](int k){switch(k){case 0:p.update(1/60.f);break;case 1:p.setView(v);break;case 2:p.render({},true);break;case 3:{std::vector<fx::FxPointLight> l;p.collectLights(l);break;}case 4:{std::vector<fx::FxParticleInfo> s;p.snapshot(s);break;}case 5:p.kill(p.play(j,{0,0,0}));break;case 6:p.move(h,{1,0,0},{0,1,0});p.setProgramParameter(h,1,2,true);break;case 7:for(auto& x:p.liveAppearanceTargets())(void)x;break;}log.clear();};
for(int k=0;k<200;++k){p.update(1/60.f);p.render({},true);}long from=rss();const int N=w==2?5000:20000;for(int k=0;k<N;++k)one(w);printf("%s: %.2f KB a call\n",W[w],double(rss()-from)/N);}
#endif
}}

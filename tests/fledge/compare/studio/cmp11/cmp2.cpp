#include "apps/studio-native/StudioNaturePreview.h"
#include "engine/render/splat/SplatSceneDocument.h"
#include "libraries/include/nemilib/world/WorldProcessesLinkedAuthoring.h"
#include "libraries/include/nemilib/world/WorldProcessesExtendedLinks.h"
#include "apps/editor/core/SoundGenOps.h"
#include <iostream>
#include <random>
#include <functional>
#include <set>
using namespace nemi;
namespace nemi::editor{}
namespace nemi::was{using namespace nemi::studio;using editor::MapDoc;
inline Json str(const std::string&s){return Json::string(s);}
#include "old2.inc"
}
namespace nemi::now{using namespace nemi::studio;
inline Json str(const std::string&s){return Json::string(s);} inline Json num(int64_t v){return Json::number(v);}
#include "new2.inc"
}
namespace nemi::studio{
#include "fake.inc"
}using nemi::studio::Fake;
static std::mt19937 g(11);static int r(int n){return int(g()%unsigned(n));}
static const char* any(std::initializer_list<const char*> l){return l.begin()[r(int(l.size()))];}
static std::string val(){return any({"0","1","2","3","0.5","-1","6","24","13","14","4","0.25","0.8","0.1","60","61","-360","360","1.5","true","false","null","\"x\"","\"merged\"","\"auto\"","\"depth\"","\"off\"","[1]","1000","0.0004","-2.0005","3600"});}
static std::string obj(std::initializer_list<const char*> keys,int most){std::string s="{";std::set<std::string> used;for(int k=r(most+1);k-->0;){std::string key=any(keys);if(!used.insert(key).second)continue;if(s.size()>1)s+=",";s+="\""+key+"\":"+val();}return s+"}";}
static std::string run(const std::function<std::string()>& f){try{return f();}catch(const std::exception& e){return std::string("!")+e.what();}}
static int F=1;static int bad=0;static long wrong=0,fine=0;static void check(const std::string& what,const std::string& a,const std::string& b){(a[0]=='!'?wrong:fine)++;if(a!=b&&bad++<15)std::cout<<what<<"\n  old "<<a<<"\n  new "<<b<<"\n";}
static void done(const char* n){std::cout<<n<<": "<<fine<<" right, "<<wrong<<" refused, differ "<<bad<<"\n";bad=0;fine=wrong=0;}
int main(int c,char** v){if(c>1)F=std::atoi(v[1]);
    for(int i=0;i<20000*F;++i){auto s=r(40)?obj({"enabled","speed","direction","gust","scale","debug","debug","other"},4):val();const Json p=Json::parse(s);
        auto f=[&](auto apply){studio::StudioWindState w;std::string e;try{apply(w,p);}catch(const std::exception&x){e=std::string("!")+x.what();}return e+studio::studioWindStateJson(w).dump(-1)+std::to_string(w.revision);};
        check(s,f([](auto&w,const Json&j){was::applyStudioWindPatch(w,j);}),f([](auto&w,const Json&j){studio::applyStudioWindPatch(w,j);}));}
    done("wind");
    editor::MapDoc map;map.data.w=map.data.h=32;
    for(int i=0;i<20000*F;++i){auto s=obj({"forest","horizon","hierarchical","grass","flames","sound","igniteOnClick","fieldOverlay","overlayVolumes","quality","volume","layer","palette","overlayRadius","overlayStride","overlayAlpha","lodScale","treeGeometry","forestMask"},5);const Json p=Json::parse(s);
        auto f=[&](bool old){Fake n;n.overlay.dirty=false;std::string e;try{if(old)n.setOld(p);else n.setNew(p);}catch(const std::exception&x){return std::string("!")+x.what();}
            return n.displayStatus().dump(-1)+std::to_string(n.distance)+" "+std::to_string(n.pitch)+" "+std::to_string(int(n.overlay.layer))+" "+std::to_string(int(n.overlay.palette))+(n.overlay.dirty?"d":"");};
        check(s,f(true),f(false));}
    done("nature");
    for(int i=0;i<20000*F;++i){auto s=obj({"scale","lodBias","visible","mine","offset","rotation"},4);
        std::string t="{\"path\":"+std::string(any({"\"a/b.aspl\"","\"a/b.aspl\"","\"a/b.aspl\"","\"a/b.aspl\"","\"/a\"","\"\"","\"a:b\"","\"..\"","3"}));
        if(r(2))t+=",\"offset\":["+val()+","+val()+","+val()+"]";if(r(2))t+=",\"rotation\":["+val()+","+val()+","+val()+"]";
        s=obj({"scale","lodBias","visible","mine"},3);if(s.size()>2)t+=","+s.substr(1);else t+="}";
        const Json scan=Json::parse(t),v=Json::parse(obj({"offsetX","offsetY","offsetZ","yaw","pitch","roll","scale","lodBias","visible","path"},3));
        check(t,run([&]{try{return was::scanCard(scan).dump(-1);}catch(const std::runtime_error&){return std::string("null");}}),run([&]{return now::scanStep("card",scan).dump(-1);}));
        check(t+v.dump(-1),run([&]{return was::editScanPlacement(scan,v).dump(-1);}),run([&]{return now::scanStep("edit",scan,v).dump(-1);}));}
    done("scans");
    const char* kinds[]={"EchoPortal","EchoEmitter","EchoReceiver","EchoZone","FractureBond","AetherDuct","MorphSpring","MorphForce","CrowdPreference","ImprintLink","CircuitWire","CircuitGate","CircuitDevice","GranularSource","EvolvePressure","SocietyContact","SocietyMessage","SocietyNpcTrigger","CrowdAgent","Other","EvolveArea"};
    const char* fields[]={"from","to","zone","first","second","node","a","b","agent","option0","inputA","inputB","output","source","target","person","region","field","enabled","loss","cell","slot","trail"};
    for(int i=0;i<10000*F;++i){editor::MapDoc m;const int n=1+r(6);std::string text;
        for(int k=0;k<n;++k){editor::DocEntity e;e.id=r(6)?std::string(1,char('a'+k)):"";std::string s="{";for(int c=0,q=r(4);c<q;++c){if(c)s+=",";s+="\""+std::string(kinds[r(21)])+"\":{";for(int f=0,z=r(4);f<z;++f){if(f)s+=",";s+="\""+std::string(fields[r(23)])+"\":"+(r(5)?"\""+std::string(1,char('a'+r(n+1)))+"\"":val());}s+="}";}
            s+="}";text+=s;e.extra=Json::object();if(r(9))e.extra.set("components",Json::parse(s));m.data.entities.push_back(e);}
        std::vector<int> idx;for(int k=1+r(2);k-->0;)idx.push_back(r(n+1)-(r(40)==0));
        check(text,run([&]{was::validateWorldProcessEntityDeletion(m,idx);return std::string("ok");}),run([&]{now::validateWorldProcessEntityDeletion(m,idx);return std::string("ok");}));
        const auto& src=m.data.entities[size_t(r(n))];if(src.id.empty())continue;const std::string c=any({"EchoZone","FractureMember","AetherCell","MorphNode","CrowdAgent","CrowdSlot","ImprintCell","CircuitNode","GranularField","EvolveRegion","SocietyPerson","Transform"});
        check(src.id+c+text,run([&]{was::takeOff(m,src,c);return std::string("ok");}),run([&]{now::takeOff(m,src,c);return std::string("ok");}));}
    done("links");
    for(int i=0;i<20000*F;++i){const std::string mode=any({"minX","centerX","maxX","minZ","centerZ","maxZ","distributeX","distributeZ","other"});std::vector<std::string> ids;editor::MapDoc m;const int n=r(8);
        for(int k=0;k<n;++k){editor::DocEntity e;e.x=float(int(g()%2000000)-1000000)/float(1+r(5000))+float(k)*1e-3f;e.z=float(r(3000))/7.f+float(k)*.01f;m.data.entities.push_back(e);ids.push_back(std::to_string(k));}
        check(mode,run([&]{return was::align(m,mode,ids);}),run([&]{return now::align(m,mode,ids);}));}
    done("lines");
}

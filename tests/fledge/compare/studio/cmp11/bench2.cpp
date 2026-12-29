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
#include <chrono>
int main(){editor::MapDoc m;for(int k=0;k<5000;++k){editor::DocEntity e;e.id="e"+std::to_string(k);e.extra=Json::object();e.extra.set("components",Json::parse("{\"EchoPortal\":{\"from\":\"q\",\"to\":\"r\",\"loss\":4},\"StaticModel\":{\"model\":\"a/b.glb\",\"scale\":1}}"));m.data.entities.push_back(e);}
auto t=[&](const char*n,auto f){double b=1e9;for(int k=0;k<7;++k){auto s=std::chrono::steady_clock::now();f();b=std::min(b,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-s).count());}std::cout<<n<<" "<<b<<" ms\n";};
t("delete old",[&]{was::validateWorldProcessEntityDeletion(m,{7});});t("delete new",[&]{now::validateWorldProcessEntityDeletion(m,{7});});}

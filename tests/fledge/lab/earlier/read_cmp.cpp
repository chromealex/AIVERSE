#ifdef NEW
#include "engine/toolkit/BuildingFeatureGenerator.h"
#include "engine/toolkit/BridgeGenerator.h"
#endif
#include "ROWS"
#include <chrono>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace nemi; using namespace nemi::lib::systems; namespace fs=std::filesystem;
struct R2{ std::vector<double> n; std::string names; template<class...T> void operator()(const T&...x){(put(x),...);} void exact(){n.push_back(1);}
 template<class T> void put(const T&x){ if constexpr(std::is_same_v<T,uint64_t>){n.push_back(double(x>>32));n.push_back(double(uint32_t(x)));} else if constexpr(std::is_arithmetic_v<T>)n.push_back(double(x)); else if constexpr(std::is_enum_v<T>)n.push_back(double(int(x))); else each(*this,const_cast<T&>(x));}
 void put(Real x){n.push_back(x.toDouble());} void put(const std::string&x){n.push_back(x.size());names+=x;}
 template<class T,size_t N> void put(const std::array<T,N>&x){for(auto&i:x)put(i);} template<class T> void put(const std::vector<T>&x){n.push_back(x.size());for(auto&i:x)put(i);}
 template<class K,class T> void put(const std::map<K,T>&x){n.push_back(x.size());for(auto&[k,v]:x){n.push_back(double(k));put(v);}} };
template<class T> uint64_t dig(const T&x){R2 r;r(x);uint64_t h=1469598103934665603ull;auto b=[&](const void*p,size_t n){for(size_t i=0;i<n;i++)h=(h^((const uint8_t*)p)[i])*1099511628211ull;};b(r.n.data(),r.n.size()*8);b(r.names.data(),r.names.size());return h;}
uint64_t digd(const BuildingDef&d){uint64_t h=7;for(Real x:{d.width,d.depth,d.floorHeight,d.wall,d.slab,d.doorWidth,d.doorHeight,d.windowWidth,d.windowHeight,d.windowSill,d.windowSpacing,d.stairWidth,d.stairRun,d.maxStepRise,d.agentRadius,d.agentHeight}){double v=x.toDouble();uint64_t u;memcpy(&u,&v,8);h=(h^u)*1099511628211ull;}return h*31+d.floors*4+d.partition*2+d.roof;}
struct Rng{uint64_t x;uint32_t next(){x=x*6364136223846793005ull+1442695040888963407ull;return x>>33;}int below(int n){return n?int(next()%uint32_t(n)):0;}};
void walk(Json&j,std::vector<Json*>&out){out.push_back(&j);if(j.isArray())for(auto&i:j.itemsMut())walk(i,out);if(j.isObject())for(auto&m:j.membersMut())walk(m.second,out);}
Json junk(Rng&r){static const char*nums[]={"0","-1","1","2","3","4","8","9","128","256","0.5","0.05","0.35","1.5","1e2","-0.25","100000","1000001","3.14159","64","65","12.000001","0.85","0.15","2147483648","99999999999999999999","0.1234567890123","+1","-6.28"};static const char*words[]={"","round","pad","stone","concrete","auto","office","beam","wood","strata","lod2","window","front","hull","glass","0123456789abcdef0123456789abcdef","box","zz\"q","пол","gable","spire","piles","steel","111","10101011"};
 switch(r.below(8)){case 0:return Json::fromBool(r.below(2));case 1:return Json::array();case 2:return Json::object();case 3:{auto a=Json::array();for(int i=1+r.below(4);i>0;i--)a.push(Json::numberText(nums[r.below(29)]));return a;}case 4:return Json();case 5:return Json::string(words[r.below(25)]);default:return Json::numberText(nums[r.below(29)]);}}
void spoil(Json&j,Rng&r){std::vector<Json*> all;walk(j,all);Json&t=*all[r.below(all.size())];
 int k=r.below(10);
 if(t.isObject()&&k<3&&t.size()){size_t i=r.below(t.size());std::string key=t.members()[i].first;if(k==0)t.erase(key);else if(k==1)t.set("oops",junk(r));else t.set(key,junk(r));}
 else if(t.isArray()&&k<3&&t.size()){if(k==0)t.eraseAt(r.below(t.size()));else t.push(junk(r));}
 else if(t.isNumber()&&k<8){double f[]={.5,.9,1.1,1.5,2,10,-1};char b[40];snprintf(b,40,"%.*f",r.below(7),t.toDouble()*f[r.below(7)]);t=Json::numberText(b);}
 else t=junk(r);}
static double ms=0; static int good=0,all_=0;
template<class F> void one(const std::string&name,Json j,F read,int runs,uint64_t seed,bool print){Rng r{seed};
 for(int i=0;i<runs;i++){Json k=j;for(int c=i?1+r.below(3):0;c>0;c--)spoil(k,r);std::string res;auto a=std::chrono::steady_clock::now();uint64_t h=0;bool ok=false;
  try{auto x=read(k);ms+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count();h=x();ok=true;}catch(const std::invalid_argument&e){res=std::string("INV ")+e.what();}catch(const JsonError&e){res=std::string("ERR ")+e.what();}
  all_++;good+=ok; if(print){ if(ok)printf("%s %d %016llx\n",name.c_str(),i,(unsigned long long)h);else printf("%s %d %s\n",name.c_str(),i,res.c_str());}}}
Json load(const fs::path&p){std::ifstream f(p);std::stringstream s;s<<f.rdbuf();return Json::parse(s.str());}
std::vector<fs::path> files(std::string d){std::vector<fs::path> o;for(auto&e:fs::directory_iterator(d))if(e.path().extension()==".json")o.push_back(e.path());std::sort(o.begin(),o.end());return o;}
int main(int c,char**v){int runs=atoi(v[1]);bool print=c<3; std::string A="engine/assets/";
 auto lap=[&](const char*n){fprintf(stderr,"%s: %d of %d good, %.2f ms\n",n,good,all_,ms);ms=0;good=all_=0;};
 auto time=[&](auto f){return f;};
 std::vector<Json> styles;
 for(auto&p:files(A+"building-styles")){styles.push_back(load(p));one("style "+p.stem().string(),styles.back(),[](const Json&j){auto s=readBuildingStyle(j);return [s,j]{ if(getenv("D")){R2 r;r(s);char b[20];snprintf(b,20,"%016llx",(unsigned long long)dig(s));if(!strcmp(b,getenv("D"))){for(double x:r.n)fprintf(stderr,"%.17g\n",x);fprintf(stderr,"%s\n",r.names.c_str());}}return dig(s);};},runs,dig(p.stem().string()),print);} lap("styles");
 for(auto&p:files(A+"building-recipes")){Json j=load(p); if(j.has("features")&&!j["features"].isArray())j=j["features"]; one("rooms "+p.stem().string(),j,[](const Json&j){auto s=readFunctionalBuildingRecipe(j);return [s,j]{ if(getenv("F")){char b[20];snprintf(b,20,"%016llx",(unsigned long long)dig(s));if(strstr(getenv("F"),b)){R2 r;r(s);for(double x:r.n)fprintf(stderr,"%.17g ",x);fprintf(stderr,"%s\n%s\n",r.names.c_str(),j.dump(-1).c_str());}}return dig(s);};},runs*8,dig(p.stem().string()),print);
 } lap("recipes");
 Json rich=Json::parse(R"({"footprint":["11"],"width":18,"height":9.5,"depth":14,"roofRise":2,"roofProfile":"gable","seed":77,"floors":2,"roomsX":2,"roomsZ":1,"interiorLighting":true,"interiorDecor":true,"interiorProfile":"mixed","furnitureDensity":3,"damageZones":[{"kind":"wall","minimum":[0,0,0],"maximum":[1,2,3]}],"roomUses":[{"floor":0,"x":1,"z":0,"use":"office","furnitureDensity":2,"lighting":false,"decor":true},{"floor":1,"x":0,"z":0,"use":"auto"}],"cornerChamfers":[0,0,0,0],"walkableSetbacks":false,"footingDepth":1,"detailMode":"strata","targetTriangles":5000,"facadeSign":"HOTEL","roofParapet":false,"pgsExterior":true,"features":[{"kind":"personnel-door","side":"front","width":1.2},{"kind":"window","side":"left","count":2,"floor":1,"operable":false,"spacing":0.5},{"kind":"stairs","stairKind":"switchback","stairMaterial":"steel","position":8,"positionZ":3},{"kind":"window","side":"back"}]})");
 one("rich",rich,[](const Json&j){auto s=readFunctionalBuildingRecipe(j);return [s,j]{ if(getenv("F")){char b[20];snprintf(b,20,"%016llx",(unsigned long long)dig(s));if(strstr(getenv("F"),b)){R2 r;r(s);for(double x:r.n)fprintf(stderr,"%.17g ",x);fprintf(stderr,"%s\n%s\n",r.names.c_str(),j.dump(-1).c_str());}}return dig(s);};},runs*60,5,print); lap("rich recipes");
 Json br=Json::parse(R"({"scheme":"truss-deck","material":"stone","length":80.5,"width":9,"deckHeight":7,"waterLevel":2,"footingDepth":1.5,"spans":3,"openFraction":0.25,"liftClearance":10,"sidewalks":false,"streetLamps":true,"seed":12345678901,"detail":"lod1","targetTriangles":20000})");
 one("bridge",br,[](const Json&j){auto s=readBridgeSpec(j);return [s,j]{ if(getenv("B")){static int n=0;R2 r;r(s);fprintf(stderr,"#%d ",n++);for(double x:r.n)fprintf(stderr,"%.17g ",x);fprintf(stderr,"%s\n",r.names.c_str());}return dig(s);};},runs*100,6,print); lap("bridges");
 Json bd=Json::parse(R"({"width":12,"depth":10,"floors":2,"floorHeight":3.2,"wall":0.25,"slab":0.2,"door":[1.4,2.3],"window":[1.2,1.2,0.9,4],"stair":[1.4,0.3,0.25],"partition":true,"roof":true})");
 one("box",bd,[](const Json&j){auto s=readBuildingDef(j);return [s]{return digd(s);};},runs*100,7,print); lap("boxes");
 std::vector<BuildingStyle> st;for(auto&j:styles)st.push_back(readBuildingStyle(j)); Rng r{3};
 for(int i=0;i<runs*200;i++){BuildingDef d;d.width=Real::fromInt(6+r.below(30));d.depth=Real::fromInt(6+r.below(20));d.floors=1+r.below(10);auto&s=st[r.below(st.size())];auto a=std::chrono::steady_clock::now();bool ok=applyBuildingStyle(d,s);ms+=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count();good+=ok;all_++;if(print)printf("apply %d %d %016llx\n",i,ok,(unsigned long long)digd(d));} lap("apply");
}

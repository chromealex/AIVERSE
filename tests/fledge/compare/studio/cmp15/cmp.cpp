#include "engine/core/Hash.h"
#include "engine/data/Json.h"
#include "engine/gfx/Gfx.h"
#include "engine/render/InteriorVolumes.h"
#include "engine/render/PhysicalSky.h"
#include "engine/render/PrismaData.h"
#include "engine/fledge/BenchRules.h"
#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdio>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <sstream>
#define bench benchold
#include "$NEMI_COMPARE/cmp15/old_renderbench/RecipeCheck.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/WalkStart.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/LightCacheKey.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/GeometryInputs.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/WalkStats.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/GpuPassStats.h"
#undef bench
#include "apps/renderbench/RecipeCheck.h"
#include "apps/renderbench/WalkStart.h"
#include "apps/renderbench/LightCacheKey.h"
#include "apps/renderbench/GeometryInputs.h"
#include "apps/renderbench/WalkStats.h"
#include "apps/renderbench/GpuPassStats.h"
using namespace nemi; namespace O=nemi::benchold; namespace N=nemi::bench;
std::mt19937_64 rng(7);
int64_t R(int64_t n){return int64_t(rng()%uint64_t(n));}
long bad=0,done=0; std::map<std::string,long> per,wrong;
void same(const char* what,const std::string& a,const std::string& b,const std::string& in=""){if(a!=b){static int n=0;std::istringstream x(a),y(b);std::string l,m;while(std::getline(x,l),std::getline(y,m),x||y)if(l!=m){if(++n<14)std::printf("AT %s\n  %s\n  %s\n",what,l.substr(0,300).c_str(),m.substr(0,300).c_str());break;}}++done;++per[what];if(a!=b&&++wrong[what]<=2&&++bad)std::printf("DIFF %s\n old %s\n new %s\n in %s\n",what,a.substr(0,600).c_str(),b.substr(0,600).c_str(),in.substr(0,400).c_str());}
std::vector<std::string> keys;
Json leaf(){switch(R(16)){case 0:return Json();case 1:return Json::fromBool(R(2));case 2:return Json::number(int64_t(R(20)-5));case 3:return Json::number(double(R(40000)-10000)/1000.,3);case 4:return Json::number(int64_t(R(100000)));
 case 5:return Json::string("");case 6:return Json::string("x");case 7:return Json::string("scene.gltf");case 8:return Json::object();case 9:return Json::array();case 10:{Json a=Json::array();for(int i=0,n=int(R(6));i<n;++i)a.push(Json::number(double(R(2000)-500)/100.,2));return a;}
 case 11:{const char* t[]={"high","low","full","hdr","baseline","auto","off","on","rain","ultra","path","day","\"q\"\n","д"};return Json::string(t[R(14)]);}
 case 12:{Json a=Json::array();for(int i=0;i<3;++i)a.push(Json::number(double(R(300))/100.,2));return a;}
 case 13:{Json o=Json::object();for(int i=0,n=int(R(3))+1;i<n;++i)o.set(keys[size_t(R(int64_t(keys.size())))],Json::number(int64_t(R(5))));return o;}
 case 14:{Json a=Json::array();Json o=Json::object();o.set("name",Json::string("a"));a.push(o);return a;}
 default:return Json::number(double(R(1000))/1000.,3);}}
Json mutate(const Json& j,int depth){
 if(j.isObject()){Json o=Json::object();for(const auto& [k,v]:j.members()){const auto r=R(60);if(r==0)continue;if(r==1){o.set(k,leaf());continue;}if(r==2){o.set(k+"s",v);continue;}o.set(k,mutate(v,depth+1));}
  if(R(depth?25:2)==0)o.set(keys[size_t(R(int64_t(keys.size())))],leaf());return o;}
 if(j.isArray()){if(j.size()>40&&depth>0)return j;Json a=Json::array();for(const auto& v:j.items()){const auto r=R(80);if(r==0)continue;a.push(r==1?leaf():mutate(v,depth+1));}return a;}
 return R(50)==0?leaf():j;}
template<class V> std::string say(const V& v){std::string s;for(const auto& i:v)s+=(i.error?"E ":"W ")+i.path+" | "+i.message+"\n";return s;}
std::string lines(const std::vector<std::string>& v){std::string s;for(auto& x:v)s+=x+"\n";return s;}
template<class F> std::string tried(F f){try{std::string s;for(double x:f()){char b[64];std::snprintf(b,64,"%a ",x);s+=b;}return s;}catch(const std::exception& e){return std::string("! ")+e.what();}}
std::string slurp(const std::string& p){std::ifstream f(p,std::ios::binary);return {std::istreambuf_iterator<char>(f),{}};}
namespace nemi{namespace gfx{}}
using namespace nemi::gfx;
#include "null.inc"
struct Card:NullDevice{std::vector<GpuPassFrame> f;std::vector<GpuPassFrame> takeGpuPassTimeline()override{return f;}} card;
double ms(){switch(R(6)){case 0:return double(R(20000))/100.;case 1:return double(R(3000))/1000.;case 2:return std::array{8.34,16.7,25.,33.4,50.,100.,250.,1000.,0.}[size_t(R(9))];case 3:return double(rng())/1.8e19*40;case 4:return double(R(2000));default:return double(rng())/1.8e19*3;}}
int main(int argc,char** argv){
 const int scale=std::atoi(argv[1]);
 {std::ifstream f("$NEMI_COMPARE/cmp15/keys.txt");std::string k;while(f>>k)keys.push_back(k);}
 std::vector<Json> base;base.push_back(Json::object());for(int i=2;i<argc;++i){try{base.push_back(Json::parse(slurp(argv[i])));}catch(...){std::printf("skip %s\n",argv[i]);}}
 same("page",O::recipeReferenceMarkdown().substr(0,0)+"",""); 
 std::ofstream("old.md")<<O::recipeReferenceMarkdown();std::ofstream("new.md")<<N::recipeReferenceMarkdown();
 const char* prof[]={"baseline","hdr","full","low"};long said=0;
 for(const auto& b:base)for(auto p:prof){same("repo recipes",say(O::checkRecipe(b,p)),say(N::checkRecipe(b,p)));same("light repo",std::to_string(O::lightCacheKey(b)),std::to_string(N::lightCacheKey(b)));}
 for(int i=0;i<4000*scale;++i){Json r;if(R(3)==0){r=Json::object();for(int k=0,n=int(R(8));k<n;++k)r.set(keys[size_t(R(int64_t(keys.size())))],leaf());}else{r=base[size_t(R(int64_t(base.size())))];for(int k=0,n=int(R(3))+1;k<n;++k)r=mutate(r,0);}
  auto p=prof[R(4)];std::string a,c;try{a=say(O::checkRecipe(r,p));}catch(const std::exception& e){a=std::string("! ")+e.what();}try{c=say(N::checkRecipe(r,p));}catch(const std::exception& e){c=std::string("! ")+e.what();}
  said+=long(std::count(a.begin(),a.end(),'\n'));same("recipes",a,c,r.dump(-1));
  std::string la,lb;try{la=std::to_string(O::lightCacheKey(r));}catch(const std::exception& e){la="!";}try{lb=std::to_string(N::lightCacheKey(r));}catch(const std::exception& e){lb="!";}same("light",la,lb,r.dump(-1));}
 std::printf("issues said %ld\n",said);
 for(int i=0;i<20000*scale;++i){const char* part[]={"1","-2.5",",",","," ","a","gate_1","-","+","e3","nan","inf","7","1e400",".5","5.","\t","_b","д","1,2,3","1,2,3,4","1,2,3,4,5"};std::string t;for(int k=0,n=int(R(8));k<n;++k)t+=part[R(22)];
  O::WalkPoses op;N::WalkPoses np;for(auto n:{"gate_1","a","_b"})if(R(2)){std::vector<double> v;for(int k=0,m=int(R(3))+3;k<m;++k)v.push_back(double(R(100))/7);op.push_back({n,v});np.push_back({n,v});}
  same("start",tried([&]{return O::parseWalkStart(t);}),tried([&]{return N::parseWalkStart(t);}),t);same("start at",tried([&]{return O::resolveWalkStart(t,op);}),tried([&]{return N::resolveWalkStart(t,np);}),t);same("pose name",O::isWalkPoseName(t)?"y":"n",N::isWalkPoseName(t)?"y":"n",t);}
 namespace fs=std::filesystem;
 for(int i=0;i<60*scale;++i){const fs::path d="geo";fs::create_directories(d/"terra");for(int k=0;k<6;++k){auto f=d/(k%2?"terra":"")/(std::string(1,char('a'+R(4)))+(R(2)?".bin":".gltf"));if(R(4)==0)fs::remove(f);else{std::ofstream o(f,std::ios::binary);std::string s(size_t(R(5)?R(300):(1<<20)+R(20)),'x');for(auto& c:s)c=char(rng());o<<s;}}
  auto a=O::scanGeometryInputs(d,"memo.old"),a2=O::scanGeometryInputs(d,"");auto b=N::scanGeometryInputs(d,"memo.new"),b2=N::scanGeometryInputs(d,"");
  same("inputs",O::geometryInputsJson(a).dump(),N::geometryInputsJson(b).dump());same("inputs fresh",O::geometryInputsJson(a2).dump(),N::geometryInputsJson(b2).dump());{auto so=[](std::string t){std::vector<std::string> v;std::istringstream f(t);for(std::string l;std::getline(f,l);){while(!l.empty()&&l.back()==',')l.pop_back();v.push_back(l);}std::sort(v.begin(),v.end());return lines(v);};same("memo",so(slurp("memo.old")),so(slurp("memo.new")));}
  static Json baked=O::geometryInputsJson(a);same("changed",lines(O::changedGeometryInputs(baked,a)),lines(N::changedGeometryInputs(baked,b)));if(R(4)==0)baked=O::geometryInputsJson(a);if(R(15)==0)baked=leaf();
  if(R(12)==0){std::ofstream("memo.old")<<"{broken";std::ofstream("memo.new")<<"{broken";}}
 for(int run=0;run<40*scale;++run){O::FrameStalls o;N::FrameStalls n;O::WalkStats ow;N::WalkStats nw;O::GpuPassStats og;N::GpuPassStats ng;
  o.trace=std::fopen("t.old","w");n.trace=std::fopen("t.new","w");o.enabled=n.enabled=true;o.log=n.log=run<3;o.thresholdMs=n.thresholdMs=std::array{25.,10.,5.5}[size_t(R(3))];if(R(2))o.maxStallRecords=n.maxStallRecords=size_t(R(8));n.origin=o.origin;
  ow.window=nw.window=20;auto os=[&](double m,const std::vector<std::pair<std::string,double>>& c){ow.frame(m,c);};auto ns=[&](double m,const std::vector<std::pair<std::string,double>>& c){nw.frame(m,c);};if(R(3)){o.onFrame=os;n.onFrame=ns;}
  auto t=o.origin;const int frames=int(R(150));const char* nm[]={"stream publish","stream release","gi","encode","vivid","light \"grid\"","д"};
  og.requested=ng.requested=og.enabled=ng.enabled=og.tried=ng.tried=true;
  for(int f=0;f<frames;++f){o.drawStart=n.drawStart=t;auto us=[&](double x){return std::chrono::duration_cast<O::FrameStalls::Clock::duration>(std::chrono::duration<double,std::milli>(x));};const double iv=ms()+double(rng()%100000)*1e-5;
   o.drawEnd=n.drawEnd=R(5)?t+us(iv*double(R(100))/100):O::FrameStalls::Clock::time_point{};o.startupFrame=n.startupFrame=R(9)==0;o.serial=n.serial=rng()%100000;o.context=n.context=R(2)?"{\"at\":[1,2]}":"";
   o.items.clear();n.items.clear();o.notes.clear();n.notes.clear();
   for(int k=0,c=int(R(7));k<c;++k){auto name=nm[R(7)];double m=ms()/5;std::string note=R(2)?"tile "+std::to_string(R(9)):"";o.add(name,m,note);n.add(name,m,note);}for(int k=0,c=int(R(3));k<c;++k){auto name=nm[R(7)];o.note(name,"cooked \"x\"");n.note(name,"cooked \"x\"");}
   t+=us(iv);o.finish(t);n.finish(t);
   gfx::Device::GpuPassFrame g;g.frame=rng()%1000;g.frameMs=ms();g.encoders=uint32_t(R(30));g.dropped=uint32_t(R(2));for(int k=0,c=int(R(9));k<c;++k)g.passes.push_back({nm[R(5)],R(4)?std::max(ms()/10,0.001):1.,R(6)?ms()/10:0});
   ++done;card.f={g};const bool cnt=R(5);std::map<std::string,float> x,y;og.onFrame=[&](const std::map<std::string,float>& m){x=m;ow.gpuFrame(m);};ng.onFrame=[&](const std::map<std::string,float>& m){y=m;nw.gpuFrame(m);};
   og.poll(card,o,cnt);ng.poll(card,n,cnt);std::string sx,sy;for(auto& [k,v]:x)sx+=k+" "+std::to_string(double(v)*1000)+";";for(auto& [k,v]:y)sy+=k+" "+std::to_string(double(v)*1000)+";";same("shares",sx,sy);
   if(R(20)==0){const bool timed=R(2);const size_t top=size_t(R(8));same("walk lines",lines(ow.lines(timed,top)),lines(nw.lines(timed,top)));}}
  same("report",o.report().dump(),n.report().dump());same("card",og.report().dump(),ng.report().dump());std::fflush(o.trace);std::fflush(n.trace);same("trace",slurp("t.old"),slurp("t.new"));}
 for(auto& [k,v]:per)std::printf("%-14s %ld\n",k.c_str(),v);std::printf("done %ld diff %ld\n",done,bad);for(auto& [k,v]:wrong)std::printf("wrong %s %ld\n",k.c_str(),v);return bad!=0;}

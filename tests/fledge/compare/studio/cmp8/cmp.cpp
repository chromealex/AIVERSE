#include "apps/studio-native/StudioAssetUsage.h"
#include "apps/studio-native/StudioNatureLayers.h"
#include "apps/studio-native/StudioWorldProcessLiveOptions.h"
#include "apps/studio-native/StudioPlanetLiveBudget.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <cmath>
#include <chrono>
#define studio was
#include "old/StudioAssetUsage.h"
#include "old/StudioNatureLayers.h"
#include "old/StudioWorldProcessLiveOptions.h"
#include "old/StudioPlanetLiveBudget.h"
#undef studio
using namespace nemi;
static size_t n=0,bad=0,fine=0;
template<class F> std::string said(F f){try{auto s=f();++fine;return s;}catch(const std::runtime_error& e){return std::string("!")+e.what();}catch(const std::exception& e){return std::string("!!")+e.what();}}
static void same(const std::string& a,const std::string& b,const std::string& what){++n;if(a!=b&&a.find("exponents are not allowed")!=std::string::npos&&b.rfind("!GRANULAR",0)==0){static size_t k=0;if(++k==356)std::cout<<"356 refused with another message\n";return;}if(a!=b&&++bad<10)std::cout<<what.substr(0,500)<<"\n old "<<a.substr(0,600)<<"\n new "<<b.substr(0,600)<<"\n";}
int main(){std::mt19937 r(5);auto below=[&](int k){return int(r()%uint32_t(k));};
 int rare=20;
 auto odd=[&]{const char* o[]={"null","\"1\"","true","{}","[]","1e999","-1","0.5","1e300","-1e999"};return std::string(o[below(10)]);};
 auto flag=[&]{return !below(rare)?odd():std::string(below(2)?"true":"false");};
 auto num=[&](int lo,int hi){char b[40];if(!below(rare))return odd();if(!below(8)){snprintf(b,40,"%.9g",below(300000)/997.);return std::string(b);}return std::to_string(lo-1+below(hi-lo+3));};
 was::StudioNatureLayers a;studio::StudioNatureLayers b;was::StudioWorldProcessLiveOptions c;studio::StudioWorldProcessLiveOptions d;
 for(int i=0;i<150000;++i){rare=below(3)?300:15;const bool agent=below(2);
  std::string t="{";auto f=[&](const std::string& k,const std::string& v){if(t.size()>1)t+=",";t+="\""+k+"\":"+v;};
  for(const auto& g:was::StudioNatureLayers::flags)if(!below(5))f(below(20)==0?g.agent:(agent?g.agent:g.toolbar),flag());
  if(!below(3))f("modelDebugMode",num(0,10));if(!below(3))f("physisRadius",num(6,24));if(!below(3))f("physisStride",num(1,4));if(!below(3))f("physisLayer",num(0,13));
  if(!below(3)){auto v=num(0,3);if(v!="\"1\"")f("strataColor",v);}
  if(!below(3))f(agent?"radius":"natureRadius",num(8,200));if(!below(3))f(agent?"spacing":"natureSpacing",num(2,32));t+="}";
  const auto p=Json::parse(t);
  const auto x=said([&]{a=a.patched(p,agent);return a.json(true).dump(-1)+a.json(false).dump(-1);});
  same(x,said([&]{b=b.patched(p,agent);return b.json(true).dump(-1)+b.json(false).dump(-1);}),t);
  t="{";const char* l[]={"combined","fertility","pollution","succession","durability","off","","off "};const char* s[]={"off","smoke","toxin","oxygen","","Smoke"};
  if(!below(3))f("layer",below(rare)?"\""+std::string(l[below(rare)?below(6):6+below(2)])+"\"":odd());
  if(!below(3))f("granularCellCm",below(3)?num(0,30):num(9980,10000));
  if(!below(3))f("aetherLayer",below(rare)?"\""+std::string(s[below(rare)?below(4):4+below(2)])+"\"":odd());
  for(const auto& g:was::StudioWorldProcessLiveOptions::flags)if(!below(4))f(g.key,flag());t+="}";
  const auto q=Json::parse(t);
  same(said([&]{c=c.patched(q);return c.json().dump(-1);}),said([&]{d=d.patched(q);return d.json().dump(-1);}),t);
 }
 std::cout<<"layers "<<n<<" accepted "<<fine<<" differ "<<bad<<"\n";
 for(int i=0;i<30000;++i){Json l=Json::object();for(int k=below(5);k;--k){Json rows=Json::array();for(int q=below(12);q;--q){if(below(3))rows.push(Json::string(std::string(size_t(below(60)),'q')));else{Json o=Json::object();o.set("i",Json::number(int64_t(below(100000))));rows.push(o);}}l.set("k"+std::to_string(k),below(6)?rows:Json::number(int64_t(k)));}
  if(!below(50))l=Json::array();Json m=l;const size_t most=size_t(below(900));const bool x=was::fitPlanetLiveLayer(l,most),y=studio::fitPlanetLiveLayer(m,most);same(std::to_string(x)+(x?l.dump(-1):""),std::to_string(y)+(y?m.dump(-1):""),"budget");}
 const char* bits[]={"content/","content/","content","a.png","b/c.lua"," ","\"","'","`","\n","\r\n","\t",")",",","\\","\"uri\"","\"uri\":\"",":","../","data:","_","9","é","x","  \t","content/a.png"};
 for(int i=0;i<60000;++i){std::vector<was::StudioTextFile> f;std::vector<studio::StudioTextFile> g;for(int k=1+below(3);k;--k){std::string t;for(int q=below(50);q;--q)t+=bits[below(26)];if(!below(8))t+="content/"+std::string(size_t(580+below(30)),'z');if(!below(8))t+=std::string(size_t(180+below(60)),' ')+"content/a.png "+std::string(size_t(below(250)),'w');t+="\"uri\":\"m"+std::to_string(below(9))+".bin\"";
   const char* names[]={"content/m.gltf","content/d/e/m.gltf","rules.json","m.gltf",".gltf","xcontent/a.gltf"};const std::string name=names[below(6)];f.push_back({name,t});g.push_back({name,t});}
  auto all=[](const auto& s){std::string o;for(auto& x:s)o+=x+"|";return o;};same(all(was::studioNamedContent(f)),all(studio::studioNamedContent(g)),f[0].text);
  const size_t most=size_t(below(4)?200:below(4));const char* w[]={"a.png","","b/c.lua","\n"};const std::string name=w[below(4)];
  same(was::studioAssetMentions(f,name,most).dump(-1),studio::studioAssetMentions(g,name,most).dump(-1),f[0].text);}
 std::cout<<"all "<<n<<" accepted "<<fine<<" differ "<<bad<<"\n";
 std::string big;while(big.size()<20000000){big+="{\"id\": \"unit_"+std::to_string(below(100000))+"\", \"model\": \"content/models/u"+std::to_string(below(1000))+".glb\", \"speed\": 3.25},\n";}
 std::vector<was::StudioTextFile> f{{"content/m.gltf",big}};std::vector<studio::StudioTextFile> g{{"content/m.gltf",big}};
 auto t=[&](const char* w,auto q){double best=1e9;for(int k=0;k<3;++k){auto s=std::chrono::steady_clock::now();volatile size_t z=q();(void)z;best=std::min(best,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-s).count());}std::cout<<w<<" "<<best<<" ms\n";};
 t("named old",[&]{return was::studioNamedContent(f).size();});t("named new",[&]{return studio::studioNamedContent(g).size();});
 t("mentions old",[&]{return was::studioAssetMentions(f,"zz").size();});t("mentions new",[&]{return studio::studioAssetMentions(g,"zz").size();});
 const auto p=Json::parse("{\"natureWind\":true}");t("20k patches old",[&]{size_t s=0;for(int i=0;i<20000;++i)s+=a.patched(p,false).physisWind;return s;});t("20k patches new",[&]{size_t s=0;for(int i=0;i<20000;++i)s+=b.patched(p,false).physisWind;return s;});
 return bad!=0;}

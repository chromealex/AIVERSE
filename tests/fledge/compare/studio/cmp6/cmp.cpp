// Old headers in a namespace of their own against the new ones.
#include "apps/studio-native/StudioBuildingTopology.h"
#include "apps/studio-native/StudioMarkupHistory.h"
#include "apps/studio-native/StudioTools.h"
#include <map>
#include <regex>
#include <iostream>
#include <random>
#include <set>
#include <iterator>
#include <algorithm>
#define studio was
#include "old/Topology.h"
#include "old/StudioMarkupHistory.h"
#include "old/StudioTools.h"
#undef studio
using namespace nemi; using namespace nemi::lib::systems;
static size_t n=0, bad=0, fine=0;
static void same(const std::string& a,const std::string& b,const char* what){++n;if(a!=b&&++bad<12)std::cout<<what<<"\n old "<<a.substr(0,500)<<"\n new "<<b.substr(0,500)<<"\n";}
template<class F> std::string said(F f){try{auto s=f();++fine;return s;}catch(const std::exception& e){return std::string("!")+e.what();}}
int main(){
  std::mt19937 r(7);auto below=[&](int k){return int(r()%uint32_t(k));};
  for(int i=0;i<1500;++i){
    FunctionalBuildingRecipe q;q.width=float(12+below(30));q.depth=float(10+below(20));q.height=float(4+below(16));q.floors=1+below(4);q.roomsX=1+below(4);q.roomsZ=1+below(3);q.seed=r();
    for(int k=below(4);k;--k){BuildingFeature f;f.kind=BuildingFeatureKind(below(9));if(f.kind==BuildingFeatureKind::Stairs){f.width=2.6f;f.depth=6.6f;}if(f.kind==BuildingFeatureKind::Elevator){f.width=2;f.depth=2;}f.side=BuildingFeatureSide(below(4));f.count=1+below(2);q.features.push_back(f);}
    auto g=buildFunctionalStructureGraph(q);
    if(!g){g.error.clear();if(below(3))continue;}
    for(int m=0;m<5;++m){
      if(m&&!g.connections.empty()){auto& c=g.connections[size_t(below(int(g.connections.size())))];
        switch(below(9)){case 0:c.kind=BuildingConnectionKind(below(5));break;case 1:c.width=below(2)?NAN:0.001f;break;case 2:c.to=c.from;break;case 3:c.id=g.connections[0].id;break;case 4:c.floor+=1;break;case 5:c.x=below(2)?INFINITY:160.f;break;case 6:c.id="vertical/x";break;case 7:c.height=float(below(2000))/7.f;break;default:c.kind=BuildingConnectionKind::Ladder;}}
      if(m&&!g.rooms.empty()&&!below(6)){auto& c=g.rooms[size_t(below(int(g.rooms.size())))];if(below(2))c.x0=c.x1;else if(below(2))c.id="";else c.y0=float(below(1000))/333.f;}
      if(m&&!g.exteriorApertures.empty()&&!below(4)){auto& c=g.exteriorApertures[0];switch(below(4)){case 0:c.end=c.start+0.001f;break;case 1:c.start=NAN;break;case 2:c.roomId="?";break;default:g.exteriorApertures.push_back(c);}}
      if(!below(20))g.error="x";
      same(said([&]{return was::studioBuildingTopology(g).dump(-1);}),said([&]{return studio::studioBuildingTopology(g).dump(-1);}),"topology");
      for(int k=0;k<4;++k){Json a=Json::object();auto room=[&]{return !below(9)||g.rooms.empty()?std::string("none"):g.rooms[size_t(below(int(g.rooms.size())))].id;};
        a.set("start",Json::string(room()));a.set("goal",Json::string(room()));a.set("allowStairs",Json::fromBool(below(2)));if(below(12))a.set("allowElevators",Json::fromBool(below(2)));
        same(said([&]{return was::studioBuildingRoute(g,a).dump(-1);}),said([&]{return studio::studioBuildingRoute(g,a).dump(-1);}),"route");}
      g.error.clear();
    }
  }
  std::cout<<"buildings "<<n<<" fine "<<fine<<" bad "<<bad<<"\n";
  using A=was::StudioMarkupHistory;using B=studio::StudioMarkupHistory;
  std::string png("\x89PNG\r\n\x1a\n",8);png.append("\0\0\0\x0dIHDR\0\0\0\x01\0\0\0\x01",16);png.resize(40,'\0');
  for(int i=0;i<60000;++i){
    auto pic=[&]{std::string p=png;if(!below(3))p[size_t(below(24))]=char(below(256));if(!below(6))p.resize(size_t(below(40)));if(!below(5)){p[18]=char(below(7));p[19]=char(below(256));}return p;};
    auto words=[&]{std::string t;for(int k=below(300);k;--k)t+=below(90)?char(' '+below(90)):below(20)?char(0xc3):char(0);if(!below(3))t+="Developer comment:\nпривет "+std::string(size_t(below(300)),'x')+"ёжик";return t;};
    const char* names[]={"game","scene","other"};const std::string sf=names[below(8)?below(2):2];const std::string t=words(),p=pic(),f=below(2)?pic():"";
    const auto a=said([&]{return A::encode({sf,t,p,f});});same(a,said([&]{return B::encode({sf,t,p,f});}),"encode");
    std::string b=a[0]=='!'?A::encode({"game","text",png,below(2)?png:""}):a;
    if(below(3))b[size_t(below(std::min(int(b.size()),70)))]=char(below(256));if(!below(4))b.resize(size_t(below(int(b.size()))));
    auto all=[](const auto& x){return x.surface+"|"+x.text+"|"+x.png+"|"+x.finalPng;};
    same(said([&]{return all(A::decode(b));}),said([&]{return all(B::decode(b));}),"decode");
    same(std::to_string(A::validId(t)),std::to_string(B::validId(t)),"id");
  }
  for(int i=0;i<2000;++i){std::string d=A::digest(std::to_string(i));if(!below(3))d[size_t(below(64))]=char('A'+below(60));if(!below(6))d+="0";same(std::to_string(A::validId(d)),std::to_string(B::validId(d)),"id");}
  std::cout<<"markup "<<n<<" fine "<<fine<<" bad "<<bad<<"\n";
  std::vector<std::string> ops;
  for(const auto& g:was::studioToolGroups()){std::vector<std::string> o(g.ops.begin(),g.ops.end());ops.insert(ops.end(),o.begin(),o.end());
    auto j=[](const auto& l){std::string s;for(auto& x:l)s+=std::string(x)+" ";return s;};same(j(was::studioToolGroup(g.panel)->ops),j(fledge::studioPanelOps(g.panel)),g.panel);}
  const size_t known=ops.size();for(size_t i=0;i<known;++i){const auto o=ops[i];ops.push_back(o+"_get");ops.push_back(o.substr(0,o.rfind('_')));ops.push_back(o.substr(o.find('_')+1));ops.push_back("pulse_"+o);ops.push_back("timetravel_"+o);ops.push_back(o+" "+o);ops.push_back(o.substr(o.rfind('_')==std::string::npos?0:o.rfind('_')));}
  ops.insert(ops.end(),{"","_","_get"," ","lockstep_desync_report"});
  for(const auto& o:ops){same(std::to_string(was::studioToolReadOnly(o)),std::to_string(fledge::studioPanelOnlyReads(o)),("reads "+o).c_str());same(std::to_string(was::studioToolAllowed(o)),std::to_string(fledge::studioPanelMayRun(o)),("may "+o).c_str());same(was::studioToolLabel(o),fledge::studioOpLabel(o),"label");}
  // the audit's texts
  const std::regex quoted(R"RE(["']([^"'\r\n]{3,240})["'])RE");
  static const std::set<std::string> exts={".png",".jpg",".jpeg",".webp",".bsp",".gltf",".glb",".obj",".fbx",".lua",".rml",".rcss",".wav",".ogg",".mp3",".json",".rtex",".ktx2"};
  for(int i=0;i<20000;++i){std::string t;const char* bits[]={"\"","'","\"","content/","a","b.png",".lua","..","://","${x}","%","\\","\n","/",".json"," ","c.obj","\"d/e.wav\"","'f.PNG'","é.ogg"};
    for(int k=below(60);k;--k)t+=bits[below(20)];if(!below(5))t+="\""+std::string(size_t(225+below(20)),'z')+".png\"";
    std::string a,b;
    for(std::sregex_iterator m(t.begin(),t.end(),quoted),last;m!=last;++m){const std::string path=(*m)[1].str();
      if(!exts.count(std::filesystem::path(path).extension().string())||path.find("://")!=std::string::npos||path.find("${")!=std::string::npos||path.find('%')!=std::string::npos)continue;
      const std::filesystem::path ref(path);if(ref.is_absolute()||path.find("..")!=std::string::npos||path.find('\\')!=std::string::npos)continue;a+=path+"\n";}
    for(auto& p:fledge::quotedFiles(t))b+=p+"\n";same(a,b,"quoted");}
  std::cout<<"all "<<n<<" fine "<<fine<<" bad "<<bad<<"\n";return bad!=0;
}

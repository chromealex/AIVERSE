#include <sstream>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <regex>
#include <any>
#include <variant>
#include <chrono>
#include <random>
#include <queue>
#include <deque>
#include <list>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <span>
#define private public
#include "engine/roads/RoadView.cpp"
#undef private
#include "tests/fledge/recorder.h"
using namespace nemi; using namespace nemi::roads;
namespace nemi::platform{bool readContentFile(const std::string&,std::string&){return false;}}
struct T { uint64_t s=88172645463325252ull,h=1469598103934665603ull;
 int below(int n){s^=s<<13;s^=s>>7;s^=s<<17;return int((s>>20)%uint64_t(n));}
 void add(int64_t v){h=(h^uint64_t(v))*1099511628211ull;}
 void f(float x){x+=0.0f;uint32_t b;memcpy(&b,&x,4);add(b);}
 void text(const std::string&t){for(unsigned char c:t)add(c);}
} t;
struct Dev:Recorder{
 gfx::BufferHandle createBuffer(const gfx::BufferDesc&d)override{
  if(d.label&&std::string(d.label)=="sprite mesh"){auto*v=(const render::SpriteVertex*)d.data;size_t n=d.size/sizeof(*v);
   for(size_t i=0;i<n;++i){for(float x:{v[i].pos.x,v[i].pos.y,v[i].pos.z,v[i].uv.x,v[i].uv.y,v[i].rpos.x,v[i].rpos.y,v[i].rpos.z,v[i].rpos.w})t.f(x);t.add(v[i].color);t.add(v[i].team);}}
  return Recorder::createBuffer(d);}
};
static const char*R=R"({"cellMeters":3,"mine":{"extends":"street_2","look":{"wear":2.5,"median":{"curb":true}},"median":{"width":2},"props":[{"shape":"lamp","side":1,"spacing":20},{"model":"a/tree.obj","side":-1,"spacing":18,"scale":1.5},{"type":"post"},{"model":"a/none.obj","side":1,"spacing":40}]}})";
static std::vector<std::string> sp(const char*s){std::istringstream i(s);std::vector<std::string>o;std::string w;while(i>>w)o.push_back(w);return o;}
static auto SC=sp("beam continuous-beam cantilever frame frame-suspended arch-under arch-through truss-deck truss-through cable-stayed suspension combined movable-bascule movable-lift movable-swing pontoon"),ST=sp("steel rc-prestressed precast stone wood");
#define S std::to_string
std::string place(int x,int z){int dx=t.below(25)-12,dz=t.below(25)-12;return "["+S(x+dx)+","+S(z+dz)+".25]";}
std::string mapOf(const std::vector<std::string>&k){int n=2+t.below(5);std::string N,E;std::vector<int>xs,zs;
 for(int i=0;i<n;++i){xs.push_back(i*30+t.below(13)-6);zs.push_back(t.below(41)-20);int y=0;if(t.below(2)!=0)y=t.below(19)-9;
  N+=(i?",":"")+("{\"id\":"+S(i+1)+",\"x\":"+S(xs[i])+".5,\"z\":"+S(zs[i])+",\"y\":"+S(y)+"}");}
 for(int i=0;i<n-1+(n>3);++i){int a=i==n-1?0:i,b=i==n-1?n-2:i+1;std::string e="\"id\":"+S(i+1)+",\"a\":"+S(a+1)+",\"b\":"+S(b+1)+",\"type\":\""+k[t.below(int(k.size()))]+"\"";
  if(t.below(2)==1){auto c1=place(xs[a]+10,zs[a]);auto c2=place(xs[b]-10,zs[b]);e+=",\"c1\":"+c1+",\"c2\":"+c2;}
  if(!t.below(4))e+=",\"reversed\":true";
  if(!t.below(3)){auto s=SC[t.below(16)],m=ST[t.below(5)];int q=t.below(5),o=t.below(4)*25;e+=",\"y1\":9,\"y2\":8,\"bridge\":{\"scheme\":\""+s+"\",\"material\":\""+m+"\",\"spans\":"+S(q)+",\"open\":0."+S(o)+",\"waterLevel\":1.5}";}
  if(!t.below(3)){int a=20+t.below(60),d=t.below(2)*2-1;e+=",\"driveways\":[{\"at\":0."+S(a)+",\"side\":"+S(d)+"}]";}
  if(!t.below(4)){int a=20+t.below(60),d=t.below(2)*2-1;e+=",\"stops\":[{\"at\":0."+S(a)+",\"side\":"+S(d)+"}]";}
  E+=(i?",{":"{")+e+"}";}
 int w=t.below(100),p=t.below(100);bool g=t.below(3)>0;
 return std::string("{\"roadNetwork\":{\"signals\":")+(g?"true":"false")+",\"replaces\":[\"road\",7,\"lane\"],\"weather\":{\"wet\":0."+S(w+100)+",\"puddles\":0."+S(p+100)+"},\"nodes\":["+N+"],\"edges\":["+E+"]}}";}
static std::map<std::string,int> seen;
int main(){Dev dev;RoadView v;
 v.init(dev,Json::parse(R),[](const std::string&p,std::string&o){if(p!="a/tree.obj")return false;o="v 0 0 0\nv 1 0 0\nv 0 0 1\nf 1 3 2\n";return true;});
 for(auto&w:v.warnings_)printf("W %s\n",w.c_str());
 std::vector<std::string> kinds;for(auto&k:v.types())kinds.push_back(k.id);
 auto hill=[](float x,float z){return x*0.013f-z*0.021f;};
 bool kit=false;
 for(int i=0;i<24;++i){auto m=mapOf(kinds);v.setMap(Json::parse(m));t.add(v.replaces().size());t.f(v.wet());
  if(!kit){kit=true;for(int k=0;k<RoadView::kMatCount;++k){auto im=roadkit::texture(k);if(!im.rgba.empty()){t.text(im.name);t.add(im.width);}}}
  // pictures of carriageways are made before the sheets
  auto made=buildRoadModel(v.net_,v.types_,{.cellMetres=v.cellMeters_,.heightAt=hill,.group=0});
  for(auto&[ty,va]:made.parts.paints){if(v.painted_.count({ty,va}))continue;RoadTypeDef d;if(ty==-2){d.id="driveway";d.centre=RoadMarking::None;d.laneLines=false;RoadLaneDef l;l.width=Real::fromRatio(std::max(va,1),1000);d.forward.push_back(l);}
   std::string key=S(ty)+"/"+S(va);auto im=roadkit::roadSurface(ty==-2?d:v.types_[ty],ty==-2?12:va);t.text(im.name);t.add(im.width);auto*b=(const uint8_t*)im.rgba.data();for(size_t q=0;q<im.rgba.size()*sizeof(im.rgba[0]);++q)t.add(b[q]);}
  try{v.commitRebuild(v.prepareRebuild(dev,hill));}catch(std::exception&e){printf("X %s\n%s\n",e.what(),m.c_str());return 1;}
  std::vector<std::span<const fledge::RoadPiece>> ch;auto&ps=made.parts.pieces;for(size_t a=0,b=0;a<ps.size();a=b){while(b<ps.size()&&ps[b].part==ps[a].part)++b;ch.push_back(std::span(ps).subspan(a,b-a));}
  std::vector<int> paints;for(auto&p:made.parts.paints)paints.push_back(v.painted_.at(p));
  for(auto&c:ch){auto m=toModel("roads",c,paints,v.images_,v.materials_);if(!m)continue;for(auto&p:m->meshes[0].primitives){t.add(p.indexCount);t.add(p.firstVertex);t.text(m->materials[p.material].name);}
   for(auto&x:m->vertices){for(float f:{x.pos.x,x.pos.y,x.pos.z,x.nrm.x,x.nrm.y,x.nrm.z,x.uv.x,x.uv.y,x.tangent.x,x.tangent.y,x.tangent.z,x.tangent.w})t.f(f);t.add(x.color);}}
  for(auto&p:v.props_)for(int q=0;q<16;++q)t.f(p.xf.m[q]);
  Json dk=roadDecks(v.net_,v.types_,v.geom_);for(const Json&d:dk.items()){t.text(d["id"].str());if(d.has("bridgeScheme")){t.text(d["bridgeScheme"].str());t.text(d["bridgeMaterial"].str());}t.add(q16(d["width"].fx()));for(const Json&p:d["path"].items())for(const Json&x:p.items())t.add(q16(x.fx()));}auto&b=v.batchStats();for(int64_t x:{int64_t(b.sourceChunks),int64_t(b.mergeGroup),int64_t(b.uploadedChunks),int64_t(b.primitives),int64_t(b.triangles),int64_t(b.materials.size())})t.add(x);
  for(auto&u:b.materials){t.add(u.primitives);t.add(u.triangles);t.add(u.chunks);}
  for(int q=0;q<200;++q){int x=t.below(1500),z=t.below(600);t.f(v.surfaceAt(float(x)*0.1f,float(z)*0.1f-30.0f,-5.0f));}
  t.add(v.warnings().size());
  if(getenv("V"))printf("%d %llu props %zu warn %zu\n",i,(unsigned long long)t.h,v.props_.size(),v.warnings().size());
 }
 printf("%llu\n",(unsigned long long)t.h);
}

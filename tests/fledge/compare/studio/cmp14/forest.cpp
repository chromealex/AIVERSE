#include "apps/editor/fledge/LiveForest.h"
#include "apps/editor/fledge/Handles.h"
#include "apps/studio-native/StudioPlanetForestOverlays.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/WindRigShader.h"
#include "engine/render/TerraWeaveGrassClump.h"
#include <random>
#include <iostream>
#include <cstring>
namespace nemi::studio{
static std::chrono::steady_clock::time_point gNow{std::chrono::seconds(100)};static auto clockNow(){return gNow;}
static std::string statusText(const char* k,std::initializer_list<std::pair<const char*,uint64_t>> l){std::string s=k;for(auto&[a,b]:l)s+=std::string(" ")+a+"="+std::to_string(b);return s;}
bool shellHidesOld(render::float3 eye,render::float3 ahead,bool o,render::float3 c,float b,float i){return fledge::shellHides(eye,ahead,o,c,b,i);}
namespace was{
#define FAR struct ForestFarChunk { render::Mesh mesh; Json rows; float scale=-1.f; size_t bytes=0; };
#define ROWS const Json&
#include "f_mock.inc"
inline render::mat4 studioFallenArborTransform(const render::mat4& body,const lib::worldprocess::PlanetArborTrunk& trunk,float radius,float halfHeight){
    const float halfLength=radius+halfHeight;const float radialScale=100.f*radius/float(trunk.radiusCm);const float axialScale=200.f*halfLength/float(trunk.heightCm);
    return body*render::mat4::translate({0,-halfLength,0})*render::mat4::scale({radialScale,axialScale,radialScale});}
#include "f_was.inc"
}
namespace now{
#undef FAR
#undef ROWS
#define FAR struct ForestFarPlant { int64_t cell=-1,species=0; std::string key; fledge::LivingPlant plant; }; struct ForestFarChunk { render::Mesh mesh; std::vector<fledge::LivingPlant> plants; float scale=-1.f; size_t bytes=0; };
#define ROWS std::vector<ForestFarPlant>
#include "f_mock.inc"
#include "f_now.inc"
}
}
using namespace nemi;using namespace nemi::studio;
static std::mt19937 g(3);static int r(int n){return int(g()%unsigned(n));}static double f(double a){return a*(double(g()%200001)/100000.-1);}
static std::string v3(double a){char b[99];if(r(60)==0)return r(2)?"[0,0,0]":"[1,2]";snprintf(b,99,"[%.4f,%.4f,%.4f]",f(a),f(a),f(a));return b;}
static std::string dir(){int k=r(12);return k==0?"[0,1,0]":k==1?"[1,0,0]":v3(1);}
static std::string row(int key,bool far){std::string s="{\"key\":\""+std::to_string(key)+"\",\"species\":"+std::to_string(1+key%4)+",\"position\":"+v3(12)+",\"up\":"+dir()+",\"east\":"+dir()+",\"sizePermille\":"+std::to_string(r(20)?r(1100):-5)+",\"foliagePermille\":"+std::to_string(r(4)?r(1100):0);
 if(far)return s+",\"cell\":"+std::to_string(r(30)?key%23:-1)+",\"shrub\":"+(key%3?"false":"true")+"}";
 const char* h[]={"tree","tree","shrub","grass"};s+=std::string(",\"body\":\"")+(r(30)?"b":"c")+"\",\"cell\":"+std::to_string(key%23)+",\"habit\":\""+h[key%7%4]+"\"";for(auto k:{"spent","physical","fallen","harvested","dead","visibleRoots"})if(r(9)==0||(k[0]=='v'&&r(2)))s+=std::string(",\"")+k+"\":true";
 if(r(2))s+=",\"seasonPermille\":"+std::to_string(r(2400)-1200);if(r(2))s+=",\"windLocal\":["+std::to_string(f(50))+","+std::to_string(f(50))+"]";s+=",\"rootDepthCm\":"+std::to_string(r(200))+",\"exposedCm\":"+std::to_string(r(100));
 s+=",\"capsule\":{\"center\":"+v3(9)+",\"axis\":"+dir()+(r(2)?",\"right\":"+dir():"")+",\"radius\":"+std::to_string(f(1)+.8)+",\"halfHeight\":"+std::to_string(f(3)+2.8)+"}";return s+"}";}
template<class S>static void init(S& s){for(uint32_t i:{0u,1u,2u,3u})if(i!=3){auto m=std::make_unique<render::Model>();m->path=std::string(i+1,'m');m->materials.resize(2);m->materials[1].baseColor={.3f,.8f,.2f,1};s.planetForestModels_[i]=std::move(m);}
 for(uint32_t i:{1u,3u}){auto m=std::make_unique<render::Model>();m->path=std::string(i+10,'l');s.planetForestLogModels_[i]=std::move(m);}s.planetForestEvergreen_[2]=true;s.planetForestOverlays_.arborTrunks[1]={1,731,37};
 for(uint32_t t:{1u,2u,3u}){auto m=std::make_unique<render::Model>();m->path=std::string(20+t,'r');s.planetForestRootModels_[{1,false,t}]=std::move(m);}s.cube_.vb.id=-7;}
int main(){long bad=0,draws=0,nums=0;double tw=0,tn=0;std::map<std::string,long> seen;
 for(int c=0;c<250;++c){was::StudioScene a;now::StudioScene b;init(a);init(b);was::editor::MapDoc da;da.data.bodies.push_back({Json::parse("{\"visual\":{\"flora\":{\"scale\":"+std::to_string(r(2)?.06:.7)+"}}}")});now::editor::MapDoc db;db.data.bodies.push_back({da.data.bodies[0].meta});
  render::Camera cam;cam.distance=5+r(40);cam.yaw=float(f(3));cam.pitch=float(f(1.2));cam.ortho=r(5)==0;cam.target={float(f(4)),float(f(4)),float(f(4))};a.cam=cam;b.cam=cam;a.planetLiveOccluderRadius_=b.planetLiveOccluderRadius_=float(r(3)*4);
  std::map<int,std::string> far,near;int n=r(4)?r(300):r(1500);for(int i=0;i<n;++i)(r(3)?far:near)[i]=row(i,false);for(auto&[k,s]:far)s=row(k,true);
  for(int q=0;q<8;++q){if(q)for(int i=0;i<6&&n;++i){int k=r(n);if(far.count(k)){far.erase(k);near[k]=row(k,false);}else{near.erase(k);far[k]=row(k,true);}}
   std::string s="{\"epoch\":\"e\",\"forest\":{\"tick\":"+std::to_string(r(99999))+",\"plants\":[";bool x=false;for(auto&[k,t]:near){if(x)s+=",";s+=t;x=true;}s+="],\"farPlants\":[";x=false;for(auto&[k,t]:far){if(x)s+=",";s+=t;x=true;}s+="]}}";
   a.planetLiveSnapshot_=Json::parse(s);b.planetLiveSnapshot_=Json::parse(s);if(r(9)==0)a.planetLiveRevision_=b.planetLiveRevision_=uint64_t(r(3));gNow+=std::chrono::milliseconds(r(8)?r(120):1500);
   a.renderer_.log.clear();b.renderer_.log.clear();a.lightingStatus_.clear();b.lightingStatus_.clear();auto t0=std::chrono::steady_clock::now();a.drawLivePlanetForestMeshes(da,"p",1600,900);auto t1=std::chrono::steady_clock::now();b.drawLivePlanetForestMeshes(db,"p",1600,900);auto t2=std::chrono::steady_clock::now();
   tw+=std::chrono::duration<double,std::micro>(t1-t0).count();tn+=std::chrono::duration<double,std::micro>(t2-t1).count();
   auto&p=a.renderer_.log;auto&o=b.renderer_.log;nums+=long(p.size());++draws;size_t i=0;for(;i<p.size()&&i<o.size();++i)if(p[i]!=o[i]&&!(std::isnan(p[i])&&std::isnan(o[i])))break;
   if(i<p.size()||p.size()!=o.size()||a.lightingStatus_!=b.lightingStatus_){if(bad++<4)std::cout<<c<<" "<<q<<" at "<<i<<" of "<<p.size()<<" "<<o.size()<<" "<<(i<p.size()?p[i]:0)<<" "<<(i<o.size()?o[i]:0)<<"\n "<<a.lightingStatus_<<"\n "<<b.lightingStatus_<<"\n";}
   if(q==3&&c%50==0)std::cout<<a.lightingStatus_<<"\n";}}
 std::cout<<draws<<" pictures "<<nums<<" numbers, differ "<<bad<<"; us "<<tw/draws<<" -> "<<tn/draws<<"\n";return bad!=0;}

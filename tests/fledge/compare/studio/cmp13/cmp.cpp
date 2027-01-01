#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/FlatMarks.h"
#include "engine/render/MeshBuilder.h"
#include <cmath>
#include <iostream>
#include <random>
#include <chrono>
#include <cstring>
#include <algorithm>
using namespace nemi; using namespace nemi::render;
using T=fledge::FlatTriangle;
static std::mt19937 g(3);static int r(int n){return int(g()%unsigned(n));}static float f(float m){return (float(g())/4294967296.f-.5f)*2*m;}
struct Ren{std::vector<fledge::SceneLine> l;void line(float3 a,float3 b,uint32_t c){l.push_back({a,b,c});}};
struct Old{const Camera& view;float W,H;std::vector<T>& out;void tri(float ax,float ay,float bx,float by,float cx,float cy,uint32_t c)const{out.push_back({ax,ay,bx,by,cx,cy,c});}
#include "overlay_old.inc"
};
struct New{fledge::HandleView eye;std::vector<T>& out;void triangles(const std::vector<T>& t)const{out.insert(out.end(),t.begin(),t.end());}void marks(const std::vector<fledge::FlatMark>& l)const{triangles(fledge::markDrawing(eye,l));}};
struct Shape{int kind=0;float3 a{},b{};float radius=8,thickness=2;uint8_t r=90,g=180,bl=255;std::string text;};
struct S{std::vector<Shape> overlayShapes_;bool brushVisible_=true,brushVolume_=false,brushFill_=false;float3 brushCenter_{};float brushRadius_=1;float3 selectedBox_[8];
 void shapes(const Old& o,const Camera& view,float W,float H,float px){
#include "shapes_old.inc"
 }
 void shapes(const New& o,const Camera& view,float W,float H,float px){
#include "shapes_new.inc"
 }
 void brush(const Old& o,const Camera& view,float W,float H){
#include "brush_old.inc"
 }
 void box(const Old& oo,const Camera& view,float W,float H){struct Overlay2D{const Old& q;void segment(float a,float b,float c,float d,float w,uint32_t e)const{q.segment(a,b,c,d,w,e);}};
#define renderer_ oo
#define Overlay2D_ 
#include "box_mid.inc"
#undef renderer_
 }
};
struct St{std::string lightingStatus_;Json planetLiveSnapshot_;bool live=false;std::string planetLiveLayer_,planetLiveAetherLayer_;Json planetLiveTerrainGrid_;
 struct{bool invalidPhysis,truncated,regionChartClipped;}planetProcessOverlays_{};struct{bool invalid,truncated;size_t plants,missingProfile,rejected;}planetForestOverlays_{};
 bool planetForestModelsPending_=false;std::vector<int> planetForestRejectedModels_,planetForestRejectedRoots_,planetForestRejectedLogs_;
 std::string was(bool useLiveTerrain){
#include "old.inc"
 (void)liveImprint;(void)liveGravity;(void)liveEvolve;return lightingStatus_;}
 std::string now(bool liveTerrain){const bool livePlanet=live,liveForest=livePlanet&&planetLiveSnapshot_["forest"].getBool("active");
#include "new.inc"
 }
};
static float worst=0;static long shown=0;
static void same(const char* what,const std::vector<T>& a,const std::vector<T>& b){bool bad=a.size()!=b.size();if(!bad)for(size_t i=0;i<a.size();++i){const float*x=&a[i].ax,*y=&b[i].ax;if(a[i].color!=b[i].color)bad=true;for(int k=0;k<6;++k){float d=std::abs(x[k]-y[k]),s=std::max({1.f,std::abs(x[k]),std::abs(y[k])});if(!(std::isnan(x[k])&&std::isnan(y[k]))){worst=std::max(worst,d/s);if(!(d/s<2e-3f))bad=true;}}}
 if(bad&&shown++<10)std::cout<<what<<" differs "<<a.size()<<" "<<b.size()<<"\n";}
int main(){
 long n=0;
 for(int i=0;i<60000;++i){Camera c;c.target={f(5),f(5),f(5)};c.distance=5+std::abs(f(30));c.yaw=f(4);c.pitch=f(1.5f);c.ortho=r(3)==0;float W=float(300+r(1500)),H=float(300+r(1000));
  std::vector<T> a,b;Old o{c,W,H,a};New m{{c,W,H},b};S s;for(int k=r(6);k-->0;){Shape q;q.kind=r(5);q.a={f(9),f(9),f(9)};q.b={f(9),f(9),f(9)};q.radius=r(5)?std::abs(f(20)):0;q.thickness=std::abs(f(4));q.r=r(256);s.overlayShapes_.push_back(q);}
  float px=std::max(1.f,std::min(W,H)/800);s.shapes(o,c,W,H,px);s.shapes(m,c,W,H,px);same("shapes",a,b);n+=a.size();a.clear();b.clear();
  s.brushCenter_={f(9),f(9),f(9)};s.brushRadius_=f(9);s.brushVolume_=r(2);s.brushFill_=r(2);s.brush(o,c,W,H);if(s.brushRadius_>0)m.triangles(fledge::brushDrawing(m.eye,{s.brushCenter_,s.brushRadius_,s.brushVolume_,s.brushFill_}));same("brush",a,b);n+=a.size();a.clear();b.clear();
  for(auto& q:s.selectedBox_)q={f(9),f(9),f(9)};s.box(o,c,W,H);m.triangles(fledge::boxDrawing(m.eye,std::span<const float3,8>(s.selectedBox_)));same("box",a,b);a.clear();b.clear();
  float3 p{f(9),f(9),f(9)},q{f(9),f(9),f(9)};if(r(4)==0)q=p+float3{f(.1f),0,0};o.arrow(p,q,3,77);std::vector<fledge::FlatMark> l{{p,q,3,0,77,fledge::MarkKind::Arrow}};m.marks(l);same("arrow",a,b);a.clear();b.clear();
  {float2 centre;if(c.worldToScreen(p,W,H,centre)){float2 last{centre.x+7,centre.y};for(int i=1;i<=16;++i){const float angle=i*(6.2831853f/16);float2 next{centre.x+7*std::cos(angle),centre.y+7*std::sin(angle)};o.segment(last.x,last.y,next.x,next.y,2.f,9);last=next;}}m.marks({{p,{},2,7,9,fledge::MarkKind::Ring}});same("ring",a,b);a.clear();b.clear();}
  Ren renderer_;{const float x=p.x,y=p.y,z=p.z;float dx=r(4)?q.x:0,dz=dx==0?0:q.z,strength=std::abs(f(1));bool fire=r(2);const uint32_t color=fire?rgba(255,int(150-110*strength),40):rgba(80+175*strength,210,255-130*strength);
#include "nature_old.inc"
  auto w=fledge::natureLines(std::vector<fledge::NatureArrow>{{p,dx,dz,strength,fire}});bool bad=w.size()!=renderer_.l.size();for(size_t k=0;!bad&&k<w.size();++k){auto&u=w[k],&v=renderer_.l[k];if(u.color!=v.color||length(u.a-v.a)>1e-4f||length(u.b-v.b)>1e-4f)bad=true;}if(bad&&shown++<10)std::cout<<"nature differs\n";}
  int ch=r(256);const unsigned cc=ch;if(fledge::borderColor((unsigned char)ch,false)!=rgba(80+(cc*47)%175,80+(cc*91)%175,80+(cc*23)%175))++shown;int kind=r(256),am=r(256);const auto alpha=uint8_t(60+18*am);const uint32_t pal[]={rgba(240,170,40,alpha),rgba(80,220,255,alpha),rgba(230,90,220,alpha)};if(fledge::fieldColor(kind,am)!=pal[kind%3])++shown;
  float rem=f(1.2f);auto fl=fledge::flashAt(rem);rem=std::clamp(rem,0.f,1.f);if(fl.fill!=rgba(120,220,255,uint8_t(70*rem))||fl.edge!=rgba(120,220,255,uint8_t(40+150*rem))||std::abs(fl.lift-.35f-(1.f-rem)*.4f)>1e-6f)++shown;
 }
 std::cout<<"triangles "<<n<<" worst "<<worst<<" bad "<<shown<<std::endl;
 long bad=0;auto val=[&]{const char* v[]={"true","false","1","0","null","\"x\"","7","-3","1.5","[1,2]","{\"a\":1}"};return std::string(v[r(r(2)?2:11)]);};
 for(int i=0;i<60000;++i){St s;std::string t="{\"active\":true";for(const char* k:{"gravity","aether","forest","society","circuit","crowd","echo","morph","fracture","evolve","granular","imprint","diagnosticBudget"}){if(!r(4))continue;t+=std::string(",\"")+k+"\":";if(!r(10)){t+=val();continue;}t+="{\"z\":1";for(const char* m:{"available","truncated","active","stormsCapped","windZonesCapped","cameraPrioritized","focusPlantCount","sampleTick","clipped","cellSizeCm"})if(r(2))t+=std::string(",\"")+m+"\":"+val();if(r(2))t+=",\"plants\":[1,2,3]";if(!r(4))t+=",\"trimmedLayers\":[\"a\"]";if(!r(4))t+=",\"omittedLayers\":[]";t+="}";}
  s.planetLiveSnapshot_=Json::parse(t+"}");s.live=r(5);const char* ly[]={"off","water","soil"};s.planetLiveLayer_=ly[r(3)];s.planetLiveAetherLayer_=ly[r(3)];s.planetLiveTerrainGrid_=Json::parse(r(2)?"{\"step\":4,\"patches\":[1,2]}":"{}");
  s.planetProcessOverlays_={!r(4),!r(4),!r(4)};s.planetForestOverlays_={!r(4),!r(4),size_t(r(3)),size_t(r(2)),size_t(r(2))};s.planetForestModelsPending_=r(2);if(r(2))s.planetForestRejectedRoots_={1};
  bool lt=r(2);auto a=s.was(lt),b=s.now(lt);if(a!=b&&bad++<5)std::cout<<t<<"\n "<<a<<"\n "<<b<<"\n";
  size_t drawn=r(3),pendingProxies=r(3),frustumRejected=r(99),horizonRejected=r(9),budgetRejected=r(9),residentBytes=g(),pending=r(3),fallback=r(3),rendered=r(99),missing=r(3);std::vector<int> drawCells(r(5)),requested(r(9)),fadingProxies(r(3));std::string lightingStatus_;
#include "chunks_old.inc"
  auto put=[](const char* what,std::initializer_list<std::pair<const char*,size_t>> c){Json p=Json::object();for(auto&[k,v]:c)p.set(k,Json::number(int64_t(v)));return fledge::editorStep("planet_status",what,p)["result"].str();};
  if(lightingStatus_!=put("chunks",{{"drawn",drawn},{"resident",drawCells.size()},{"asked",requested.size()},{"temporary",pendingProxies},{"beside",frustumRejected},{"behind",horizonRejected},{"over",budgetRejected},{"kib",residentBytes/1024},{"pending",pending}})&&bad++<5)std::cout<<lightingStatus_<<"\n";lightingStatus_.clear();
#include "plants_old.inc"
  if(lightingStatus_!=put("plants",{{"simple",fallback},{"fading",fadingProxies.size()},{"drawn",rendered},{"missing",missing}})&&bad++<5)std::cout<<lightingStatus_<<"\n";
 }
 std::cout<<"status bad "<<bad<<std::endl;
 {St s;s.planetLiveSnapshot_=Json::parse("{\"gravity\":{\"available\":true},\"aether\":{\"available\":true},\"forest\":{\"active\":true},\"society\":{\"available\":true},\"crowd\":{},\"echo\":{},\"evolve\":{\"sampleTick\":4}}");s.live=true;s.planetLiveLayer_="water";auto t0=std::chrono::steady_clock::now();size_t z=0;for(int i=0;i<20000;++i)z+=s.was(true).size();auto t1=std::chrono::steady_clock::now();for(int i=0;i<20000;++i)z+=s.now(true).size();auto t2=std::chrono::steady_clock::now();
  std::cout<<"status us "<<std::chrono::duration<double,std::micro>(t1-t0).count()/20000<<" -> "<<std::chrono::duration<double,std::micro>(t2-t1).count()/20000<<" "<<z%2<<"\n";
  Camera c;c.distance=20;std::vector<T> a;Old o{c,1600,900,a};fledge::HandleView e{c,1600,900};std::vector<fledge::FlatMark> l;for(int i=0;i<200;++i)l.push_back({{f(3),f(3),f(3)},{f(3),f(3),f(3)},2,0,1,fledge::MarkKind::Arrow});t0=std::chrono::steady_clock::now();for(int i=0;i<2000;++i){a.clear();for(auto&k:l)o.arrow(k.a,k.b,k.width,k.color);z+=a.size();}t1=std::chrono::steady_clock::now();for(int i=0;i<2000;++i)z+=fledge::markDrawing(e,l).size();t2=std::chrono::steady_clock::now();
  std::cout<<"200 arrows us "<<std::chrono::duration<double,std::micro>(t1-t0).count()/2000<<" -> "<<std::chrono::duration<double,std::micro>(t2-t1).count()/2000<<" "<<z%2<<"\n";}
}

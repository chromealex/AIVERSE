#ifdef OLD
#include "engine/world/nereid/NereidWaterSurfaceMesh.h"
#include "engine/world/nereid/NereidCascades.h"
#include "old/NereidCascadeScene.h"
#include "old/NereidWindField.h"
#include "old/NereidUnderwaterView.h"
namespace W=old::world;namespace R=old::render;
#else
#include "engine/world/NereidCascadeScene.h"
#include "engine/world/NereidWindField.h"
#include "engine/world/NereidUnderwaterView.h"
namespace W=nemi::world;namespace R=nemi::render;
#endif
#include <chrono>
#include <cstdio>
#include <random>
using namespace std;using namespace nemi;using namespace nemi::lib::nereid;
struct Sum{uint64_t h=1469598103934665603ull;void b(const void*p,size_t n){for(size_t i=0;i<n;++i)h=(h^((const uint8_t*)p)[i])*1099511628211ull;}
 template<class T>void one(const T&v){if constexpr(is_floating_point_v<T>){if(v!=v){int q=7;b(&q,4);return;}}b(&v,sizeof v);}template<class...T>void add(const T&...v){(one(v),...);}};
mt19937_64 rng(9);uint64_t U(uint64_t n){return rng()%n;}
double D(double a,double b){return a+(b-a)*double(rng()>>11)/9007199254740992.0;}
Real Q(double a,double b){return fromQ16(int64_t(D(a,b)*kQ16One));}
Real I(int a,int b){return Real::fromInt(a+int(U(uint64_t(b-a+1))));}
W::NereidSceneSurface water(){W::NereidSceneSurface s;s.id=1+U(9);auto&b=s.body;b.enabled=U(9)!=0;b.footprint=WaterFootprint(U(3));b.center={U(2)?I(-20,20):Q(-20,20),0_fx,Q(-20,20)};
 b.surfaceY=Q(-2,14);b.bottomY=b.surfaceY-Q(-1,9);b.halfExtents={Q(0,30),Q(0,30)};b.radius=Q(0,30);b.priority=int(U(3));
 s.useGeometry=U(2);s.geometry.enabled=U(8)!=0;s.geometry.kind=WaterGeometryKind(U(2));int n=int(U(9))+(U(9)?2:0);double t=D(0,6);double x=D(-20,20),z=D(-20,20);
 for(int i=0;i<n;++i){WaterGeometryPoint p;if(s.geometry.kind==WaterGeometryKind::Polygon){double a=6.2831853*i/n+t,r=D(6,30);p.x=Q(r*cos(a),r*cos(a));p.z=Q(r*sin(a),r*sin(a));}else{p.x=Q(x,x);p.z=Q(z,z);p.halfWidth=Q(.2,7);t+=D(-.6,.6);x+=cos(t)*D(2,12);z+=sin(t)*D(2,12);}s.geometry.points.push_back(p);}
 s.autoLod=U(6)!=0;s.mediumDistance=float(D(5,60));s.farDistance=s.mediumDistance+float(D(-3,60));s.lodHysteresis=float(D(0,8));s.mesh.lod=WaterSurfaceLod(U(3));s.mesh.useGrade=U(4)==0;s.mesh.grade.risePerMetre={Q(-.05,.05),Q(-.05,.05)};
 s.style.turbidity=float(D(0,1));s.style.absorption=float(D(0,2));s.waves.enabled=U(9)==0;return s;}
int main(int c,char**v){const int n=c>1?atoi(v[1]):200000;int joined=0;
 {Sum s;long seen=0,lod[3]{};for(int i=0;i<n;++i){auto w=water();Vec3 o{Q(-90,90),Q(-9,40),Q(-90,90)};bool a=W::NereidWaterScene::visibleFrom(w,U(20)?&o:nullptr,float(D(-3,60)));seen+=a;
   optional<WaterSurfaceLod> p;if(U(4))p=WaterSurfaceLod(U(3));float g=U(9)?float(D(.3,1.2)):NAN;auto l=W::NereidWaterScene::selectedLod(w,U(30)?&o:nullptr,p,g);++lod[int(l)];s.add(a,l);}
  printf("seen %016llx  %ld of %d, detail %ld %ld %ld\n",(unsigned long long)s.h,seen,n,lod[0],lod[1],lod[2]);}
 {Sum s;for(int i=0;i<n;++i){W::NereidCascadeSource f;f.inletWaterId=U(5)?1:0;f.outletWaterId=U(5)?2:0;f.joinLength=U(20)?float(D(.05,12)):float(D(-1,60));f.joinWidthBlend=float(D(0,1));f.requireFootprint=U(4)!=0;
   int k=U(30)?2+int(U(6)):int(U(3));double x=D(-20,20),y=10,z=D(-20,20),a=D(0,6);for(int j=0;j<k;++j){f.cascade.points.push_back({{Q(x,x),Q(y,y),Q(z,z)},Q(.2,6)});double r=U(5)?D(0,5):0;x+=cos(a)*r;z+=sin(a)*r;y-=D(0,4);}
   if(U(300)==0){f.cascade.points.resize(124+U(5));}
   switch(U(4)){case 0:f.cascade.widthAxis={0_fx,1_fx};break;case 1:f.cascade.widthAxis={1_fx,0_fx};break;default:f.cascade.widthAxis={Q(.1,2),Q(-2,2)};}
   auto up=water(),down=water();if(U(3)){up.body.center=f.cascade.points.empty()?Vec3{}:f.cascade.points.front().position;up.useGeometry=U(3)==0;up.body.surfaceY=Q(9,14);up.body.bottomY=Q(-3,8);}
   if(U(3)&&!f.cascade.points.empty()){down.body.center=f.cascade.points.back().position;down.useGeometry=U(3)==0;down.body.surfaceY=Q(-3,y+2);down.body.bottomY=-9_fx;}
   auto put=[&](const WaterCascadeComponent&r){s.add(r.points.size());for(auto&p:r.points)s.add(p.position.x,p.position.y,p.position.z,p.halfWidth);joined+=int(r.points.size()>f.cascade.points.size());};
   put(W::connectedNereidCascade(f,U(9)?&up:nullptr,U(9)?&down:nullptr));
   put(W::connectedNereidCascade(f,U(9)?optional<Real>(up.body.surfaceY):nullopt,U(9)?optional<Real>(down.body.surfaceY):nullopt));}
  printf("falls %016llx  joined %d of %d\n",(unsigned long long)s.h,joined,2*n);}
 {Sum s;for(int k=0;k<n/50;++k){W::NereidVisualWindField f;auto w=[&]{return W::NereidVisualWind{float(U(30)?D(-120,120):NAN),float(D(-30,30)),float(D(-.2,1.2)),float(U(30)?D(-.2,1.2):INFINITY)};};f.setBase(w());vector<W::NereidWindZone> z(U(12));for(auto&x:z)x={D(-90,90),D(-90,90),D(1,150),w(),float(D(0,1))};
   if(U(5)==0&&!z.empty()){auto&x=z[U(z.size())];switch(U(5)){case 0:x.radius=0;break;case 1:x.x=NAN;break;case 2:x.influence=1.5f;break;case 3:x.radius=INFINITY;break;default:x.influence=NAN;}}
   bool ok=true;try{f.setZones(z);}catch(const invalid_argument&){ok=false;}s.add(ok);for(int i=0;i<50;++i){auto a=f.sample(U(90)?D(-120,120):NAN,D(-120,120));s.add(a.east,a.north,a.gust,a.coupling);}}
  printf("wind %016llx\n",(unsigned long long)s.h);}
 {Sum s;int under=0;for(int i=0;i<n/4;++i){vector<W::NereidSceneSurface> all(U(5));for(auto&x:all){x=water();if(U(2))x.id=0;}Vec3 e{Q(-25,25),Q(-4,14),Q(-25,25)};auto u=W::sampleNereidUnderwater(all,e);under+=u.submerged;
   s.add(u.submerged,u.waterId,u.depthMetres,u.waterSurfaceY,u.absorption,u.transmission,u.deepR,u.turbidity,u.distortion,u.scattering,u.surfaceBlend,u.silt);}
  printf("under %016llx  %d of %d\n",(unsigned long long)s.h,under,n/4);}
 {Sum s;for(int i=0;i<n;++i){double a=U(40)?D(-1e6,1e6):NAN,r=U(9)?D(.1,900):D(-1,0);s.add(R::nereidPatchAnchor64(a,r),R::nereidPatchAnchor(float(a),float(r)),R::nereidPatchAnchor(3.4e38f,float(r)),R::nereidPatchAnchor(-3.4e38f,1.7e38f));}
  printf("anchor %016llx\n",(unsigned long long)s.h);}
 {Sum s;for(int i=0;i<n/50;++i){WaterCascadeMesh cpu;int steps=1+int(U(16));cpu.vertices.resize(size_t(steps)*8*(1+U(3))-(U(9)==0));for(auto&x:cpu.vertices)x.foam=float(D(0,1));bool top=U(2),foot=U(2);
#ifdef OLD
   const size_t count=cpu.vertices.size();
   for(int side=0;side<2;++side){if(!(side?foot:top)||count<size_t(steps)*8)continue;const size_t first=side?count-size_t(steps)*8:0;for(int j=0;j<steps;++j){const float t=float(j)/float(steps),u=float(j+1)/float(steps);const size_t base=first+size_t(j)*8;
     for(size_t k:{0,1,4,5})cpu.vertices[base+k].foam=std::max(cpu.vertices[base+k].foam,(side?t:1.f-t)*0.9f);for(size_t k:{2,3,6,7})cpu.vertices[base+k].foam=std::max(cpu.vertices[base+k].foam,(side?u:1.f-u)*0.9f);}}
#else
   if(top)W::whitenNereidSeam(cpu,steps,false);if(foot)W::whitenNereidSeam(cpu,steps,true);
#endif
   for(auto&x:cpu.vertices)s.add(x.foam);}
  printf("seam %016llx\n",(unsigned long long)s.h);}
 auto time=[&](const char*what,int k,auto f){auto a=chrono::steady_clock::now();for(int i=0;i<k;++i)f(i);fprintf(stderr,"%-10s %9.1f ns\n",what,chrono::duration<double,nano>(chrono::steady_clock::now()-a).count()/k);};
 double keep=0;for(int r=0;r<2;++r){W::NereidSceneSurface s;s.body.footprint=WaterFootprint::Disc;s.body.radius=20_fx;s.body.surfaceY=9_fx;s.autoLod=true;auto g=s;g.useGeometry=true;g.geometry.enabled=true;g.geometry.kind=WaterGeometryKind::RiverSpline;for(int i=0;i<32;++i)g.geometry.points.push_back({Real::fromInt(4*i-50),0_fx,3_fx});
  Vec3 o{30_fx,5_fx,9_fx};time("seen",1000000,[&](int){keep+=W::NereidWaterScene::visibleFrom(s,&o,50);});time("seen river",300000,[&](int){keep+=W::NereidWaterScene::visibleFrom(g,&o,50);});time("detail",1000000,[&](int){keep+=int(W::NereidWaterScene::selectedLod(g,&o));});
  W::NereidCascadeSource f;f.inletWaterId=1;f.outletWaterId=2;f.cascade.points={{{0_fx,9_fx,0_fx},2_fx},{{4_fx,3_fx,0_fx},2_fx}};f.cascade.widthAxis={0_fx,1_fx};auto d=s;d.body.surfaceY=2_fx;time("fall",200000,[&](int){keep+=double(W::connectedNereidCascade(f,&g,&d).points.size());});
  W::NereidVisualWindField w;w.setZones(vector<W::NereidWindZone>(16,{1,1,90,{1,2,.5f,1},.5f}));time("wind 16",1000000,[&](int i){keep+=w.sample(i%50,3).east;});}
 fprintf(stderr,"%g\n",keep);}

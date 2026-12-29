#include "engine/data/Json.h"
#include "engine/render/CameraBehavior.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/GiEnvironmentLight.h"
#include "engine/render/PhysicalSky.h"
#include "engine/render/Model.h"
#include "engine/render/StaticPointShadows.h"
#include "engine/platform/Platform.h"
#include "engine/fledge/BenchWalk.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <chrono>
#define bench benchold
#include "$NEMI_COMPARE/cmp15/old_renderbench/WalkTimeOfDay.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/WalkBodyCam.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/CameraTour.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/WalkSwitches.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/WalkSwitchBindings.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/MacroFlyCamera.h"
#include "$NEMI_COMPARE/cmp15/old_renderbench/SunStudy.h"
#undef bench
#include "apps/renderbench/WalkTimeOfDay.h"
#include "apps/renderbench/WalkBodyCam.h"
#include "apps/renderbench/CameraTour.h"
#include "apps/renderbench/WalkSwitches.h"
#include "apps/renderbench/WalkSwitchBindings.h"
#include "apps/renderbench/MacroFlyCamera.h"
#include "apps/renderbench/SunStudy.h"
using namespace nemi; namespace O=nemi::benchold; namespace N=nemi::bench; using render::float3;
std::mt19937_64 rng(11); int64_t R(int64_t n){return int64_t(rng()%uint64_t(n));} float F(float a,float b){return a+(b-a)*float(rng()%1000003)/1000003.f;}
long done=0;std::map<std::string,long> per,wrong;double worst=0;
void same(const char* w,const std::string& a,const std::string& b,const std::string& in=""){++done;++per[w];if(a!=b&&++wrong[w]<=4)std::printf("DIFF %s\n old %s\n new %s\n in %s\n",w,a.substr(0,500).c_str(),b.substr(0,500).c_str(),in.substr(0,500).c_str());}
std::string hex(std::initializer_list<double> l){std::string s;char b[40];for(double x:l){std::snprintf(b,40,"%.9g ",x);s+=b;}return s;}
std::string v3(float3 v){return hex({v.x,v.y,v.z});}
std::string cam(const render::Camera& c){return v3(c.target)+hex({c.distance,c.yaw,c.pitch,c.fovY,c.zNear,c.zFar,double(c.usePose)})+v3(c.position)+hex({c.rotation.x,c.rotation.y,c.rotation.z,c.rotation.w})+"| "+v3(c.eye());}
template<class F> std::string tried(F f){try{return f();}catch(const std::exception& e){return std::string("! ")+e.what();}}
Json num(double v,int d=3){return Json::number(v,d);}
Json odd(){switch(R(9)){case 0:return Json();case 1:return Json::fromBool(R(2));case 2:return Json::string("x");case 3:return num(double(R(4000)-2000)/10);case 4:return Json::array();case 5:return Json::object();case 6:{Json a=Json::array();a.push(num(1));a.push(R(2)?Json::string("q"):num(2));a.push(num(0));return a;}case 7:return num(1e30,1);default:return num(0);}}
Json vec(double lo,double hi,int d=3){Json a=Json::array();for(int i=0;i<3;++i)a.push(num(lo+(hi-lo)*double(R(1001))/1000,d));return a;}
template<class M> void put(Json& o,const char* k,M make,int often=2,int bad=60){if(R(often+1)==0)return;o.set(k,R(bad)==0?odd():make());}
template<class S> std::string state(const S& s){std::string r;const float* f=&s.sunDirection.x;for(int i=0;i<41;++i)r+=hex({f[i]});return r;}
template<class T> std::string day(const T& t){std::string s=hex({t.blendSeconds,double(t.current),double(t.target),double(t.changed),t.elapsed});for(auto& p:t.presets)s+="["+p.id+"|"+p.label+"|"+std::to_string(p.key)+"|"+state(p.state)+"]";return s+state(t.now)+state(t.from);}
template<class S> std::string sw(const S& s){std::string r=hex({s.reach,s.fadeSeconds,double(s.targeted)});for(auto& i:s.items){r+="{"+i.id+"|"+i.label+"|"+i.rocker+"|"+v3(i.position)+v3(i.normal)+hex({i.emissiveOff,i.rockerDegrees,double(i.on),i.level});for(auto l:i.lights)r+=std::to_string(l)+",";for(auto& e:i.emissive)r+="("+e.model+","+e.node+","+e.material+")";r+="}";}for(auto& w:s.warnings)r+="\n"+w;return r;}
int main(int argc,char** argv){const int n=std::atoi(argv[1]);std::freopen("/dev/null","w",stderr);
 for(int i=0;i<300*n;++i){O::TimeOfDayState ob;N::TimeOfDayState nb;float* f=&ob.sunDirection.x;for(int k=0;k<41;++k)f[k]=F(0,1);if(R(10))f[30]=0,f[31]=1,f[32]=0;if(R(40)==0)f[R(41)]=-3;std::memcpy((void*)&nb,&ob,164);
  Json d=Json::object();put(d,"blendSeconds",[]{return num(double(R(3100))/100);});const char* ids[]={"a","day","ночь","","b"};put(d,"start",[&]{return Json::string(ids[R(5)]);});
  put(d,"presets",[&]{Json a=Json::array();for(int k=0,m=int(R(R(15)?6:13));k<m;++k){Json p=Json::object();p.set("id",Json::string(ids[R(R(9)?3:5)]));put(p,"label",[]{return Json::string("L \"q\"");});put(p,"key",[]{return num(double(R(10)));},1);
   put(p,"sunDirection",[]{return vec(-1,1);});for(auto c:{"sunColor","skyColor","groundColor","fogColor","clearColor"})put(p,c,[]{return vec(0,2);},1);put(p,"sunIntensity",[]{return num(double(R(1000))/10);},1);put(p,"nightGlow",[]{return num(double(R(1000))/100);},1);
   put(p,"physicalSky",[]{Json o=Json::object();put(o,"sunRadiance",[]{return num(double(R(100)));});put(o,"coverage",[]{return num(double(R(100))/100);});put(o,"haze",[]{return num(double(R(20))/10000,6);});return o;},1);
   put(p,"volumetricLight",[]{Json o=Json::object();put(o,"density",[]{return num(double(R(100))/100);});put(o,"tint",[]{return vec(0,1);});put(o,"ambient",[]{return vec(0,1);});return o;},1);
   put(p,"dynamicGI",[]{Json o=Json::object();for(auto c:{"sunColor","skyColor"})put(o,c,[]{return vec(0,1);});for(auto c:{"sunIntensity","skyIntensity"})put(o,c,[]{return num(double(R(100))/10);});return o;},1);a.push(R(60)?p:odd());}return a;},30);
  if(R(60)==0)d=odd();O::WalkTimeOfDay o;N::WalkTimeOfDay t;const auto a=tried([&]{o.load(d,ob);return day(o);}),b=tried([&]{t.load(d,nb);return day(t);});same("day",a,b,d.dump(-1));
  if(a[0]!='!')for(int k=0;k<15;++k){const int s=int(R(8))-1;if(R(3)==0){o.select(s);t.select(s);}const double dt=double(R(700)-20)/1000;const bool x=o.update(dt),y=t.update(dt);same("day step",day(o)+(x?"y":"n")+std::to_string(o.byKey(3)),day(t)+(y?"y":"n")+std::to_string(t.byKey(3)),d.dump(-1));}}
 for(int i=0;i<300*n;++i){Json d=Json::object();for(auto k:{"strideLength","bob","runBob","sway","rollDegrees","joltDegrees","breathDegrees","tremorDegrees","lagSeconds","landDip","leanDegrees"})put(d,k,[&]{return num(double(R(1000))/300-(k[0]=='l'&&k[4]=='D'?0.:.1));},1);put(d,"enabled",[]{return Json::fromBool(R(5));},1);if(R(40)==0)d=odd();
  O::WalkBodyCam o;N::WalkBodyCam t;const float walk=F(-.2f,5);o.configure(d,walk);t.configure(d,walk);if(R(5)==0){o.configure(d,walk+1);t.configure(d,walk+1);}same("body",hex({double(o.enabled),o.stride,o.bob,o.runBob,o.sway,o.rollDeg,o.joltDeg,o.breathDeg,o.tremorDeg,o.lag,o.landDip,o.leanDeg,o.walkSpeed}),hex({double(t.enabled),t.stride,t.bob,t.runBob,t.sway,t.rollDeg,t.joltDeg,t.breathDeg,t.tremorDeg,t.lag,t.landDip,t.leanDeg,t.walkSpeed}),d.dump(-1));
  render::CameraLook look;float3 vel{};bool g=true,fly=false;for(int k=0;k<200;++k){look.yaw=F(0,1)*(R(20)==0)+look.yaw*(1);look.motion(F(-60,60),F(-40,40));if(R(8)==0)vel={F(-6,6),F(-9,3),F(-6,6)};if(R(12)==0)g=!g;if(R(40)==0)fly=!fly;const double dt=R(30)?double(R(40))/1000:double(R(300)-50)/100;const float3 eye{F(-50,50),F(0,4),F(-50,50)};const float mx=F(-1,1);
   same("body step",cam(o.apply(look,eye,dt,vel,mx,g,fly)),cam(t.apply(look,eye,dt,vel,mx,g,fly)),d.dump(-1)+std::to_string(k));}}
 for(int i=0;i<600*n;++i){Json d=Json::object();put(d,"continuousMotion",[]{return Json::fromBool(R(3));},3);put(d,"minDistanceMetres",[]{return num(double(R(12))/1000,4);},0==R(2)?1:0);Json last=Json();
  auto pose=[&]{Json p=Json::object();p.set("eye",R(90)?vec(-5,5):odd());p.set("target",R(90)?vec(-5,5):odd());put(p,"fovYDegrees",[]{return num(double(R(600))/10+8);},2,90);return p;};
  put(d,"shots",[&]{Json a=Json::array();for(int k=0,m=int(R(6))+(R(12)?1:0);k<m;++k){Json s=Json::object();s.set("from",!last.isNull()&&R(3)?last:pose());last=pose();s.set("to",last);s.set("duration",R(60)?num(double(R(5000)+100)/1000):odd());a.push(s);}return a;},40);
  O::CameraTour o;N::CameraTour t;const auto a=tried([&]{o.load(d);std::string s=hex({o.duration});for(auto& x:o.shots)s+=cam(x.from)+cam(x.to)+hex({x.duration});return s;}),b=tried([&]{t.load(d);std::string s=hex({t.duration});for(auto& x:t.shots)s+=cam(x.from)+cam(x.to)+hex({x.duration});return s;});same("tour",a,b,d.dump(-1));
  if(a[0]!='!')for(int k=0;k<60;++k){const double at=R(20)?o.duration*double(R(10000))/9999:double(R(100)-50);int x=-1,y=-1;const auto p=cam(o.sample(at,x)),q=cam(t.sample(at,y));const int j=int(R(8))-1;same("tour at",p+std::to_string(x)+(o.joinsPrevious(j)?"j":"-"),q+std::to_string(y)+(t.joinsPrevious(j)?"j":"-"),d.dump(-1)+hex({at}));}}
 for(int i=0;i<600*n;++i){Json lamps=Json::array();const char* id[]={"a","key","hall1-0","ж",""};for(int k=0,m=int(R(6));k<m;++k){Json l=Json::object();put(l,"id",[&]{return Json::string(id[R(5)]);});put(l,"name",[&]{return Json::string(id[R(5)]);});lamps.push(l);}if(R(50)==0)lamps=odd();
  Json w=Json::object();put(w,"switchReach",[]{return num(double(R(110))/10);});put(w,"switchFadeSeconds",[]{return num(double(R(110)-4)/10);});
  put(w,"switches",[&]{Json a=Json::array();for(int k=0,m=int(R(6));k<m;++k){Json s=Json::object();put(s,"id",[&]{return Json::string(id[R(5)]);},4);put(s,"label",[]{return Json::string("Зал \"1\"");});put(s,R(3)?"position":"pos",[]{return vec(-2,2);},20,30);put(s,"normal",[]{return R(5)?vec(-1,1):vec(0,0);});
   put(s,R(3)?"lights":"pointLights",[&]{Json l=Json::array();for(int z=0,q=int(R(5));z<q;++z)l.push(R(9)==0?odd():R(2)?Json::string(id[R(5)]):num(double(R(16))/2-1.5));return l;},4,30);
   put(s,std::array{"emissive","emissiveMaterials","materials"}[size_t(R(3))],[&]{Json l=Json::array();for(int z=0,q=int(R(4));z<q;++z){if(R(3)==0){l.push(R(3)?Json::string("Strip"):odd());continue;}Json e=Json::object();for(auto c:{"model","node","material"})put(e,c,[&]{return Json::string(id[R(5)]);});l.push(e);}return l;},4,30);
   put(s,"emissiveOff",[]{return num(double(R(140)-20)/100);});put(s,"rocker",[]{return Json::string("r");},1);put(s,"rockerDegrees",[]{return num(double(R(240)-120));});put(s,R(2)?"on":"initiallyOn",[]{return Json::fromBool(R(2));});a.push(R(40)?s:odd());}return a;},30);if(R(60)==0)w=odd();
  O::WalkSwitches o;N::WalkSwitches t;const size_t first=size_t(R(5)),all=first+size_t(R(7));o.load(w,lamps,first,all);t.load(w,lamps,first,all);same("switches",sw(o),sw(t),w.dump(-1)+lamps.dump(-1));
  for(int k=0;k<12;++k){const float3 e{F(-2,2),F(-2,2),F(-2,2)};float3 f=o.items.empty()||R(4)==0?float3{F(-1,1),F(-1,1),F(-1,1)}:o.items[size_t(R(int64_t(o.items.size())))].position-e+float3{F(-.3f,.3f),F(-.3f,.3f),0};f=render::normalize(f);const int p=o.pick(e,f),q=t.pick(e,f);const int s=int(R(6))-1;if(R(3)==0){o.toggle(s);t.toggle(s);}const double dt=double(R(600)-30)/1000;const bool x=o.update(dt),y=t.update(dt);std::string l1,l2;for(size_t z=0;z<8;++z){l1+=hex({o.lightLevel(z),o.lightLevel(z,true)});l2+=hex({t.lightLevel(z),t.lightLevel(z,true)});}same("switch step",sw(o)+std::to_string(p)+(x?"y":"n")+l1,sw(t)+std::to_string(q)+(y?"y":"n")+l2,w.dump(-1));}
  const char* path[]={"a/b.glb","b.glb","x\\b.glb","b","","a/","/","c.glb"};for(int k=0;k<8;++k){std::string a=path[R(8)],b=path[R(8)],c=path[R(8)];same("means",O::WalkSwitchBindings::matches(a,b,c)?"y":"n",N::WalkSwitchBindings::matches(a,b,c)?"y":"n",a+" "+b+" "+c);}}
 for(int i=0;i<12*n;++i){render::StaticShadowGeometry g;const int side=int(R(6))+2;std::vector<float> h;for(int k=0;k<=side*(side+2);++k)h.push_back(F(-1,1));for(int x=0;x<side;++x)for(int z=0;z<side;++z){auto p=[&](int a,int b){return float3{float(a)*3-float(side)*1.5f,h[size_t(a*side+b)],float(b)*3-float(side)*1.5f};};decltype(g.triangles)::value_type t{};t.a=p(x,z);t.b=p(x+1,z);t.c=p(x,z+1);g.triangles.push_back(t);t.a=p(x+1,z);t.b=p(x+1,z+1);t.c=p(x,z+1);g.triangles.push_back(t);}
  for(int fl=0;fl<6;++fl){O::MacroFlyCamera o;N::MacroFlyCamera t;render::Camera c;c.target={F(-3,3),F(-1,2),F(-3,3)};c.distance=F(.01f,12);c.yaw=F(-4,4);c.pitch=F(-1.4f,1.4f);if(R(3)){o.setTerrain(g,.01f);t.setTerrain(g,.01f);}o.reset(c);t.reset(c);
   for(int k=0;k<150;++k){const auto key=platform::Key(R(int64_t(platform::Key::Count)));using K=platform::Key;const K ks[]={K::W,K::A,K::S,K::D,K::Q,K::E,K::Space,K::LeftShift,K::RightAlt,K::LeftCtrl};const K u=R(8)?ks[R(10)]:key;const bool down=R(5)>1;o.key(u,down);t.key(u,down);const float mx=F(-90,90),my=F(-50,50);o.mouse(mx,my);t.mouse(mx,my);if(R(6)==0){const float s=R(30)?F(-6,6):R(2)?NAN:F(-90,90);o.scaleSpeed(s);t.scaleSpeed(s);}const double dt=R(30)?double(R(60))/1000:R(2)?-1:NAN;o.update(dt);t.update(dt);same("fly",v3(o.eye)+hex({o.speed})+cam(o.camera()),v3(t.eye)+hex({t.speed})+cam(t.camera()));}}
  if(i<8*n)for(int k=0;k<2;++k){g.build();render::Camera c;c.target={F(-1,1),0,F(-1,1)};c.distance=F(3,9);c.yaw=F(-4,4);c.pitch=F(.3f,1.3f);Json d=Json::array();for(int z=0,m=int(R(5))+(R(12)?1:0);z<m;++z){Json x=Json::object(),s=Json::array();for(int y=0;y<2;++y)s.push(num(double(R(400)+300)/1000));x.set("screen",R(60)?s:odd());put(x,"lit",[]{return Json::fromBool(R(3));});put(x,"weight",[]{return num(double(R(99)+1)/10);},1,90);put(x,"name",[]{return Json::string("n \"1\"");});d.push(x);}
   same("sun",tried([&]{return O::studySun(g,c,1.6f,d).dump();}),tried([&]{return N::studySun(g,c,1.6f,d).dump();}),d.dump(-1));}}
 for(auto& [k,v]:per)std::printf("%-12s %ld wrong %ld\n",k.c_str(),v,wrong[k]);std::printf("done %ld\n",done);}

#include "engine/toolkit/fledge/HouseRows.h"
#include "engine/toolkit/BuildingInstances.h"
#include "engine/toolkit/BuildingRouteExecutor.h"
#include "engine/toolkit/BuildingStreamPolicy.h"
#include "engine/toolkit/BuildingSurfaceCache.h"
#include <bit>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
extern "C" {
const char *try32_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
fl_arr_f64 try32_shop(fl_arr_u8 style, fl_arr_u8 other, fl_arr_f64 n, fl_str text);
fl_arr_f64 try32_shelf(int64_t room, int32_t most, fl_arr_int ops, fl_arr_str names);
fl_arr_f64 try32_surface(fl_arr_int ops, fl_arr_str names);
fl_arr_f64 try32_walk(fl_arr_f64 n, fl_str text);
}
using namespace nemi; using namespace nemi::lib::systems; using S=std::string;
static std::mt19937_64 rng(5); static int n(int k){return int(rng()%uint64_t(k));}
static long differ=0; static std::map<S,long> kinds;
constexpr int64_t M=1099511627775; static int64_t mix(int64_t h,int64_t v){return (h*1000003^v)&M;}
// The same row that Fledge writes.
struct Flat_{std::vector<double> n;std::vector<StyledMesh*> meshes;
 template<class...T>void operator()(const T&...x){(put(x),...);} void exact(){}
 template<class T>void put(const T&x){
  if constexpr(std::is_same_v<T,uint64_t>){n.push_back(double(x>>32));n.push_back(double(uint32_t(x)));}
  else if constexpr(std::is_same_v<T,uint32_t>)n.push_back(double(int32_t(x)));
  else if constexpr(std::is_arithmetic_v<T>)n.push_back(double(x));
  else if constexpr(std::is_enum_v<T>)n.push_back(double(int(x)));
  else each(*this,const_cast<T&>(x));}
 void put(Real x){n.push_back(x.toDouble());} void put(const nemi::Vec3&x){(*this)(x.x,x.y,x.z);} void put(const BuildingBox&x){(*this)(x.min,x.max);}
 void put(const S&x){n.push_back(double(x.size()));for(unsigned char c:x)n.push_back(c);}
 template<class T,size_t N>void put(const std::array<T,N>&x){for(auto&i:x)put(i);}
 template<class T>void put(const std::vector<T>&x){n.push_back(double(x.size()));for(auto&i:x)put(i);}
 template<class K,class T>void put(const std::map<K,T>&x){n.push_back(double(x.size()));for(auto&[k,i]:x)(*this)(k,i);}
 void put(const StyledMesh&x){n.push_back(double(x.vertices.size()));n.push_back(double(x.triangles()*3));put(x.materials);for(float c:x.boundsMin)n.push_back(c);for(float c:x.boundsMax)n.push_back(c);}
};
static void shape(Flat_&o,const StyledMesh&m){int64_t h=7;for(auto&v:m.vertices)for(float f:std::bit_cast<std::array<float,8>>(v))h=mix(h,std::bit_cast<uint32_t>(f));
 o.n.push_back(double(m.vertices.size()));o.n.push_back(double(h));for(auto&p:m.parts){if(p.indices.empty())continue;int64_t k=7;for(auto i:p.indices)k=mix(k,i);o.n.push_back(p.material);o.n.push_back(double(p.indices.size()));o.n.push_back(double(k));}}
static void made(Flat_&o,const RuntimeBuildingResult&r){o(int(r.error),r.message);FunctionalBuildingResult f{r.building,r.structureGraph,r.featureAnchors,""};o(f);
 if(!r.building.mesh.vertices.empty()){o(int(1+r.building.visualLods.size()));shape(o,r.building.mesh);for(auto&l:r.building.visualLods)shape(o,l.mesh);}
 ++kinds["made: "+(r?S("fine"):r.message.substr(0,60))];}
static void stats(Flat_&o,BuildingCacheStats s){for(uint64_t v:{uint64_t(s.entries),s.hits,s.misses,s.evictions,s.bypasses})o.n.push_back(double(v));}
static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
static fl_arr_u8 G(const S&s){return {(uint8_t*)s.data(),int64_t(s.size())};}
static void check(const S&what,const std::vector<double>&a,fl_arr_f64 b){if(auto*e=try32_error())std::cout<<"!! "<<e<<"\n";size_t i=0;while(i<a.size()&&i<size_t(b.len)&&(a[i]==b.ptr[i]||a[i]+4294967296.0==b.ptr[i]||(a[i]!=a[i]&&b.ptr[i]!=b.ptr[i])))++i;
 kinds["numbers"]+=long(a.size());if(i==a.size()&&i==size_t(b.len))return;if(++differ<6){std::cout<<"differ "<<what<<" at "<<i<<" of "<<a.size()<<"/"<<b.len<<"\n A";for(size_t k=i>8?i-8:0;k<i+12&&k<a.size();++k)std::cout<<" "<<a[k];std::cout<<"\n B";for(size_t k=i>8?i-8:0;k<i+12&&k<size_t(b.len);++k)std::cout<<" "<<b.ptr[k];std::cout<<"\n";}}
static float pick(float a,float b){return a+(b-a)*float(n(1001))/1000;}
static S root="$NEMI_TREE/engine/assets/building-styles/";
static S file(const S&p){std::ifstream f(root+p+".json");std::stringstream s;s<<f.rdbuf();return s.str();}
static FunctionalBuildingRecipe recipe(bool plain){FunctionalBuildingRecipe r;r.seed=rng()>>(n(2)?0:40);r.roomsX=1+n(3);r.roomsZ=1+n(3);r.floors=1+n(3);
 r.width=n(40)?std::max(8.f,float(r.roomsX*(5+n(5)))):pick(-2,60);r.depth=std::max(8.f,float(r.roomsZ*(5+n(5))));r.height=std::max(4.f,float(r.floors)*pick(3,4.5f)+1);
 r.furnitureDensity=n(5);r.interiorProfile=BuildingInteriorProfile(n(6));r.interiorLighting=n(2);r.interiorDecor=n(2);
 if(n(3)==0){r.roofProfile=FunctionalRoofProfile(n(8));r.roofRise=pick(0,3);r.height+=r.roofRise;}
 int c=n(6);for(int i=0;i<c;++i){BuildingFeature f;f.kind=BuildingFeatureKind(n(9));f.side=BuildingFeatureSide(n(4));f.floor=n(4)?0:n(int(r.floors));
  if(f.kind==BuildingFeatureKind::Window){f.width=1;f.height=1.2f;f.count=1+n(2);f.floor=n(int(r.floors));}
  if(f.kind==BuildingFeatureKind::LargeGate){f.width=4;f.height=2.8f;} if(f.kind==BuildingFeatureKind::SmallGate){f.width=2.4f;f.height=2.6f;}
  if(f.kind==BuildingFeatureKind::Stairs||f.kind==BuildingFeatureKind::Elevator){f.width=2.6f;f.depth=2.6f+float(n(3));f.height=2.4f;if(n(2)){f.position=pick(1.5f,r.width);f.positionZ=pick(1.5f,r.depth);}}
  if(!plain){f.stairKind=BuildingStairKind(n(4));f.stairMaterial=BuildingStairMaterial(n(4));f.shaftKind=BuildingElevatorShaftKind(n(4));f.landingDepth=n(3)?0:1.5f;f.safetyCage=n(2);f.roofAccess=n(2);f.operable=f.kind==BuildingFeatureKind::Window&&n(2);}
  r.features.push_back(f);}
 if(n(5)==0){r.footprint.assign(r.roomsZ,S(r.roomsX,'#'));if(n(2)&&r.roomsX>1)r.footprint[0][0]='.';}
 if(n(8)==0)for(uint32_t f=0;f<r.floors;++f)r.floorFootprints.push_back(std::vector<S>(r.roomsZ,S(r.roomsX,'#')));
 if(n(6)==0)r.cornerChamfers[size_t(n(4))]=pick(.3f,2);
 if(n(5)==0)r.roomUses.push_back({uint32_t(n(int(r.floors))),uint32_t(n(int(r.roomsX))),uint32_t(n(int(r.roomsZ))),BuildingRoomUse(n(10)),bool(n(2)),int8_t(n(6)-1),int8_t(n(3)-1),int8_t(n(3)-1)});
 if(n(6)==0){BuildingDamageZone z;z.kind=BuildingDamageKind(n(3));z.minimum={0,0,0};z.maximum={pick(1,4),pick(1,4),pick(1,4)};r.damageZones.push_back(z);}
 r.walkableSetbacks=n(5)==0;
 if(!plain){r.footingDepth=n(3)?0:pick(-1,9);r.detailMode=n(12)==0;r.targetTriangles=n(4)?0:uint32_t(n(300000));}
 return r;}
static RuntimeBuildingRequest from(const FunctionalBuildingRecipe&r){RuntimeBuildingRequest q;q.seed=r.seed;q.size={r.width,r.height,r.depth};q.features=r.features;q.roofProfile=r.roofProfile;q.roofRise=r.roofRise;q.floors=r.floors;q.roomsX=r.roomsX;q.roomsZ=r.roomsZ;q.footprint=r.footprint;q.floorFootprints=r.floorFootprints;q.walkableSetbacks=r.walkableSetbacks;q.cornerChamfers=r.cornerChamfers;q.interiorProfile=r.interiorProfile;q.furnitureDensity=r.furnitureDensity;q.interiorLighting=r.interiorLighting;q.interiorDecor=r.interiorDecor;q.roomUses=r.roomUses;q.damageZones=r.damageZones;q.detailMode=r.detailMode?BuildingDetailMode::Strata:BuildingDetailMode::Standard;q.targetTriangles=r.targetTriangles;q.footingDepth=r.footingDepth;return q;}
static double far_(){return n(40)?n(4000)/8.0-250:n(2)?1e6:-999001;}
static nemi::Vec3 spot(bool wild){auto f=[&]{return Real::fromRatio(int64_t((wild?far_():n(4000)/8.0-250+n(65536)/65536.0)*65536),65536);};auto x=f(),y=f(),z=f();return {x,y,z};}
struct Ask{RuntimeBuildingRequest q;FunctionalBuildingRecipe r;};
static Ask ask(const std::vector<S>&styles,const std::vector<std::vector<S>>&names,bool plain){Ask a;a.r=recipe(plain);bool rooms=n(2);int s=n(int(styles.size()));
 if(!rooms){a.r=[&]{auto r=a.r;r.width=r.height=r.depth=0;if(n(2)){r.width=pick(8,60);r.depth=pick(8,50);r.height=pick(5,30);if(!n(10))r.width=n(2)?NAN:200;if(!n(12))r.height=n(2)?0:3;}return r;}();}
 a.q=from(a.r);a.q.composeFeatures=rooms;a.q.style=n(60)?styles[size_t(s)]:"nowhere";a.q.function=rooms&&n(2)?"":n(40)?names[size_t(s)][size_t(n(int(names[size_t(s)].size())))]:n(2)?"":"castle of air";
 a.q.generateVisualLods=n(3)==0;a.q.origin=n(2)?spot(false):nemi::Vec3{};a.q.yaw=n(40)?n(4):4;
 if(!n(80))a.q.style=S(65,'s');if(rooms&&!n(30)){a.r.width=a.r.height=a.r.depth=0;a.q.size={};}
 if(!n(60)){a.r.floorFootprints.assign(9,{});a.q.floorFootprints=a.r.floorFootprints;}
 return a;}
static void write(nemi::lib::systems::Row&w,const Ask&a){w(a.q.style,a.q.function,a.q.composeFeatures,a.q.generateVisualLods,a.q.yaw,a.q.origin,a.r);}
static void shops(){
 static const std::vector<S> files{"scifi","medieval-fantasy","modern","post-apocalypse","cyberpunk","underwater","industrial-steel","steampunk","asian-historical"};
 S one=file(files[size_t(n(9))]),two=file(files[size_t(n(9))]);if(!n(6)){size_t p=two.find("\"materials\"");two.insert(p,"\"oops\":1,");}
 int most=1+n(6);CachedRuntimeBuildingGenerator c(size_t(1)<<40,size_t(most));RuntimeBuildingGenerator plainOnes;Flat_ o;nemi::lib::systems::Row w;w(int(kExact),most);
 for(auto&t:{one,two,one}){S e;c.registerStyleJson(t,&e);o(e);S e2;plainOnes.registerStyleJson(t,&e2);++kinds["style: "+e.substr(0,40)];}
 auto styles=plainOnes.styleIds();std::vector<std::vector<S>> names;for(auto&i:styles){std::vector<S> k;for(auto&x:plainOnes.style(i)->structures)k.push_back(x.id);if(k.empty())k.push_back("house");names.push_back(k);}
 std::vector<Ask> old;std::vector<BuildingPlacedInstance> placed;bool cleared=false;
 for(int i=0;i<30;++i){int k=n(40);k=k<8?0:k<20?1:k<34?2:k<39?3:n(10)?3:4;
  if(cleared){cleared=false;w(5);S e;c.registerStyleJson(one,&e);plainOnes.registerStyleJson(one,&e);o(e);stats(o,c.stats());o(-7);--i;continue;}
  w(k);
  if(k==0){auto a=ask(styles,names,false);write(w,a);made(o,plainOnes.generate(a.q));}
  if(k==1||k==2){Ask a=old.empty()||n(2)?ask(styles,names,true):old[size_t(n(int(old.size())))];old.push_back(a);if(k==2&&n(3))a.q.yaw%=4;write(w,a);
   if(k==1)made(o,*c.generate(a.q));
   else{auto num=[&]{return n(40)?1+uint64_t(n(2)):uint64_t(0);};uint64_t x=num(),y=num(),z=num();BuildingInstancePlacement p{n(30)?rng()>>2:0,spot(true),uint32_t(n(30)?n(4):4)};
    w(x,y,z,p.id,p.origin,p.yaw);auto t=acquireBuildingInstanceTemplate(c,a.q,x,y,z);if(!t){o(-1);++kinds["no template"];}else{o(1);BuildingPlacedInstance b;if(!placeBuildingInstance(t,p,b)){o(-2);++kinds["not placed"];}
     else{FunctionalBuildingResult f;f.building.boxes=b.boxes;f.building.gates=b.gates;f.anchors=b.anchors;o(f);placed.push_back(b);++kinds["placed"];}}}}
  if(k==3){BuildingStreamPolicy p{double(50+n(300)),0,size_t(n(8)),size_t(n(4)),size_t(n(3))};p.exitDistance=p.enterDistance+n(60)-1;if(!n(10))p={};nemi::Vec3 eye=spot(false);int salt=n(3);std::set<uint64_t> was;for(auto&b:placed)if(n(2))was.insert(b.placement.id);
   w(p.enterDistance,p.exitDistance,int(p.maxInstances),int(p.maxModels),int(p.maxNewModels),eye,salt,int(was.size()));for(auto v:was)w(v);
   std::map<S,int> known;for(size_t j=0;j<placed.size();++j)known.try_emplace(placed[j].resource.modelKey,int(j));BuildingStreamPlan plan;S e;
   if(!planBuildingStream(placed,eye,p,was,[&](const S&m){return (known.at(m)+salt)%3==0;},plan,&e)){o(e);++kinds["stream: "+e];}
   else{o(int(plan.outside),int(plan.deferred),int(plan.newModels));for(auto*b:plan.instances)o(int(b-placed.data()));kinds["shown"]+=long(plan.instances.size());}}
  if(k==4){c.clear();plainOnes.clear();cleared=true;}
  stats(o,c.stats());o(-7);}
 check("shop",o.n,try32_shop(G(one),G(two),w.numbers(),w.text()));}
static void shelves(){size_t room=size_t(300+n(3000)),most=size_t(n(7));BuildingCpuCache<int> c(room,most);Flat_ o;std::vector<int> ops;std::vector<S> keys;int count=200;
 for(int i=0;i<count;++i){S k(size_t(20+n(12)),'x');int kind=n(60)?(n(8)?1:0):-1,size=n(30)?n(400):5000;keys.push_back(k);ops.push_back(kind);ops.push_back(size);
  if(kind<0)c.clear();else{auto v=c.get(k,[&]{return i;},[&](int){return kind>0;},[&](int){return size_t(size);});o(*v==i?-1:*v);}
  stats(o,c.stats());o.n.push_back(double(c.stats().estimatedBytes));}
 std::vector<fl_str> t;for(auto&k:keys)t.push_back(g(k));check("shelf",o.n,try32_shelf(int64_t(room),int32_t(most),{ops.data(),int64_t(ops.size())},{t.data(),int64_t(t.size())}));}
static void surfaces(){static const std::vector<S> pat{"brick","concrete","wood","metal","plaster","stone","tiles","glass","nothing","","corrugated","rust","planks"};BuildingSurfaceCache c(size_t(1)<<40,5);Flat_ o;std::vector<int> ops;std::vector<S> names;
 for(int i=0;i<12;++i){S p=n(30)?pat[size_t(n(13))]:S(65,'p'),m=n(30)?S(1,char('a'+n(2))):S(257,'m');int seed=n(2),ch=n(12)?n(4):4,size=n(12)?128:n(2)?256:100;names.push_back(p);names.push_back(m);ops.insert(ops.end(),{seed,ch,size});
  auto v=c.get(p,m,uint32_t(seed),BuildingSurfaceChannel(ch),size);int64_t h=7;for(auto b:v->rgba)h=mix(h,b);o.n.push_back(double(v->rgba.size()));o.n.push_back(double(h));stats(o,c.stats());++kinds[v->rgba.empty()?"no surface":"surface"];}
 std::vector<fl_str> t;for(auto&k:names)t.push_back(g(k));check("surface",o.n,try32_surface({ops.data(),int64_t(ops.size())},{t.data(),int64_t(t.size())}));}
static bool walks(){FunctionalBuildingRecipe r;r.roomsX=2+n(2);r.roomsZ=2+n(2);r.floors=2+n(3);r.width=float(r.roomsX*(6+n(3)));r.depth=float(r.roomsZ*(6+n(3)));r.height=float(r.floors)*3.5f+.5f;
 BuildingFeature d;r.features.push_back(d);int lifts=n(3);int stairs=lifts?n(4)==0:1;for(int i=0;i<stairs+lifts;++i){BuildingFeature f;f.kind=i<lifts?BuildingFeatureKind::Elevator:BuildingFeatureKind::Stairs;f.width=2.6f;f.depth=i<lifts?2.6f:5.8f;f.height=2.4f;f.position=(float(i%int(r.roomsX))+.5f)*r.width/float(r.roomsX);f.positionZ=r.depth-(i<lifts?2.f:4.f);r.features.push_back(f);}
 auto graph=buildFunctionalStructureGraph(r);if(!graph){++kinds["walk graph: "+graph.error.substr(0,60)];if(n(20))return false;}
 nemi::lib::systems::Row w;Flat_ o;w(r);std::map<uint32_t,BuildingLiftController> l;w(int(r.features.size()));for(uint32_t f=0;f<r.features.size();++f){BuildingLiftController c;S why;if(c.initialize(graph,f,&why)){l.emplace(f,c);auto&p=c.platformPose();o(S(""),p.x0,p.z0,p.x1,p.z1,p.thickness);}else{++kinds["no lift: "+why];o(why);}}
 w(int(l.size()));for(auto&[f,c]:l){w(int(f),int(c.floorCount()));for(uint32_t k=0;k<c.floorCount();++k)w(uint64_t(*c.floorHeightMm(k)));}
 if(l.empty())++kinds["walk without lifts"];
 BuildingRouteExecutor x;auto room=[&]{return graph.rooms.empty()||!n(30)?S("attic"):graph.rooms[size_t(n(int(graph.rooms.size())))].id;};auto feature=[&]{int k=n(int(l.size()));auto i=l.begin();std::advance(i,k);return i->first;};S here;
 for(int i=0;i<400;++i){auto cmd=BuildingRouteExecutor(x).command(graph);int k=n(100);
  if(x.phase()==BuildingRoutePhase::Idle||cmd.terminal)k=k<85?0:k;else if(k<60){k=cmd.requiresMovementAck?2:cmd.phase==BuildingRoutePhase::BoardLift?4:cmd.phase==BuildingRoutePhase::DisembarkLift?5:n(2)?3:7;k+=1000;}
  int op=k>=1000?k-1000:k<4?0:k<65?1:k<70?2:k<78?3:k<81?4:k<84?5:k<86?6:k<96?7:k<98?8:k<99?9:1;if(l.empty()&&(op==4||op==5||op==8||op==6))op=1;if(x.phase()==BuildingRoutePhase::Idle&&n(2))op=0;
  if((op==9&&n(2))||(op==1&&!n(4)))op=10;bool did=true;w(op);if(op==0){here=room();auto way=planBuildingRoomRoute(graph,here,room(),{.requireAvailableLift=false},&l);if(!n(8)&&!way.steps.empty()){auto&s=way.steps[size_t(n(int(way.steps.size())))];int q=n(4);if(q==0)s.edgeId="vertical/9/x";if(q==1)s.toRoom=room();if(q==2)s.action=BuildingRouteAction(n(3));if(q==3)way.steps.pop_back();}
    w(way.reachable,int(way.steps.size()));for(auto&s:way.steps)w(s.edgeId,s.fromRoom,s.toRoom,s.action);w(here);did=x.begin(way,graph,here);++kinds[did?"way":"no way: "+x.error()];}
  if(op==1){auto c=x.command(graph);o(int(c.phase),c.liftFeature,c.fromFloor,c.toFloor,c.requiresMovementAck,c.terminal,c.edgeId,c.fromRoom,c.toRoom,c.error);}
  if(op==2){S to=n(8)?cmd.toRoom:room();w(to);did=x.acknowledgeMovement(to);}
  if(op==3)did=x.pump(graph,l);
  if(op==4||op==5){uint32_t f=n(6)&&l.count(cmd.liftFeature)?cmd.liftFeature:feature();w(int(f));if(op==4)did=x.acknowledgeBoarded(l.at(f));else{S to=n(6)?cmd.toRoom:room();w(to);did=x.acknowledgeDisembarked(l.at(f),to);}if(did)++kinds[op==4?"boarded":"left the lift"];}
  if(op==6){int f=n(3)?int(feature()):-1;w(f);did=x.cancel(f<0?nullptr:&l.at(uint32_t(f)));}
  if(op==7){int ms=50+n(3000);w(ms);for(auto&[f,c]:l)if(c.snapshot().phase!=BuildingLiftPhase::Open)did=c.advance(uint32_t(ms));}
  if(op==8){uint32_t f=feature();bool off=n(6)==0;w(int(f),off);l.at(f).setOffline(off);}
    if(op==10){S a=n(20)?room():"",b=n(20)?room():"";BuildingRoutePolicy p{n(4)!=0,n(4)!=0,n(2)!=0};bool with=n(4);w(a,b,p.allowStairs,p.allowElevators,p.requireAvailableLift,with);std::map<uint32_t,BuildingLiftController> none;auto y=planBuildingRoomRoute(graph,a,b,p,with?&l:&none);o(y.error,int(y.steps.size()));for(auto&z:y.steps)o(z.edgeId,z.fromRoom,z.toRoom,int(z.action));++kinds[y.reachable?"route":"route: "+y.error];}
  if(op==9){std::map<uint32_t,BuildingLiftController> none;x.pump(graph,none);}
  o(did,int(x.phase()),int(x.stepIndex()),x.error());for(auto&[f,c]:l){auto s=c.snapshot();BuildingLiftCheckpoint cp;auto copy=c;bool can=c.captureCheckpoint(cp);o(can);if(!n(3)){w(1);auto m=c.takePlatformMotion();if(m){++kinds["motion"];o(1);o.n.push_back(double(m->oldYmm));o.n.push_back(double(m->newYmm));o.n.push_back(double(m->revision));}else o(0);}else w(0);copy.takePlatformMotion();copy.captureCheckpoint(cp);
   for(int64_t v:{int64_t(s.phase),int64_t(s.currentFloor),int64_t(s.targetFloor),s.platformYmm,cp.travelRemainder,int64_t(s.passengerCount),int64_t(s.revision),int64_t(s.phaseElapsedMs)})o.n.push_back(double(v));}
  if(x.finished())++kinds["finished"];}
 check("walk",o.n,try32_walk(w.numbers(),w.text()));return true;}
int main(int c,char**v){int rounds=atoi(v[1]);rng.seed(uint64_t(atoi(v[2])));S what=c>3?v[3]:"swfk";long k=0;
 for(int i=0;i<rounds;++i){if(what.find('s')!=S::npos)shops();if(what.find('w')!=S::npos)for(int j=0;j<10;++j)walks();if(what.find('f')!=S::npos)surfaces();if(what.find('k')!=S::npos)shelves();++k;}
 for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<k<<" rounds, "<<differ<<" differ\n";}

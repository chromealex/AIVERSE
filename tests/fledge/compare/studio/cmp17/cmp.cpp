#include "engine/scene/SceneStreamingCells.h"
#include "engine/toolkit/BuildingRouteExecutor.h"
#include "engine/toolkit/BuildingStreamPolicy.h"
#include <random>
#include <cstdio>
#include <set>
#include <cstring>
#include <charconv>
#include <array>
#include <cmath>
using namespace nemi;
namespace old_scene{using scene::SceneResourceBackend;using scene::SceneResourcePhase;
#include "o/asset.inc"
#include "o/cells.inc"
}
namespace old_b{using namespace nemi::lib::systems;
namespace in{
#include "o/route.inc"
#include "o/stream.inc"
}}
std::mt19937_64 rng(7);int64_t R(int64_t n){return int64_t(rng()%uint64_t(n));}
long bad=0,seen=0;std::map<std::string,long> why;
void same(bool ok,const std::string& w){++seen;if(!ok&&++bad<=12)std::printf("DIFF %s\n",w.c_str());}
std::string pick(std::initializer_list<const char*> l){return *(l.begin()+R(int64_t(l.size())));}
std::string key(){std::string s;if(R(12)==0)return pick({"","/a","a/","a//b","a/./b","../a",".","..","a b","...","a/..","\\u00e9","a:b"});for(int i=0,n=1+int(R(4));i<n;++i)s+=(i?"/":"")+pick({"a","b","Room.1","x-y","z_9","Q"});if(R(400)==0)s+=std::string(510,'k');if(R(900)==0){s=std::string(512,'k');}return s;}
std::string num(bool wild){if(!wild||R(12))return std::to_string(1+R(12));return pick({"0","-1","1.0","01","1e2","9223372036854775807","9223372036854775808","18446744073709551616","-0","null","\"3\"","true"});}
void manifests(long n){for(long i=0;i<n;++i){const bool wild=R(3)==0;std::string j="{\"version\":"+std::string(wild&&R(15)==0?pick({"2","1.0","\"1\""}):"1")+",\"id\":"+(wild&&R(15)==0?pick({"3","null"}):"\""+(wild?key():std::string("main"))+"\"")+",\"dependencies\":[";
 std::set<std::string> have;bool first=true;for(int k=0,m=int(R(6));k<m;++k){auto s=wild?key():"k"+std::to_string(R(1000));if(!wild&&!have.insert(s).second)continue;j+=(first?"":",")+std::string(wild&&R(40)==0?"4":"\""+s+"\"");first=false;}j+="],\"objects\":[";
 std::vector<int> ids;for(int k=1;k<=12;++k)ids.push_back(k);std::shuffle(ids.begin(),ids.end(),rng);const int m=int(R(12));const bool loops=R(4)==0;
 for(int k=0;k<m;++k){j+=(k?",":"")+std::string("{\"id\":")+(wild&&R(9)==0?num(true):std::to_string(ids[size_t(k)]));if(R(3)){const int up=loops?int(R(m)):k?int(R(k)):-1;if(up>=0)j+=",\"parent\":"+(wild&&R(9)==0?num(true):std::to_string(ids[size_t(up)]));else j+=",\"parent\":0";}
  if(!wild||R(50))j+=",\"prefab\":\""+(wild?key():std::string("p/")+char('a'+R(9)))+"\"";if(R(3)==0)j+=",\"properties\":"+std::string(wild&&R(9)==0?pick({"[]","null","3"}):pick({"{}","{\"a\":[1,{\"b\":null}],\"c\":\"d\"}"}));j+="}";if(wild&&R(60)==0)j+=",7";}
 j+="]}";if(wild&&R(60)==0)j=pick({"{}","[]","3","{\"version\":1,\"id\":\"a\",\"dependencies\":[],\"objects\":{}}"});
 const Json d=Json::parse(j);old_scene::SceneAsset a;scene::SceneAsset b;std::string e1="x",e2="x";const bool r1=old_scene::SceneAsset::decode(d,a,&e1),r2=scene::SceneAsset::decode(d,b,&e2);++why[r1?"scene ok":e1];
 bool eq=r1==r2&&e1==e2&&a.id==b.id&&a.dependencies==b.dependencies&&a.objects.size()==b.objects.size();for(size_t k=0;eq&&k<a.objects.size();++k){auto&x=a.objects[k];auto&y=b.objects[k];eq=x.id==y.id&&x.parent==y.parent&&x.prefab==y.prefab&&x.properties.dump()==y.properties.dump();}same(eq,e1+" | "+e2+" | "+j);
 const auto k=key();same(old_scene::SceneAsset::validKey(k)==scene::SceneAsset::validKey(k),"key "+k);std::string raw;for(int q=0,w=int(R(8));q<w;++q)raw+=char(R(5)?pick({"a","/",".","_"})[0]:char(R(256)));same(old_scene::SceneAsset::validKey(raw)==scene::SceneAsset::validKey(raw),"raw "+raw);
 const auto t=num(true);if(t!="01"){const Json v=Json::parse(t);uint64_t u=5,w=5;const bool z=R(2);const bool q1=old_scene::SceneAsset::decodeId(v,u,z),q2=scene::SceneAsset::decodeId(v,w,z);same(q1==q2&&u==w,"id "+t);}}}
float f(int m){return float(R(2*m*4)-m*4)/4+(R(3)?0.f:float(rng()%1000)/7777);}
float odd(float x){return R(150)?x:R(3)==0?INFINITY:R(2)?NAN:-INFINITY;}
template<class D,class V>D desc(uint64_t s){rng.seed(s);D d;d.id=R(60)?"c"+std::to_string(R(3)):key();auto v=[&](int m){return V{odd(f(m)),odd(f(m)),odd(f(m))};};d.boundsMin=v(10);d.boundsMax={d.boundsMin.x+float(R(20)),d.boundsMin.y+float(R(9)),d.boundsMin.z+float(R(20))};if(R(60)==0)d.boundsMax=v(5);d.prefetchDistance=odd(float(R(50)?R(12):-1));d.unloadDistance=odd(d.prefetchDistance+float(R(40)?1+R(8):0));d.minResidentSeconds=odd(float(R(4)-(R(90)==0)));d.retrySeconds=odd(float(R(3)));d.releaseDelaySeconds=odd(float(R(3))/2);
 if(R(2)){d.portal.enabled=true;d.portal.point=v(10);d.portal.normal=R(40)?v(2):V{};d.portal.enterMargin=odd(float(R(4))/2-(R(60)==0));d.portal.exitMargin=d.portal.enterMargin+float(R(4))/2-(R(60)==0);d.portal.releaseBehind=R(2);}
 for(int i=0,n=R(60)?1+int(R(3)):0;i<n;++i)d.resources.push_back(R(60)?"r"+std::to_string(R(5)):key());return d;}
bool eqf(double a,double b){return a==b||(a!=a&&b!=b);}
void cells(long n){for(long i=0;i<n;++i){using namespace scene;
 auto make=[&](uint64_t s){(void)s;auto b=std::make_unique<SceneResourceBackend>();SceneResourceHooks h;h.prepare=[](const std::string& k,std::string& e){if(k=="r4"){e="broken";return ScenePreparedResource{};}return ScenePreparedResource(std::make_shared<int>(1));};h.publish=[](const std::string&,const ScenePreparedResource&,std::string&){return true;};h.retire=[](const std::string&){};b->registerKind(SceneResourceKind::Other,h);for(int k=0;k<5;++k)b->define("r"+std::to_string(k),{});return b;};
 auto b1=make(i),b2=make(i);old_scene::SceneStreamingCells a;SceneStreamingCells b;for(int k=0;k<3;++k){const auto s=rng();std::string e1,e2;const auto keep=rng;const bool r1=a.add(desc<old_scene::StreamingCellDesc,old_scene::StreamingVec3>(s),&e1),r2=b.add(desc<StreamingCellDesc,StreamingVec3>(s),&e2);rng=keep;++why[r1?"cell ok":e1.substr(e1.rfind(": ")+2)];same(r1==r2&&e1==e2,"add "+e1+" | "+e2);}
 double now=0;StreamingObserver w{{f(20),f(5),f(20)},{},0};for(int t=0;t<40;++t){now+=double(R(100))/100;std::vector<StreamingObserver> o;if(R(20)){w.velocity={odd(f(6)),0,f(6)};w.position.x+=f(5);w.position.z+=f(5);w.lookaheadSeconds=float(R(3))/2;o.push_back(w);if(R(3)==0)o.push_back({{odd(f(20)),f(5),f(20)},{f(3),f(3),f(3)},float(R(2))});}
  std::vector<old_scene::StreamingObserver> p(o.size());if(!o.empty())std::memcpy((void*)p.data(),o.data(),o.size()*sizeof(o[0]));a.update(*b1,p,now);b.update(*b2,o,now);
  // the same loads end in both: wait for the workers
  for(auto*x:{b1.get(),b2.get()})for(int q=0;q<400;++q){x->update(9,99,1<<20);const auto s=x->status();if(!s.pending&&!s.preparing&&!s.prepared)break;std::this_thread::sleep_for(std::chrono::microseconds(20));}
  bool eq=a.cells().size()==b.cells().size()&&a.settled(*b1)==b.settled(*b2);for(size_t k=0;eq&&k<a.cells().size();++k){auto&x=a.cells()[k];auto&y=b.cells()[k];eq=int(x.state)==int(y.state)&&x.wanted==y.wanted&&x.behindPortal==y.behindPortal&&eqf(x.distance,y.distance)&&eqf(x.boxDistance,y.boxDistance)&&x.releaseSince==y.releaseSince&&x.releasesAvoided==y.releasesAvoided&&x.loads==y.loads&&x.releases==y.releases&&x.failures==y.failures&&x.desc.portal.normal.x==y.desc.portal.normal.x;why["releases"]+=x.releases;why["avoided"]+=x.releasesAvoided;why["behind"]+=x.behindPortal;}
  auto u=a.takeEvents();auto v=b.takeEvents();eq=eq&&u.size()==v.size();for(size_t k=0;eq&&k<u.size();++k)eq=int(u[k].kind)==int(v[k].kind)&&u[k].cell==v[k].cell&&u[k].time==v[k].time&&eqf(u[k].distance,v[k].distance)&&u[k].error==v[k].error;same(eq,"cells step");}
 a.releaseAll(*b1,now);b.releaseAll(*b2,now);}}
namespace L=lib::systems;namespace O=old_b::in;
void routes(long n){for(long i=0;i<n;++i){L::BuildingStructureGraph g;const int m=2+int(R(5));for(int k=0;k<m;++k){L::BuildingGraphRoom r;r.id="r"+std::to_string(k);r.floor=uint32_t(R(3));g.rooms.push_back(r);}
 for(int k=0;k<m+2;++k){L::BuildingGraphConnection c;const int kind=int(R(20)?R(3):3);c.kind=L::BuildingConnectionKind(kind);c.from="r"+std::to_string(k<m-1?k:R(m));c.to="r"+std::to_string(k<m-1?k+1:R(m));const int f=int(R(3));c.id=kind==2||R(9)==0?"vertical/"+(R(20)?std::to_string(f):pick({"","x","12345678","1234567"}))+(R(30)?"/"+std::to_string(k):""):"door/"+std::to_string(k);if(c.id.starts_with("vertical/")&&R(12)){L::BuildingGraphSocket s;s.id="lift/"+c.id.substr(9);s.kind=R(15)?L::BuildingFeatureKind::Elevator:L::BuildingFeatureKind::Window;g.sockets.push_back(s);}g.connections.push_back(c);}
 if(R(60)==0)g.error="x";
 L::BuildingRoomRoute r;r.reachable=R(40);int at=0;for(int k=0,s=int(R(m));k<s;++k){const auto& c=g.connections[size_t(R(12)?k:R(m+2))];L::BuildingRouteStep t;t.edgeId=c.id;t.fromRoom=c.from;t.toRoom=c.to;if(R(20)==0)std::swap(t.fromRoom,t.toRoom);t.action=R(25)?(c.kind==L::BuildingConnectionKind::Elevator?L::BuildingRouteAction::RequestLift:c.kind==L::BuildingConnectionKind::Stair?L::BuildingRouteAction::ClimbStairs:L::BuildingRouteAction::WalkThrough):L::BuildingRouteAction(R(3));if(R(60)==0)t.toRoom="gone";r.steps.push_back(t);}(void)at;
 const std::string from=R(25)?(r.steps.empty()?"r0":r.steps[0].fromRoom):pick({"","r1","zz"});O::BuildingRouteExecutor a;L::BuildingRouteExecutor b;
 auto lifts=[&]{std::map<uint32_t,L::BuildingLiftController> m;for(uint32_t f=0;f<3;++f){L::BuildingLiftController c;std::string e;c.initializeAuthored({0,3000,6000},{f,0,0,0,2,2,.18f,1},&e);if(f==2&&i%5==0)c.setOffline(true);m.emplace(f,c);}return m;};auto l1=lifts(),l2=lifts();
 bool x=a.begin(r,g,from),y=b.begin(r,g,from);++why[x?"way ok":a.error().substr(0,30)];
 auto check=[&](const char* w){auto c=a.command(g);auto d=b.command(g);bool eq=int(c.phase)==int(d.phase)&&c.edgeId==d.edgeId&&c.fromRoom==d.fromRoom&&c.toRoom==d.toRoom&&c.liftFeature==d.liftFeature&&c.fromFloor==d.fromFloor&&c.toFloor==d.toFloor&&c.requiresMovementAck==d.requiresMovementAck&&c.terminal==d.terminal&&c.error==d.error&&int(a.phase())==int(b.phase())&&a.stepIndex()==b.stepIndex()&&a.error()==b.error()&&a.route().steps.size()==b.route().steps.size();for(auto&[f,z]:l1)eq=eq&&z.snapshot()==l2.at(f).snapshot();same(x==y&&eq,std::string(w)+" "+a.error()+" | "+b.error());return c;};
 if(R(6))check("begin");for(int k=0;k<60&&!a.finished()&&!a.blocked();++k){x=a.pump(g,l1);y=b.pump(g,l2);if(R(50)==0&&!g.sockets.empty())g.sockets.pop_back();auto c=check("pump");const uint32_t f=c.liftFeature<3?c.liftFeature:0;if(c.phase==O::BuildingRoutePhase::BoardLift){x=a.acknowledgeBoarded(l1.at(f));y=b.acknowledgeBoarded(l2.at(f));check("board");}if(c.phase==O::BuildingRoutePhase::DisembarkLift){x=a.acknowledgeDisembarked(l1.at(f),c.toRoom);y=b.acknowledgeDisembarked(l2.at(f),c.toRoom);check("leave");++why["rides"];}if(c.requiresMovementAck){x=a.acknowledgeMovement(c.toRoom);y=b.acknowledgeMovement(c.toRoom);check("walk");}
  for(auto&[z,q]:l1)q.advance(400);for(auto&[z,q]:l2)q.advance(400);if(R(120)==0){x=a.cancel(&l1.at(f));y=b.cancel(&l2.at(f));check("cancel");}if(R(90)==0){l1.at(0).setOffline(k%2);l2.at(0).setOffline(k%2);}}}}
void streams(long n){auto cache=std::vector<std::shared_ptr<int>>();for(long i=0;i<n;++i){std::vector<L::BuildingPlacedInstance> in(size_t(R(30)));const bool wild=R(4)==0;
 std::vector<L::BuildingInstanceTemplate> ts;for(int k=0;k<6;++k){L::BuildingInstanceTemplate t;using P=std::remove_const_t<std::remove_reference_t<decltype(*t.local)>>;auto p=std::make_shared<P>();auto& b=p->building;b.mesh.vertices.resize(1);b.constructionSize.width=wild&&R(20)==0?0.f:float(4+R(30))/3;b.constructionSize.depth=wild&&R(20)==0?NAN:float(4+R(30))/3;for(int z=0;z<3;++z){b.mesh.boundsMin[z]=-float(R(4))/3;b.mesh.boundsMax[z]=float(R(50))/3-(wild&&R(9)==0?20:0);}t.local=p;t.modelKey="m"+std::to_string(R(8));if(wild&&R(60)==0)t.modelKey="";ts.push_back(t);}
 int id=1;for(auto& x:in){x.resource=ts[size_t(R(6))];x.placement={uint64_t(wild&&R(60)==0?R(3):id),{Real::fromInt(int(R(200))-100),Real::fromInt(int(R(9))),Real::fromInt(int(R(200))-100)},uint32_t(R(wild?25:4)?R(4):4)};if(!wild)x.placement.yaw=uint32_t(R(4));if(R(4)==0&&&x!=&in[0])x.placement.origin=in[0].placement.origin;++id;}std::shuffle(in.begin(),in.end(),rng);
 L::BuildingStreamPolicy p{double(R(90)),0,size_t(R(3)?R(30):2048),size_t(R(8)),size_t(R(5))};p.exitDistance=p.enterDistance+double(R(20))-(R(60)==0);if(R(200)==0)p.maxInstances=size_t(-1);O::BuildingStreamPolicy q{p.enterDistance,p.exitDistance,p.maxInstances,p.maxModels,p.maxNewModels};std::set<uint64_t> prev;for(int k=0;k<8;++k)prev.insert(uint64_t(R(30)));const Vec3 eye{Real::fromRatio(R(900)-450,7),Real::fromRatio(R(90),7),Real::fromRatio(R(900)-450,7)};
 std::vector<std::string> c1,c2;const int m=int(R(8));L::BuildingStreamPlan b;O::BuildingStreamPlan a;std::string e1="x",e2="x";const bool r1=O::planBuildingStream(in,eye,q,prev,[&](const std::string& k){c1.push_back(k);return k[1]-'0'<m;},a,&e1),r2=L::planBuildingStream(in,eye,p,prev,[&](const std::string& k){c2.push_back(k);return k[1]-'0'<m;},b,&e2);
 ++why[r1?"stream ok":e1];why["deferred"]+=a.deferred;same(r1==r2&&e1==e2&&c1==c2&&a.instances==b.instances&&a.selectedIds==b.selectedIds&&a.selectedModels==b.selectedModels&&a.outside==b.outside&&a.deferred==b.deferred&&a.newModels==b.newModels,"stream "+e1+" | "+e2);
 for(auto& x:in)if(x.resource&&x.placement.yaw<4){double u=-5,v=-5;const bool g=O::buildingStreamDistanceSquared(x,eye,u),h=L::buildingStreamDistanceSquared(x,eye,v);same(g==h&&(!g||u==v),"away");}}}
int main(int c,char** v){const long n=std::atol(v[1]);manifests(n);cells(n/60);routes(n);streams(n/2);for(auto&[k,x]:why)std::printf("%9ld %s\n",x,k.c_str());std::printf("checks %ld diff %ld\n",seen,bad);}

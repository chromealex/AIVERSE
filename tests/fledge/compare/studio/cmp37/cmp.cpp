#include "apps/studio-native/StudioHierarchyGroups.h"
#include "apps/studio-native/StudioEntityNesting.h"
#include "apps/studio-native/StudioPlanetLiveBudget.h"
#include "apps/studio-native/StudioForestCameraFocus.h"
#include "try37.h"
#include <iostream>
#include <random>
#include <map>
using namespace nemi;using namespace nemi::studio;using S=std::string;
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::vector<S> l){return l[size_t(n(int(l.size())))];}
static std::map<S,long> kinds;static long differ=0;static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
struct Many{std::vector<fl_str> v;Many(const std::vector<S>&a){for(auto&x:a)v.push_back(g(x));}fl_arr_str c(){return {v.data(),int64_t(v.size())};}};
static S str(fl_str o){return S(o.ptr,size_t(o.len));}
static void same(const S&k,const S&a,const S&b){kinds[k]++;if(a!=b&&++differ<6)std::cout<<"differ "<<k<<"\n A "<<a.substr(0,500)<<"\n B "<<b.substr(0,500)<<"\n";}
static void tree(){World w;std::vector<editor::WorldRow> rows;int k=n(14);std::vector<uint64_t> ids;for(int i=0;i<k;++i)ids.push_back(uint64_t(1+i*3+n(3)));std::shuffle(ids.begin(),ids.end(),rng);std::vector<int64_t> r,p,s;
 for(int i=0;i<k;++i){editor::WorldRow x;x.ref=ids[size_t(i)];x.e.v=x.ref;uint64_t up=n(4)?ids[size_t(n(k))]:n(2)?0:uint64_t(900+n(4));if(n(2))x.parent=up;else if(up)w.up.push_back({x.ref,up});rows.push_back(x);r.push_back(int64_t(x.ref));p.push_back(int64_t(up));}
 std::unordered_set<uint64_t> shut;for(auto i:ids)if(!n(5)){shut.insert(i);s.push_back(int64_t(i));}std::vector<const editor::WorldRow*> m;for(auto&x:rows)m.push_back(&x);
 S a;for(auto&x:nestedEntities(m,w,shut))a+=(a.empty()?"":" ")+std::to_string(x.entity-rows.data())+"/"+std::to_string(x.parent)+"/"+std::to_string(x.depth)+"/"+std::to_string(x.children);
 same("trees",a,str(try37_nested({r.data(),k},{p.data(),k},{s.data(),int64_t(s.size())})));}
static void groups(){S j="{\"groupings\":[";int k=n(4);for(int i=0;i<k;++i)j+=(i?",":"")+S("{\"title\":\"t")+char('a'+i)+"\",\"by\":"+one({"[\"component\"]","[\"category\",\"type\"]","[\"parent\"]","[]","[\"type\"]","[\"origin\",\"type\"]"})+"}";j+="]}";S a;for(auto&x:studioHierarchyConfig(Json::parse(j)).groupings){a+=(a.empty()?"":"|")+x.title+":";for(size_t i=0;i<x.by.size();++i)a+=(i?",":"")+x.by[i];}
 editor::WorldRow r;r.comps=std::bitset<4>(size_t(n(16)));S key=one({"component","type"}),l;std::vector<S> own;r.eachComp([&](int i){own.push_back(S(1,char('A'+i)));});visitHierarchyLabels({}, {}, r,key,[&](const S&x){l+=(l.empty()?"":" ")+x;});fl_str o{};try37_groups(g(j),g(key),Many(own).c(),&o);same("groups",a+"\n"+l,str(o));}
static S layer(int most){if(!n(15))return one({"[1,2]","7","null"});S j="{\"count\":"+std::to_string(n(9999));int k=n(4);for(int i=0;i<k;++i){j+=S(",\"")+char('a'+i)+"\":[";int m=n(most);for(int q=0;q<m;++q)j+=(q?",":"")+one({"1","{\"x\":1.50,\"y\":[1,2]}","\"\xd0\xb6text\"","[]","{\"long\":\"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\"}"});j+="]";}if(!n(4))j+=",\"payloadTruncated\":"+one({"true","false"});return j+",\"s\":\"t\"}";}
static void fits(){S j=layer(30);Json x=Json::parse(j);int most=n(5)?n(int(j.size())+40):60+n(200);bool ok=fitPlanetLiveLayer(x,size_t(most));fl_str o{};try37_fit(g(j),most,&o);same(ok?"fits":"does not fit",(ok?"true":"false")+x.dump(-1),str(o));}
static void whole(){int c=n(16);std::vector<S> nm,all;int k=1+n(4);PlanetLivePayloadBudget p{size_t(c)};Json out=Json::object();for(int i=0;i<k;++i){nm.push_back(S("l")+char('a'+i));all.push_back(layer(n(3)?40:9000));p.add(out,nm.back().c_str(),Json::parse(all.back()));}p.finish(out);fl_str o{};try37_payload(c,Many(nm).c(),Many(all).c(),&o);same(out["diagnosticBudget"]["trimmedLayers"].size()?"payload, trimmed":"payload",out.dump(-1),str(o));
 std::vector<int32_t> ops;PlanetLiveLineBudget l;long lines=0;S last;k=1+n(9);while(k--){int x=n(2)?n(3000):-1-n(2500);ops.push_back(x);if(x>=0)l.beginLayer(size_t(x));else for(int i=0;i<-x;++i){l.take();++lines;}++lines;int y=std::abs(x);last=std::to_string(l.remaining)+" "+std::to_string(l.layerRemaining)+" "+std::to_string(l.dropped)+" "+std::to_string(planetLiveShare(size_t(y),3))+" "+std::to_string(planetLiveOwnerLimit(size_t(y),size_t(y%17)));}
 same("lines",std::to_string(lines)+"\n"+last,str(try37_lines({ops.data(),int64_t(ops.size())})));}
static float f(float a){return (float(n(20001))/10000.f-1.f)*a;}
static void rank(){StudioForestCameraFocus c;c.body="b";auto&v=c.camera;v.target={f(60),f(60),f(60)};v.distance=n(9)?1+std::abs(f(200)):f(1);v.pitch=f(1.5f);v.yaw=f(3);v.fovY=n(9)?.3f+std::abs(f(1)):f(4);v.ortho=!n(4);if(!n(30))v.target.x=NAN;c.width=n(20)?100+n(2000):n(3);c.height=n(20)?100+n(2000):n(3);auto m=c.viewProjection();std::vector<float> a;for(int i=0;i<4;++i)for(int j=0;j<4;++j)a.push_back(m.at(j,i));auto e=v.eye();for(float x:{e.x,e.y,e.z,v.target.x,v.target.y,v.target.z,v.distance,v.fovY})a.push_back(x);
 float R=n(3)?50.f:300.f;render::float3 p{f(1),f(1),f(1)};p=render::normalize(p)*(n(5)?50.f:std::abs(f(60)));if(!n(40))p={0,0,0};auto [q,d,t]=c.rank(p,R,m);std::vector<float> b{p.x,p.y,p.z,R},o(3);bool ok=try37_rank({a.data(),24},c.width,c.height,v.ortho,{b.data(),4},{o.data(),3});
 auto h=[](float x){char s[40];snprintf(s,40,"%a",double(x));return S(s);};same("rank "+std::to_string(q)+(c.valid()?"":" not usable"),S(c.valid()?"y ":"n ")+h(float(q))+" "+h(d)+" "+h(t),S(ok?"y ":"n ")+h(o[0])+" "+h(o[1])+" "+h(o[2]));}
int main(int,char**v){rng.seed(uint64_t(atoi(v[2])));for(int i=0;i<atoi(v[1]);++i){tree();groups();fits();if(i%20==0)whole();for(int j=0;j<9;++j)rank();}for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<differ<<" differ\n";}

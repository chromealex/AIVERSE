#include "apps/studio-native/StudioActorLightingDocument.h"
#include "apps/studio-native/StudioShaderGraphDraft.h"
#include "apps/studio-native/StudioGameInput.h"
#include "try38.h"
#include <iostream>
#include <map>
#include <regex>
#include <random>
using namespace nemi;using namespace nemi::studio;using S=std::string;
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::vector<S> l){return l[size_t(n(int(l.size())))];}
static std::map<S,long> kinds;static long differ=0;static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
struct Many{std::vector<fl_str> v;Many(const std::vector<S>&a){for(auto&x:a)v.push_back(g(x));}fl_arr_str c(){return {v.data(),int64_t(v.size())};}};
static S norm(const S&s){static const std::regex r("light-[0-9]+-[0-9]+");return std::regex_replace(s,r,"NEW");}
static void same(const S&k,const S&a,const S&b){if(a!=b&&++differ<6)std::cout<<"differ "<<k<<"\n A "<<a.substr(0,900)<<"\n B "<<b.substr(0,900)<<"\n";}
static S num(){return one({"0","1","0.5","2.55555","-3","1000","1e2","100000000","0.0001","7","12.3456","90"});}
static S value(){return n(2)?num():one({"true","false","null","\"auto\"","\"split\"","\"vsm\"","\"baked\"","\"mixed\"","\"steady\"","\"spot\"","\"tube\"","\"sphere\"","\"\"","\"cave\"","\"lamp\"","[1,0.5,0.123456]","[1,2,3]","{\"time\":0.5,\"clouds\":1,\"storm\":0}","{\"time\":2,\"clouds\":1,\"storm\":0}","{}","\"desert\"","\"flicker\"","\"strobe\""});}
static const std::vector<S> keys{"x","z","height","radius","intensity","color","shadowMode","halo","name","bake","pattern","rate","electric","nightOnly","type","angle","softness","pitch","yaw","sweep","sweepSpeed","length","sourceRadius","junk","time","clouds","storm","preset","sunVsmMode","sunVsmPageJobs","remove","weather","sunIntensity","ambient","dayLength","fog"};
static void lights(){S d=n(12)?S("{\"n\":1"):S("[1");if(d[0]=='{'){if(n(4)){d+=",\"lights\":[";int k=n(4);for(int i=0;i<k;++i)d+=(i?",":"")+one({"{\"x\":1,\"z\":2}","{\"entityId\":\"a\",\"type\":\"spot\",\"angle\":30,\"yaw\":2}","{\"pos\":[1,2,3],\"radius\":4}","{\"entityId\":\"b\",\"type\":\"tube\",\"length\":3}"});d+="]";}else if(!n(3))d+=",\"lights\":5";if(n(2))d+=",\"lighting\":"+one({"{\"time\":0.5}","{\"preset\":\"cave\",\"sunVsmMode\":\"off\"}","null","{\"sunVsmMode\":\"bad\"}"});d+="}";}else d+="]";
 std::vector<S> m,p;int k=1+n(9);while(k--){S t=one({"studio.lightingSet","studio.lightingSet","studio.lightAdd","studio.lightUpdate","studio.lightUpdate","studio.lightUpdate","studio.lightDelete","studio.other"});m.push_back(t);S q="{\"key\":\""+one(keys)+"\",\"value\":"+value();if(t=="studio.lightAdd"){if(n(3))q+=",\"x\":"+(n(4)?num():value());if(n(3))q+=",\"z\":"+num();}else q+=",\"index\":"+one({"0","0","1","1","2","0.5","-1","9","null","1.0"});p.push_back(q+"}");}
 Json doc=Json::parse(d);S a;for(size_t i=0;i<m.size();++i){S r;try{doc=editActorLighting(doc,m[i],Json::parse(p[i]));r=doc.dump(-1);}catch(std::exception&e){r=S("!")+e.what();}kinds[m[i]+" "+(r[0]=='!'?r.substr(0,60):"fine")]++;a+=r+"\n";}a+=actorLightingView(doc).dump(-1);
 fl_str o{};if(try38_lights(g(d),Many(m).c(),Many(p).c(),&o))same("lights",a,try38_error());else {S b(o.ptr,size_t(o.len));if(norm(a)!=norm(b)&&differ<5){std::cout<<d<<"\n";for(size_t i=0;i<m.size();++i)std::cout<<m[i]<<" "<<p[i]<<"\n";}same("lights",norm(a),norm(b));}}
static void draft(){S d="{\"domain\":"+one({"\"material\"","\"material\"","\"postfx\"","\"particle\"","\"x\""})+",\"nodes\":[";int k=n(20)?n(5):120+n(20);for(int i=0;i<k;++i){d+=(i?",":"")+S("{\"id\":")+(n(40)?"\"n"+std::to_string(i)+"\"":one({"\"n0\"","\"\"","5","\"a b\"","\""+S(65,'a')+"\""}))+",\"op\":"+(n(40)?"\"mix\"":one({"\"\"","null","\"a.b\""}));if(n(2))d+=",\"position\":"+(n(20)?"["+num()+","+num()+"]":one({"[1]","5","null","[1,\"a\"]","[1,-1000000]","[1000000.5,1]"}));if(n(2))d+=",\"inputs\":"+(n(20)?S("[1,2]"):one({"null","{}","[1,2,3,4,5,6,7,8,9,0,1,2,3,4,5,6]","[1,2,3,4,5,6,7,8,9,0,1,2,3,4,5,6,7]"}));d+="}";}d+="]";if(!n(40))d+=",\"big\":\""+S(size_t(262000+n(400)),'x')+"\"";d+="}";
 S a,b;try{a=validStudioShaderGraphDraft(Json::parse(d))?"good":"bad";}catch(std::exception&e){a="number";}bool o=false;b=try38_draft(g(d),&o)?"error":o?"good":"bad";kinds["draft "+a]++;if(a=="number"){return;}same("draft",a,b);}
int main(int,char**v){rng.seed(uint64_t(atoi(v[2])));for(int i=0;i<256;++i){S s(1,char(i));same("key",std::to_string(int(studioGameKey(s))),std::to_string(try38_key(g(s))));}for(S s:{"","Escape","Enter","Tab","Backspace","Delete","ArrowLeft","ArrowRight","ArrowUp","ArrowDown","Home","End","PageUp","PageDown","Shift","F1","Left","ab","  "})same("key "+s,std::to_string(int(studioGameKey(s))),std::to_string(try38_key(g(s))));
 for(int i=0;i<atoi(v[1]);++i){lights();draft();}for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<differ<<" differ\n";}

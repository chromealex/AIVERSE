#include "engine/data/Json.h"
#include "told.h"
#include "nemilib/BehaviorData.h"
#include "nemilib/mechanics/NarrativeSceneData.h"
#include "nemilib/mechanics/prestige/PrestigeData.h"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <functional>
#include <sstream>
using namespace nemi;using namespace nemi::lib;using namespace nemi::lib::mechanics;
struct Rng{uint64_t s;uint64_t next(){s+=0x9e3779b97f4a7c15ull;uint64_t z=s;z=(z^(z>>30))*0xbf58476d1ce4e5b9ull;z=(z^(z>>27))*0x94d049bb133111ebull;return z^(z>>31);}size_t below(size_t n){return size_t(next()%n);}bool one(size_t n){return below(n)==0;}};
Json raw(const std::string&text){auto j=Json::parse("["+text+"]");return j[size_t(0)];}
// ---- Ways to spoil a file.
std::vector<std::string> words;
struct Node{const Json*at;};
void walk(const Json&j,std::vector<const Json*>&all){all.push_back(&j);if(j.isObject()){for(auto&[k,v]:j.members())walk(v,all);}else if(j.isArray())for(auto&v:j.items())walk(v,all);}
Json number(Rng&r,const Json*old){
 static const char*odd[]={"0","1","-1","2","3","1000","1001","-1000","999999999","1000000000000","9223372036854775807","9223372036854775808","-9223372036854775808","1.5","-0.25","1e3","1.0","-0","0.0312","65536","4096","256","16","0.00001","140737488355328"};
 if(r.one(2))return raw(odd[r.below(std::size(odd))]);
 if(old&&old->isNumber()){double v=std::atof(old->numberLiteral().c_str());bool whole=old->numberLiteral().find('.')==std::string::npos;double k=(r.below(2000))/1000.0;double x=r.one(3)?v+double(r.below(5))-2:v*k;char b[64];if(whole)std::snprintf(b,64,"%lld",(long long)x);else std::snprintf(b,64,"%.4f",x);return raw(b);}
 return raw(std::to_string(int64_t(r.below(2000))-500));}
Json any(Rng&r,const Json*old,const std::vector<const Json*>&all){
 switch(r.below(9)){case 0:return Json();case 1:return Json::fromBool(r.one(2));case 2:case 3:return number(r,old);case 4:return Json::string(words[r.below(words.size())]);case 5:return Json::array();case 6:return Json::object();default:return *all[r.below(all.size())];}}
Json change(const Json&j,const Json*target,Rng&r,const std::vector<const Json*>&all){
 if(&j==target){
  if(j.isNumber()&&!r.one(5))return number(r,&j);
  if(j.isString()&&!r.one(4))return Json::string(words[r.below(words.size())]);
  if(j.type()==Json::Type::Bool&&!r.one(4))return Json::fromBool(!j.boolean());
  if(j.isArray()&&!r.one(5)){Json a=Json::array();const size_t n=j.size(),k=n?r.below(n):0;const auto how=r.below(4);for(size_t i=0;i<n;++i){if(how==0&&i==k)continue;a.push(how==1&&i==k?j[n-1-k]:j[i]);if(how==2&&i==k)a.push(j[i]);}if(how==3)a.push(any(r,nullptr,all));return a;}
  if(j.isObject()&&!r.one(6)){Json o=Json::object();const auto&m=j.members();const size_t k=m.empty()?0:r.below(m.size());const auto how=r.below(5);for(size_t i=0;i<m.size();++i){if(how<=2&&i==k)continue;o.set(m[i].first,m[i].second);}if(how==3)o.set(words[r.below(words.size())],any(r,nullptr,all));if(how==4&&!m.empty())o.set(m[k].first,any(r,&m[k].second,all));return o;}
  return any(r,&j,all);}
 if(j.isObject()){Json o=Json::object();for(auto&[k,v]:j.members())o.set(k,change(v,target,r,all));return o;}
 if(j.isArray()){Json a=Json::array();for(auto&v:j.items())a.push(change(v,target,r,all));return a;}
 return j;}
Json spoil(Json j,Rng&r,int times){for(;times>0;--times){std::vector<const Json*> all;walk(j,all);const Json*t=all[r.below(all.size())];j=change(j,t,r,all);}return j;}
struct Kind{const char*name;std::function<void(const Json&,told::Told&)> read;};
#define R(x) [](const Json&j,told::Told&t){t(x);}
AiFrozenPolicy model(){AiFrozenPolicy m;for(uint32_t i:{1u,2u,5u}){m.actions.push_back({i,{}});}return m;}
NarrativeConfig feelings(){NarrativeConfig c;c.meter={-50,70,5};return c;}
void layers(const Json&j,told::Told&t){std::string e;auto g=prestigeFromJson(j,&e);if(!g)throw JsonError(e);for(auto&l:g->layers()){t(l.id);t(l.currency);t(l.sourceLayer);t(l.sourceValue);t(l.threshold.text());t(l.scale.text());t(l.gain);t(l.root);t(l.resets);t(l.keep);}}
int main(int c,char**v){
 const int runs=std::atoi(v[1]);const uint64_t seed=std::strtoull(v[2],0,10);const bool times=c>3&&v[3][0]=='t';const std::string only=c>3&&!times?v[3]:"";const int show=c>4?std::atoi(v[4]):-1;
 std::map<std::string,std::vector<Json>> files;{std::ifstream f("minds_bases.json");std::stringstream s;s<<f.rdbuf();auto all=Json::parse(s.str());for(auto&[k,x]:all.members())for(auto&y:x.items())files[k].push_back(y);}
 {std::ifstream f("minds_words.txt");std::string w;while(std::getline(f,w))words.push_back(w);}
 static const AiFrozenPolicy known=model();
 Kind kinds[]={{"plans",R(readAiPlanning(j))},{"plan",R(readAiDefinition(j,"edit.value"))},{"profile",R(readAiLivingProfile(j,"p[1]"))},{"weights",R(readAiModel(j))},{"samples",R(readAiDataset(j,known))},{"pace",R(readAiDirectorConfig(j))},{"places",R(readAiQueryConfig(j))},
  {"tale",R(readNarrativeWorld(j))},{"tale2",R(readNarrativeWorld(j,feelings()))},{"prestige",layers}};
 int k=0;for(auto&kind:kinds){++k;if(!only.empty()&&only!=kind.name)continue;auto&base=files[kind.name];if(base.empty()){std::printf("no %s\n",kind.name);continue;}
  if(times){for(auto&b:{base[0]}){auto t0=std::chrono::steady_clock::now();int n=0;double ns;do{for(int i=0;i<20;++i){told::Told t;kind.read(b,t);++n;}ns=double((std::chrono::steady_clock::now()-t0).count());}while(ns<3e7);std::fprintf(stderr,"%s %.0f\n",kind.name,ns/n);}continue;}
  Rng r{seed*1000003+uint64_t(k)};
  for(int i=0;i<runs;++i){const int many=i<int(base.size())?0:r.one(8)?0:1+int(r.below(2))*int(r.below(3));auto j=spoil(base[i<int(base.size())?size_t(i):r.below(base.size())],r,many);
   if(r.one(25)){auto text=j.dump(0);if(auto at=text.find("\"id\": 1");at!=text.npos){text.insert(at,"\"id\": 2,");j=raw(text);}}
   if(show>=0&&i!=show)continue;
   told::Told t;t.show=show>=0;if(show>=0)std::puts(j.dump(0).c_str());
   try{kind.read(j,t);std::printf("%s %d %d ok %016llx %s\n",kind.name,i,many,(unsigned long long)t.h,t.text.c_str());}catch(const std::exception&e){std::printf("%s %d %d wrong %s\n",kind.name,i,many,e.what());}}}
}

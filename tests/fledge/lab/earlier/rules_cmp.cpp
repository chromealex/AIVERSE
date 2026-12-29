#include "engine/data/Json.h"
#include "told.h"
#include "engine/mechanics/PerksData.h"
#include "engine/mechanics/VehicleData.h"
#include "engine/mechanics/RaceSessionData.h"
#include "engine/mechanics/laststanding/Data.h"
#include "engine/mechanics/world/RegionResidencyConfig.h"
#include "engine/mechanics/world/SimulationLod.h"
#include "engine/toolkit/Gear.h"
#include "engine/toolkit/voxel/VoxelData.h"
#include "engine/toolkit/voxelgen/VoxelGenData.h"
#include "engine/toolkit/voxelticks/VoxelTicksData.h"
#include "nemilib/mechanics/CombatData.h"
#include "nemilib/mechanics/Data.h"
#include "nemilib/mechanics/EcologyData.h"
#include "nemilib/mechanics/EncounterData.h"
#include "nemilib/mechanics/InteractionData.h"
#include "nemilib/mechanics/MatchObjectivesData.h"
#include "nemilib/mechanics/SensesData.h"
#include "nemilib/mechanics/SportsData.h"
#include "nemilib/mechanics/WeaponData.h"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <functional>
#include <sstream>
using namespace nemi;using namespace nemi::lib::mechanics;using namespace nemi::lib::systems;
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
AttackSet attacks(){AttackSet s;for(int i=1;i<=3;++i){AttackDef d;d.windup=uint32_t(2+i);d.active=uint32_t(4+i);s[i]=d;s[i].id=i;}return s;}
int main(int c,char**v){
 const int runs=std::atoi(v[1]);const uint64_t seed=std::strtoull(v[2],0,10);const bool times=c>3&&v[3][0]=='t';const std::string only=c>3&&!times?v[3]:"";const int show=c>4?std::atoi(v[4]):-1;
 std::map<std::string,std::vector<Json>> files;{std::ifstream f("rules_bases.json");std::stringstream s;s<<f.rdbuf();auto all=Json::parse(s.str());for(auto&[k,x]:all.members())for(auto&y:x.items())files[k].push_back(y);}
 {std::ifstream f("rules_words.txt");std::string w;while(std::getline(f,w))words.push_back(w);}
 static const AttackSet defs=attacks();
 std::string e0;static const BlockRegistry blocks=[&]{std::string e;return readBlockRegistry(files["blocks"][0]);}();
 static const VehicleSurfaceTable roads=defaultVehicleSurfaces();
 Kind kinds[]={{"perks",R(readPerkDefinitions(j))},{"summons",R(readSummonPoints(j))},{"deck",R(readBattleDeck(j))},{"vehicles",R(readVehicleDefinitions(j))},{"surfaces",R(readVehicleSurfaces(j,"way.surfaces"))},
  {"zones",R(readVehicleSurfaceZones(j,roads,"map.zones"))},{"wheeled",[](const Json&j,told::Told&t){VehicleWheeledConfig w;vehicleDataDetail::wheeled(j,"a.wheeled",w);t(w);}},{"race",R(readRaceRules(j,"rules.race",30))},{"track",R(readRaceTrack(j,"map.race",Real::fromRatio(5,2)))},
  {"hits",R(readHitboxes(j,defs))},{"encounter",R(readEncounterData(j))},{"weapons",R(readWeaponDefinitions(j))},{"things",R(readInteractionDefinitions(j))},{"goals",R(readObjectiveLayout(j))},
  {"sports",R(readSportsDefinitions(j))},{"senses",R(readSenseDefinitions(j))},{"story",R(readStory(j))},{"last",R(readLastStanding(j))},{"ecology",R(readEcologyDefinitions(j))},{"animals",R(readEcologyAnimals(j))},
  {"growths",R(readEcologyResources(j))},{"blocks",R(readBlockRegistry(j))},{"world",R(readVoxelGen(j,blocks))},{"steps",R(readVoxelTicks(j,blocks))},{"gear",R(readGearCatalog(j,"rules.gear"))},
  {"awake1",R(nemi::world::readRegionResidencyBlock(j))},{"awake2",R(nemi::world::readRegionResidency(j))},{"awake3",R(nemi::world::readRegionResidencyConfig(j))},{"detail",R(nemi::world::readSimulationLod(j))}};
 int k=0;for(auto&kind:kinds){++k;if(!only.empty()&&only!=kind.name)continue;auto&base=files[kind.name];if(base.empty()){std::printf("no %s\n",kind.name);continue;}
  if(times){for(auto&b:{base[0]}){auto t0=std::chrono::steady_clock::now();int n=0;double ns;do{for(int i=0;i<20;++i){told::Told t;kind.read(b,t);++n;}ns=double((std::chrono::steady_clock::now()-t0).count());}while(ns<3e7);std::fprintf(stderr,"%s %.0f\n",kind.name,ns/n);}continue;}
  Rng r{seed*1000003+uint64_t(k)};
  for(int i=0;i<runs;++i){const int many=i<int(base.size())?0:r.one(8)?0:1+int(r.below(2))*int(r.below(3));auto j=spoil(base[i<int(base.size())?size_t(i):r.below(base.size())],r,many);if(show>=0&&i!=show)continue;
   told::Told t;t.show=show>=0;if(show>=0)std::puts(j.dump(0).c_str());
   try{kind.read(j,t);std::printf("%s %d %d ok %016llx %s\n",kind.name,i,many,(unsigned long long)t.h,t.text.c_str());}catch(const std::exception&e){std::printf("%s %d %d wrong %s\n",kind.name,i,many,e.what());}}}
}

#include "engine/toolkit/BuildingFeatureGenerator.h"
#include "engine/toolkit/BuildingStyle.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <map>
#include <random>
using namespace nemi;using namespace nemi::lib::systems;
namespace nemi::lib::systems{std::string functionalBuildingReport(const BuildingStyle&,const FunctionalBuildingRecipe&,bool saved);}
#include "old.inc"
std::mt19937_64 rng(3);int R_(int n){return int(rng()%uint64_t(n));}
double ms(auto&& f){auto a=std::chrono::steady_clock::now();f();return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-a).count();}
int main(int c,char** v){namespace fs=std::filesystem;const fs::path root="../wt/engine/assets";std::vector<BuildingStyle> styles;for(auto& f:fs::directory_iterator(root/"building-styles"))if(f.path().extension()==".json")styles.push_back(readBuildingStyle(Json::parseFile(f.path().string()),f.path().string()));
 std::vector<FunctionalBuildingRecipe> rs;for(auto& f:fs::directory_iterator(root/"building-recipes"))try{rs.push_back(readFunctionalBuildingRecipe(Json::parseFile(f.path().string()),"r"));}catch(const std::exception& e){std::printf("skip %s\n",e.what());}
{FunctionalBuildingRecipe b;b.width=24;b.depth=24;b.height=10;b.floors=2;b.roomsX=b.roomsZ=3;b.floorFootprints={{"111","101","111"},{"111","101","111"}};BuildingFeature d;d.floor=1;d.side=BuildingFeatureSide::Back;d.wallLine=1;d.position=12;d.open=1;d.balconyDepth=1.8f;b.features={d};for(int k=0;k<4;++k)rs.push_back(b);b.features[0].balconySupport=BuildingBalconySupport::Columns;b.features[0].balconyDepth=2.5f;for(int k=0;k<4;++k)rs.push_back(b);
  b.floorFootprints.clear();b.features.clear();b.damageZones={{BuildingDamageKind::Wall,{10,.24f,0},{14,2.8f,.36f}},{BuildingDamageKind::Roof,{9,9.72f,9},{15,10,15}}};for(int k=0;k<4;++k)rs.push_back(b);b.damageZones.clear();
  b.floorFootprints={{"111","111","111"},{"110","110","111"}};b.walkableSetbacks=true;for(int k=0;k<4;++k)rs.push_back(b);b.features={d};b.features[0].balconyDepth=0;b.features[0].side=BuildingFeatureSide::Right;b.features[0].wallLine=2;b.features[0].position=12;for(int p=1;p<24;p+=3){b.features[0].position=float(p);rs.push_back(b);}
  b.floorFootprints.clear();b.features.clear();b.walkableSetbacks=false;b.floors=1;b.height=8;b.footprint={"111","101","111"};for(int k=0;k<4;++k)rs.push_back(b);}
 long bad=0,made=0,failed=0,graph=0;std::map<std::string,long> keys;double t0=0,t1=0;const int n=std::atoi(v[1]);
 for(int i=0;i<n;++i){auto r=rs[size_t(i)<rs.size()?size_t(i):size_t(R_(int(rs.size())))];const auto& st=styles[size_t(R_(int(styles.size())))];
  if(size_t(i)>=rs.size()){r.seed=rng()%100000;if(R_(3)==0)r.roofProfile=FunctionalRoofProfile(R_(8));if(R_(3)==0)r.roofRise=float(R_(30))/7;if(R_(3)==0)r.width+=float(R_(60))/7;if(R_(3)==0)r.depth+=float(R_(60))/7;if(R_(4)==0)r.height+=float(R_(20))/7;
   if(R_(2)){r.interiorProfile=BuildingInteriorProfile(R_(6));r.furnitureDensity=decltype(r.furnitureDensity)(R_(4));r.interiorLighting=R_(2);r.interiorDecor=R_(2);if(R_(2)&&r.interiorProfile!=BuildingInteriorProfile::None){BuildingRoomUseOverride u;u.floor=0;u.x=0;u.z=0;u.overrideUse=R_(2);u.use=BuildingRoomUse(R_(10));u.furnitureDensity=R_(4)-1;u.lighting=R_(3)-1;u.decor=R_(3)-1;r.roomUses={u};}}
   if(R_(4)==0){BuildingDamageZone z;z.kind=BuildingDamageKind(R_(3));z.minimum={float(R_(9)),0,-1};z.maximum={float(R_(9))+4,3.5f,float(R_(5))};r.damageZones={z};}
   if(R_(5)==0)r.cornerChamfers[size_t(R_(4))]=float(R_(20))/9;if(R_(5)==0)r.roofParapet=!r.roofParapet;if(R_(6)==0)r.pgsExterior=true;
   for(auto& f:r.features){if(R_(4)==0)f.open=float(R_(10))/10;if(R_(5)==0)f.position+=float(R_(20))/11;if(f.kind==BuildingFeatureKind::Window&&R_(3)==0)f.operable=true;if(R_(6)==0)f.stairMaterial=BuildingStairMaterial(R_(4));if(R_(6)==0)f.shaftKind=BuildingElevatorShaftKind(R_(4));}}
  FunctionalBuildingResult d;t0+=ms([&]{d=generateFunctionalBuilding(st,r);});if(!d){++failed;continue;}++made;Json a,b;t0+=ms([&]{a=oldTold(d,r);});try{t1+=ms([&]{b=Json::parse(functionalBuildingReport(st,r,false));});}catch(const std::exception& e){std::printf("THROW %s\n",e.what());++bad;continue;}
  for(auto& [k,x]:a.members())if(x.isArray())keys[k]+=long(x.size());if(a.dump(-1)!=b.dump(-1)){if(++bad<=3){for(auto& [k,x]:a.members())if(x.dump(-1)!=b[k].dump(-1))std::printf("DIFF %s\n %s\n %s\n",k.c_str(),x.dump(-1).substr(0,600).c_str(),b[k].dump(-1).substr(0,600).c_str());}}
  a=oldSaved(d,r);b=Json::parse(functionalBuildingReport(st,r,true));for(auto& [k,x]:a.members())if(x.isArray())keys["saved."+k]+=long(x.size());if(a.dump(-1)!=b.dump(-1)){if(++bad<=3)std::printf("DIFF saved\n %s\n %s\n",a.dump(-1).substr(0,900).c_str(),b.dump(-1).substr(0,900).c_str());}
  const auto g=buildFunctionalStructureGraph(r);bool eq=g.rooms.size()==d.graph.rooms.size()&&g.connections.size()==d.graph.connections.size()&&g.sockets.size()==d.graph.sockets.size()&&g.exteriorApertures.size()==d.graph.exteriorApertures.size()&&bool(g)==bool(d.graph);for(size_t k=0;eq&&k<g.connections.size();++k)eq=g.connections[k].id==d.graph.connections[k].id&&g.connections[k].x==d.graph.connections[k].x;graph+=!eq;}
 for(auto&[k,x]:keys)std::printf("%8ld %s\n",x,k.c_str());std::printf("made %ld refused %ld diff %ld graphs %ld; old %.1f ms new %.1f ms each\n",made,failed,bad,graph,t0/n,t1/std::max(1l,made));}

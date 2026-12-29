#include "engine/view/game/GameGroundFx.h"
#include "engine/view/game/GamePlanet.h"
#include "engine/view/game/GameWater.h"
#include "engine/view/game/GameTerrainRender.h"
#include "engine/data/Json.h"
#include "iface.h"
#include <cstring>
#include <chrono>
using namespace nemi; using namespace nemi::game;
namespace {
struct Out{std::string s; void n(double x){char b[40];std::snprintf(b,40,"%.9g ",x);s+=b;} void t(const std::string&x){s+="'"+x+"' ";} void c(render::float3 f){n(f.x);n(f.y);n(f.z);}};
std::string docTerrain(const std::vector<std::string>& docs){
  TerrainLook l; for(auto&d:docs) applyTerrainLook(l,Json::parse(d));
  Out o; for(auto&x:l.layers){o.t(x.id);o.t(x.texture);o.t(x.normal);o.n(x.scale);o.c(x.tint);o.n(x.stochastic);}
  o.t(l.groundCover.dump(-1));o.t(l.nereid.dump(-1)); for(int i=0;i<8;++i){o.n(l.cellLayer[i]);o.n(l.hasColor[i]);o.c(l.color[i]);}
  o.t(l.cliffTexture);o.t(l.cliffNormal);o.n(l.cliffScale);o.n(l.slopeStart);o.n(l.slopeEnd);o.n(l.splatStrength);o.c(l.cliffTint);o.n(int(l.water));
  o.n(l.waterColor.x);o.n(l.waterColor.y);o.n(l.waterColor.z);o.n(l.waterColor.w);o.n(l.waterOffset);o.n(int(l.waterRenderer));o.n(l.lod);o.n(l.lodRange);o.n(l.smooth);o.n(l.detailScale);
  o.n(l.bevel);o.n(l.wobble);o.n(l.roughness);o.n(l.blendSharpness);o.n(l.macro);o.n(l.detailRange);o.c(l.rockColor);o.n(l.hasRockColor);o.n(l.pbr);o.n(l.packedPbr);o.n(l.pbrRoughness);o.n(l.render);
  auto&c=l.cover;o.t(c.field);o.t(c.iceField);o.c(c.color);o.c(c.iceColor);for(float x:{c.lift,c.slope,c.specular,c.iceSpecular,c.iceTop,c.range,c.iceRange,c.band[0],c.band[1],c.iceBand[0],c.iceBand[1],c.models,l.waterLevelMax})o.n(x);
  o.n(c.iceTopSet);o.n(c.physis);o.n(c.icePhysis);return o.s;}
std::string docMarks(const std::vector<std::string>& docs){
  static Rules* rules=[]{auto*r=(Rules*)calloc(1,sizeof(Rules));new(&r->diggables)std::vector<DiggableDef>;for(char c:{'o','g','x'}){r->diggables.emplace_back();r->diggables.back().ch=c;}return r;}();
  static GameGroundFx* f=(GameGroundFx*)calloc(1,sizeof(GameGroundFx));
  f->rules_=rules;new(&f->terr_)GameGroundFx::TerritoryLook;new(&f->dig_)GameGroundFx::DigLook;new(&f->lane_)GameGroundFx::LaneLook;new(&f->road_)GameGroundFx::RoadLook;new(&f->conc_)GameGroundFx::ConcreteLook;
  f->dig_.kinds.resize(3);
  for(auto&d:docs)f->parseLook(Json::parse(d));
  Out o;auto tx=[&](auto&t){o.t(t.path);o.n(t.scale);o.n(t.strength);};
  {auto&t=f->terr_;o.n(t.on);for(float x:{t.fill,t.border,t.glow,t.transition,t.lift,t.roomFill})o.n(x);o.n(t.pulse);o.n(t.smooth);for(auto&c:t.colors)o.c(c);for(auto&[k,c]:t.rooms){o.t(k);o.c(c);}tx(t.tex);}
  {auto&t=f->dig_;o.n(t.on);o.n(t.height);o.c(t.mark);o.n(t.progress);for(auto&k:t.kinds){o.c(k.rock);o.c(k.vein);o.n(k.style);o.n(k.glow);}}
  {auto&t=f->lane_;o.n(t.on);o.c(t.color);o.c(t.edge);o.n(t.alpha);o.n(t.width);o.n(t.sideLanes);o.n(t.all);tx(t.tex);}
  {auto&t=f->road_;o.n(t.on);o.c(t.color);o.c(t.edge);o.n(t.alpha);o.n(t.width);o.n(t.cobbles);tx(t.tex);}
  {auto&t=f->conc_;o.n(t.on);o.c(t.color);o.c(t.seam);o.n(t.alpha);tx(t.tex);}
  return o.s;}
std::string docWater(const std::vector<std::string>& docs){
  Out o;water::ShoreTypes T;
  try{T=water::loadShoreTypes(Json::parse(docs[0]));}catch(const std::exception&e){return std::string("E1 ")+e.what();}
  o.n(T.cellMeters);
  for(auto&t:T.list){o.t(t.id);o.t(t.name);o.n(int(t.kind));o.n(t.wallHeight);o.t(t.wallSurface);o.t(t.parapet);o.n(t.parapetHeight);o.n(t.postSpacing);o.n(t.promenade);o.t(t.promenadeSurface);o.n(t.stairs);
   for(float x:{t.heightMin,t.heightMax,t.slopeMin,t.slopeMax,t.top,t.widthMin,t.widthMax})o.n(x);o.t(t.rockSurface);o.t(t.topSurface);o.t(t.sandSurface);o.n(t.rubble);o.n(t.foam);o.n(t.surf);o.n(t.builtin);
   for(auto&p:t.props){o.t(p.shape);o.t(p.model);o.n(p.spacing);o.n(p.phase);o.n(p.offset);o.n(p.scale);}for(auto&[k,v]:t.textures){o.t(k);o.t(v);}
   o.s+=water::shoreTypeToJson(t).dump(-1);}
  try{auto n=water::parseNetwork(Json::parse(docs[1]),T);for(auto&b:n.bodies){o.n(b.id);o.n(int(b.kind));for(auto&p:b.points){o.n(p[0]);o.n(p[1]);o.n(p[2]);}o.t(b.side);o.n(b.depth);o.n(b.autoShores);for(auto&s:b.shores){o.n(s.side);o.n(s.from);o.n(s.to);o.t(s.type);o.n(s.generated);}}
   for(auto&[k,v]:n.tiles){o.t(k);o.t(v);}o.s+=water::networkToJson(n).dump(-1);}catch(const std::exception&e){o.s+=std::string("E2 ")+e.what();}
  return o.s;}
std::string docPlanets(const std::vector<std::string>& docs){
  Out o;std::vector<std::string> w;Json j=Json::parse(docs[0]);
  if(docs.size()>1){ // a body's own heights
    Json*b=j.find("world")?j.find("world")->find("bodies"):nullptr; if(b&&b->isArray()&&b->size())b->at(b->size()-1).member("terrain").member("detail").set("blob",Json::string(docs[1]));}
  try{auto p=loadPlanetWorld(j,&w);o.n(p.start);o.t(p.forestManifest.dump(-1));
  for(auto&b:p.bodies){o.t(b.id);o.n(int(b.kind));for(float x:{b.radius,b.seaLevel,b.orbitAltitude,b.orbitRadius,b.period,b.phase,b.atmoHeight,b.floraDensity,b.floraScale,b.roughness,b.craters})o.n(x);o.n(b.faceSize);o.n(b.parent);o.c(b.pos);o.c(b.color);o.n(b.atmosphere);o.c(b.atmoColor);
   o.n(b.style);o.n(b.detailScale);o.n(b.detailK);for(auto x:b.corners)o.n(x);for(auto x:b.flags)o.n(x);for(auto x:b.detail)o.n(x);o.t(encodePlanetDetail(b.detail));}}
  catch(const std::exception&e){return std::string("E ")+e.what();}
  for(auto&x:w)o.t(x);return o.s;}
template<class F>double best(F f,int k){double b=1e9;for(int r=0;r<25;++r){auto a=std::chrono::steady_clock::now();for(int i=0;i<k;++i)f();b=std::min(b,std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count()/k*1e6);}return b;}
}
std::string SIDE(int kind,const std::vector<std::string>& d){return kind==0?docTerrain(d):kind==1?docMarks(d):kind==2?docWater(d):docPlanets(d);}
double SIDET(int kind,const std::vector<std::string>& d){
  if(kind==4){std::vector<Json> j;for(auto&x:d)j.push_back(Json::parse(x));return best([&]{TerrainLook l;for(auto&x:j)applyTerrainLook(l,x);},200);}
  if(kind==5){return best([&]{docMarks(d);},50);}
  if(kind==6){Json a=Json::parse(d[0]),b=Json::parse(d[1]);return best([&]{auto T=water::loadShoreTypes(a);},50);}
  if(kind==7){Json a=Json::parse(d[0]),b=Json::parse(d[1]);auto T=water::loadShoreTypes(a);return best([&]{water::parseNetwork(b,T);},50);}
  if(kind==8){Json a=Json::parse(d[0]),b=Json::parse(d[1]);auto T=water::loadShoreTypes(a);auto n=water::parseNetwork(b,T);return best([&]{water::networkToJson(n);},50);}
  if(kind==9){Json a=Json::parse(d[0]);return best([&]{loadPlanetWorld(a);},2);}
  if(kind==10){std::vector<int16_t> v;std::string e;return best([&]{decodePlanetDetail(d[0],64,4,v,&e);},2);}
  if(kind==11){std::vector<int16_t> v(d[0].size()/2,-77);return best([&]{encodePlanetDetail(v);},2);}
  if(kind==12){Json a=Json::parse(d[0]);return best([&]{parseMaterialRows(a,256,256);},5);}
  if(kind>=20){std::vector<Json> j;for(auto&x:d)j.push_back(Json::parse(x));return best([&]{for(auto&x:j){JsonRows r;r.add(x);}},kind==23?2:100);}
  static volatile int sink;return best([&]{for(int i=0;i<256;++i)sink+=terrainCellKind(uint8_t(i),i%3==0);},50)/256;}
std::string SIDEM(const std::string& d,int w,int h){auto v=parseMaterialRows(Json::parse(d),w,h);std::string o;for(auto x:v)o+=std::to_string(x)+",";for(int i=0;i<256;++i){o+=std::to_string(terrainCellKind(uint8_t(i),false))+std::to_string(terrainCellKind(uint8_t(i),true));}for(int i=-1;i<10;++i)o+=cellKindName(i);return o;}

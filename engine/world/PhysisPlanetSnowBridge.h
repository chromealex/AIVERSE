#pragma once
// Explicit PHYSIS planetary snow host bridge. Canonical Surface owns topology
// and terrain, PHYSIS owns snow water/bulk volume. No planetary weather
// generator, renderer dependency, mutable terrain copy or global XZ lookup.
#include "../physis/PhysisEnvironment.h"
#include "../physis/PhysisAreaSnowpack.h"
#include "engine/spatial/Surface.h"
#include <algorithm>
#include <array>
#include <limits>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

namespace nemi::physis {

struct PlanetSnowKey {
    std::string bodyId;
    int32_t face=0,x=0,y=0;
    bool operator==(const PlanetSnowKey&) const = default;
};
inline bool planetSnowLess(const PlanetSnowKey& a,const PlanetSnowKey& b) {
    return std::tie(a.bodyId,a.face,a.y,a.x)<std::tie(b.bodyId,b.face,b.y,b.x);
}
struct PlanetSnowCell {
    PlanetSnowKey key;
    Real referenceRadius{};
    int32_t faceSize=0;
    AreaSnowColumn column{};
};
struct PlanetSnowpackState {
    SnowpackConfig config{};
    uint64_t lastTick=0,totalAreaCm2=0;
    uint32_t cellCount=0;
};
struct PlanetSnowSeed {
    PlanetSnowKey key;
    SnowColumn initial{};
};
struct PlanetSnowSite {
    PlanetSnowKey key;
    int body=-1,cell=-1;
    Vec3 ground{},up{};
};
struct PlanetSnowWeather {
    PlanetSnowKey key; // must match the requested canonical snow site
    uint64_t climateTick=0;
    Real snowfall{},temperature{},freezingPoint{};
    // Explicit owner-mapped body-local Cartesian metres/sec, not planar
    // PHYSIS X/Z values or orbit/world render coordinates.
    Vec3 wind{};
};
// Optional explicit binding to an already committed PHYSIS atmosphere
// source. Wind is provided in body-local Cartesian axes by the host.
struct PlanetSnowWeatherMapping {
    PlanetSnowKey key;
    Entity climateCell=kNullEntity;
    Vec3 bodyWind{};
};
struct PlanetSnowTransfer {
    Entity donor=kNullEntity,receiver=kNullEntity;
    uint64_t water=0;
};
struct PlanetSnowReceipt {
    uint64_t tick=0,before=0,after=0,accepted=0,rejected=0,melted=0,moved=0;
    std::vector<PlanetSnowTransfer> transfers;
};
struct PlanetSnowSurfaceSample {
    PlanetSnowSite site{};
    SnowSurfaceSample snow{};
    Vec3 snowTop{};
    uint64_t areaCm2=0,water=0,melted=0; // exact volume units, not rounded SWE
};

namespace planet_snow_detail {
inline bool validSurface(const game::Surface& s) {
    if(!s.sphere()||!s.tab||s.W<=0||s.H<=0||s.bodies.empty()||
       s.bodies.size()>size_t(game::Surface::kMaxBodies)||
       int64_t(s.W)*s.H>std::numeric_limits<int32_t>::max())return false;
    const auto n=size_t(s.W)*size_t(s.H);
    if(n>std::numeric_limits<size_t>::max()/8)return false;
    for(size_t i=0;i<s.bodies.size();++i)
        for(size_t j=0;j<i;++j)if(s.bodies[i].id==s.bodies[j].id)return false;
    return s.tab->dir.size()==n&&s.tab->nb.size()==8*n&&
        s.tab->bodyOfRow.size()==size_t(s.H)&&s.tab->cs.size()==s.bodies.size();
}
inline bool resolve(const game::Surface& s,const PlanetSnowKey& key,int& body,int& cell) {
    if(key.bodyId.empty()||key.bodyId.size()>128||key.face<0||key.face>=6)return false;
    body=s.findBody(key.bodyId);
    if(body<0)return false;
    const auto& b=s.bodies[size_t(body)];
    if((b.kind!=game::BodyKind::Planet&&b.kind!=game::BodyKind::Moon)||
       b.radius<=Real{}||b.radius>Real::fromInt(1500)||b.faceSize<=0||
       b.faceSize>s.W||b.faceSize>s.H/6||b.rowBase<0||
       int64_t(b.rowBase)+int64_t(b.faceSize)*6>s.H||
       s.cubeOf(body).faceSize()!=b.faceSize||
       !s.cubeOf(body).validCell(key.face,key.x,key.y))return false;
    const uint64_t side=uint64_t(b.faceSize)+1,cornerCount=6*side*side;
    if(b.cornerBase>s.corners.size()||cornerCount>s.corners.size()-b.cornerBase)return false;
    const auto row=int64_t(b.rowBase)+int64_t(key.face)*b.faceSize+key.y;
    if(row<0||row>=s.H||s.tab->bodyOfRow[size_t(row)]!=body)return false;
    cell=int(row*s.W+key.x);
    return true;
}
// Two chordal triangles on the immutable reference-radius shell (planet_snow.fdg), quantized to
// millimetres and the nearest square centimetre. Not exact curved area or terrain-slope area.
// Stable under soil edits.
uint64_t cellArea(const std::array<Vec3,4>& corners);
inline uint64_t referenceArea(const game::Surface& s,int body,const PlanetSnowKey& key) {
    const auto radius=s.bodies[size_t(body)].radius;
    const auto& cube=s.cubeOf(body);
    const auto point=[&](int dx,int dy){return cube.cornerDir(key.face,key.x+dx,key.y+dy)*radius;};
    return cellArea({point(0,0),point(1,0),point(0,1),point(1,1)});
}
inline bool weatherValid(const PlanetSnowWeather& w,const PlanetSnowKey& key,uint64_t tick) noexcept {
    const auto temp=Real::fromInt(80),wind=Real::fromInt(100);
    return w.key==key&&w.climateTick==tick&&w.snowfall>=Real{}&&w.snowfall<=Real::fromInt(1)&&
        w.temperature>=-temp&&w.temperature<=temp&&w.freezingPoint>=-temp&&w.freezingPoint<=temp&&
        w.wind.x>=-wind&&w.wind.x<=wind&&w.wind.y>=-wind&&w.wind.y<=wind&&w.wind.z>=-wind&&w.wind.z<=wind;
}
struct Work {
    Entity entity=kNullEntity;
    PlanetSnowCell cell{};
    int body=-1,global=-1;
};
inline bool collect(const World& world,const game::Surface& surface,
                    const PlanetSnowpackState& state,std::vector<Work>& out,bool verifyArea) {
    if(!validSurface(surface)||!validSnowpackConfig(state.config)||
       world.resourceConst<SnowpackState>()||!state.cellCount||state.cellCount>snowMaxAreaColumns||
       world.countExisting<PlanetSnowCell>()!=state.cellCount)return false;
    bool valid=true;uint64_t area=0;
    out.reserve(state.cellCount);
    world.eachExistingConst<PlanetSnowCell>([&](Entity e,const PlanetSnowCell& c){
        if(!valid)return;
        Work w;w.entity=e;w.cell=c;
        if(!world.alive(e)||world.has<Surface>(e)||!resolve(surface,c.key,w.body,w.global)||
           c.referenceRadius!=surface.bodies[size_t(w.body)].radius||
           c.faceSize!=surface.bodies[size_t(w.body)].faceSize||
           !validAreaSnowColumn(c.column,state.config)||
           (verifyArea&&referenceArea(surface,w.body,c.key)!=c.column.areaCm2)||
           c.column.areaCm2>snowMaxTotalAreaCm2-area){valid=false;return;}
        area+=c.column.areaCm2;out.push_back(std::move(w));
    });
    if(!valid||area!=state.totalAreaCm2||out.size()!=state.cellCount)return false;
    std::sort(out.begin(),out.end(),[](const Work& a,const Work& b){return planetSnowLess(a.cell.key,b.cell.key);});
    for(size_t i=1;i<out.size();++i)if(out[i-1].cell.key==out[i].cell.key)return false;
    return true;
}
inline PlanetSnowSite siteAt(const game::Surface& s,const Work& w) {
    return {w.cell.key,w.body,w.global,s.cellCenter(w.global),s.cellDir(w.global)};
}
// One tick of all cells, whose weather was looked at already; fills the receipt but for its tick.
// False if a column does not come out sound or the water does not add up.
bool step(const game::Surface& surface,std::vector<Work>& cells,const std::vector<PlanetSnowWeather>& weather,
          const SnowpackConfig& config,PlanetSnowReceipt& receipt);
} // namespace planet_snow_detail

// No position-to-planar-grid projection: a host explicitly associates a
// canonical planet site with a PHYSIS weather source and converts wind.
inline bool readMappedPlanetSnowWeather(const World& world,const PlanetSnowSite& site,
                                       uint64_t tick,const PlanetSnowWeatherMapping& mapping,
                                       PlanetSnowWeather& output) {
    const auto* climate=world.resourceConst<State>();
    const auto* coord=world.tryGetConst<Cell>(mapping.climateCell);
    const auto* air=world.tryGetConst<Atmosphere>(mapping.climateCell);
    if(mapping.key!=site.key||!climate||!coord||!air||climate->tick!=tick||
       climate->settings.width<=0||climate->settings.height<=0||
       uint64_t(climate->settings.width)*uint64_t(climate->settings.height)!=climate->cells.size())return false;
    const auto x=int64_t(coord->x)-climate->settings.originX;
    const auto z=int64_t(coord->z)-climate->settings.originZ;
    if(x<0||z<0||x>=climate->settings.width||z>=climate->settings.height)return false;
    const size_t index=size_t(z)*size_t(climate->settings.width)+size_t(x);
    if(climate->cells[index]!=mapping.climateCell||
       !cellSimulated(world.resourceConst<ActiveChunks>(),climate->settings.width,index))return false;
    const auto* material=world.tryGetConst<SurfaceMaterial>(mapping.climateCell);
    PlanetSnowWeather next;
    next.key=site.key;next.climateTick=tick;next.snowfall=air->snow;next.temperature=air->temperature;
    next.freezingPoint=material?material->simulation.freezingPoint:Real{};
    next.wind=mapping.bodyWind;
    if(!planet_snow_detail::weatherValid(next,site.key,tick))return false;
    output=std::move(next);return true;
}

inline std::optional<uint64_t> planetSnowReferenceArea(const game::Surface& surface,const PlanetSnowKey& key) {
    int b=-1,c=-1;
    if(!planet_snow_detail::validSurface(surface)||!planet_snow_detail::resolve(surface,key,b,c))return {};
    const auto area=planet_snow_detail::referenceArea(surface,b,key);
    if(!area||area>snowMaxAreaCm2)return {};
    return area;
}

// Sparse, explicitly authored coverage. Missing cells and distinct bodies
// are closed boundaries. No assumption that a full planet fits the budget.
// Call during a serialized setup barrier, with no outstanding World refs.
inline bool initializePlanetSnowpack(World& world,const game::Surface& surface,
                                     std::vector<PlanetSnowSeed> seeds,SnowpackConfig config) {
    if(!planet_snow_detail::validSurface(surface)||!validSnowpackConfig(config)||
       world.resourceConst<PlanetSnowpackState>()||world.resourceConst<SnowpackState>()||
       world.countExisting<PlanetSnowCell>()||seeds.empty()||seeds.size()>snowMaxAreaColumns)return false;
    std::sort(seeds.begin(),seeds.end(),[](const auto& a,const auto& b){return planetSnowLess(a.key,b.key);});
    std::vector<PlanetSnowCell> cells;cells.reserve(seeds.size());
    uint64_t totalArea=0;
    for(const auto& seed:seeds){
        if(!cells.empty()&&cells.back().key==seed.key)return false;
        int b=-1,global=-1;
        if(!planet_snow_detail::resolve(surface,seed.key,b,global))return false;
        const auto area=planet_snow_detail::referenceArea(surface,b,seed.key);
        if(!area||area>snowMaxTotalAreaCm2-totalArea)return false;
        const auto& def=surface.bodies[size_t(b)];
        PlanetSnowCell cell;cell.key=seed.key;cell.referenceRadius=def.radius;cell.faceSize=def.faceSize;
        if(!makeAreaSnowColumn(area,seed.initial,config,cell.column))return false;
        totalArea+=area;cells.push_back(std::move(cell));
    }
    World staged=world;
    staged.setAccessAudit(world.accessAudit());
    for(auto& cell:cells)staged.add<PlanetSnowCell>(staged.create(),std::move(cell));
    staged.setResource<PlanetSnowpackState>(PlanetSnowpackState{config,0,totalArea,uint32_t(cells.size())});
    world=std::move(staged);return true;
}

// WeatherProvider(const World&,const PlanetSnowSite&,uint64_t,PlanetSnowWeather&)
// returns bool. It must supply committed same-tick, explicitly body-mapped
// weather and must not mutate any World/host state. No automatic projection
// of the legacy planar PHYSIS atmosphere grid onto a sphere.
template<class WeatherProvider>
inline std::optional<PlanetSnowReceipt> advancePlanetSnowpack(
        World& world,const game::Surface& surface,uint64_t tick,WeatherProvider&& weather) {
    using namespace planet_snow_detail;
    const auto* state=world.resourceConst<PlanetSnowpackState>();
    if(!state||state->lastTick==std::numeric_limits<uint64_t>::max()||tick!=state->lastTick+1)return {};
    std::vector<Work> work;
    if(!collect(world,surface,*state,work,false))return {};
    std::vector<PlanetSnowWeather> seen;seen.reserve(work.size());
    for(const auto& w:work){
        PlanetSnowWeather input;
        if(!weather(static_cast<const World&>(world),siteAt(surface,w),tick,input)||!weatherValid(input,w.cell.key,tick))return {};
        seen.push_back(std::move(input));
    }
    PlanetSnowReceipt receipt;receipt.tick=tick;
    if(!step(surface,work,seen,state->config,receipt))return {};
    World staged=world;
    staged.setAccessAudit(world.accessAudit());
    for(auto& w:work)staged.get<PlanetSnowCell>(w.entity)=std::move(w.cell);
    staged.resource<PlanetSnowpackState>()->lastTick=tick;
    world=std::move(staged);return receipt;
}

// Known cell handle, read only. Surface terrain may have changed since
// setup, but radius/resolution and the reference-area convention may not.
inline bool samplePlanetSnowpack(const World& world,const game::Surface& surface,
                                 Entity entity,PlanetSnowSurfaceSample& output) {
    const auto* state=world.resourceConst<PlanetSnowpackState>();
    const auto* c=world.tryGetConst<PlanetSnowCell>(entity);
    planet_snow_detail::Work w;
    if(!state||!c||world.resourceConst<SnowpackState>()||world.has<Surface>(entity)||
       !planet_snow_detail::validSurface(surface)||
       !planet_snow_detail::resolve(surface,c->key,w.body,w.global)||
       c->referenceRadius!=surface.bodies[size_t(w.body)].radius||
       c->faceSize!=surface.bodies[size_t(w.body)].faceSize||
       !validAreaSnowColumn(c->column,state->config))return false;
    w.cell=*c;
    PlanetSnowSurfaceSample next;
    next.site=planet_snow_detail::siteAt(surface,w);
    const auto& a=c->column;
    next.areaCm2=a.areaCm2;next.water=a.water;next.melted=a.melted;
    next.snow={areaSnowDepth(a.water,a.areaCm2),areaSnowDepth(a.bulk,a.areaCm2),
               areaSnowDensity(a),fromQ16(int64_t(a.melted/a.areaCm2)),state->lastTick,state->lastTick};
    next.snowTop=next.site.ground+next.site.up*next.snow.depth;
    output=std::move(next);return true;
}
} // namespace nemi::physis

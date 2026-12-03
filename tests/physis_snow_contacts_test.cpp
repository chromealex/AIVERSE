#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/physis/PhysisIntegration.h"
#include "engine/physis/PhysisPlanarSnowContacts.h"
#include "engine/physis/PhysisSnowContactFootprint.h"
#include "engine/world/PhysisPlanetSnowContacts.h"
#include "engine/world/TerraWeaveSnowHeightField.h"
#include "engine/world/TerraWeavePlanetSnowTrackField.h"
#include <cassert>
#include <cstdio>
#include <memory>
#include <array>
using namespace aiverse;
using namespace aiverse::physis;

static void planeClimate(World& world,Fixed snowfall,Fixed temp){
    for(auto e:world.resourceConst<State>()->cells){
        auto& a=world.get<Atmosphere>(e);a.snow=snowfall;a.temperature=temp;a.wind={};
    }
    advanceSurface(world,[](const Cell&){return SurfaceParameters{};});
    ++world.resource<State>()->tick;
}
static SnowpackConfig snowConfig(uint32_t hz=1){
    SnowpackConfig c;c.tickRate=hz;c.snowfallMmPerHour=100000;
    c.meltMmPerHourPerC=100000;c.compactMmPerHour=c.driftMmPerHour=0;return c;
}
static void planar(){
    World w;w.enableCowSnapshots();Settings settings;
    settings.originX=-1;settings.width=2;settings.height=1;settings.cellSizeMeters=16;
    initialize(w,settings);
    const auto column=cellAt(w,-1,0),other=cellAt(w,0,0);
    const auto mass=Fixed::fromRatio(1,10);
    w.get<Surface>(column).snowpack=mass;
    initializeSnowpack(w,snowConfig());
    SnowContactConfig c;c.tickRate=1;
    assert(initializePlanarSnowContacts(w,c));
    const auto site=locatePlanarSnowContact(w,{Fixed::fromInt(-8),{},8_fx});
    assert(site&&site->column==column&&site->u==32&&site->v==32);
    const auto area=planarSnowContactArea(*w.resourceConst<State>());
    const auto bin=snowContactBinArea(area,c.subdivisions,31,31);
    SnowContactRectangle rectangle{column,31*1024,31*1024,33*1024,33*1024,uint64_t(c.fullPa)*4*bin/10};
    const auto footprint=rasterizeSnowContactRectangle(rectangle,area,1,c);
    assert(footprint&&footprint->size()==4);
    uint64_t force=0,covered=0;
    for(const auto& l:*footprint){force+=l.normalLoadMilliN;covered+=l.coveredAreaCm2;}
    assert(force==rectangle.normalLoadMilliN&&covered==4*bin);
    auto oversized=rectangle;oversized.u0=oversized.v0=0;oversized.u1=oversized.v1=65536;
    assert(!rasterizeSnowContactRectangle(oversized,area,1,c));
    std::array<Entity,4> slots{};
    for(auto& e:slots){e=w.create();w.add<SnowLoadContact>(e);}
    auto bare=terraweave::freezeSnowHeightField(w);assert(bare);
    const auto oldDepth=w.tryGetConst<SnowpackLayer>(column)->depth;
    assert(publishSnowContactSamples(w,1,slots,*footprint));
    World snapshot=w;
    planeClimate(w,{},Fixed::fromInt(-5));
    assert(!terraweave::freezeSnowHeightField(w)); // contact phase not yet committed
    assert(advancePlanarSnowContacts(w,1));
    const auto* tracks=w.resourceConst<SnowContactState>();
    assert(tracks&&tracks->tracks.size()==4&&tracks->lastTick==1);
    assert(w.tryGetConst<Surface>(column)->snowpack==mass&&w.tryGetConst<Surface>(other)->snowpack==Fixed{});
    assert(w.tryGetConst<SnowpackLayer>(column)->depth<oldDepth);
    auto marked=terraweave::freezeSnowHeightField(w);assert(marked);
    assert(marked->tracks.depressions.size()==4);
    assert(marked->offsetCm(-800,800)<marked->SnowHeightLattice::offsetCm(-800,800));
    assert(!marked->sameGeometry(*bare)&&terraweave::snowHeightDirty(*bare,*marked));
    assert(!advancePlanarSnowContacts(w,1));
    World replay=snapshot;planeClimate(replay,{},Fixed::fromInt(-5));
    assert(advancePlanarSnowContacts(replay,1));
    assert(replay.resourceConst<SnowContactState>()->tracks==tracks->tracks);
    assert(*replay.tryGetConst<SnowpackLayer>(column)==*w.tryGetConst<SnowpackLayer>(column));
    // A future sample rejects the whole contact batch. Stale samples do
    // not apply again; clearing the future sample allows the same tick.
    w.get<SnowLoadContact>(slots[0]).completedTick=3;
    planeClimate(w,{},Fixed::fromInt(-5));
    const auto before=w.tryGetConst<SnowpackLayer>(column)->depth;
    assert(!advancePlanarSnowContacts(w,2));
    assert(w.resourceConst<SnowContactState>()->lastTick==1&&w.tryGetConst<SnowpackLayer>(column)->depth==before);
    w.get<SnowLoadContact>(slots[0])=SnowLoadContact{};
    assert(advancePlanarSnowContacts(w,2));
    assert(w.tryGetConst<SnowpackLayer>(column)->depth==before);
    // Actual accepted fresh snow fills the trace; no separate source of mass.
    assert(publishSnowContactSamples(w,3,slots,{}));
    planeClimate(w,1_fx,Fixed::fromInt(-5));
    const auto afterSnow=w.tryGetConst<Surface>(column)->snowpack;
    assert(afterSnow>mass&&advancePlanarSnowContacts(w,3));
    assert(w.tryGetConst<Surface>(column)->snowpack==afterSnow&&w.resourceConst<SnowContactState>()->tracks.empty());
    planeClimate(w,{},80_fx);
    assert(advancePlanarSnowContacts(w,4)&&w.tryGetConst<Surface>(column)->snowpack==Fixed{});
    assert(w.resourceConst<SnowContactState>()->remainders.empty());
}
static void planetary(){
    game::Surface surface;game::BodyDef planet,moon;
    planet.id="planet";planet.radius=100_fx;planet.faceSize=8;
    moon.id="moon";moon.kind=game::BodyKind::Moon;moon.radius=50_fx;moon.faceSize=8;
    surface.bodies={planet,moon};surface.build();
    World w;auto cfg=snowConfig();cfg.snowfallMmPerHour=0;
    const auto swe=Fixed::fromRatio(1,10);
    const SnowColumn initial{swe,snowDepthFor(swe,cfg.freshDensityPermille)};
    assert(initializePlanetSnowpack(w,surface,{{{"planet",0,3,3},initial},{{"moon",0,3,3},initial}},cfg));
    SnowContactConfig c;c.tickRate=1;
    assert(initializePlanetSnowContacts(w,surface,c));
    const auto point=game::Surface::anchor(0)+surface.facePoint(0,0,Fixed::fromRatio(449,128),Fixed::fromRatio(449,128),false);
    const auto loc=locatePlanetSnowContact(w,surface,"planet",point);
    assert(loc&&!locatePlanetSnowContact(w,surface,"moon",point));
    const auto other=locatePlanetSnowContact(w,surface,"moon",surface.cellCenter(surface.gridCell(1,0,3,3)));
    assert(other&&other->site.column!=loc->site.column);
    const auto before=w.tryGetConst<PlanetSnowCell>(loc->site.column)->column;
    const auto moonBefore=w.tryGetConst<PlanetSnowCell>(other->site.column)->column;
    const auto bin=snowContactBinArea(before.areaCm2,c.subdivisions,loc->site.u,loc->site.v);
    const auto sample=w.create();
    w.add<SnowLoadContact>(sample,SnowLoadContact{loc->site,1,uint64_t(c.fullPa)*bin/10,bin,true});
    const auto weather=[](const World&,const PlanetSnowSite& s,uint64_t tick,PlanetSnowWeather& weather){
        weather.key=s.key;weather.climateTick=tick;weather.temperature=Fixed::fromInt(-5);return true;
    };
    const auto substrate=std::make_shared<const game::Surface>(surface);
    const auto emptyField=terraweave::freezePlanetSnowTrackField(w,substrate);
    assert(emptyField&&emptyField->bodies.empty());
    assert(advancePlanetSnowpack(w,surface,1,weather));
    assert(!terraweave::freezePlanetSnowTrackField(w,substrate));
    assert(advancePlanetSnowContacts(w,surface,1));
    const auto field=terraweave::freezePlanetSnowTrackField(w,substrate);
    assert(field&&field->climateTick==1&&!field->sameGeometry(*emptyField));
    assert(field->bodies.size()==1&&field->bodies.contains("planet"));
    const auto& relief=field->bodies.at("planet");
    assert(relief.depressions.size()==1&&relief.marks.contains({0,3,3}));
    const auto& [key,depth]=*relief.depressions.begin();
    const auto a=Fixed::fromRatio(2*key.x+1,2*relief.subdivisions);
    const auto b=Fixed::fromRatio(2*key.y+1,2*relief.subdivisions);
    assert(field->chart.sample(relief.depressions,relief.faceSize,relief.subdivisions,key.face,a.raw,b.raw)==depth);
    assert(field->residualRaw("planet",key.face,a,b)<0);
    assert(field->residualRaw("moon",key.face,a,b)==0);
    assert(field->snowDepth("planet",key.face,a,b,Fixed{})==Fixed{});
    assert(terraweave::freezePlanetSnowTrackField(w,substrate)->sameGeometry(*field));
    World malformed=w;
    malformed.resource<SnowContactState>()->tracks.front().site.column=sample;
    assert(!terraweave::freezePlanetSnowTrackField(malformed,substrate));
    const auto after=w.tryGetConst<PlanetSnowCell>(loc->site.column)->column;
    assert(after.water==before.water&&after.bulk<before.bulk);
    assert(w.tryGetConst<PlanetSnowCell>(other->site.column)->column==moonBefore);
    assert(samplePlanetSnowTrackRelief(w,surface,"planet",point)>Fixed{});
    assert(samplePlanetSnowTrackRelief(w,surface,"moon",point)==Fixed{});
    assert(w.resourceConst<SnowContactState>()->remainders.empty());
}

class ContactHost final:public GameModule {
public:
    std::string name()const override{return "physis-snow-contact-test";}
    void setup(Simulation& sim,const Json&,const Json&) override{
        InstallOptions options;options.climate.width=options.climate.height=1;
        options.climate.cellSizeMeters=16;options.climate.baseTemperature=Fixed::fromInt(-15);
        options.enableSnowpack=true;options.snowpack=snowConfig(sim.tickRate());
        options.snowpack.snowfallMmPerHour=options.snowpack.meltMmPerHourPerC=0;
        install(sim,options);
        auto& w=sim.world();const auto column=cellAt(w,0,0);
        const auto swe=Fixed::fromRatio(1,10);
        w.get<Surface>(column).snowpack=swe;
        w.get<SnowpackLayer>(column).depth=snowDepthFor(swe,options.snowpack.freshDensityPermille);
        const auto sample=w.create();w.add<SnowLoadContact>(sample);
        sim.addSystem("test.real_contact_fixture",[column,sample](Simulation& s){
            const auto* contacts=s.world().resourceConst<SnowContactState>();
            const auto area=planarSnowContactArea(*s.world().resourceConst<State>());
            const auto bin=snowContactBinArea(area,contacts->config.subdivisions,12,12);
            const uint64_t tick=uint64_t(s.tick())+1;
            const std::array<Entity,1> slots{sample};
            const std::array<SnowLoadContact,1> loads{{{{column,12,12},tick,uint64_t(contacts->config.fullPa)*bin/10,bin,true}}};
            assert(publishSnowContactSamples(s.world(),tick,slots,loads));
        });
        installPlanarSnowContacts(sim);
    }
    void applyCommand(Simulation&,const Command&)override{}
    void hashState(Simulation&,Hasher&)override{}
    int result(Simulation&)override{return 0;}
    bool serializeState(Simulation&,Archive& a)override{return a.ok();}
};
static std::unique_ptr<Simulation> makeSim(){
    SimConfig cfg;cfg.tickRate=60;
    auto sim=std::make_unique<Simulation>(cfg,std::make_unique<ContactHost>());
    sim->setup(Json::object(),Json::object());return sim;
}
static void persistence(){
    auto a=makeSim(),b=makeSim();
    for(int i=0;i<60;++i){a->step();b->step();}
    const auto* tracks=a->world().resourceConst<SnowContactState>();
    assert(tracks&&tracks->lastTick==60&&tracks->tracks.size()==1&&a->checksum()==b->checksum());
    const auto bytes=a->serialize();auto loaded=makeSim();std::string error;
    assert(!bytes.empty()&&loaded->deserialize(bytes,&error)&&loaded->checksum()==a->checksum());
    SimSnapshot snap;loaded->saveState(snap);const auto hash=loaded->checksum();
    a->step();loaded->step();assert(a->checksum()==loaded->checksum());
    loaded->loadState(snap);assert(loaded->checksum()==hash);
    // Valid structural codec but wrong authoritative owner in the track.
    Entity nonColumn=kNullEntity;
    a->world().eachExistingConst<SnowLoadContact>([&](Entity e,const SnowLoadContact&){nonColumn=e;});
    a->world().resource<SnowContactState>()->tracks.front().site.column=nonColumn;
    const auto bad=a->serialize();assert(!bad.empty()&&!loaded->deserialize(bad,&error));
}
int main(){planar();planetary();persistence();std::puts("PHYSIS snow contacts: PASS");}

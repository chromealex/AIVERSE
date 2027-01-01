// NEREID Stage 63: bounded, deterministic, volume-conserving flood routing.
// One equal-area heightfield cell stores a centimetre water column (a
// volume-equivalent for that cell). This is an OPTIONAL extension to NEREID,
// NOT a separate water-body solver or a replacement for WaterBodyComponent.
// The native host seeds initial columns from actual NEREID water footprints,
// maintains ground heights from authoritative TerraWeave, and owns tick order.
#pragma once
#include "NereidFlowObstacles.h"
#include "engine/fledge/Water.h"
#include <bit>
#include <cstring>
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::lib::nereid {

struct WaterFloodCell {
    int32_t x=0,z=0;                  // grid cells, signed
    int32_t groundCm=0;
    uint32_t volumeCm=0;              // 0..100000, equal-area column
    Entity waterBody=kNullEntity;     // originating real NEREID water body
    int32_t flowXcmPerSec=0,flowZcmPerSec=0;
    // Persisted sub-centimetre flux progress through a partially permeable
    // obstruction on this cell's +X / +Z edge, in milli-cm (-999..999).
    // Positive = towards the +X/+Z neighbour, negative = towards this cell.
    // Without it, integer quantization made any permeability<1000 watertight
    // for small heads. Schema "nereid.flood" v2; v1 saves load with 0.
    int16_t carryXMilliCm=0,carryZMilliCm=0;
    constexpr bool operator==(const WaterFloodCell&) const = default;
};
enum class WaterFloodPortKind : uint8_t {
    Inflow=0, Outflow=1
};
struct WaterFloodPort {
    int32_t x=0,z=0;
    WaterFloodPortKind kind=WaterFloodPortKind::Inflow;
    uint32_t maxCmPerTick=0; // 1..5000; equal-area column volume
    Entity waterBody=kNullEntity; // required for inflow, ignored by outflow
    constexpr bool operator==(const WaterFloodPort&) const = default;
};
struct WaterFloodResource {
    uint32_t version=1;
    int32_t gridCm=100;               // equal square cell size
    int64_t originXcm=0,originZcm=0;  // grid origin, includes negative world
    uint64_t revision=0;
    uint64_t wetnessRevision=0;       // new wet/dry cells: auto-bank topology trigger
    uint64_t groundRevision=0;        // TerraWeave soil revision sampled by this grid
    uint32_t lastTick=UINT32_MAX;
    uint64_t externalVolumeCm=0;      // closed, explicitly supplied reservoir
    std::vector<WaterFloodCell> cells; // sorted strictly by x,z
    std::vector<WaterFloodPort> ports; // <=64, stable and explicit
};
struct WaterFloodSettings {
    uint32_t maxFluxCmPerEdge=30;   // <=500 per tick
    uint32_t fluxPermille=1000;     // <=1000, multiplies head gradient
    uint32_t minHeadDifferenceCm=2; // 2..1000, prevents 1cm oscillation
};
struct WaterFloodEdge {
    int32_t fromX=0,fromZ=0,toX=0,toZ=0;
    uint32_t volumeCm=0;
    uint32_t permeabilityPermille=1000;
    bool overtopped=false;         // destination was dry at start of tick
};
struct WaterFloodTick {
    uint64_t totalBeforeCm=0,totalAfterCm=0,movedCm=0;
    uint64_t suppliedCm=0,drainedCm=0;
    uint32_t newlyWetCells=0,newlyDryCells=0;
    std::vector<WaterFloodEdge> edges;  // <=32768 bounded pair evaluations
};

// Resolve permeability for a real NEREID obstruction at the centre of the
// shared edge. The authority samples the same WaterFlowObstructionComponent
// ECS data that locally deflects the ordinary NEREID water current.
using WaterFloodPermeability=std::function<uint32_t(
    Entity waterBody,int64_t edgeXcm,int64_t edgeZcm,
    int32_t waterSurfaceCm)>;

// Index of the cell (x,z) in the strictly sorted cell list, or cells.size().
inline size_t findNereidFloodCell(const WaterFloodResource& r,
                                  int32_t x,int32_t z){
    const auto key=std::pair{x,z};
    const auto it=std::lower_bound(r.cells.begin(),r.cells.end(),key,
        [](const WaterFloodCell& a,const std::pair<int32_t,int32_t>& b){
            return std::pair{a.x,a.z}<b;
        });
    if(it==r.cells.end() || it->x!=x || it->z!=z)return r.cells.size();
    return size_t(it-r.cells.begin());
}

namespace flood_detail {
static_assert(sizeof(WaterFloodCell)==9*sizeof(int32_t) && std::is_trivially_copyable_v<WaterFloodCell> &&
              std::endian::native==std::endian::little);
inline std::vector<int32_t> cells(const WaterFloodResource& r){
    std::vector<int32_t> out(9*r.cells.size());
    if(!out.empty())std::memcpy(out.data(),r.cells.data(),out.size()*sizeof(int32_t));
    return out;
}
inline std::vector<int32_t> ports(const WaterFloodResource& r){
    std::vector<int32_t> out;
    out.reserve(7*r.ports.size());
    for(const auto& p:r.ports)
        out.insert(out.end(),{p.x,p.z,int32_t(p.kind),int32_t(std::min(p.maxCmPerTick,5001u)),
            int32_t(p.waterBody.index),int32_t(p.waterBody.gen),0});
    return out;
}
// What is wrong, in the words of the callers; the constants of flood.fdg.
inline void check(int64_t error){
    switch(error){
        case 0:return;
        case 1:throw std::invalid_argument("NEREID flood configuration/budget");
        case 2:throw std::invalid_argument("NEREID invalid/unsorted flood cell");
        case 3:throw std::invalid_argument("NEREID unknown flood port kind");
        case 4:throw std::invalid_argument("NEREID invalid/duplicate flood boundary port");
        case 5:throw std::invalid_argument("NEREID flood boundary port outside grid");
        case 6:throw std::invalid_argument("NEREID invalid/stale flood tick");
        case 7:throw std::invalid_argument("NEREID flood obstruction permeability");
        case 8:throw std::overflow_error("NEREID external flood reservoir full");
        default:throw std::logic_error("NEREID flood routing did not conserve water");
    }
}
inline fledge::FloodGrid grid(const WaterFloodResource& r,const std::vector<int32_t>& ports){
    if(r.version!=1)check(1);
    return {r.gridCm,r.originXcm,r.originZcm,ports,int64_t(std::min<uint64_t>(r.externalVolumeCm,INT64_MAX))};
}
} // namespace flood_detail

inline void validateNereidFlood(const WaterFloodResource& r){
    const auto ports=flood_detail::ports(r);
    flood_detail::check(fledge::checkFlood(flood_detail::grid(r,ports),flood_detail::cells(r)));
}
// Schema v1 (formatVersion 1) has no flux carries; v2+ (and unversioned
// hashing, formatVersion UINT32_MAX) persists them.
inline bool nereidFloodHasCarries(const Archive& a){
    return a.formatVersion>=2u;
}
inline void io(Archive& a,WaterFloodCell& c){
    a(c.x,c.z,c.groundCm,c.volumeCm,c.waterBody,
      c.flowXcmPerSec,c.flowZcmPerSec);
    if(nereidFloodHasCarries(a))a(c.carryXMilliCm,c.carryZMilliCm);
}
inline void io(Archive& a,WaterFloodPort& p){
    a(p.x,p.z,p.kind,p.maxCmPerTick,p.waterBody);
}
inline void io(Archive& a,WaterFloodResource& r){
    a(r.version,r.gridCm,r.originXcm,r.originZcm,
      r.revision,r.wetnessRevision,r.groundRevision,r.lastTick,
      r.externalVolumeCm);
    // Each cell is exactly 32 persisted bytes (6 int32 fields + Entity),
    // plus two int16 flux carries from schema v2.
    uint32_t n=a.count(r.cells.size(),nereidFloodHasCarries(a)?36:32);
    if(!a.ok() || n>16384u){a.fail();return;}
    if(!a.writing())r.cells.assign(n,{});
    for(auto& c:r.cells)if(a.ok())a(c);
    uint32_t portCount=a.count(r.ports.size(),21);
    if(!a.ok() || portCount>64u){a.fail();return;}
    if(!a.writing())r.ports.assign(portCount,{});
    for(auto& p:r.ports)if(a.ok())a(p);
    if(!a.writing() && a.ok()){
        try{validateNereidFlood(r);}
        catch(const std::exception&){a.fail();}
    }
}
inline void registerNereidFloodPersistence(Simulation& sim){
    // v2 adds per-edge flux carries (WaterFloodCell::carry*MilliCm).
    sim.registerPersistentResource<WaterFloodResource>("nereid.flood",2);
    // The v1 chunk is decoded with formatVersion=1, i.e. without carries.
    sim.registerPersistentResourceMigration<WaterFloodResource>(
        "nereid.flood",1,[](Archive& a,WaterFloodResource& r){io(a,r);});
}

inline WaterFloodTick stepNereidFlood(
        WaterFloodResource& r,uint32_t tick,uint32_t dtMs,
        WaterFloodSettings settings={},
        WaterFloodPermeability obstruction={}) {
    const auto limit=[](uint32_t v){return std::min(v,1u<<20);}; // too much for all of them
    const auto ports=flood_detail::ports(r);
    const auto grid=flood_detail::grid(r,ports);
    auto cells=flood_detail::cells(r);
    if(tick==UINT32_MAX || (r.lastTick!=UINT32_MAX && tick<=r.lastTick)){
        validateNereidFlood(r);
        flood_detail::check(6);
    }
    fledge::FloodReport report{};
    const auto edges=fledge::stepFlood(grid,cells,limit(settings.maxFluxCmPerEdge),limit(settings.fluxPermille),
        limit(settings.minHeadDifferenceCm),limit(dtMs),
        !obstruction?fledge::FloodResistance():[&](int32_t index,int32_t generation,int64_t x,int64_t z,int32_t surface){
            return obstruction(Entity{uint32_t(index),uint32_t(generation)},x,z,surface);
        },report);
    flood_detail::check(report.error);
    const bool changed=report.wet || report.dry;
    const bool ran=report.moved || report.supplied || report.drained;
    if(changed && r.wetnessRevision==UINT64_MAX)
        throw std::overflow_error("NEREID flood wetness revision overflow");
    if(ran && r.revision==UINT64_MAX)
        throw std::overflow_error("NEREID flood revision overflow");
    WaterFloodTick result;
    result.totalBeforeCm=uint64_t(report.before);
    result.totalAfterCm=uint64_t(report.after);
    result.movedCm=uint64_t(report.moved);
    result.suppliedCm=uint64_t(report.supplied);
    result.drainedCm=uint64_t(report.drained);
    result.newlyWetCells=uint32_t(report.wet);
    result.newlyDryCells=uint32_t(report.dry);
    result.edges.reserve(edges.size());
    for(const auto& e:edges)
        result.edges.push_back({e.x,e.z,e.toX,e.toZ,uint32_t(e.water),uint32_t(e.passes),e.dry!=0});
    if(!cells.empty())std::memcpy(static_cast<void*>(r.cells.data()),cells.data(),cells.size()*sizeof(int32_t));
    r.externalVolumeCm=uint64_t(report.store);
    r.lastTick=tick;
    r.wetnessRevision+=changed;
    r.revision+=ran;
    return result;
}

// On a dry riverbank outside the authored footprint, a positive flood
// column creates a WaterSample that still carries the original NEREID
// body identity/kind and its own dynamically accumulated surface height.
// When the sampled authored water surface is already higher, it remains
// authoritative; flood overlays cannot subtract/hide original water.
inline WaterSample applyNereidFloodSample(
        const World& world,const WaterFloodResource* flood,
        Vec3 point,WaterSample base) {
    if(!flood || flood->cells.empty())return base;
    // validateNereidFlood is required at load/structural publication, NOT
    // for every water probe: the resource is immutable during the ECS read.
    if(q16(point.x)>std::numeric_limits<int64_t>::max()/100 ||
       q16(point.x)<std::numeric_limits<int64_t>::min()/100 ||
       q16(point.z)>std::numeric_limits<int64_t>::max()/100 ||
       q16(point.z)<std::numeric_limits<int64_t>::min()/100)
        return base;
    const int64_t px=q16(point.x)*100/kQ16One;
    const int64_t pz=q16(point.z)*100/kQ16One;
    const int64_t gx=px-flood->originXcm,gz=pz-flood->originZcm;
    const auto floorDivide=[](int64_t n,int64_t d){
        int64_t q=n/d;
        if(n%d<0)--q;
        return q;
    };
    const int64_t ix=floorDivide(gx,flood->gridCm);
    const int64_t iz=floorDivide(gz,flood->gridCm);
    if(ix<INT32_MIN || ix>INT32_MAX || iz<INT32_MIN || iz>INT32_MAX)
        return base;
    const auto it=std::lower_bound(flood->cells.begin(),
        flood->cells.end(),std::pair{int32_t(ix),int32_t(iz)},
        [](const WaterFloodCell& a,
           const std::pair<int32_t,int32_t>& b){
            return std::pair{a.x,a.z}<b;
        });
    if(it==flood->cells.end() || it->x!=ix || it->z!=iz ||
       !it->volumeCm || !it->waterBody.valid() ||
       !world.alive(it->waterBody))
        return base;
    const auto* body=world.tryGetConst<WaterBodyComponent>(
        it->waterBody);
    if(!body || !validWaterBody(*body))return base;
    const int64_t surface=int64_t(it->groundCm)+it->volumeCm;
    const Real waterTop=Real::fromRatio(surface,100);
    if(base.found && base.surfaceY>=waterTop)return base;
    base.body=it->waterBody;
    base.kind=body->kind;
    base.surfaceY=waterTop;
    base.bottomY=Real::fromRatio(it->groundCm,100);
    base.priority=body->priority;
    base.flow={Real::fromRatio(it->flowXcmPerSec,100),
               Real{},
               Real::fromRatio(it->flowZcmPerSec,100)};
    base.found=true;
    base.submerged=point.y<waterTop && point.y>=base.bottomY;
    base.depth=fxClamp(waterTop-point.y,Real{},
                       waterTop-base.bottomY);
    return base;
}

// Enabled obstructions bucketed once per flood tick by water body (sorted by
// generation-safe entity id), instead of iterating every ECS obstruction for
// each of up to 32768 edge probes. permeability() is the minimum over the
// matching obstructions, so it is independent of iteration order and equal
// to the former per-call ECS scan.
class NereidFloodObstructionIndex {
public:
    explicit NereidFloodObstructionIndex(const World& read){
        entries_.reserve(read.countExisting<WaterFlowObstructionComponent>());
        read.eachExistingConst<WaterFlowObstructionComponent>(
            [&](Entity id,const WaterFlowObstructionComponent& obs){
                if(!read.alive(id) || !obs.enabled)return;
                entries_.push_back({obs.waterBody.packed(),obs.center,
                    obs.radius,obs.bottomY,obs.topY,
                    obs.permeabilityPermille});
            });
        std::stable_sort(entries_.begin(),entries_.end(),
            [](const Entry& a,const Entry& b){return a.body<b.body;});
    }
    uint32_t permeability(Entity body,int64_t x,int64_t z,
                          int32_t surface)const{
        uint32_t strength=1000u;
        const uint64_t key=body.packed();
        auto it=std::lower_bound(entries_.begin(),entries_.end(),key,
            [](const Entry& e,uint64_t k){return e.body<k;});
        if(it==entries_.end() || it->body!=key)return strength;
        const Real fx=Real::fromRatio(x,100);
        const Real fz=Real::fromRatio(z,100);
        const Real top=Real::fromRatio(surface,100);
        for(;it!=entries_.end() && it->body==key;++it){
            if(it->topY<=top-Real::fromInt(1) ||
               it->bottomY>=top ||
               fxAbs(fx-it->center.x)>=it->radius ||
               fxAbs(fz-it->center.y)>=it->radius)continue;
            strength=std::min(strength,it->permeabilityPermille);
        }
        return strength;
    }
    bool empty()const{return entries_.empty();}
private:
    struct Entry {
        uint64_t body=0;
        Vec2 center{};
        Real radius{},bottomY{},topY{};
        uint32_t permeabilityPermille=1000;
    };
    std::vector<Entry> entries_;
};

inline void addNereidFloodRoutingSystem(
        Simulation& sim,std::string name,
        uint32_t dtMs=16,WaterFloodSettings config={}){
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<WaterBodyComponent, WaterFlowObstructionComponent>()
        .writeResource<WaterFloodResource>(),
        [dtMs,config](Simulation& current){
            World& world=current.world();
            if(const auto* peek=world.resourceConst<WaterFloodResource>();
               !peek || peek->cells.empty())return;
            // Step the resource in place: resource() detaches a COW-shared
            // snapshot, and stepNereidFlood keeps the strong exception
            // guarantee itself, so no second whole-resource copy is needed.
            WaterFloodResource& next=*world.resource<WaterFloodResource>();
            // An inflow whose NEREID water body died or was disabled is
            // skipped for this tick (deterministically, in port order)
            // instead of throwing every tick; the configured ports persist.
            std::vector<WaterFloodPort> configured;
            const auto liveInflow=[&](const WaterFloodPort& port){
                if(port.kind!=WaterFloodPortKind::Inflow)return true;
                const auto* body=world.tryGetConst<WaterBodyComponent>(
                    port.waterBody);
                return world.alive(port.waterBody) && body &&
                       validWaterBody(*body);
            };
            if(!std::all_of(next.ports.begin(),next.ports.end(),
                            liveInflow)){
                configured=next.ports;
                next.ports.erase(std::remove_if(next.ports.begin(),
                    next.ports.end(),[&](const WaterFloodPort& port){
                        return !liveInflow(port);
                    }),next.ports.end());
            }
            // Restore the configured ports on every exit, including a throw.
            struct RestorePorts {
                WaterFloodResource& r;std::vector<WaterFloodPort>& ports;
                ~RestorePorts(){if(!ports.empty())r.ports=std::move(ports);}
            } restore{next,configured};
            // Obstruction lookup is host-independent, based only on the
            // immutable ECS record for the same water tick.
            const NereidFloodObstructionIndex obstructions(world);
            WaterFloodPermeability resistance;
            if(!obstructions.empty())
                resistance=[&obstructions](Entity body,int64_t x,int64_t z,
                                           int32_t surface){
                    return obstructions.permeability(body,x,z,surface);
                };
            (void)stepNereidFlood(next,current.tick(),dtMs,
                                  config,resistance);
        });
}

} // namespace nemi::lib::nereid

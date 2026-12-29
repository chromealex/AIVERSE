#pragma once
// What the ways to keep a tree cost, and whether one is worth it: engine/fledge/route_costs.fdg.
#include "MortonSnapshotPolicy.h"
#include "SpatialPerformanceRouter.h"
#include <array>

namespace nemi::spatial {

// Caller-owned workload identity. Change epoch on device, scene, camera,
// workload, selector settings or timing scope changes. Compare only
// equivalent workloads, not arbitrary samples from different passes.
struct MortonTimingKey {
    uint64_t workload=0,epoch=0;
    uint32_t count=0;
    bool valid()const{return workload&&epoch&&count&&count<=4096;}
    bool operator==(const MortonTimingKey&)const=default;
};

// Legacy baseline is separate from all maintenance routes, which have the numbers of MortonSnapshotRoute.
enum class MortonCostRoute : uint8_t { Legacy, Rebuild, FullRefit, DirtyRefit, Reuse };
inline bool mortonCostRoute(MortonSnapshotRoute route,MortonCostRoute& out) {
    if(route==MortonSnapshotRoute::Refused||route>MortonSnapshotRoute::Reuse)return false;
    out=MortonCostRoute(route);
    return true;
}
struct MortonRouteEstimate {
    double cpuMs=0,gpuMs=0;
    uint64_t frame=0;
    uint32_t samples=0;
};
class MortonMeasuredRoute {
public:
    bool prepare(const MortonTimingKey& key,uint64_t frame);
    void reset(){*this={};}
    bool record(const MortonTimingKey& key,MortonCostRoute route,uint64_t frame,
                double cpuMs,double gpuMs,SpatialMeasurement source);
    MortonRouteEstimate estimate(MortonCostRoute route)const;
    // CPU+GPU is a cost proxy, not frame wall time or FPS. Additionally
    // require neither side to regress more than 5%. Conservative default:
    // no evidence, stale evidence, no admission or no parity => legacy.
    // Diagnostic benchmark exploration remains an explicit host action.
    bool prefer(MortonCostRoute route,bool parity,bool admitted);

    struct Key{uint64_t workload=0,epoch=0,frame=0;uint32_t count=0,liked=0;};
private:
    Key key_{};
    std::array<MortonRouteEstimate,5> estimates_{};
};

} // namespace nemi::spatial

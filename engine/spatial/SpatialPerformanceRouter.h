#pragma once
// Which way to ask about boxes is worth it by measurements: engine/fledge/route_costs.fdg.
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::spatial {

enum class SpatialBackend : uint8_t {
    CpuFlat,CpuHash,CpuHierarchical,CpuBvh2,CpuBvh4,CpuBvh8,
    CpuPresentationFlat,CpuCompact,CpuTemporal,
    GpuFlat,GpuGrid,GpuWide,GpuCompact,GpuMorton,GpuTemporal,
    Count
};
enum class SpatialSemantics : uint8_t { IntegerAabb,FloatAabb,FloatFrustum };
enum class SpatialResidency : uint8_t { Cpu,Gpu,Both };
enum class SpatialMeasurement : uint8_t { CpuWall,PhysicalGpuCompleted,SoftwareGpu };
// No extrapolation across workload classes, devices or scene distributions.
// Caller chooses a stable nonzero workloadClass that separates distributions,
// query selectivity and cache warmth. Counts describe the complete batch.
struct SpatialWorkload {
    uint64_t platform=0,workloadClass=0;
    uint32_t objects=0,changed=0,queries=0;
    SpatialSemantics semantics=SpatialSemantics::FloatAabb;
    SpatialResidency input=SpatialResidency::Cpu,output=SpatialResidency::Cpu;
    bool rebuild=false;
    bool operator==(const SpatialWorkload&)const=default;
    bool valid()const;
};

// Nonoverlapping critical-path phase costs for one complete batch, in us.
// The caller must not sum overlapping CPU and GPU work or use encode time
// as GPU completion time. switchUs is additional one-time transition cost,
// conservatively bounded across the source routes for this workload.
struct SpatialCostSample {
    double buildUs=0,updateUs=0,queryUs=0,compactUs=0,transferUs=0,syncUs=0,switchUs=0;
};
struct SpatialProfile {
    SpatialWorkload workload{};
    uint64_t lastTick=0;
    double recurringUs=0,switchUs=0;
    uint32_t samples=0;
    SpatialBackend backend=SpatialBackend::Count;
};
class SpatialCalibration {
    static constexpr size_t capacity_=128;
    std::vector<SpatialProfile> profiles_;
public:
    void clear(){profiles_.clear();}
    size_t size()const{return profiles_.size();}
    std::span<const SpatialProfile> profiles()const{return profiles_;}
    // Measurements are certified by their producer. Reject software GPU and
    // mismatched clocks; a GPU sample must represent completed physical work.
    bool record(const SpatialWorkload& workload,SpatialBackend backend,
                SpatialMeasurement source,const SpatialCostSample& sample,uint64_t tick,
                uint64_t maxGap=600);
    // Borrowed pointer is valid only until the next calibration mutation.
    const SpatialProfile* find(const SpatialWorkload& w,SpatialBackend b,uint64_t now,
                               uint32_t minimumSamples,uint64_t maxAge)const;
};

// Peak budgets include scratch, retained history, output, overlapping old/new
// allocations during a route switch, and staging/transfer buffers. Costs are
// supplied by the actual resource owner, never inferred from node size alone.
struct SpatialCandidate {
    SpatialBackend backend=SpatialBackend::Count;
    bool supported=false,parityCertified=false,transferSupported=false;
    uint64_t peakCpuBytes=0,peakGpuBytes=0,logicalWork=0;
};
struct SpatialRoutePolicy {
    uint64_t maxCpuBytes=0,maxGpuBytes=0,maxWork=0;
    uint64_t minDwell=30,maxSampleAge=600;
    uint32_t minimumSamples=3,horizon=60;
    double minImprovement=.15;
    bool allowGpu=false,authoritative=false;
    SpatialBackend fallback=SpatialBackend::Count;
};
enum class SpatialRouteReason : uint8_t {
    NoSafeRoute,AuthoritativePinned,Uncalibrated,Dwell,Hysteresis,MeasuredSwitch,MeasuredKeep
};
struct SpatialRouteDecision {
    SpatialBackend backend=SpatialBackend::Count;
    SpatialRouteReason reason=SpatialRouteReason::NoSafeRoute;
    double estimatedUs=0;
    bool valid()const{return backend!=SpatialBackend::Count;}
};

// Pure planning; never changes the active backend. Caller reports current
// only after successful resource publication, and records switch tick then.
// Unknown/expired profiles cannot trigger a switch. No safe fallback means
// refusal, not an unsafe implicit route. Timing never drives lockstep logic.
SpatialRouteDecision chooseSpatialRoute(const SpatialWorkload& w,
        std::span<const SpatialCandidate> candidates,const SpatialCalibration& calibration,
        const SpatialRoutePolicy& policy,SpatialBackend current,uint64_t now,uint64_t lastSwitch);

} // namespace nemi::spatial

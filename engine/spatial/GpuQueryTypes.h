#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace aiverse::spatial {

// GPU presentation bounds in caller-selected local coordinates. Padding lanes
// are ignored. IDs are input indices; the owning scene retains stable IDs.
struct alignas(16) GpuBounds {
    std::array<float,4> lo{}, hi{};
};
enum class QueryMode : uint32_t { Aabb=0, Frustum=1 };
struct alignas(16) GpuQueryParams {
    GpuBounds box{};
    std::array<std::array<float,4>,6> planes{};
    // count, mode, plane count, reserved. Planes face inward.
    std::array<uint32_t,4> info{};
};
struct alignas(16) GpuQueryCounters {
    uint32_t produced=0, invalidBounds=0, reserved0=0, reserved1=0;
};
static_assert(sizeof(GpuBounds)==32 && alignof(GpuBounds)==16);
static_assert(sizeof(GpuQueryParams)==144 && offsetof(GpuQueryParams,info)==128);
static_assert(sizeof(GpuQueryCounters)==16);
inline constexpr uint32_t kMaxGpuQueryEntries=16u*1024u*1024u;
inline constexpr float kGpuCoordinateLimit=1e15f;

inline bool validGpuBounds(const GpuBounds& b) {
    for (size_t i=0;i<3;++i)
        if (!(std::abs(b.lo[i])<=kGpuCoordinateLimit &&
              std::abs(b.hi[i])<=kGpuCoordinateLimit && b.lo[i]<=b.hi[i]))
            return false;
    return true;
}
inline bool validGpuQuery(const GpuQueryParams& p) {
    if (p.info[0]>kMaxGpuQueryEntries || p.info[3]!=0) return false;
    if (p.info[1]==uint32_t(QueryMode::Aabb))
        return p.info[2]==0 && validGpuBounds(p.box);
    if (p.info[1]!=uint32_t(QueryMode::Frustum) ||
        p.info[2]<1 || p.info[2]>6) return false;
    for (uint32_t i=0;i<p.info[2];++i) {
        const auto& plane=p.planes[i];
        for (float v:plane) if (!(std::abs(v)<=kGpuCoordinateLimit)) return false;
        if (plane[0]==0 && plane[1]==0 && plane[2]==0) return false;
    }
    return true;
}

// CPU presentation oracle for a validated query. Invalid input bounds fail
// open and are counted separately; never hide an object on malformed input.
// The frustum test allows rounding margin at the support point.
inline bool gpuQueryVisible(const GpuBounds& b,const GpuQueryParams& p) {
    if (!validGpuBounds(b)) return true;
    if (p.info[1]==uint32_t(QueryMode::Aabb)) {
        for (size_t i=0;i<3;++i)
            if (b.hi[i]<p.box.lo[i] || p.box.hi[i]<b.lo[i]) return false;
        return true;
    }
    for (uint32_t i=0;i<p.info[2];++i) {
        const auto& n=p.planes[i];
        const float x=n[0]*(n[0]>=0?b.hi[0]:b.lo[0]);
        const float y=n[1]*(n[1]>=0?b.hi[1]:b.lo[1]);
        const float z=n[2]*(n[2]>=0?b.hi[2]:b.lo[2]);
        const float margin=(std::abs(x)+std::abs(y)+std::abs(z)+std::abs(n[3]))*2e-6f+1e-6f;
        if (((x+y)+z)+n[3]<-margin) return false;
    }
    return true;
}

} // namespace aiverse::spatial

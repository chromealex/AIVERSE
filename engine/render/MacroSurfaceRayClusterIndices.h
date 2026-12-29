#pragma once
// Exact oriented source-triangle identity for a selected STRATA index range.
// This is CPU provenance, not a visibility or GPU residency certificate.
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>

namespace nemi::render::macro {
inline constexpr uint32_t maxSurfaceRayClusterSourceFaces=2048;
inline constexpr uint32_t maxSurfaceRayClusterSourceCatalogFaces=4096;
inline constexpr uint32_t maxSurfaceRayClusterFaces=128;
inline constexpr uint32_t maxSurfaceRayClusterNodeVisits=1024;
inline constexpr uint32_t maxSurfaceRayClusterCertifiedFaces=4096;
using SurfaceRayIndexTriangle=std::array<uint32_t,3>;
struct SurfaceRayClusterIndexMatch {
    std::array<uint32_t,maxSurfaceRayClusterFaces> sourceFaces{};
    uint32_t count=0;
};
class SurfaceRayClusterIndexLookup {
    struct Entry {SurfaceRayIndexTriangle key{};uint32_t face=0;};
    std::array<Entry,maxSurfaceRayClusterSourceFaces> entries_{};
    uint32_t count_=0;
public:
    bool build(std::span<const SurfaceRayIndexTriangle> source)noexcept;
    bool match(std::span<const uint32_t> indices,SurfaceRayClusterIndexMatch& out)const noexcept;
};
} // namespace nemi::render::macro

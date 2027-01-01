// Conservative, presentation-only hybrid coverage routing for a whole
// clipmap rectangle. Existing terrain/flat/volume/STRATA owners are unchanged.
// A partial tile or uncertified seam is NEVER replaced by this version.
// Decided by engine/fledge/ground_cover.fdg.
#pragma once
#include "engine/render/GeometryClipmapDrawData.h"
#include <algorithm>

namespace nemi::render {

struct GeometryClipmapTileKey {
    int32_t x=0,z=0;
    auto operator<=>(const GeometryClipmapTileKey&)const=default;
};
enum class GeometryClipmapSurfaceKind:uint8_t {
    Unknown, Empty, Heightfield, FlatQuad, ClippedOrVolume, Strata, AuthoredMesh
};
enum class GeometryClipmapSide:uint8_t {West,East,North,South};

// A point on the EXISTING drawn fallback boundary, in absolute centimetres.
// Along = Z for W/E, X for N/S. Actual visual (not collision) heights,
// after the existing mesh's own edge stitching. Strict integer-profile
// certificates are optional; missing/uncertified boundaries fail closed.
struct GeometryClipmapBoundaryPoint {
    int64_t alongCm=0;
    int32_t heightCm=0;
};
struct GeometryClipmapCoverageTile {
    GeometryClipmapTileKey key{};
    GeometryClipmapSurfaceKind kind=GeometryClipmapSurfaceKind::Unknown;
    GeometryClipmapHeightStamp stamp{};
    bool ready=false;
    uint32_t triangles=0,drawCalls=0;
    std::array<std::span<const GeometryClipmapBoundaryPoint>,4> edges{};
};

enum class GeometryClipmapRouteMode:uint8_t {Disabled,Auto,PreferClipmap};
enum class GeometryClipmapRouteReason:uint8_t {
    Selected,Disabled,NoCompleteRoster,StaleHeight,Unaligned,TooManyTiles,
    MissingTile,ProtectedSurface,UnreadyTile,BoundaryMismatch,Cost
};
struct GeometryClipmapRouteSettings {
    GeometryClipmapRouteMode mode=GeometryClipmapRouteMode::Auto;
    uint32_t maxTiles=65536;
    // In Auto both counters must fit the measured fallback draw's geometry
    // envelope; no inferred GPU timings or game-specific thresholds.
    uint32_t maxTrianglePermille=1000;
    uint32_t maxDrawPermille=1000;
};
struct GeometryClipmapCoveragePlan {
    GeometryClipmapHeightWindow window{};
    uint64_t coverageVersion=0;
    int64_t tileSpanCm=0;
    GeometryClipmapRouteReason reason=GeometryClipmapRouteReason::Disabled;
    std::vector<GeometryClipmapTileKey> suppressed;
    uint64_t fallbackTriangles=0,fallbackDrawCalls=0;
    uint64_t clipmapTriangles=0,clipmapDrawCalls=0;
    bool selected()const noexcept{return reason==GeometryClipmapRouteReason::Selected;}
    bool suppresses(GeometryClipmapTileKey key)const {
        return selected()&&std::binary_search(suppressed.begin(),suppressed.end(),key);
    }
};

uint64_t geometryClipmapTriangleCount(const GeometryClipmapPlan& p);
// The height at x and z, cm.
using GeometryClipmapHeightAt=std::function<int64_t(int64_t,int64_t)>;

namespace clipmap_coverage_detail {
constexpr int64_t maxHeightCm=1000000; // same as native Terra collision range
constexpr bool validHeight(int64_t h){return h>=-maxHeightCm&&h<=maxHeightCm;}
bool validProfile(std::span<const GeometryClipmapBoundaryPoint> edge,int64_t lo,int64_t hi);
}

// Check a complete exterior mesh edge against the clipmap's actual outer
// piecewise-linear boundary, including every breakpoint in either profile.
// All terms fit int64 under the validated 1e9 cm world and 1e6 cm height
// limits. Finer collinear subdivisions are allowed; mismatched height,
// missing endpoints, gaps or an omitted kink are rejected.
bool geometryClipmapBoundaryMatches(const GeometryClipmapLevel& outer,
        GeometryClipmapSide side,int64_t lo,int64_t hi,
        std::span<const GeometryClipmapBoundaryPoint> edge,const GeometryClipmapHeightAt& sample);

// The roster must include every occupied OR explicitly empty tile touching
// the full rectangle, including its one-tile exterior collar and corners.
// The same stamp/version must describe actual resident geometry and the
// authoritative sampler. No inferred occupancy from camera visibility.
// A Selected result is a CPU geometry/ownership certificate, not a GPU
// pass-parity certificate. The host still needs a matching live atlas lease
// and exclusive routing of every affected pass before suppressing meshes.
GeometryClipmapCoveragePlan planGeometryClipmapCoverage(
        const GeometryClipmapHeightWindow& window,GeometryClipmapHeightStamp current,
        uint64_t coverageVersion,int64_t tileSpanCm,
        std::span<const GeometryClipmapCoverageTile> roster,const GeometryClipmapHeightAt& sample,
        GeometryClipmapRouteSettings settings={});

} // namespace nemi::render

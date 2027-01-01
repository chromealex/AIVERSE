#pragma once
// CPU diagnostic only: metric chart area inside an unjittered perspective
// frustum. No geometry generation, depth readback or claim of pixel visibility.
#include <array>
#include <cmath>
#include <cstddef>
#include <optional>
#include <span>

namespace nemi::render::macro {
struct EstimatePoint { double x=0,y=0,z=0; };
inline bool estimateFinite(EstimatePoint a){return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}
struct GrainEstimateTriangle {
    std::array<EstimatePoint,3> points{};
    double chartArea=0; // transformed UV area times authored tile metres squared
    double sitesPerChartM2=0;
    bool doubleSided=false;
    std::optional<std::array<double,3>> mixedSitesPerChartM2;
};
struct GrainEstimateView {
    EstimatePoint eye{},right{1,0,0},up{0,1,0},forward{0,0,-1};
    double tanX=1,tanY=1,nearMetres=.001,farMetres=100;
    int width=1,height=1;
};
struct GrainFrustumEstimate {
    bool valid=false;
    double chartAreaM2=0,worldAreaM2=0,expectedSites=0,projectedPixels=0;
    size_t clippedTriangles=0;
    std::optional<size_t> centreTriangle;
    double centreChartMetres=0; // nearest chart on the centre ray, before other geometry
};
GrainFrustumEstimate estimateGrainsInFrustum(std::span<const GrainEstimateTriangle> triangles,const GrainEstimateView& v); // engine/fledge/grain_count.fdg
}

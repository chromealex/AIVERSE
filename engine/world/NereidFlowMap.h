#pragma once
// Bounded, camera-independent PRESENTATION snapshot of canonical NEREID flow.
// No simulation state, GPU handles, saved world, or independent water solver.
// Worked out in Fledge: engine/fledge/flow_map.fdg, FlowMap.cpp.
#include "engine/world/nereid/NereidRiverGrade.h"
#include "engine/world/nereid/NereidVortices.h"
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <vector>

namespace nemi::world {
struct NereidFlowBounds { double minX=0,minZ=0,maxX=0,maxZ=0; };
struct NereidFlowMapOptions {
    double cellMetres=2;
    uint32_t maxDimension=256;
    size_t maxTexels=16384;
    // Infinite water needs an explicit bounded, world-anchored patch.
    std::optional<NereidFlowBounds> infinitePatch;
};
struct NereidFlowMapSource {
    const lib::nereid::WaterBodyComponent& body;
    const lib::nereid::WaterGeometryComponent* geometry=nullptr;
    const lib::nereid::WaterRiverGradeComponent* grade=nullptr;
    const lib::nereid::WaterCurrentFieldComponent* currents=nullptr;
    const lib::nereid::WaterVortexFieldComponent* vortices=nullptr;
    float rapidStrength=0,rapidThreshold=3;
    // Optional existing host confluence/cascade/obstruction resolver. Borrowed
    // synchronously during build; never retained by the resulting snapshot.
    std::function<Vec3(Vec3,Vec3)> resolve;
};
struct NereidFlowMap {
    double minX=0,minZ=0,cellMetres=0;
    uint32_t width=0,height=0;
    // RG: world X/Z metres/sec. B: local rapid intensity. A: valid sample.
    std::vector<render::float4> texels;
    bool empty()const{return width==0||height==0||!std::isfinite(cellMetres)||
        cellMetres<=0||!std::isfinite(minX)||!std::isfinite(minZ)||
        texels.size()!=size_t(width)*height;}
    render::float4 rect(double originX=0,double originZ=0)const {
        if(empty()||!std::isfinite(originX)||!std::isfinite(originZ))return {};
        return {float(minX-originX),float(minZ-originZ),
            float(1/(width*cellMetres)),float(1/(height*cellMetres))};
    }
    // Same clamp + bilinear convention as the native linear GPU sampler.
    render::float4 sample(double x,double z)const;
};

// Nothing for a disabled or bad water, and for an infinite one without a patch.
std::optional<NereidFlowBounds> nereidFlowBounds(
        const NereidFlowMapSource& src,const NereidFlowMapOptions& options);
// The local SURFACE layer, including an inclined river's height.
Vec3 nereidSurfaceCurrentAt(const NereidFlowMapSource& src,Vec3 point);
NereidFlowMap buildNereidFlowMap(const NereidFlowMapSource& src,
        const NereidFlowMapOptions& options={});
} // namespace nemi::world

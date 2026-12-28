// Precise CPU picking for the geometry actually submitted by HTML5 Studio:
// a rotated unit cube scaled to the document proxy half-extents (picking.fdg).
// Unlike world AABBs, this never selects the empty corners of a rotated proxy.
#pragma once
#include "apps/studio-native/StudioDocumentVisuals.h"
#include "apps/editor/fledge/Picking.h"
#include <limits>
#include <string>
#include <vector>

namespace nemi::studio {

inline fledge::Ray studioRay(render::float3 origin,render::float3 direction){
    return {origin.x,origin.y,origin.z,direction.x,direction.y,direction.z};
}

inline float studioRayMesh(render::float3 origin,render::float3 direction,const render::MeshBuilder& geometry){
    if(geometry.indices().empty())return std::numeric_limits<float>::infinity();
    // Shared mesh vertices can round a boundary barycentric weight a few
    // ulps outside the triangle. Include that edge on either incident face.
    constexpr float edgeTolerance=8*std::numeric_limits<float>::epsilon();
    return fledge::rayMesh(studioRay(origin,direction),geometry.vertices(),geometry.indices(),edgeTolerance,1e-7f);
}

struct StudioVisualPick {
    std::string id;
    float distance = std::numeric_limits<float>::infinity();
};

inline fledge::PickBox studioPickBox(const StudioDocumentProxy& proxy) {
    return {proxy.center.x,proxy.center.y,proxy.center.z,proxy.half.x,proxy.half.y,proxy.half.z,proxy.yaw};
}

inline float studioRayProxyBox(const StudioDocumentProxy& proxy,
                              render::float3 origin, render::float3 direction) {
    return fledge::rayBox(studioRay(origin,direction),studioPickBox(proxy));
}

inline StudioVisualPick studioPickVisibleProxy(
    const std::vector<StudioDocumentProxy>& proxies,
    render::float3 origin,render::float3 direction) {
    std::vector<fledge::PickBox> boxes;
    boxes.reserve(proxies.size());
    for (const auto& proxy:proxies) boxes.push_back(studioPickBox(proxy));
    const auto hit=fledge::rayBoxes(studioRay(origin,direction),boxes);
    if (hit.number<0) return {};
    return {proxies[size_t(hit.number)].id,hit.distance};
}

} // namespace nemi::studio

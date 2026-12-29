// Perspective projection policy for local virtual shadow maps. No camera,
// receiver or scene ownership. Coordinates use canonical Y-up UV; target
// orientation is applied only by the RHI sampling adapter. The code is
// engine/fledge/lamp_shadow.fdg.
#pragma once
#include "VirtualShadowLocalPages.h"
#include "Math3D.h"
#include <cmath>

namespace nemi::render {
inline bool localShadowFinite(float3 p){
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
}
struct LocalShadowWorldBounds {
    float3 lo{},hi{};
    bool valid()const{
        return localShadowFinite(lo)&&localShadowFinite(hi)&&
            lo.x<=hi.x&&lo.y<=hi.y&&lo.z<=hi.z;
    }
};
enum class LocalShadowCoverage : uint8_t { Invalid,Outside,Intersects };
struct LocalShadowProjection {
    VirtualShadowMapIdentity map{};
    float3 position{},forward{},up{},right{};
    float nearPlane=0,farPlane=0,halfTangent=0;
    bool valid()const;
    // Same near/far depth mapping for every page, only X/Y crop changes.
    bool matrix(bool zeroToOne,mat4& out)const;
    // Z and W stay bit-identical to the full projection.
    bool pageMatrix(LocalShadowPage page,bool zeroToOne,mat4& out)const;
    bool receiver(float3 world,float2& uv,float& depth01)const;
    // Conservative: Outside only if all corners lie strictly outside a common
    // plane. If the near plane cuts the box, the full map is covered.
    LocalShadowCoverage projectBounds(const LocalShadowWorldBounds& box,LocalShadowBounds& out)const;
};

bool localShadowMakeProjection(VirtualShadowMapIdentity map,float3 position,
        float3 direction,float3 referenceUp,float nearPlane,float farPlane,float halfTangent,
        LocalShadowProjection& out);
bool localShadowSpotProjection(VirtualShadowMapIdentity map,float3 position,
        float3 direction,float cosOuter,float nearPlane,float farPlane,LocalShadowProjection& out);
// Canonical face order +X,-X,+Y,-Y,+Z,-Z. The same basis must be used
// by future receiver shaders; there is no hardware cubemap orientation dependency.
bool localShadowPointProjection(VirtualShadowMapIdentity map,float3 position,
        float nearPlane,float farPlane,LocalShadowProjection& out);
int localShadowPointFace(float3 delta);
// The same map and equal matrices.
bool localShadowSameProjection(const LocalShadowProjection& a,const LocalShadowProjection& b);
} // namespace nemi::render

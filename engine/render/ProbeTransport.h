#pragma once
#include "StaticDiffuseField.h"
namespace nemi::render {
// Offline (lit_probes.fdg) diffuse transport links; no geometry traversal or extra coefficients at runtime.
struct ProbeTransportLink {
    uint32_t receiver=0;
    float3 direction{}, normal{}, albedo{};
    std::array<uint32_t,8> sources{};
    std::array<float,8> weights{};
    int count=0;
};
void appendProbeTransport(std::vector<ProbeTransportLink>& links,const StaticShadowGeometry& geometry,
                          const StaticDiffuseField& field,uint32_t receiver,float3 position,
                          float3 normal,float3 direction,float3 albedo);
void propagateProbeTransport(StaticDiffuseField& field,const std::vector<ProbeTransportLink>& links,int samples,int bounces);
}

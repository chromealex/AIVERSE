#pragma once
#include "Lights.h"
namespace nemi::render {
struct StaticBounceSource {PointLight light;float3 normal;};
// One diffuse bounce (lit_probes.fdg): deterministic equal-solid-angle rays sample illuminated opaque surfaces.
// The finite-radius engine light convention is retained; this is an approximation, not path tracing.
std::vector<StaticBounceSource> bakePointBounce(const StaticShadowGeometry& geometry,
        const std::vector<PointLight>& lights,int samples=16,float radius=5,float strength=1);
StaticDiffuseField bakeDiffuseField(const StaticShadowGeometry& geometry,const std::vector<PointLight>& direct,
        const std::vector<StaticBounceSource>& bounce,float spacing=2);
}

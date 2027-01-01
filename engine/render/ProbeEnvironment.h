#pragma once
#include "StaticDiffuseField.h"
#include "ProbeTransport.h"
namespace nemi::render {
// Offline transport for a fixed sun direction and uniform hemispherical sky (lit_probes.fdg).
// Runtime color/intensity changes only modify uniforms; geometry/direction changes need a rebake.
StaticDiffuseField makeDiffuseVolume(const StaticShadowGeometry& geometry,float3 lo,float3 hi,float spacing);
// Sky irradiance of a surface exactly as the lit shaders show it, for one unit of sky radiance:
// visibility-tested probe sky visibility (clamped first-order SH / hemisphere normalization),
// times the sky half of the shader's hemisphere mix. The ground half is not transported.
float runtimeSkyIrradiance(const StaticShadowGeometry& geometry,const StaticDiffuseField& f,float3 position,float3 n);
// runtimeSky: bounced sky uses runtimeSkyIrradiance at each hit, in the same no-1/pi display
// convention as the sun term, so runtime probe sky radiance equals the linear sky colour. The legacy
// estimator traces sky rays from each hit (physically stricter than the shaders' probe visibility).
void bakeProbeEnvironment(const StaticShadowGeometry& geometry,StaticDiffuseField& f,float3 sunDirection,int samples=32,float distance=50,int bounces=1,bool runtimeSky=false);
}

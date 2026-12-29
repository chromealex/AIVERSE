// Bounded portable HDR lat-long convolution. Renderer owns no asset I/O.
// Bands 0..3 are GGX importance-sampled specular radiance at roughness
// 0, 1/3, 2/3, 1; band 4 is cosine-weighted irradiance / pi.
// Split-sum approximation assumes N=V=R during prefiltering.
#pragma once
#include "HdrTexture.h"
#include <stdexcept>
#include <span>
namespace nemi::render::environment_ibl {
inline constexpr int width=128,height=64,bandWidth=width+2,bandHeight=height+2,bands=5;
inline constexpr float pi=3.14159265358979323846f;
struct Vec {float x=0,y=0,z=0;};
// The code of all this is engine/fledge/sky_bands.fdg.
float halfValue(uint16_t h);
// Deterministic Hammersley sequence (base-2 radical inverse).
float radicalInverse(uint32_t bits);
struct WeightedDirection {Vec direction;float weight=0;};
// GGX NDF importance sample H, alpha=perceptual roughness squared, with V=N=(0,0,1).
WeightedDirection ggxDirection(float roughness,float u,float v);
WeightedDirection diffuseDirection(float u,float v);
inline constexpr int specularSamples=256,diffuseSamples=128;
// Independent split-sum BRDF integral. The LUT is stored below the five
// radiance bands, with a one-texel clamp gutter, to avoid another sampler.
inline constexpr int brdfSize=128,brdfSamples=512;
inline constexpr int radianceHeight=bandHeight*bands,brdfHeight=brdfSize+2,combinedHeight=radianceHeight+brdfHeight;
static_assert(brdfSize+2==bandWidth);
std::array<float,2> integrateBrdf(float ndv,float roughness);
// Cached CPU pixels are independent of project/environment and immutable.
const std::vector<uint16_t>& brdfLut();
// Full-sphere UV domain; box-filter V into a 2:1 lat-long image.
// Lighting uses nonnegative radiance and ignores material alpha.
RadianceImage fromGraphLatLong(int side,std::span<const float> rgba);
RadianceImage convolve(const RadianceImage& source);
// Keep legacy convolve() contract intact for native consumers. Studio opts
// into the extended atlas; older borrowed atlases retain analytic BRDF.
RadianceImage convolveWithBrdf(const RadianceImage& source);
} // namespace nemi::render::environment_ibl

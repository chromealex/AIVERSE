#pragma once
#include <cstdint>
namespace nemi::render::hybrid {
// Per-ray surface input supplied by a spatial material/lighting provider.
// direct.rgb is incident irradiance already visibility weighted.
// albedo.w is provider confidence; emissive is outgoing linear HDR.
struct alignas(16) DdgiSurfaceLighting {
 float albedo[4]{},direct[4]{},emissive[4]{};
};
static_assert(sizeof(DdgiSurfaceLighting)==48);
struct alignas(16) DdgiRadianceUniforms {
 float sky[4]{},ground[4]{};
 uint32_t counts[4]{}; // ray count
};
static_assert(sizeof(DdgiRadianceUniforms)==48);
}

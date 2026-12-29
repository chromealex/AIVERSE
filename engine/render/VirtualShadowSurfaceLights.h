// Explicit alternative direct-light path for ordinary opaque surfaces.
// All submitted lights fit in the packet, or the view uses the ordinary
// light-map path. Never subtract approximate light from an RGBA8 map.
#pragma once
#include "Lights.h"
#include "VirtualShadowLocalSampling.h"
#include <array>
#include <cstring>

namespace nemi::render {
inline constexpr size_t kLocalVsmSurfaceLights=8;
// U6 remains owned by dynamic indirect GI or HDR environment. U7 is
// free only on the ordinary, non-VT, non-MACRO, non-auxiliary model route.
inline constexpr int kLocalVsmModelUniformSlot=7;
inline constexpr int kLocalVsmSurfaceAtlasSlot=25,kLocalVsmSurfaceTableSlot=26,kLocalVsmSurfaceSpotSlot=27;
// Reserve the same non-overlapping high slots for both directional modes.
inline constexpr int kCombinedVsmLocalAtlasSlot=29,kCombinedVsmLocalTableSlot=30,kCombinedVsmLocalSpotSlot=31;
inline constexpr int localVsmSurfaceAtlasSlot(bool combined){return combined?kCombinedVsmLocalAtlasSlot:kLocalVsmSurfaceAtlasSlot;}
inline constexpr int localVsmSurfaceTableSlot(bool combined){return combined?kCombinedVsmLocalTableSlot:kLocalVsmSurfaceTableSlot;}
inline constexpr int localVsmSurfaceSpotSlot(bool combined){return combined?kCombinedVsmLocalSpotSlot:kLocalVsmSurfaceSpotSlot;}
inline constexpr bool localVsmSurfaceSlotsFit(int slots,bool combined){return slots>localVsmSurfaceSpotSlot(combined);}
struct alignas(16) LocalVsmSurfaceLight {
    float4 positionRadius{},energyInner{},directionOuter{};
    float4 control{}; // x conventional spot fallback, y explicit Off
    LocalShadowSampleUniforms map{};
};
static_assert(sizeof(LocalVsmSurfaceLight)==480);
struct alignas(16) LocalVsmSurfaceUniforms {
    mat4 spotVP{};
    float4 spotInfo{}; // scale, offset, flip, texel
    float4 info{}; // count, admitted map lights, reserved
    std::array<LocalVsmSurfaceLight,kLocalVsmSurfaceLights> lights{};
};
static_assert(sizeof(LocalVsmSurfaceUniforms)==3936);
struct LocalVsmSurfacePacket {
    LocalVsmSurfaceUniforms uniforms{};
    gfx::TextureHandle atlas{},table{},spot{};
    uint64_t fence=0;
    bool valid()const{
        return fence&&atlas.valid()&&table.valid()&&spot.valid()&&
            uniforms.info.x>=1&&uniforms.info.x<=kLocalVsmSurfaceLights&&uniforms.info.y>=1&&
            uniforms.info.y<=uniforms.info.x;
    }
};
bool packLocalVsmSurfaceLights(std::span<const PointLight> lights,
        const LocalShadowRasterBank::Binding& b,const LocalShadowProjectionSet& set,
        uint64_t fence,int spotOrdinal,const mat4& spotVP,int spotSize,bool zeroToOne,bool flipY,
        gfx::TextureHandle spotTexture,LocalVsmSurfacePacket& out); // engine/fledge/lamp_choice.fdg
} // namespace nemi::render

// RHI bridge for a host-owned height texture array. It neither owns a Device
// nor allocates/destroys texture resources implicitly. The render host must
// establish exclusive write access (GPU completion and no captured readers)
// and use existing retirement/allocation-budget owners for the actual texture.
#pragma once
#include "engine/render/GeometryClipmapHeightCache.h"
#include "engine/gfx/Gfx.h"

namespace aiverse::render {

inline gfx::TextureDesc geometryClipmapHeightTextureDesc(const GeometryClipmapSettings& settings) {
    validateGeometryClipmapSettings(settings);
    gfx::TextureDesc desc{};
    desc.width=desc.height=int(4*settings.quarterCells+1);
    desc.arrayLayers=int(settings.levels);
    desc.dimension=gfx::TextureDimension::Texture2DArray;
    desc.format=gfx::PixelFormat::R32F;
    desc.filter=gfx::Filter::Nearest;
    desc.mipLevels=1;
    desc.label="GeometryClipmap heights";
    return desc;
}

// Bind a dedicated texture of the requested descriptor to one observer.
// Changing handles/storage requires a new empty window and full upload.
// Never call during an active render pass, with in-flight readers, or with
// a capture that could replay the old atlas later. A failed transfer clears
// publication, so the existing terrain renderer must remain the fallback.
inline bool publishGeometryClipmapHeightTexture(gfx::Device& device,
        gfx::TextureHandle texture,const GeometryClipmapSettings& settings,
        GeometryClipmapHeightPages& pages,const GeometryClipmapHeightBatch& batch,
        std::optional<GeometryClipmapHeightWindow>& window,
        bool exclusiveWriteAccess) {
    if(!exclusiveWriteAccess || !texture.valid() ||
       !device.supportsTextureDimension(gfx::TextureDimension::Texture2DArray))
        return false;
    validateGeometryClipmapSettings(settings);
    if(batch.after.plan.quarterCells!=settings.quarterCells ||
       batch.after.plan.count!=settings.levels ||
       batch.after.plan.levels[0].spacingCm!=settings.baseSpacingCm)
        return false;
    gfx::TextureInfo info{};
    const auto desc=geometryClipmapHeightTextureDesc(settings);
    if(!device.textureInfo(texture,info) || info.width!=desc.width ||
       info.height!=desc.height || info.format!=desc.format)
        return false; // no silent fallback to another texture format
    return publishGeometryClipmapHeights(pages,batch,window,
        [&](const GeometryClipmapHeightUpload& r,std::span<const float> texels) {
            gfx::TextureUploadDesc upload{};
            upload.arrayLayer=int(r.layer);
            upload.x=int(r.x);upload.y=int(r.z);
            upload.width=int(r.width);upload.height=int(r.height);
            upload.rowPitchBytes=int(r.width*sizeof(float));
            upload.slicePitchBytes=int(texels.size_bytes());
            upload.data=texels.data();
            return device.updateTextureRegion(texture,upload);
        });
}

} // namespace aiverse::render

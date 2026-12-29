// Portable Radiance RGBE (.hdr) decoder and native HDR texture uploader.
// Header-only so native game projects can import HDR images without linking
// the editor or changing deterministic ECS state.
#pragma once
#include "engine/gfx/Gfx.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::render {

struct RadianceImage {
    int width = 0, height = 0;
    // Linear RGBA16F pixels, four IEEE-754 binary16 values per pixel.
    std::vector<uint16_t> rgba16f;
};

// The code of all this is engine/fledge/radiance.fdg.
namespace hdr_detail {
// Positive, finite RGBE radiance -> IEEE binary16, saturating above 65504.
// No alpha channel in RGBE; the importer writes alpha=1 exactly (0x3c00).
uint16_t toHalf(float value);
} // namespace hdr_detail

// Supports modern Radiance 32-bit_rle_rgbe, including new per-channel scanline
// RLE and simple interleaved RGBE scanlines. The old (1,1,1,N) repeat marker
// and XY-major rotations are explicitly unsupported rather than misdecoded.
// Resolution signs preserve -Y/+Y and +X/-X orientation. Radiance pixel values
// are interpreted as linear radiance; EXPOSURE/GAMMA header tags are not
// baked into texels (callers may apply scene exposure themselves).
bool parseRadianceHdr(std::string_view bytes, RadianceImage& out, std::string& error, size_t maxDecodedBytes=size_t(512)<<20);

// CPU pixels are consumed synchronously by the RHI allocation/upload call.
// Caller owns the resulting TextureHandle. Unlike RGBA8, HDR radiance stays
// linear and is never sRGB-decoded or silently tonemapped.
inline gfx::TextureHandle uploadRadianceHdr(gfx::Device& device,
                                             const RadianceImage& source,
                                             std::string& error) {
    error.clear();
    if (source.width < 1 || source.height < 1 ||
        source.rgba16f.size() != size_t(source.width) * size_t(source.height) * 4u) {
        error = "HDR: invalid decoded pixel buffer";
        return {};
    }
    if (!device.supports(gfx::PixelFormat::RGBA16F)) {
        error = "HDR: GPU does not support RGBA16F sampling";
        return {};
    }
    gfx::TextureDesc desc;
    desc.width = source.width;
    desc.height = source.height;
    desc.format = gfx::PixelFormat::RGBA16F;
    desc.data = source.rgba16f.data();
    desc.filter = gfx::Filter::Linear;
    gfx::TextureHandle texture = device.createTexture(desc);
    if (!texture.valid()) {
        error = device.lastError();
        if (error.empty()) error = "HDR: RGBA16F GPU allocation failed";
    }
    return texture;
}

// Convenience path for user-provided .hdr bytes. Decode only once, then
// upload; the decoded CPU scratch is released on return. Neither stage
// submits asynchronous GPU jobs or retains a dangling source pointer.
inline gfx::TextureHandle loadRadianceHdr(gfx::Device& device,
                                          std::string_view encoded,
                                          std::string& error) {
    RadianceImage source;
    if (!parseRadianceHdr(encoded, source, error)) return {};
    return uploadRadianceHdr(device, source, error);
}

} // namespace nemi::render

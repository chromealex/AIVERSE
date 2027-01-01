// Narrow, bounds-checked OpenEXR scanline importer for native Nemi games.
// Supports single-part, untiled, uncompressed scanlines with HALF/FLOAT
// R/G/B[/A] channels; rejects unsupported EXR compression and multipart data.
// Other channels are retained only for scanline offset calculation and ignored.
// No external EXR dependency and no changes to ECS/save/replication.
#pragma once
#include "HdrTexture.h"

#include <string>
#include <string_view>

namespace nemi::render {

// The code of all this is engine/fledge/exr.fdg.
namespace exr_detail {
uint16_t signedHalf(float value);
} // namespace exr_detail

bool parseOpenExr(std::string_view bytes, RadianceImage& out, std::string& error, size_t maxDecodedBytes=size_t(512)<<20);

// All decoded texels are linear. No implicit exposure, chromaticity
// conversion or tone mapping; caller owns the GPU texture.
inline gfx::TextureHandle loadOpenExr(gfx::Device& device,
                                      std::string_view encoded,
                                      std::string& error) {
    RadianceImage image;
    if (!parseOpenExr(encoded,image,error)) return {};
    return uploadRadianceHdr(device,image,error);
}

} // namespace nemi::render

#include "BrandingOps.h"
#include "PrismaOps.h"
#include "engine/data/Base64.h"
#include "engine/data/PngWriter.h"

namespace nemi::editor {

std::string base64Encode(const std::string& in) { return data::base64Encode(in); }

std::string encodePngRgba(int w, int h, const std::vector<uint8_t>& rgba) {
    const auto png = data::pngEncodeRgba8Stored(uint32_t(w), uint32_t(h), rgba);
    return {png.begin(), png.end()};
}

} // namespace nemi::editor

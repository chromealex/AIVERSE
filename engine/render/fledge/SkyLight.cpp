// Calls radiance.fdg and sky_bands.fdg for HdrTexture.h and EnvironmentIbl.h.
#include "engine/fledge/Call.h"
#include "engine/render/EnvironmentIbl.h"
#include <limits>

namespace nemi::render {
using namespace fledge::detail;

static fl_arr_u16 numbers(const std::vector<uint16_t>& from) { return {const_cast<uint16_t*>(from.data()), int64_t(from.size())}; }

uint16_t hdr_detail::toHalf(float value) { return uint16_t(nemi_fdg_half_from(value)); }

bool parseRadianceHdr(std::string_view bytes, RadianceImage& out, std::string& error, size_t maxDecodedBytes) {
    out = {};
    error.clear();
    const SmallMemory memory;
    const fl_str file = given(bytes);
    const fl_arr_u8 all{reinterpret_cast<uint8_t*>(const_cast<char*>(file.ptr)), file.len};
    const HdrHead head = nemi_fdg_hdr_head(all, int64_t(std::min<uint64_t>(maxDecodedBytes, uint64_t(1) << 40)));
    HdrFault fault = head.fault;
    if (!fault) {
        out.width = head.width, out.height = head.height;
        out.rgba16f.resize(size_t(head.width) * size_t(head.height) * 4);
        fault = nemi_fdg_hdr_points(all, head, numbers(out.rgba16f));
    }
    if (!fault) return true;
    out = {};
    error = text(nemi_fdg_hdr_fault(fault));
    return false;
}

namespace environment_ibl {

float halfValue(uint16_t h) { return nemi_fdg_half_to(h); }
float radicalInverse(uint32_t bits) { return nemi_fdg_sky_even(int32_t(bits)); }

static WeightedDirection taken(const SkyTry& t) { return {{t.way.x, t.way.y, t.way.z}, t.weight}; }
WeightedDirection ggxDirection(float roughness, float u, float v) { return taken(nemi_fdg_sky_rough_way(roughness, u, v)); }
WeightedDirection diffuseDirection(float u, float v) { return taken(nemi_fdg_sky_dull_way(u, v)); }

std::array<float, 2> integrateBrdf(float ndv, float roughness) {
    const SmallMemory memory;
    const ThrownBack t = nemi_fdg_sky_thrown(ndv, roughness);
    return {t.scale, t.add};
}

const std::vector<uint16_t>& brdfLut() {
    static const std::vector<uint16_t> table = [] {
        const ThreadMemory memory;
        std::vector<uint16_t> out(size_t(bandWidth) * brdfHeight * 4);
        nemi_fdg_sky_table(numbers(out));
        return out;
    }();
    return table;
}

RadianceImage fromGraphLatLong(int side, std::span<const float> rgba) {
    if (!nemi_fdg_sky_good_square(side, int64_t(rgba.size()))) throw std::invalid_argument("Invalid square HDR graph environment");
    RadianceImage out{side, side / 2, std::vector<uint16_t>(size_t(side) * size_t(side / 2) * 4)};
    if (!nemi_fdg_sky_from_square(side, {const_cast<float*>(rgba.data()), int64_t(rgba.size())}, numbers(out.rgba16f)))
        throw std::invalid_argument("Invalid HDR environment radiance");
    return out;
}

RadianceImage convolve(const RadianceImage& source) {
    if (!nemi_fdg_sky_good(source.width, source.height, int64_t(source.rgba16f.size())))
        throw std::invalid_argument("HDR environment must be a bounded 2:1 lat-long image");
    const ThreadMemory memory;
    RadianceImage out{bandWidth, radianceHeight, std::vector<uint16_t>(size_t(bandWidth) * radianceHeight * 4)};
    nemi_fdg_sky_spread(numbers(source.rgba16f), source.width, source.height, numbers(out.rgba16f));
    return out;
}

RadianceImage convolveWithBrdf(const RadianceImage& source) {
    RadianceImage atlas = convolve(source);
    const auto& table = brdfLut();
    atlas.rgba16f.insert(atlas.rgba16f.end(), table.begin(), table.end());
    atlas.height = combinedHeight;
    return atlas;
}

} // namespace environment_ibl
} // namespace nemi::render

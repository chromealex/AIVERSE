// Calls exr.fdg and radiance.fdg for ExrTexture.h and CameraExr.h.
#include "engine/fledge/Call.h"
#include "engine/render/CameraExr.h"
#include "engine/render/ExrTexture.h"
#include <cmath>
#include <cstring>
#include <fstream>

namespace nemi::render {
using namespace fledge::detail;

uint16_t exr_detail::signedHalf(float value) { return uint16_t((std::signbit(value) ? 0x8000 : 0) | nemi_fdg_half_from(std::fabs(value))); }

bool parseOpenExr(std::string_view bytes, RadianceImage& out, std::string& error, size_t maxDecodedBytes) {
    out = {};
    error.clear();
    const ThreadMemory memory;
    const fl_str file = given(bytes);
    const fl_arr_u8 all{reinterpret_cast<uint8_t*>(const_cast<char*>(file.ptr)), file.len};
    const int64_t most = int64_t(std::min<uint64_t>(maxDecodedBytes, uint64_t(1) << 40));
    ExrSize size;
    int32_t points = 0;
    if (!nemi_fdg_exr_size(all, most, &size)) {
        out.width = size.width, out.height = size.height;
        out.rgba16f.resize(size_t(size.width) * size_t(size.height) * 4);
        if (!nemi_fdg_exr_points(all, most, {out.rgba16f.data(), int64_t(out.rgba16f.size())}, &points)) return true;
    }
    error = nemi_fdg_error();
    out = {};
    return false;
}

uint16_t cameraFloatToHalf(float value) { return uint16_t(nemi_fdg_half_close(value)); }
float cameraHalfToFloat(uint16_t h) { return nemi_fdg_half_open(h); }

static bool good(int width, int height, size_t numbers) {
    return width > 0 && height > 0 && width <= 16384 && height <= 16384 && numbers == size_t(width) * size_t(height) * 4;
}

bool cameraEncodeExrHalf(int width, int height, std::span<const uint16_t> rgbaHalf, std::vector<uint8_t>& output) {
    if (!good(width, height, rgbaHalf.size())) return false;
    const size_t size = size_t(nemi_fdg_exr_file_size(width, height));
    if (size > kMost) return false;
    std::vector<uint8_t> file(size);
    nemi_fdg_exr_write({const_cast<uint16_t*>(rgbaHalf.data()), int64_t(rgbaHalf.size())}, width, height, {file.data(), int64_t(file.size())});
    output = std::move(file);
    return true;
}

bool cameraEncodeExrFloat(int width, int height, std::span<const float> rgba, std::vector<uint8_t>& output) {
    if (!good(width, height, rgba.size())) return false;
    std::vector<uint16_t> half(rgba.size());
    nemi_fdg_half_close_all({const_cast<float*>(rgba.data()), int64_t(rgba.size())}, {half.data(), int64_t(half.size())});
    return cameraEncodeExrHalf(width, height, half, output);
}

bool cameraWriteExrRgba16F(const std::string& path, int width, int height, std::span<const uint8_t> bytes) {
    if (bytes.size() % 2 || !good(width, height, bytes.size() / 2)) return false;
    std::vector<uint16_t> half(bytes.size() / 2);
    std::memcpy(half.data(), bytes.data(), bytes.size());
    std::vector<uint8_t> file;
    if (!cameraEncodeExrHalf(width, height, half, file)) return false;
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(file.data()), std::streamsize(file.size()));
    return bool(out);
}
} // namespace nemi::render

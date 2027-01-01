// PNG writer without compression: RGBA8, top-down rows, filter None, zlib stream of stored DEFLATE blocks. The one copy
// for the engine: engine/fledge/digests.fdg. Callers keep their own size limits and error style.
// No GPU twin (outside the GPU-twin rule): file encoding (I/O).
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::data {

// The whole file. width, height > 0 and rgba.size() == width * height * 4 are the caller's checks. Empty from 2 GB on.
std::vector<uint8_t> pngEncodeRgba8Stored(uint32_t width, uint32_t height, std::span<const uint8_t> rgba);

} // namespace nemi::data

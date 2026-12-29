// Smaller copies of pictures with holes, leaves for one, for drawing only: as large a part of each copy passes the test of alpha as of the
// picture, and colours are mixed as light and by their alpha, so that holes leave no dark rim. The code is engine/fledge/image_upload.fdg.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render {
struct AlphaCoverageMip {
    int width = 0, height = 0;
    std::vector<uint8_t> rgba;
};
// How large a part of the pixels has at least this alpha.
double alphaTestCoverage(std::span<const uint8_t> rgba, uint8_t threshold);
// All copies below the picture itself. False for a picture that is too large (4096 a side, 4 million pixels) or not whole, and for no threshold.
bool buildAlphaCoverageMips(int width, int height, std::span<const uint8_t> source, uint8_t threshold, std::vector<AlphaCoverageMip>& levels);
} // namespace nemi::render

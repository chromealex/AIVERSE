// Calls image_upload.fdg for AlphaCoverageMips.h and ktx2_check.fdg for Ktx2Transcode.h.
#include "engine/fledge/Call.h"
#include "engine/render/AlphaCoverageMips.h"
#include "engine/render/Ktx2Transcode.h"
#include <algorithm>

namespace nemi::render {
using namespace fledge::detail;

double alphaTestCoverage(std::span<const uint8_t> rgba, uint8_t threshold) {
    if (rgba.empty() || rgba.size() % 4) return 0;
    size_t covered = 0;
    for (size_t i = 3; i < rgba.size(); i += 4) covered += rgba[i] >= threshold;
    return double(covered) / double(rgba.size() / 4);
}

bool buildAlphaCoverageMips(int width, int height, std::span<const uint8_t> source, uint8_t threshold, std::vector<AlphaCoverageMip>& levels) {
    levels.clear();
    PictureFacts f{};
    f.bytes = int64_t(source.size()), f.width = width, f.height = height, f.threshold = threshold;
    if (!nemi_fdg_picture_covered(f)) return false;
    std::vector<uint8_t> all(size_t(nemi_fdg_picture_below(width, height, 4)));
    {
        const ThreadMemory memory;
        nemi_fdg_picture_cover(items(source), width, height, threshold, items(std::span(all)));
    }
    for (auto at = all.begin(); at != all.end();) {
        width = std::max(1, width / 2), height = std::max(1, height / 2);
        const auto end = at + ptrdiff_t(width) * height * 4;
        levels.push_back({width, height, {at, end}});
        at = end;
    }
    return true;
}

bool inspectKtx2(std::string_view file, Ktx2Head& out, std::string& error) {
    const ThreadMemory memory;
    Ktx2Source s{};
    if (nemi_fdg_ktx2_inspect({reinterpret_cast<uint8_t*>(const_cast<char*>(file.data())), int64_t(file.size())}, &s)) return error = nemi_fdg_error(), false;
    out = {s.width, s.height, s.depth, s.layers, s.faces, s.levels, s.line, s.volume, s.basis};
    return true;
}

bool validateTranscodedImage(const CompressedImage& image, std::string& error) {
    std::vector<int64_t> sizes;
    for (const auto& level : image.levels) sizes.push_back(int64_t(level.size()));
    const bool known = image.format <= BlockFormat::BC6H_SFloat;
    const ThreadMemory memory;
    const Ktx2Source s{image.width, image.height, image.depth, image.arrayLayers, image.faces, int(sizes.size()), image.oneDimensional, image.threeDimensional, false};
    if (nemi_fdg_ktx2_check(s, known ? Format(image.format) : Format(0), known, items(std::span(sizes)))) return error = nemi_fdg_error(), false;
    error.clear();
    return true;
}
} // namespace nemi::render

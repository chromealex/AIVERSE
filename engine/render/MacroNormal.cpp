// Calls engine/fledge/macro_relief.fdg.
#include "MacroNormal.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <utility>

namespace nemi::render::macro {
using namespace fledge::detail;
static_assert(sizeof(float3) == 3 * sizeof(float));

bool buildNormalHeightTile(const NormalTileInput& in, NormalHeightTile& out, std::string* error) {
    const ThreadMemory memory;
    NormalHeightTile next;
    next.width = in.width;
    next.height = in.height;
    // A tile that is too large is refused before anything is written.
    const size_t n = in.width <= maxNormalTileSide && in.height <= maxNormalTileSide ? size_t(in.width) * in.height : 0;
    next.heights.resize(n);
    next.normals.resize(n);
    const ReliefTile tile{.tolerance = in.relativeTolerance,
                          .width = int32_t(std::min(in.width, maxNormalTileSide + 1)),
                          .height = int32_t(std::min(in.height, maxNormalTileSide + 1)),
                          .metres = {in.tileMetresU, in.tileMetresV},
                          .bound = in.maxDisplacementMetres,
                          .scale = in.normalScale,
                          .iterations = int32_t(std::min(in.maxIterations, 65536u)),
                          .flat = in.normalXY};
    double numbers[3]{};
    if (nemi_fdg_relief_make(items(in.normalRgba), items(in.heightRgba), tile, view(next.heights),
                             {n ? &next.normals[0].x : nullptr, int64_t(n * 3)}, {numbers, 3})) {
        if (error) *error = nemi_fdg_error();
        return false;
    }
    next.iterations = uint32_t(numbers[0]);
    next.relativeResidual = numbers[1];
    next.appliedHeightScale = float(numbers[2]);
    next.explicitHeight = !in.heightRgba.empty();
    out = std::move(next);
    if (error) error->clear();
    return true;
}

bool sampleNormalHeight(const NormalHeightTile& tile, float2 uv, ReliefSample& out) {
    float made[4];
    if (tile.width > maxNormalTileSide || tile.height > maxNormalTileSide || tile.normals.empty() ||
        !nemi_fdg_relief_sample(view(tile.heights), {const_cast<float*>(&tile.normals[0].x), int64_t(tile.normals.size() * 3)},
                                int32_t(tile.width), int32_t(tile.height), uv.x, uv.y, {made, 4}))
        return false;
    out = {made[0], {made[1], made[2], made[3]}};
    return true;
}

} // namespace nemi::render::macro

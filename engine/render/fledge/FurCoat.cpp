#include "FurCoat.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(FurTufts) == sizeof(::FurTufts) && sizeof(FurTile) == sizeof(::FurTile) && sizeof(render::ModelVertex) == sizeof(DraftVertex));

static FurSample sample(const FurSpot& s) { return {s.tone, s.covered, s.across, s.along}; }

FurSample furSpot(const FurTile& tile, float x, float y) {
    const SmallMemory memory;
    return sample(nemi_fdg_fur_spot(value(tile), x, y));
}

FurSample furPixel(const FurTile& tile, uint32_t index) {
    const SmallMemory memory;
    return sample(nemi_fdg_fur_pixel(value(tile), int32_t(index)));
}

void paintFur(const FurTile& tile, float gain, float relief, size_t first, size_t count, std::span<uint8_t> colours, std::span<uint8_t> normals) {
    const ThreadMemory memory;
    nemi_fdg_fur_paint(value(tile), gain, relief, int32_t(first), int32_t(count), items(colours), items(normals));
}

render::float2 dressFur(const FurTufts& tufts, std::span<render::ModelVertex> vertices) {
    const ThreadMemory memory;
    const vec2 span = nemi_fdg_fur_dress(value(tufts), items(vertices));
    return {span.x, span.y};
}

bool growFur(const FurTufts& tufts, render::float2 span, std::span<const uint32_t> chosen, std::vector<render::ModelVertex>& vertices,
             std::vector<uint32_t>& indices, size_t mostVertices, size_t mostIndices) {
    std::vector<render::ModelVertex> points(mostVertices);
    std::vector<uint32_t> corners(mostIndices);
    int32_t made[2]{};
    {
        const ThreadMemory memory;
        if (!nemi_fdg_fur_grow(value(tufts), {span.x, span.y}, items(std::span(vertices)), view(indices), items(chosen), items(std::span(points)),
                view(corners), {made, 2})) return false;
    }
    vertices.insert(vertices.end(), points.begin(), points.begin() + made[0]);
    indices.insert(indices.end(), corners.begin(), corners.begin() + made[1]);
    return true;
}

} // namespace nemi::fledge

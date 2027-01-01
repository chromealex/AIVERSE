#pragma once
// For the .cpp files that call cast_rows.fdg.
#include "engine/render/LumaGpuAlphaPacket.h"
#include "engine/render/fledge/LitScene.h"

namespace nemi::render {
// What Fledge gets of the triangles that are not plain and of the pictures on them. It borrows the bytes of the pictures.
struct CastRows {
    std::vector<CastCover> covers;
    std::vector<CastPicture> pictures;
    std::vector<CastLevel> levels;
    std::vector<std::span<const uint8_t>> bytes; // of each level, then of each relief
    std::vector<CastRelief> reliefs;
    int64_t pictureBytes = -1; // below 0: something is not valid

    CastRows(std::span<const GiCpuAlphaTriangle> coverage, std::span<const std::shared_ptr<const GiCpuAlphaImage>> images, size_t reliefSources);
    void add(const macro::RayReliefSource& source, bool wide = false, std::span<const uint8_t> heights = {});
    CastUp charts(std::span<const GiGpuBvhTri> triangles, bool whole) const;
    // The nodes that carry it to the card. None if there would be more than `most`.
    std::optional<std::vector<GiGpuBvhNode>> nodes(uint32_t magic, size_t triangles, size_t most) const;
};
} // namespace nemi::render

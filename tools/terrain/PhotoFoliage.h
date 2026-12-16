#pragma once

#include <filesystem>
#include <string>

namespace aiverse::terrain_export {

// Host-only bake. No project, device or network access. The caller owns publication.
struct PhotoFoliageSettings {
    int heightCm = 70;
    int threshold = 48; // RGB distance for an opaque photo
};

struct PhotoFoliagePack {
    std::string glb;
    std::string wind;
    std::string catalog;
};

PhotoFoliagePack bakePhotoFoliage(const std::string& encodedImage, PhotoFoliageSettings settings = {});
void exportPhotoFoliage(const std::filesystem::path& source, const std::filesystem::path& output,
                        PhotoFoliageSettings settings = {});

} // namespace aiverse::terrain_export

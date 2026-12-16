#pragma once

#include <filesystem>
#include <string>

namespace aiverse::terrain_export {

// Host-only bake. No project, device or network access. The caller owns publication.
struct PhotoFoliageSettings {
    int heightCm = 70;
    int threshold = 48; // RGB distance for an opaque photo
    int textureSize = 2048;
    std::string maskMode = "auto";
};

struct PhotoFoliagePack {
    std::string glb;
    std::string wind;
    std::string catalog;
};

std::string previewPhotoFoliage(const std::string& encodedImage, PhotoFoliageSettings settings = {});
PhotoFoliagePack bakePhotoFoliage(const std::string& encodedImage, PhotoFoliageSettings settings = {});
void exportPhotoFoliage(const std::filesystem::path& source, const std::filesystem::path& output,
                        PhotoFoliageSettings settings = {}, bool previewOnly = false);

} // namespace aiverse::terrain_export

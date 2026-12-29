#pragma once
#include "MaterialPatch.h"
#include "engine/render/graph/TextureGraph.h"

namespace nemi::livepatch {
inline constexpr std::size_t MaxImportedTextureBytes=8u*1024u*1024u;
inline constexpr std::size_t MaxImportedTexturePixels=4u*1024u*1024u;
struct ImportedMap {
    std::string output;
    std::string encoded;
};
struct ImportedTextureSet {
    view::LiveAppearanceMaterialTarget identity;
    std::vector<ImportedMap> maps;
};
inline bool importedTexturePacket(std::span<const std::uint8_t> bytes) {
    return fledge::patchHasPictures(bytes);
}
inline bool importedOutput(std::string_view name) noexcept {
    return name=="color"||name=="normal"||name=="metallicRoughness"||
        name=="ao"||name=="emissive";
}
// Fixed magic, u32 little-endian header length, exact UTF-8 JSON header,
// then concatenated raster bytes in listed order. No filesystem references.
inline std::optional<ImportedTextureSet> parseImportedTexture(
        std::span<const std::uint8_t> bytes,std::size_t material) {
    const auto p=fledge::patchPictures(bytes);
    if(!p)return {};
    ImportedTextureSet out{{p->publication,p->version,material},{}};
    for(const auto& map:p->maps)out.maps.push_back({map.name,std::string(map.bytes.begin(),map.bytes.end())});
    return out;
}
} // namespace nemi::livepatch

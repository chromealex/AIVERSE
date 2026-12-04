#pragma once
#include "MaterialPatch.h"
#include "engine/render/graph/TextureGraph.h"
#include <cstring>

namespace aiverse::livepatch {
inline constexpr std::string_view ImportedTextureMagic="LPIMG1\n";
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
inline bool importedTexturePacket(std::span<const std::uint8_t> bytes) noexcept {
    return bytes.size()>=ImportedTextureMagic.size() &&
        std::memcmp(bytes.data(),ImportedTextureMagic.data(),ImportedTextureMagic.size())==0;
}
inline bool importedOutput(std::string_view name) noexcept {
    return name=="color"||name=="normal"||name=="metallicRoughness"||
        name=="ao"||name=="emissive";
}
// Fixed magic, u32 little-endian header length, exact UTF-8 JSON header,
// then concatenated raster bytes in listed order. No filesystem references.
inline std::optional<ImportedTextureSet> parseImportedTexture(
        std::span<const std::uint8_t> bytes,std::size_t material) {
    constexpr std::size_t prefix=ImportedTextureMagic.size()+4;
    if(!importedTexturePacket(bytes)||bytes.size()<prefix||
       bytes.size()>MaxImportedTextureBytes+4096+prefix)return {};
    const auto* p=bytes.data()+ImportedTextureMagic.size();
    const auto n=std::uint32_t(p[0])|(std::uint32_t(p[1])<<8)|
        (std::uint32_t(p[2])<<16)|(std::uint32_t(p[3])<<24);
    if(!n||n>4096||n>bytes.size()-prefix||bytes.size()-prefix-n>MaxImportedTextureBytes)return {};
    try {
        const auto j=Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()+prefix),n));
        if(!j.isObject()||j.size()!=3)return {};
        const auto publication=view::parseAppearanceIdentity(j.getStr("publication"));
        const auto version=view::parseAppearanceIdentity(j.getStr("version"));
        const auto& maps=j["maps"];
        if(!publication||!version||version>UINT64_MAX-2||!maps.isArray()||maps.size()==0||maps.size()>5)return {};
        ImportedTextureSet out{{publication,version,material},{}};
        std::size_t offset=prefix+n;
        for(const auto& item:maps.items()) {
            if(!item.isObject()||item.size()!=2||!item["bytes"].isNumber())return {};
            const auto output=item.getStr("output");
            const auto length=item.getInt("bytes",-1);
            if(!importedOutput(output)||length<8||item["bytes"].toDouble()!=double(length)||
               std::uint64_t(length)>bytes.size()-offset||
               std::any_of(out.maps.begin(),out.maps.end(),[&](const auto& m){return m.output==output;}))return {};
            std::string data(reinterpret_cast<const char*>(bytes.data()+offset),std::size_t(length));
            offset+=std::size_t(length);
            const bool png=data.compare(0,8,"\x89PNG\r\n\x1a\n",8)==0;
            const bool jpeg=std::uint8_t(data[0])==0xff&&std::uint8_t(data[1])==0xd8;
            // Lossy JPEG only for color/emissive. Numeric maps are PNG.
            if(!png&&!(jpeg&&(output=="color"||output=="emissive")))return {};
            out.maps.push_back({output,std::move(data)});
        }
        if(offset!=bytes.size())return {};
        std::sort(out.maps.begin(),out.maps.end(),[](const auto& a,const auto& b){return a.output<b.output;});
        return out;
    }catch(...){return {};}
}
} // namespace aiverse::livepatch

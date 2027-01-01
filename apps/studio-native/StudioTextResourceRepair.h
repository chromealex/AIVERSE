// Exact byte-span edits for supported Wavefront and COLLADA resource slots.
#pragma once
#include "engine/render/Xml.h"
#include "apps/editor/fledge/ResourceRepair.h"
#include <filesystem>
#include <map>
#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>

namespace nemi::studio {
using StudioTextResourceSlot=fledge::TextSlot;
inline std::vector<StudioTextResourceSlot> studioWavefrontSlots(const std::filesystem::path& path,const std::string& bytes){
    return fledge::wavefrontSlots(bytes,path.extension()==".obj");
}
inline std::string studioDaeRepairText(const std::string& bytes){
    const auto endian=fledge::utf16Order(bytes);
    if(!endian)return bytes;
    auto text=render::xml::toUtf8(bytes);
    if(fledge::toUtf16(text,endian)!=bytes)throw std::runtime_error("Non-roundtrippable UTF-16 DAE");
    return text;
}
inline std::vector<StudioTextResourceSlot> studioDaeSlots(const std::string& input){
    const auto bytes=studioDaeRepairText(input);
    const auto doc=render::xml::parse(bytes);
    if(doc.name!="COLLADA")throw std::runtime_error("Invalid DAE repair document");
    std::vector<StudioTextResourceSlot> result;size_t index=0;
    doc.each("library_images",[&](const render::xml::Element& library){
        library.each("image",[&](const render::xml::Element& image){
            const auto key="/library_images/image/"+std::to_string(index++)+"/init_from";
            const auto* init=image.child("init_from");if(!init)return;
            const auto* ref=init->child("ref");const auto* leaf=ref?ref:init;
            if(!leaf->children.empty()||leaf->contentEnd<=leaf->contentBegin)return;
            const auto raw=bytes.substr(leaf->contentBegin,leaf->contentEnd-leaf->contentBegin);
            // Do not erase comments, CDATA or processing instructions.
            if(raw.find('<')!=std::string::npos)return;
            const auto start=raw.find_first_not_of(" \t\r\n"),last=raw.find_last_not_of(" \t\r\n");
            if(start==std::string::npos)return;
            result.push_back({key,leaf->text,leaf->contentBegin+start,leaf->contentBegin+last+1});
        });
    });
    return result;
}
inline std::vector<StudioTextResourceSlot> studioTextSlots(const std::filesystem::path& path,const std::string& bytes){
    return path.extension()==".dae"?studioDaeSlots(bytes):studioWavefrontSlots(path,bytes);
}
inline std::string studioPatchResourceText(const std::filesystem::path& path,const std::string& bytes,
    const std::vector<StudioTextResourceSlot>& slots,const std::map<std::string,std::string>& replacements){
    if(path.extension()!=".dae")return fledge::patchedSlots(bytes,slots,replacements);
    auto result=fledge::patchedSlots(studioDaeRepairText(bytes),slots,replacements);
    return fledge::toUtf16(result,fledge::utf16Order(bytes));
}
} // namespace nemi::studio

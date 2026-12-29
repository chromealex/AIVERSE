#pragma once
#include "apps/studio-native/StudioFacialRigDocument.h"
#include "engine/character/vivid/HumanFaceShape.h"
#include "engine/data/Base64.h"
namespace nemi::studio {
inline bool validStudioHumanLookName(const std::string& name){return validStudioFacialRigName(name);}
inline bool validStudioHumanLookDraft(const Json& doc,std::string* error){try{(void)vivid::HumanLookPreset::read(doc);return true;}catch(const std::exception& ex){if(error)*error=ex.what();return false;}}
inline const StudioProjectFolder& studioHumanLooks() {
    static const StudioProjectFolder folder{"human-looks", "human look", vivid::HumanLookPreset::maxBytes};
    return folder;
}
inline std::filesystem::path studioHumanLookFile(const std::string& projectRoot,const std::string& name,bool createFolder=false) {
    return studioHumanLooks().file(projectRoot,name,createFolder);
}
inline Json listStudioHumanLooks(const std::string& projectRoot) { return studioHumanLooks().list(projectRoot,"looks"); }

inline Json readStudioHumanLook(const std::string& root,const std::string& name) {
    const Json doc=studioHumanLooks().read(root,name);
    try {
        return vivid::HumanLookPreset::read(doc).result(name);
    } catch(const std::exception& ex) {
        throw std::runtime_error(std::string("Invalid saved human look: ")+ex.what());
    }
}

inline Json saveStudioHumanLook(const std::string& root,const std::string& name,const Json& doc) {
    const auto preset=vivid::HumanLookPreset::read(doc);
    const auto bytes=preset.document().dump(2)+"\n";
    if(bytes.size()>vivid::HumanLookPreset::maxBytes)
        throw std::invalid_argument("Human preset exceeds 512 KiB");
    studioHumanLooks().write(root,name,bytes);
    return preset.result(name);
}

// Preset preview picture beside the look: human-looks/<name>.png, written by
// the native viewport after a save and shown on the preset cards.
inline std::filesystem::path studioHumanLookThumbnailFile(const std::string& projectRoot,const std::string& name,bool createFolder=false) {
    return studioHumanLooks().file(projectRoot,name,createFolder,".png");
}
// {name: "data:image/png;base64,..."} for every look that has a picture.
inline Json readStudioHumanLookThumbnails(const std::string& projectRoot) {
    namespace fs=std::filesystem;
    Json out=Json::object();
    const auto list=listStudioHumanLooks(projectRoot);
    for(const auto& n:list["looks"].items()) {
        const auto path=studioHumanLookThumbnailFile(projectRoot,n.str());
        std::error_code ec;
        if(!fs::is_regular_file(path,ec) || fs::file_size(path,ec)>512*1024)continue;
        std::ifstream in(path,std::ios::binary);
        std::string bytes((std::istreambuf_iterator<char>(in)),{});
        if(bytes.size()<8)continue;
        out.set(n.str(),Json::string("data:image/png;base64,"+data::base64Encode(bytes)));
    }
    return out;
}

} // namespace nemi::studio

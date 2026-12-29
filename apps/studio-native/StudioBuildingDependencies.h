#pragma once
// Building texture reimport inspection, against the EXISTING AssetCatalog.
// Read-only: determines whether a generated .recipe.json references stale
// image bytes or changed importer settings. No watcher/GPU owner invented.
// The rules are apps/editor/fledge/building_upkeep.fdg; this finds the files.
#include "apps/editor/fledge/EditorOps.h"
#include "apps/studio-native/StudioAssetCatalog.h"
#include "apps/studio-native/StudioContentDirectory.h"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::studio {
struct StudioBuildingDependencyStatus {
    std::string guid;
    std::string reason;
};
struct StudioBuildingDependencyReport {
    bool current=false;
    std::vector<StudioBuildingDependencyStatus> stale;
};

// Fingerprints of authored material definitions and of imported images.
template<class Bytes> std::string studioBuildingFingerprint(const Bytes& data){
    uint64_t digest=14695981039346656037ULL;
    for(const auto byte:data){digest^=uint8_t(byte);digest*=1099511628211ULL;}
    return std::to_string(digest);
}
inline std::string studioBuildingMaterialFingerprint(const Json& material){return studioBuildingFingerprint(material.dump(-1));}

namespace buildingDependencyDetail {
// The texture as it is now: its settings, and its bytes or why there are none. Null if it is no texture of the project.
inline Json textureNow(const std::filesystem::path& root,const StudioAssetCatalog& catalog,const std::string& guid){
    namespace fs=std::filesystem;
    if(guid.empty())return {};
    const auto asset=catalog.byGuid(guid);
    if(!asset||asset->directory||asset->importer!="texture")return {};
    Json now=Json::object();now.set("settings",asset->settings);
    const auto wrong=[&](const char* why){now.set("wrong",Json::string(why));return now;};
    const fs::path relative(asset->path);
    if(relative.empty()||relative.is_absolute())return wrong("Invalid indexed texture path");
    fs::path path=root;
    std::error_code ec;
    for(const auto& segment:relative){
        path/=segment;
        if(segment.empty()||segment=="."||segment==".."||fs::is_symlink(fs::symlink_status(path,ec))||ec)
            return wrong("Texture source unavailable or unsafe");
    }
    if(!fs::is_regular_file(path,ec)||ec)return wrong("Texture source unavailable or unsafe");
    const auto size=fs::file_size(path,ec);
    if(ec||size>16u*1024u*1024u)return wrong("Texture exceeds supported input budget");
    std::ifstream in(path,std::ios::binary);
    const std::vector<uint8_t> bytes(std::istreambuf_iterator<char>{in},std::istreambuf_iterator<char>{});
    if(!in.is_open()||in.bad())return wrong("Texture bytes could not be read");
    now.set("bytes",Json::number(int64_t(bytes.size())));
    now.set("fingerprint",Json::string(studioBuildingFingerprint(bytes)));
    return now;
}
}

// Compare saved embedded-texture evidence with the project catalog and the
// actual source file. The caller can enqueue regeneration and renderer
// reupload on mismatch; this function does not mutate files or GPU state.
inline StudioBuildingDependencyReport studioCheckBuildingDependencies(
    const std::filesystem::path& project,const Json& recipe,
    const StudioAssetCatalog& catalog){
    namespace fs=std::filesystem;
    Json asked=Json::object(),facts=Json::array();
    asked.set("recipe",recipe);
    const Json watched=fledge::buildingStep("watched",asked);
    if(watched.size()){
        const auto root=studioContentRoot(project);
        for(const auto& guid:watched.items())facts.push(buildingDependencyDetail::textureNow(root,catalog,guid.str()));
    }
    asked.set("facts",std::move(facts));
    const auto file=project/"materials.json";
    std::error_code ec;
    if(recipe.isObject()&&recipe.has("materialDependencies")&&fs::is_regular_file(fs::symlink_status(file,ec))&&!ec)
        asked.set("library",Json::parseFile(file.string())["materials"]);
    const Json stale=fledge::buildingStep("stale",asked);
    StudioBuildingDependencyReport report;
    for(const auto& row:stale.items())report.stale.push_back({row.getStr("guid"),row.getStr("reason")});
    report.current=report.stale.empty();
    return report;
}

// Read-only bounded scan for generated buildings whose embedded texture
// sources or .meta importer settings changed. No silent overwrites and no
// renderer/GPU operations inside this catalog inspection.
inline Json studioBuildingStaleMaterials(const std::filesystem::path& project){
    namespace fs=std::filesystem;
    const auto root=studioContentRoot(project);
    const auto generated=root/"GeneratedBuildings";
    Json out=Json::object(),items=Json::array();
    std::error_code ec;
    if(!fs::is_directory(generated,ec)){
        out.set("stale",std::move(items));
        return out;
    }
    StudioAssetCatalog catalog(project);
    catalog.rebuild();
    size_t inspected=0;
    for(const auto& file:fs::directory_iterator(generated)){
        if(++inspected>2000)
            throw std::runtime_error("Generated building scan budget exceeded");
        if(file.path().extension()!=".json"||
           file.path().filename().string().find(".glb.recipe.json")==std::string::npos)
            continue;
        if(fs::is_symlink(file.symlink_status(ec))||ec||
           !fs::is_regular_file(file.symlink_status(ec)))
            continue;
        const auto recipe=Json::parseFile(file.path().string());
        const auto report=studioCheckBuildingDependencies(project,recipe,catalog);
        if(report.current)continue;
        Json item=Json::object(),reasons=Json::array();
        item.set("recipe",Json::string(file.path().lexically_relative(root).generic_string()));
        for(const auto& stale:report.stale){
            Json detail=Json::object();
            detail.set("guid",Json::string(stale.guid));
            detail.set("reason",Json::string(stale.reason));
            reasons.push(std::move(detail));
        }
        item.set("changes",std::move(reasons));
        items.push(std::move(item));
    }
    out.set("stale",std::move(items));
    return out;
}

// Read-only provenance lookup for a catalogued texture. A manifest is an
// authored bake record, not proof that the current PNG bytes still match it.
inline Json studioBuildingTextureProvenance(const std::filesystem::path& project,const Json& params){
    namespace fs=std::filesystem;
    const auto guid=params.getStr("guid");
    if(project.empty()||!studioValidGuid(guid))throw std::runtime_error("Invalid texture provenance request");
    StudioAssetCatalog catalog(project);catalog.rebuild();
    const auto entry=catalog.byGuid(guid);
    if(!entry||entry->directory||entry->importer!="texture")throw std::runtime_error("Unknown texture asset");
    Json out=Json::object();out.set("guid",Json::string(guid));out.set("path",Json::string(entry->path));
    out.set("manifestFound",Json::fromBool(false));
    Json asked=Json::object();asked.set("path",out["path"]);
    const std::string set=fledge::buildingStep("set_of",asked).str();
    if(set.empty())return out;
    const auto root=studioContentRoot(project);
    std::error_code ec;
    for(const std::string& path:{entry->path,set}){
        auto file=root;
        for(const auto& part:fs::path(path)){
            file/=part;
            if(fs::is_symlink(fs::symlink_status(file,ec))||ec)return out;
        }
    }
    const auto manifest=root/set;
    if(!fs::is_regular_file(manifest,ec)||ec)return out;
    const auto size=fs::file_size(manifest,ec);
    if(ec||size>512u*1024u)return out;
    asked.set("set",Json::parseFile(manifest.string()));
    const Json origin=fledge::buildingStep("origin",asked);
    if(!origin.has("output"))return out;
    out.set("manifestFound",Json::fromBool(true));
    out.set("manifestPath",Json::string(manifest.lexically_relative(root).generic_string()));
    for(const auto& [name,value]:origin.members())out.set(name,value);
    return out;
}
} // namespace nemi::studio

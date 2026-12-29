// Studio reference graph: typed material/rules slots and conservative exact
// map path candidates, independent of UI and genre runtime.
// materials.json stores project-relative paths; GUID is resolved via .meta index.
#pragma once
#include "apps/studio-native/StudioAssetCatalog.h"
#include "engine/data/Json.h"
#include "engine/render/Xml.h"
#include "apps/editor/core/ProjectFileEdits.h"
#include "apps/studio-native/StudioModelRepairBytes.h"
#include "apps/studio-native/StudioTextResourceRepair.h"
#include "apps/editor/fledge/AssetLinks.h"
#include "apps/editor/fledge/EditorOps.h"
#include <iterator>
#include <map>
#include <unordered_map>
#include <string_view>
#include <algorithm>
#include <cctype>
#include <set>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <optional>
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace nemi::studio {

struct StudioAssetReference {
    std::string document; // project document or current map
    std::string owner;    // material/type name or map scope
    std::string field;    // documented slot or JSON pointer
    std::string path;     // runtime-compatible project-relative path
    std::string guid;     // empty for unresolved/legacy paths
    bool writable = false; // currently only materials.json slots support repair
    std::string uri{}; // original model resource name, native relocation validation only
    std::string editDocument{}; // physical text owner for OBJ/MTL repair
    size_t editLine=0;
    std::string editSlot{};
};

inline constexpr const char* kStudioTextureFields[] = {
    "texture", "normalMap", "emissiveMap", "teamMask",
    "metallicRoughnessMap", "occlusionMap"
};

// Build GUID lookup once; no implicit rebuild or filesystem write in discovery.
inline std::map<std::string, std::string> studioReferenceGuids(
    const std::vector<StudioAssetEntry>& assets) {
    std::map<std::string, std::string> result;
    for (const auto& asset : assets)
        if (!asset.directory && !asset.guid.empty())
            result.emplace("content/" + asset.path, asset.guid);
    return result;
}

inline std::vector<StudioAssetReference> studioCollectAssetReferences(
    const Json& materials, const Json& rules,
    const std::vector<StudioAssetEntry>& assets) {
    // Actual rules schema: types.<type>.view.model may be string, string-array, or entries with a "file" string. The runtime uses
    // those paths directly; never rewrite rules/includes here.
    constexpr std::string_view content = "content/";
    std::unordered_map<std::string_view, const std::string*> guids;
    for (const auto& asset : assets)
        if (!asset.directory && !asset.guid.empty()) guids.emplace(asset.path, &asset.guid);
    auto files = fledge::namedFiles(materials, rules["types"]);
    std::vector<StudioAssetReference> out;
    out.reserve(files.size());
    for (auto& file : files) {
        if (file.field.empty()) continue;
        const std::string_view path = file.path;
        const auto guid = path.starts_with(content) ? guids.find(path.substr(content.size())) : guids.end();
        out.push_back({file.field.starts_with("view.") ? "rules.json" : "materials.json", std::move(file.owner), std::move(file.field), file.path,
            guid == guids.end() ? std::string{} : *guid->second, file.writable});
    }
    return out;
}

// Apply only validated old->new mappings to known material slots. Caller
// persists via existing engine material validation + save routine.
inline std::size_t studioRemapMaterialReferences(
    Json& materials, const std::map<std::string, std::string>& relocated) {
    if (relocated.empty()) return 0;
    std::vector<fledge::FileMove> moves;
    for (const auto& [from, to] : relocated) moves.push_back({from, to, false});
    return fledge::relinkMaterials(materials, moves);
}

inline bool studioReferenceMatchesPath(const std::string& value,const std::string& path,bool directory){
    return value==path||(directory&&value.starts_with(path+"/"));
}
inline bool studioIsGltfResourceReference(const StudioAssetReference& ref){
    return ref.document.starts_with("content/")&&(ref.owner=="glTF resource"||ref.owner=="OBJ resource"||ref.owner=="DAE resource");
}
using StudioReferenceRelocation=fledge::FileMove;
inline fledge::LinkKind studioLinkKind(const StudioAssetReference& ref){
    if(!studioIsGltfResourceReference(ref))return fledge::LinkKind::Other;
    return ref.owner=="OBJ resource"?fledge::LinkKind::Obj:ref.owner=="DAE resource"?fledge::LinkKind::Dae:fledge::LinkKind::Gltf;
}
inline std::vector<fledge::AssetLink> studioAssetLinks(const std::vector<StudioAssetReference>& refs){
    std::vector<fledge::AssetLink> links;
    links.reserve(refs.size());
    for(const auto& ref:refs)links.push_back({studioLinkKind(ref),ref.document,ref.path,ref.uri});
    return links;
}
inline std::string studioRelocatedReferencePath(const std::string& path,
    const std::vector<StudioReferenceRelocation>& moves){
    for(const auto& move:moves)
        if(studioReferenceMatchesPath(path,move.from,move.directory))
            return move.to+path.substr(move.from.size());
    return path;
}
// Resolve the set of known dependencies affected by an internal move.
// This is a preview, not a rename executor. Exact paths and folder descendants
// are matched; an unaffected resource in another folder must not match.
inline Json studioMoveReferenceImpact(const Json& transfer,
    const std::vector<StudioAssetReference>& references) {
    Json result=Json::array();
    std::vector<Json> ids;
    std::vector<StudioReferenceRelocation> moves,defaults;
    std::vector<int32_t> free;
    for(const auto& item:transfer["items"].items()){
        if(!item["from"].isString()||!item["to"].isString())continue;
        StudioReferenceRelocation move{"content/"+item.getStr("from"),"content/"+item.getStr("to"),item.getBool("directory")};
        const bool open=item.getStr("conflict").empty();
        if(open)defaults.push_back(move);
        if(!item["id"].isNumber())continue;
        ids.push_back(item["id"]);free.push_back(open);moves.push_back(std::move(move));
    }
    if(moves.empty())return result;
    // Preview only proves a single non-conflicting default relocation;
    // the native transfer owner checks the actual complete plan again.
    using Broken=fledge::BrokenLink;
    for(const auto& found:fledge::brokenLinks(studioAssetLinks(references),moves,free,defaults,transfer["items"].size()==1)){
        const auto& ref=references[size_t(found.link)];
        const auto& move=moves[size_t(found.move)];
        Json row=Json::object();
        row.set("id",ids[size_t(found.move)]);
        row.set("document",Json::string(ref.document));
        row.set("owner",Json::string(ref.owner));
        row.set("field",Json::string(ref.field));
        row.set("from",Json::string(ref.path));
        row.set("to",Json::string(found.bits&Broken::kTargetMoves?move.to+ref.path.substr(move.from.size()):ref.path));
        row.set("writable",Json::fromBool(ref.writable));
        if(studioIsGltfResourceReference(ref)){
            // Exact selected paths (including keep-both names) are checked
            // by the native transfer owner. A resource row is never a
            // promise that rewriting the source is supported.
            row.set("validateOnApply",Json::fromBool(true));
            row.set("preservesDefault",Json::fromBool(found.bits&Broken::kStays));
            row.set("repairCandidate",Json::fromBool(bool(found.bits&Broken::kTouched)&&
                studioRepairModelExtension(std::filesystem::path(ref.editDocument.empty()?ref.document:ref.editDocument))));
        }
        result.push(std::move(row));
    }
    return result;
}

// Conservative fence for authored map/rules paths, including folder descendants.
// Material slots use the separate writable owner. This is not a dynamic script
// or binary dependency resolver. Many documents: fledge::JoinedDocuments.
inline bool studioDocumentNamesAsset(const Json& document,const std::string& path,bool directory){
    if(document.isString()){
        const auto value=document.str();
        for(const auto& name:{path,"content/"+path})
            if(value==name||(directory&&value.starts_with(name+"/")))return true;
    }else if(document.isArray()){
        for(const auto& value:document.items())if(studioDocumentNamesAsset(value,path,directory))return true;
    }else if(document.isObject()){
        for(const auto& [key,value]:document.members()){
            (void)key;if(studioDocumentNamesAsset(value,path,directory))return true;
        }
    }
    return false;
}
// Shared enumeration and byte budget for read-only discovery and mutation fences.
template<class Visitor>
inline void studioVisitSavedMaps(const std::filesystem::path& project,
    const Json& manifest, Visitor&& visit){
    namespace fs=std::filesystem;
    const auto root=fs::canonical(project);
    std::set<fs::path> maps;
    const auto add=[&](const fs::path& path){
        const auto canonical=fs::canonical(path);
        const auto relative=canonical.lexically_relative(root);
        if(relative.empty()||relative.is_absolute()||*relative.begin()==".."||
           !fs::is_regular_file(fs::symlink_status(path)))
            throw std::runtime_error("Unsafe saved map dependency");
        if(!maps.count(canonical)&&maps.size()>=512)throw std::runtime_error("Too many map documents to validate asset references");
        // Reject symlinked ancestors and paths outside the canonical project.
        const auto lexical=path.lexically_normal().lexically_relative(root);
        if(lexical.empty()||lexical.is_absolute()||*lexical.begin()=="..")
            throw std::runtime_error("Unsafe saved map dependency");
        auto cursor=root;
        for(const auto& part:lexical){cursor/=part;if(fs::is_symlink(fs::symlink_status(cursor)))
            throw std::runtime_error("Symlink in saved map dependency");}
        maps.insert(canonical);
    };
    for(const auto& map:manifest["maps"].items()){
        const auto file=map.getStr("file");
        if(!file.empty())add(root/file);
    }
    const auto folder=root/"maps";
    if(fs::exists(folder)){
        if(!fs::is_directory(fs::symlink_status(folder)))throw std::runtime_error("Unsafe maps folder");
        for(auto it=fs::recursive_directory_iterator(folder);it!=fs::recursive_directory_iterator();++it){
            const auto& entry=*it;
            if(entry.path().filename()==".aiverse-cache"){it.disable_recursion_pending();continue;}
            const auto status=entry.symlink_status();
            if(fs::is_symlink(status))throw std::runtime_error("Symlink in maps folder");
            if(fs::is_regular_file(status)&&entry.path().extension()==".json")add(entry.path());
        }
    }
    std::uintmax_t bytes=0;
    for(const auto& map:maps){
        const auto size=fs::file_size(map);
        if(size>64ull*1024*1024-bytes)throw std::runtime_error("Saved map validation budget exceeded");
        bytes+=size;
        std::ifstream input(map,std::ios::binary);
        if(!input)throw std::runtime_error("cannot open "+map.string());
        std::string text(static_cast<size_t>(size),'\0');
        input.read(text.data(),static_cast<std::streamsize>(size));
        text.resize(static_cast<size_t>(input.gcount()));
        visit(std::move(text),map.string(),map.lexically_relative(root).generic_string());
    }
}
// What a link in a model means is in apps/editor/fledge/asset_links.fdg. A path is never opened there, and never outside of content.
inline std::string studioGltfResourcePath(const std::string& source,const std::string& uri){
    return fledge::linkedPath(fledge::LinkKind::Gltf,source,uri);
}
inline std::string studioObjResourcePath(const std::string& source,const std::string& name){
    return fledge::linkedPath(fledge::LinkKind::Obj,source,name);
}
inline std::string studioDaeResourcePath(const std::string& source,const std::string& uri){
    return fledge::linkedPath(fledge::LinkKind::Dae,source,uri);
}
inline bool studioSafeModelResourceFile(const std::filesystem::path& root,const std::string& path){
    namespace fs=std::filesystem;
    auto cursor=root;
    for(const auto& part:fs::path(path)){
        cursor/=part;
        const auto status=fs::symlink_status(cursor);
        if(!fs::exists(status))return false;
        if(fs::is_symlink(status))throw std::runtime_error("Symlink in model dependency path");
    }
    if(!fs::is_regular_file(fs::symlink_status(cursor)))throw std::runtime_error("Invalid model dependency file");
    return true;
}
inline void studioAccountModelJson(std::uintmax_t size,std::uintmax_t& bytes){
    if(size>16ull*1024*1024||size>64ull*1024*1024-bytes)
        throw std::runtime_error("Model dependency byte budget exceeded");
    bytes+=size;
}
// GLB v2: stream the JSON chunk, never load BIN payloads. Non-GLB opaque
// files remain outside coverage (some legacy projects have placeholder models).
struct StudioModelText{std::string text,label;}; // label: goes before an error in the text
inline std::optional<StudioModelText> studioReadModelText(const std::filesystem::path& path,
    std::uintmax_t& bytes,bool binary){
    namespace fs=std::filesystem;
    const auto size=fs::file_size(path);
    std::ifstream input(path,std::ios::binary);
    const auto whole=[&]{
        studioAccountModelJson(size,bytes);
        if(!input)throw std::runtime_error("cannot open "+path.string());
        input.clear();input.seekg(0);
        std::string text(size_t(size),'\0');
        input.read(text.data(),static_cast<std::streamsize>(size));text.resize(size_t(input.gcount()));
        return StudioModelText{std::move(text),path.string()+": "};
    };
    if(!binary)return whole();
    if(!input)throw std::runtime_error("Cannot read GLB dependency");
    unsigned char header[12]{};
    input.read(reinterpret_cast<char*>(header),12);
    const auto count=input.gcount();
    if(count<4||std::memcmp(header,"glTF",4)!=0){
        // Runtime also accepts a text JSON model regardless of extension.
        input.clear();input.seekg(0);
        char first=0;
        size_t probe=0;
        while(input.get(first)&&std::isspace(static_cast<unsigned char>(first))){
            if(++probe>4096)throw std::runtime_error("GLB text probe budget exceeded");
        }
        if(first!='{')return std::nullopt;
        return whole();
    }
    const auto le=[](const unsigned char* p){
        return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);
    };
    if(count!=12||le(header+4)!=2||uint64_t(le(header+8))!=size||size<20)
        throw std::runtime_error("Invalid GLB dependency header");
    unsigned char chunk[8]{};
    input.read(reinterpret_cast<char*>(chunk),8);
    if(input.gcount()!=8||le(chunk+4)!=0x4e4f534a||!le(chunk)||le(chunk)%4||uint64_t(le(chunk))>size-20)
        throw std::runtime_error("Invalid GLB JSON chunk");
    const auto length=le(chunk);studioAccountModelJson(length,bytes);
    std::string json(length,'\0');
    input.read(json.data(),static_cast<std::streamsize>(length));
    if(input.gcount()!=static_cast<std::streamsize>(length))throw std::runtime_error("Truncated GLB JSON chunk");
    // The runtime accepts multiple chunks. Do not permit a second JSON chunk
    // to shadow the dependency graph. Inspect headers only, seek past payloads.
    uint64_t offset=20ull+length;
    size_t chunks=0;
    while(offset<size){
        if(++chunks>4096||size-offset<8)throw std::runtime_error("Invalid GLB dependency chunk table");
        input.read(reinterpret_cast<char*>(chunk),8);
        if(input.gcount()!=8)throw std::runtime_error("Truncated GLB dependency chunk header");
        const auto next=le(chunk);
        if(le(chunk+4)==0x4e4f534a||next%4||uint64_t(next)>size-offset-8)
            throw std::runtime_error("Invalid or duplicate GLB dependency chunk");
        offset+=8ull+next;
        input.seekg(static_cast<std::streamoff>(offset),std::ios::beg);
        if(!input)throw std::runtime_error("Cannot seek GLB dependency chunk");
    }
    return StudioModelText{std::move(json),{}};
}
inline Json studioParseModelText(const StudioModelText& model){
    try{return Json::parse(model.text);}
    catch(const JsonError& error){throw JsonError(model.label+error.what());}
}
inline std::vector<fledge::WavefrontLink> studioWavefrontLinks(const std::filesystem::path& path,std::uintmax_t& bytes,bool obj){
    const auto size=std::filesystem::file_size(path);
    studioAccountModelJson(size,bytes);
    std::ifstream input(path,std::ios::binary);
    if(!input)throw std::runtime_error("Cannot read Wavefront dependency");
    std::string text(size_t(size),'\0');
    input.read(text.data(),static_cast<std::streamsize>(size));
    if(input.bad())throw std::runtime_error("Cannot finish Wavefront dependency read");
    text.resize(size_t(input.gcount()));
    return fledge::wavefrontLinks(text,obj);
}
struct StudioDependencyCoverage{
    size_t gltf=0,glb=0,obj=0,dae=0,opaqueGlb=0,unsupportedModels=0,symlinks=0,unsupportedUris=0,missingLibraries=0,embedded=0;
    Json json()const{
        Json out=Json::object();
        const auto count=[&](const char* name,size_t value){out.set(name,Json::number(int64_t(value)));};
        count("gltf",gltf);count("glb",glb);count("obj",obj);count("dae",dae);count("opaqueGlb",opaqueGlb);
        count("unsupportedModels",unsupportedModels);count("symlinks",symlinks);count("unsupportedUris",unsupportedUris);
        count("missingLibraries",missingLibraries);count("embedded",embedded);
        out.set("complete",Json::fromBool(false));
        out.set("note",Json::string("Known typed edges and conservative map candidates only. DAE includes declared images; dynamic references and unhandled formats are not resolved."));
        return out;
    }
};
inline std::vector<StudioAssetReference> studioCollectGltfReferences(
    const std::filesystem::path& project,const std::map<std::string,std::string>& guids,StudioDependencyCoverage* coverage=nullptr,bool includeUnsupportedWavefront=false){
    namespace fs=std::filesystem;
    const auto root=fs::canonical(project),content=root/"content";
    std::vector<StudioAssetReference> refs;
    if(!fs::exists(fs::symlink_status(content)))return refs;
    if(!fs::is_directory(fs::symlink_status(content)))throw std::runtime_error("Unsafe content dependency root");
    std::vector<fs::path> models;
    size_t entries=0;
    for(auto it=fs::recursive_directory_iterator(content);it!=fs::recursive_directory_iterator();++it){
        if(++entries>100000)throw std::runtime_error("glTF dependency directory budget exceeded");
        const auto status=it->symlink_status();
        if(fs::is_symlink(status)){if(coverage)++coverage->symlinks;it.disable_recursion_pending();continue;}
        const auto name=it->path().filename().string();
        if(name==".aiverse-cache"||name.starts_with(".aiverse-save-")){it.disable_recursion_pending();continue;}
        if(!fs::is_regular_file(status))continue;
        auto ext=it->path().extension().string();
        for(auto& c:ext)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if(ext!=".gltf"&&ext!=".glb"&&ext!=".obj"&&ext!=".dae"){
            if(coverage&&(ext==".fbx"||ext==".3ds"||ext==".3do"||ext==".mdl"||ext==".mdx"||ext==".w3d"||ext==".ply"||ext==".vox"))++coverage->unsupportedModels;
            continue;
        }
        if(models.size()>=2048)throw std::runtime_error("glTF dependency file budget exceeded");
        models.push_back(it->path());
    }
    std::sort(models.begin(),models.end());
    std::uintmax_t bytes=0;
    for(const auto& model:models){
        auto ext=model.extension().string();
        for(auto& c:ext)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        const auto source=model.lexically_relative(root).generic_string();
        const auto append=[&](const std::string& owner,const std::string& field,const std::string& name,const std::string& target,
            const std::string& editDocument=std::string{},size_t editLine=0,const std::string& editSlot=std::string{}){
            if(target.empty()){
                if(coverage&&!name.empty()){
                    if(name.starts_with("data:"))++coverage->embedded;else ++coverage->unsupportedUris;
                }
                if(!includeUnsupportedWavefront||owner!="OBJ resource"||editDocument.empty())return;
            }
            const auto found=guids.find(target);
            if(refs.size()>=32768)throw std::runtime_error("Model dependency result budget exceeded");
            refs.push_back({source,owner,field,target,found==guids.end()?std::string{}:found->second,false,name,editDocument,editLine,editSlot});
        };
        if(ext==".dae"){
            if(coverage)++coverage->dae;
            studioAccountModelJson(fs::file_size(model),bytes);
            std::ifstream input(model,std::ios::binary);
            if(!input)throw std::runtime_error("Cannot read DAE dependency");
            const std::string data{std::istreambuf_iterator<char>(input),{}};
            const auto doc=render::xml::parse(render::xml::toUtf8(data));
            if(doc.name!="COLLADA")throw std::runtime_error("Invalid DAE dependency root");
            // Conservative declared image candidates (even unused effects);
            // do not confuse surface init_from IDs with image file paths.
            size_t index=0;
            doc.each("library_images",[&](const render::xml::Element& library){
                library.each("image",[&](const render::xml::Element& image){
                    const auto field="/library_images/image/"+std::to_string(index++)+"/init_from";
                    const auto* init=image.child("init_from");
                    if(!init){if(coverage)++coverage->embedded;return;}
                    const auto* ref=init->child("ref");
                    const auto name=ref?ref->text:init->text;
                    append("DAE resource",field,name,studioDaeResourcePath(source,name));
                });
            });
            continue;
        }
        if(ext==".obj"){
            if(coverage)++coverage->obj;
            for(const auto& library:studioWavefrontLinks(model,bytes,true)){
                const auto mtl=studioObjResourcePath(source,library.name);
                append("OBJ resource","line "+library.line+" / mtllib",library.name,mtl,source,std::stoul(library.line),"mtllib");
                if(mtl.empty())continue;
                if(!studioSafeModelResourceFile(root,mtl)){if(coverage)++coverage->missingLibraries;continue;}
                for(const auto& texture:studioWavefrontLinks(root/mtl,bytes,false))
                    append("OBJ resource",mtl+":"+texture.line+" / "+texture.key,texture.name,
                        studioObjResourcePath(source,texture.name),mtl,std::stoul(texture.line),texture.key);
            }
            continue;
        }
        const auto read=studioReadModelText(model,bytes,ext==".glb");
        if(!read){if(coverage)++coverage->opaqueGlb;continue;}
        const auto found=fledge::gltfLinks(source,read->text,read->label);
        if(coverage){if(ext==".glb")++coverage->glb;else ++coverage->gltf;coverage->embedded+=found.inside;}
        for(const auto& link:found.links)append("glTF resource",link.field,link.name,link.path);
    }
    return refs;
}
// Conservative mutation fence: refuse moving either endpoint of known
// external resource edges. Relative URI rewrite/coordinated folder relocation
// is deliberately not implemented by this read-only graph.
inline void studioCheckGltfAssetPaths(const std::filesystem::path& project,
    const std::vector<std::pair<std::string,bool>>& paths){
    if(paths.empty())return;
    for(const auto& ref:studioCollectGltfReferences(project,{}))
        for(const auto& [path,directory]:paths)
            if(studioReferenceMatchesPath(ref.path,"content/"+path,directory)||
               studioReferenceMatchesPath(ref.document,"content/"+path,directory))
                throw std::runtime_error("Asset operation blocked by glTF resource: "+ref.document+" "+ref.field);
}
inline void studioCheckGltfRelocations(const std::filesystem::path& project,
    const std::vector<StudioReferenceRelocation>& moves){
    if(moves.empty())return;
    const auto refs=studioCollectGltfReferences(project,{});
    const auto stay=fledge::linksStay(studioAssetLinks(refs),moves);
    for(size_t i=0;i<refs.size();++i)
        if(!stay[i])throw std::runtime_error("Asset move would change model resource resolution: "+refs[i].document+" "+refs[i].field);
}
// A model with only what repairs look at: "buffers" and "images".
inline Json studioModelLists(const Json& doc){
    Json out=Json::object();
    for(const char* group:{"buffers","images"})if(doc.has(group))out.set(group,doc[group]);
    return out;
}
// Repair typed textual resource slots against their projected owner and target; what changes is planned by asset_repairs.fdg.
// The original and new complete bytes are retained verbatim.
inline std::vector<editor::ProjectFileEdit> studioPlanGltfRepairs(const std::filesystem::path& project,
    const std::vector<StudioReferenceRelocation>& moves,const std::vector<editor::ProjectFileEdit>* replay=nullptr){
    namespace fs=std::filesystem;
    const auto root=fs::canonical(project);
    if(moves.empty())return {};
    const auto refs=studioCollectGltfReferences(project,{},nullptr,true);
    std::vector<std::string> slots,retained;
    for(const auto& ref:refs)slots.push_back(ref.owner=="OBJ resource"?std::to_string(ref.editLine)+"/"+ref.editSlot:ref.field);
    std::vector<fledge::LinkPlace> places;
    for(size_t i=0;i<refs.size();++i)places.push_back({refs[i].editDocument.empty()?refs[i].document:refs[i].editDocument,slots[i]});
    if(replay)for(const auto& edit:*replay)retained.push_back(edit.path.generic_string());
    struct Planned{bool model=false;std::vector<fledge::LinkRepair> links;};
    std::map<std::string,Planned> planned;
    for(auto& repair:fledge::linkRepairs(studioAssetLinks(refs),places,moves,retained)){
        auto& file=planned[repair.file];
        file.model=repair.model;
        if(!repair.slot.empty())file.links.push_back(std::move(repair));
    }
    if(planned.size()>32)throw std::runtime_error("Resource repair document count exceeded");
    constexpr size_t half=StudioResourceEditBudget/2;
    std::vector<editor::ProjectFileEdit> result;
    size_t beforeBytes=0,afterBytes=0;
    for(const auto& [name,file]:planned){
        const fs::path path=name;
        if(!studioRepairModelExtension(path)||!studioSafeModelResourceFile(root,name))
            throw std::runtime_error("Model resource cannot be repaired safely: "+name);
        const auto fits=[&](uint64_t size){
            if(size>half-beforeBytes)throw std::runtime_error("Resource repair history budget exceeded");
        };
        editor::ProjectFileEdit edit{path,{},{}};
        bool compact=file.model&&fs::file_size(root/path)>1024u*1024u&&path.extension()==".glb"&&studioGlbMagicFile(root/path);
        if(file.model&&replay)for(const auto& saved:*replay)if(saved.path.generic_string()==name)compact=studioStreamingResource(saved);
        if(compact){
            auto snapshot=studioReadGlbPrefix(root/path);
            edit.before=std::move(snapshot.prefix);edit.tailDigest=std::move(snapshot.digest);edit.tailBytes=snapshot.tailBytes;
        }else{
            fits(fs::file_size(root/path));
            edit.before=editor::readProjectFileBytes(root/path);
        }
        fits(edit.before.size());
        beforeBytes+=edit.before.size();
        if(file.model){
            StudioModelRepairDocument doc;
            if(compact)doc.json=studioDecodeGlbPrefix(edit.before,edit.tailBytes);
            else doc=studioDecodeModelRepair(path,edit.before);
            Json params=studioModelLists(doc.json),links=Json::array();
            for(const auto& link:file.links){
                Json row=Json::array();
                for(const auto* text:{&link.slot,&link.was,&link.now})row.push(Json::string(*text));
                links.push(std::move(row));
            }
            params.set("links",std::move(links));
            const Json lists=fledge::editorStep("asset_repairs","model",params);
            for(const auto& [group,list]:lists.members())doc.json.set(group,list);
            edit.after=compact?studioEncodeGlbPrefix(doc.json,edit.tailBytes):studioEncodeModelRepair(doc);
        }else{
            const auto found=studioTextSlots(path,edit.before);
            std::map<std::string,std::string> replacements;
            for(const auto& link:file.links){
                const auto slot=std::find_if(found.begin(),found.end(),[&](const auto& value){return value.key==link.slot;});
                if(slot==found.end()||slot->value!=link.was)throw std::runtime_error("Text resource changed during repair planning");
                replacements.emplace(link.slot,path.extension()==".dae"?fledge::xmlEscaped(link.now):link.now);
            }
            edit.after=studioPatchResourceText(path,edit.before,found,replacements);
        }
        // The same planner runs in both replay directions. Bound each side
        // independently so a larger JSON chunk never makes undo impossible.
        if(edit.after.size()>half-afterBytes)throw std::runtime_error("Resource repair history budget exceeded");
        afterBytes+=edit.after.size();
        result.push_back(std::move(edit));
    }
    size_t bytes=beforeBytes+afterBytes;
    const auto indexPath=root/"materials.json";
    if(fs::is_regular_file(fs::symlink_status(indexPath))){
        const auto index=Json::parseFile(indexPath.string());
        std::set<std::string> visited;
        for(const auto& [name,entry]:index["materials"].members()){
            if(!entry.isString())continue;
            const auto path=entry.str();
            if(!visited.insert(path).second)continue;
            if(!view::materialAssetPath(path)||!studioSafeModelResourceFile(root,path))
                throw std::runtime_error("Invalid indexed material: "+name);
            auto before=editor::readProjectFileBytes(root/path);
            auto material=Json::parse(before);
            if(!material.isObject())throw std::runtime_error("Invalid material: "+name);
            Json only=Json::object();
            only.set(name,std::move(material));
            if(!fledge::relinkMaterials(only,moves))continue;
            material=std::move(*only.find(name));
            auto after=material.dump(2)+"\n";
            if(result.size()>=32||before.size()>StudioResourceEditBudget-bytes||
               after.size()>StudioResourceEditBudget-bytes-before.size())
                throw std::runtime_error("Material repair history budget exceeded");
            bytes+=before.size()+after.size();
            result.push_back({fs::path(path),std::move(before),std::move(after)});
        }
    }
    std::sort(result.begin(),result.end(),[](const auto& a,const auto& b){return a.path.generic_string()<b.path.generic_string();});
    return result;
}
// Replay may restore an equivalent noncanonical URI spelling and original
// formatting. Compare normalized typed resource resolution, all other JSON
// fields unchanged; exact source bytes are separately verified.
inline std::string studioCanonicalGltfRepair(const std::string& path,const std::string& bytes,const std::string& tailDigest={},uint64_t tailBytes=0){
    if(view::materialAssetPath(path)){
        const auto document=Json::parse(bytes);
        if(!document.isObject()||!tailDigest.empty()||tailBytes)throw std::runtime_error("Invalid material repair");
        return document.dump(-1);
    }
    if(!studioRepairGltfExtension(std::filesystem::path(path))){
        const auto slots=studioTextSlots(std::filesystem::path(path),bytes);
        Json params=Json::object(),rows=Json::array();
        for(const auto& slot:slots){
            Json row=Json::array();row.push(Json::string(slot.key));row.push(Json::string(slot.value));rows.push(std::move(row));
        }
        params.set("path",Json::string(path));params.set("slots",std::move(rows));
        const Json files=fledge::editorStep("asset_repairs","text_files",params);
        std::map<std::string,std::string> normalized;
        for(const auto& [key,value]:files.members())normalized.emplace(key,value.str());
        return studioPatchResourceText(std::filesystem::path(path),bytes,slots,normalized);
    }
    StudioModelRepairDocument model;
    if(tailDigest.empty())model=studioDecodeModelRepair(std::filesystem::path(path),bytes);
    else{model.binary=true;model.json=studioDecodeGlbPrefix(bytes,tailBytes);model.tail=tailDigest;}
    auto& doc=model.json;
    Json params=studioModelLists(doc);
    params.set("source",Json::string(path));
    const Json lists=fledge::editorStep("asset_repairs","model_files",params);
    for(const auto& [group,list]:lists.members())doc.set(group,list);
    // Include binary identity, with explicit framing to avoid collisions.
    const auto normalized=doc.dump(-1);
    return std::string(model.binary?"glb:":"text:")+std::to_string(normalized.size())+":"+normalized+model.tail;
}
inline std::vector<editor::ProjectFileEdit> studioAbsoluteResourceEdits(const std::filesystem::path& project,
    const std::vector<editor::ProjectFileEdit>& edits,const std::vector<StudioReferenceRelocation>& moves={}){
    auto result=edits;
    const auto root=std::filesystem::canonical(project);
    for(auto& edit:result)edit.path=root/studioRelocatedReferencePath(edit.path.generic_string(),moves);
    return result;
}
inline void studioCheckMapAssetPaths(const std::filesystem::path& project,
    const Json& currentMap,const Json& rules,const Json& manifest,
    const std::vector<std::pair<std::string,bool>>& paths,bool checkGltf=true){
    if(paths.empty())return;
    const auto check=[&](const fledge::JoinedDocuments& documents,const std::vector<std::string>& names){
        if(const auto [path,document]=documents.firstNamed(paths);path>=0)
            throw std::runtime_error("Asset move blocked by "+names[size_t(document)]+" reference: "+paths[size_t(path)].first);
    };
    fledge::JoinedDocuments open,saved;
    open.add(currentMap.dump(-1));open.add(rules.dump(-1));
    check(open,{"current map","rules"});
    std::vector<std::string> names;
    studioVisitSavedMaps(project,manifest,[&](std::string text,const std::string& file,const std::string& name){
        saved.add(text,file);names.push_back(name);
    });
    check(saved,names);
    if(checkGltf)studioCheckGltfAssetPaths(project,paths);
}
// Conservative candidates, not schema-validated rewrite locations. Explicit
// content/ paths (including missing assets) or exact existing catalog paths
// are reported; arbitrary substrings and dynamic scripts are not interpreted.
inline void studioAppendMapReferences(const fledge::JoinedDocuments& documents,const std::vector<std::string>& names,
    const std::map<std::string,std::string>& guids,std::vector<StudioAssetReference>& refs){
    std::vector<std::string_view> files;
    files.reserve(guids.size());
    for(const auto& [path,guid]:guids){(void)guid;files.push_back(path);}
    for(auto& place:documents.candidates(files,32768-refs.size())){
        const auto found=guids.find(place.path);
        refs.push_back({names[size_t(place.document)],"map",std::move(place.pointer),std::move(place.path),
            found==guids.end()?std::string{}:found->second,false});
    }
}
inline std::vector<StudioAssetReference> studioCollectProjectAssetReferences(
    const std::filesystem::path& project,const Json& materials,const Json& rules,
    const Json& currentMap,const Json& manifest,const std::vector<StudioAssetEntry>& assets,
    StudioDependencyCoverage* coverage=nullptr){
    auto refs=studioCollectAssetReferences(materials,rules,assets);
    if(refs.size()>32768)throw std::runtime_error("Asset reference result budget exceeded");
    const auto guids=studioReferenceGuids(assets);
    fledge::JoinedDocuments documents;
    std::vector<std::string> names{"current map"};
    documents.add(currentMap.dump(-1));
    studioVisitSavedMaps(project,manifest,[&](std::string text,const std::string& file,const std::string& name){
        documents.add(text,file);names.push_back(name);
    });
    studioAppendMapReferences(documents,names,guids,refs);
    auto gltf=studioCollectGltfReferences(project,guids,coverage);
    if(gltf.size()>32768-refs.size())throw std::runtime_error("Asset reference result budget exceeded");
    refs.insert(refs.end(),gltf.begin(),gltf.end());
    return refs;
}
// Both directions of one selected asset, without substring matches.
inline std::vector<StudioAssetReference> studioAssetDependencyEdges(
    const std::vector<StudioAssetReference>& refs,const std::string& path,bool directory){
    const auto target="content/"+path;
    std::vector<StudioAssetReference> out;
    for(const auto& ref:refs)
        if(studioReferenceMatchesPath(ref.path,target,directory)||
           studioReferenceMatchesPath(ref.document,target,directory))out.push_back(ref);
    return out;
}
// The nearest edges first. Only asset documents lead on, not maps, materials
// and rules; an edge that closes a circle is marked.
struct StudioDependencyVisit {size_t edge=0,depth=0;bool cycle=false;};
inline std::vector<StudioDependencyVisit> studioTraverseAssetDependencies(
    const std::vector<StudioAssetReference>& refs,const std::string& path,bool directory,
    bool reverse,size_t maxDepth){
    if(maxDepth<1||maxDepth>16)throw std::runtime_error("Invalid dependency depth");
    std::vector<StudioDependencyVisit> result;
    for(const auto& found:fledge::reachedLinks(studioAssetLinks(refs),"content/"+path,directory,reverse,int(maxDepth)))
        result.push_back({size_t(found.link),size_t(found.depth),found.cycle!=0});
    return result;
}
inline Json studioReferenceGraphJson(const std::vector<StudioAssetReference>& refs) {
    Json result = Json::array();
    for (const auto& ref : refs) {
        Json row = Json::object();
        row.set("document", Json::string(ref.document));
        row.set("owner", Json::string(ref.owner));
        row.set("field", Json::string(ref.field));
        row.set("path", Json::string(ref.path));
        row.set("guid", Json::string(ref.guid));
        row.set("writable", Json::fromBool(ref.writable));
        result.push(std::move(row));
    }
    return result;
}

inline Json studioDependencyTraversalJson(const std::vector<StudioAssetReference>& refs,
    const std::string& path,bool directory,size_t depth){
    Json out=Json::array();
    for(bool reverse:{true,false}){
        for(const auto& visit:studioTraverseAssetDependencies(refs,path,directory,reverse,depth)){
            auto rows=studioReferenceGraphJson({refs[visit.edge]});
            auto row=rows[0];
            row.set("direction",Json::string(reverse?"incoming":"outgoing"));
            row.set("depth",Json::number(static_cast<int64_t>(visit.depth)));
            row.set("cycle",Json::fromBool(visit.cycle));
            out.push(std::move(row));
        }
    }
    return out;
}

// Page only the selected direction while hashing the complete selected graph
// and coverage. A subsequent page cannot silently mix two graph snapshots.
inline Json studioDependencyPage(const std::vector<StudioAssetReference>& refs,
    const std::string& path,bool directory,size_t depth,const std::string& direction,
    size_t offset,size_t limit,const Json& coverage,const std::string& expectedToken){
    std::vector<fledge::LinkOwner> owners;
    owners.reserve(refs.size());
    for(const auto& ref:refs)owners.push_back({ref.owner,ref.field,ref.guid,ref.writable});
    const auto whole=[](size_t value){return int(std::min<size_t>(value,1u<<20));}; // more is refused there
    return Json::parse(fledge::linkPage(studioAssetLinks(refs),owners,
        {path,directory,whole(depth),direction,expectedToken,whole(offset),whole(limit)},coverage.dump(-1)));
}

} // namespace nemi::studio

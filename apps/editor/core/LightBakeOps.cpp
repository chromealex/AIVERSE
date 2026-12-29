#include "LightBakeOps.h"
#include "BrandingOps.h"
#include "FledgeOps.h"
#include "apps/editor/fledge/Call.h"
#include "apps/editor/fledge/EditorOps.h"
#include "PrismaOps.h"
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace nemi::editor {

namespace fs = std::filesystem;

std::string lightBakeMapRel(const Workspace& ws) {
    if (ws.map.path.empty() || ws.project.dir.empty()) return {};
    const fs::path relative=ws.relative(ws.map.path);
    if(relative.empty() || relative.is_absolute() || *relative.begin()=="..")return {};
    return relative.generic_string();
}

bake::BakeSettings lightBakeSettings(const Workspace& ws) {
    bake::BakeSettings s;
    std::string err;
    if (const Json& b = ws.map.data.extra["bake"]; b.isObject()) bake::settingsFromJson(b.dump(-1), s, err);
    return s;
}

void applyLightBakeSettings(Workspace& ws,const bake::BakeSettings& settings) {
    Json block=Json::parse(bake::settingsToJson(settings));
    ws.map.beginEdit();
    ws.map.data.extra.set("bake",std::move(block));
    ws.map.touched();
}

static Json bakeIndex(const std::string& dir,const std::string& rel,Json& index) {
    Json r = Json::object();
    if (rel.empty() || dir.empty()) { r.set("exists", Json::fromBool(false)); return r; }
    const std::string folder = bake::bakeFolderFor(rel);
    r.set("folder", Json::string(folder));
    auto read = [&dir](const std::string& p, std::string& out) {
        std::ifstream f(dir + "/" + p, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
    bake::LightmapData d;
    std::string err;
    if (!bake::readLightmapHeader(folder, read, d, err, &index)) { r.set("exists", Json::fromBool(false)); return r; }
    r.set("exists", Json::fromBool(true));
    r.set("hash", Json::string(bake::hex64(d.hash)));
    r.set("rgbmRange",Json::number(d.rgbmRange,6));
    r.set("mode", Json::string(bake::bakedModeName(d.mode)));
    try { r.set("settings", Json::parse(d.settingsJson)); r.set("stats", Json::parse(d.statsJson)); } catch (...) {}
    return r;
}

// What light_bake_ops.fdg calls the folder of a map. The names of the pictures in it are not shown to anybody.
static Json bakeFolder(const std::string& project,const std::string& relativeMap) {
    Json out=Json::object(),index;
    out.set("bake",bakeIndex(project,relativeMap,index));
    out.set("index",std::move(index));
    return out;
}

static Json step(const char* name,const Json& params,std::initializer_list<Json> answers) {
    Json around=Json::object(),got=Json::array();
    for(const auto& answer:answers)got.push(answer);
    around.set("got",std::move(got));
    return fledge::editorStep("bake",name,params,around);
}

Json lightBakeInfo(const Workspace& ws) {
    return step("lightbake_get",Json::object(),{Json::object(),bakeFolder(ws.project.dir,lightBakeMapRel(ws))})["result"]["bake"];
}

// A small picture of one page as base64.
static Json atlasPage(const std::string& project,const Json& with) {
    const auto directory=fs::path(project)/with.getStr("folder");
    const auto path=directory/with.getStr("file");
    if(fs::is_symlink(directory) || fs::is_symlink(path) || !fs::is_regular_file(path))
        throw std::runtime_error("Atlas page file unavailable");

    std::ifstream file(path,std::ios::binary | std::ios::ate);
    const auto size=file.tellg();
    if(size<24 || size>300*1024*1024)throw std::runtime_error("Invalid atlas page size");
    file.seekg(0);
    unsigned char header[24];
    if(!file.read(reinterpret_cast<char*>(header),24) || std::memcmp(header,"\x89PNG\r\n\x1a\n",8) ||
       std::memcmp(header+12,"IHDR",4))throw std::runtime_error("Invalid atlas PNG");
    auto dimension=[&](int i){return uint32_t(header[i])<<24 | uint32_t(header[i+1])<<16 |
                                     uint32_t(header[i+2])<<8 | header[i+3];};
    const uint32_t w=dimension(16),h=dimension(20);
    if(!w || !h || w>8192 || h>8192 || w!=with.getInt("width") || h!=with.getInt("height"))
        throw std::runtime_error("Atlas dimensions differ from the bake header");
    std::string bytes(static_cast<size_t>(size),'\0');
    file.seekg(0);
    render::Image image;
    if(!file.read(bytes.data(),size) || !render::decodeImage(bytes,image) ||
       image.rgba.size()!=size_t(w)*h*4)throw std::runtime_error("Cannot decode atlas page");

    using namespace fledge::detail;
    const BriefEditorMemory memory;
    const auto small=nemi_editor_fdg_bake_picture_size(int(w),int(h));
    const auto pixels=nemi_editor_fdg_bake_picture(items(std::span<const uint8_t>(image.rgba)),int(w),int(h),float(with["range"].toDouble()),with.getBool("mask"));
    return Json::string(base64Encode(encodePngRgba(int(small.ptr[0]),int(small.ptr[1]),std::vector<uint8_t>(pixels.ptr,pixels.ptr+pixels.len))));
}

Json lightBakeAtlasPreview(const std::string& project,const std::string& relativeMap,const Json& params) {
    const auto folder=bakeFolder(project,relativeMap);
    const auto page=atlasPage(project,step("lightbake_atlas_preview",params,{folder})["ask"].items()[1]);
    return step("lightbake_atlas_preview",params,{folder,page})["result"];
}

void registerLightBakeRuntimeOps(Workspace& ws,const LightBakeRuntimeHandler& handler) {
    auto add=[&](const char* name,const char* description,Json schema) {
        ws.registerOp({name,description,std::move(schema),[handler,name](const Json& params){
            if(!handler)throw std::runtime_error("Open a Studio project and connect to its editor link");
            return handler(name,params);
        },true});
    };
    Json schema=Json::object();
    for(const auto& op:ws.ops())if(op.name=="lightbake_set"){schema=op.schema;break;}
    schema.member("properties").set("force",Json::parse(R"({"type":"boolean"})"));
    add("lightbake_bake","Start baking the open map in the background. Optional settings update the map. Poll lightbake_status for progress.",std::move(schema));
    add("lightbake_status","Read background bake progress, the last result and the open map's baked lighting statistics.",Json::object());
}

void registerLightBakeOps(Workspace& ws) {
    registerFledgeOps(ws,"bake");
    registerLightBakeRuntimeOps(ws);
}

// What apps/editor/fledge/light_bake_ops.fdg asks for: "bake.settings" with changes gives the settings of the map with them, "bake.folder" what
// was baked, "bake.page" a small picture, "bake.clear" deletes all of it.
std::optional<Json> bakeAnswer(const Workspace& ws,const std::string& what,const Json& with) {
    if(what=="bake.settings"){
        auto settings=lightBakeSettings(ws);
        std::string error;
        if(with.size() && !bake::settingsFromJson(with.dump(-1),settings,error))throw std::runtime_error(error);
        return Json::parse(bake::settingsToJson(settings));
    }
    if(what=="bake.folder")return bakeFolder(ws.project.dir,lightBakeMapRel(ws));
    if(what=="bake.page")return atlasPage(ws.project.dir,with);
    if(what!="bake.clear")return {};
    const std::string map=lightBakeMapRel(ws);
    if(map.empty() || ws.project.dir.empty())throw std::runtime_error("no saved map is open");
    const auto folder=bake::bakeFolderFor(map);
    std::error_code ec;
    const auto removed=fs::remove_all(fs::path(ws.project.dir)/folder,ec);
    if(ec)throw std::runtime_error(folder+": "+ec.message());
    Json out=Json::object();
    out.set("folder",Json::string(folder));
    out.set("removed",Json::number(int64_t(removed)));
    return out;
}

} // namespace nemi::editor

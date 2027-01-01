// What the operations of lens_ops.fdg need of the engine: cameras.json as a file, the loader of cameras, presets.
#include "LensOps.h"
#include "engine/core/Hash.h"
#include "engine/data/CameraPresets.h"
#include "engine/sim/CameraSceneAsset.h"
#include "engine/render/CameraLensPhysics.h"
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
constexpr size_t maxBytes = 1024 * 1024;
fs::path assetPath(const std::string& projectDir) {
    if (projectDir.empty()) throw std::runtime_error("open_game first");
    const fs::path path = fs::path(projectDir) / "cameras.json";
    if (fs::is_symlink(fs::symlink_status(path)))
        throw std::runtime_error("LENS refuses a symlink cameras.json");
    return path;
}
std::string revisionOf(const std::string& bytes) {
    Hasher h;
    h.bytes(bytes.data(), bytes.size());
    char text[17];
    std::snprintf(text, sizeof text, "%016llx", static_cast<unsigned long long>(h.value()));
    return text;
}
// Bytes of the current file; nullopt when it does not exist.
std::optional<std::string> readBytes(const fs::path& path) {
    if (!fs::exists(fs::symlink_status(path))) return std::nullopt;
    if (!fs::is_regular_file(path) || fs::file_size(path) > maxBytes)
        throw std::runtime_error("cameras.json must be a regular file of at most 1 MiB");
    std::ifstream input(path, std::ios::binary);
    std::string text(maxBytes + 1, '\0');
    input.read(text.data(), std::streamsize(text.size()));
    if (input.bad()) throw std::runtime_error("cannot read cameras.json");
    text.resize(size_t(input.gcount()));
    if (text.size() > maxBytes) throw std::runtime_error("cameras.json exceeds 1 MiB");
    return text;
}
std::string currentRevision(const std::optional<std::string>& bytes) { return bytes ? revisionOf(*bytes) : "missing"; }

Json file(const Workspace& ws) {
    const auto bytes = readBytes(assetPath(ws.project.dir));
    Json out = Json::object();
    out.set("revision", Json::string(currentRevision(bytes)));
    if (bytes) out.set("text", Json::string(*bytes));
    return out;
}

// With the readings of the lens of the camera `opticsId`, if it is there.
Json check(const Json& scene, int64_t opticsId) {
    World world;
    SceneHierarchy hierarchy;
    std::string error;
    Json response = Json::object();
    const bool valid = loadCameraScene(world, hierarchy, scene, nullptr, &error);
    response.set("ok", Json::fromBool(valid));
    if (!valid) response.set("error", Json::string(error));
    else {
        if(opticsId>0)world.eachExistingConst<CameraLensComponent>([&](Entity entity,const CameraLensComponent& lens) {
            const auto* name=world.tryGetConst<CameraNameComponent>(entity);
            if(!name || name->stableId!=uint64_t(opticsId))return;
            const auto values=render::cameraLensValues(lens);
            if(!render::cameraLensValuesValid(values))return;
            Json readings=Json::object();
            readings.set("ev100",Json::number(render::cameraLensEV100(values),8));
            readings.set("exposureStops",Json::number(render::cameraLensExposureStops(values,lens.exposureCompensation.toDouble()),8));
            const auto dof=render::cameraLensDepthOfField(values,1080);
            if(dof.valid){
                readings.set("nearMetres",Json::number(dof.nearMetres,8));
                readings.set("hyperfocalMetres",Json::number(dof.hyperfocalMetres,8));
                readings.set("farInfinite",Json::fromBool(dof.farInfinite));
                if(!dof.farInfinite)readings.set("farMetres",Json::number(dof.farMetres,8));
            }
            response.set("optics",std::move(readings));
        });
        response.set("normalizedScene", cameraSceneToJson(world));
    }
    return response;
}

// Nothing in the answer: somebody else wrote the file since it was read.
Json save(const Workspace& ws, const std::string& text, const std::string& expected) {
    const auto destination = assetPath(ws.project.dir);
    if (currentRevision(readBytes(destination)) != expected) return Json::object();
    // An exclusively created sibling directory avoids shared temporary files and
    // leaves the previous asset untouched on validation/write/rename failures.
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto temporary = destination.parent_path() / (".lens-save-" + std::to_string(stamp));
    if (!fs::create_directory(temporary)) throw std::runtime_error("cannot stage camera scene");
    struct Cleanup { fs::path path; ~Cleanup() { std::error_code ec; fs::remove_all(path, ec); } } cleanup{temporary};
    const auto staged = temporary / "cameras.json";
    {
        std::ofstream out(staged, std::ios::binary);
        out << text;
        out.close();
        if (!out) throw std::runtime_error("cannot write staged camera scene");
    }
    std::error_code ec;
    fs::rename(staged, destination, ec); // Never delete last-good data as a fallback.
    if (ec) throw std::runtime_error("cannot replace cameras.json: " + ec.message());
    Json out = Json::object();
    out.set("revision", Json::string(revisionOf(text)));
    return out;
}

Json presets() {
    Json list = Json::array();
    for (const auto& name : render::cameraPresetNames()) {
        Json item = Json::object();
        item.set("name", Json::string(name));
        item.set("body", Json::string(render::cameraPresetBody(name)));
        item.set("keys", render::cameraPresets()[name]);
        list.push(std::move(item));
    }
    return list;
}
} // namespace

std::optional<Json> lensAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "lens.file") return file(ws);
    if (what == "lens.check") return check(with["scene"], with.getInt("optics"));
    if (what == "lens.save") return save(ws, with.getStr("text"), with.getStr("revision"));
    if (what == "lens.presets") return presets();
    return std::nullopt;
}
} // namespace nemi::editor

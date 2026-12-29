// Models from pictures, from generators and in packs for the operations of apps/editor/fledge/model_part_ops.fdg: files, and what
// libraries/modeling draws, measures and builds.
#include "ModelingOps.h"
#include "BrandingOps.h"
#include "engine/data/Base64.h"
#include <nemilib/modeling/AssetPack.h>
#include <nemilib/modeling/Generators.h>
#include <nemilib/modeling/ImageMatch.h>
#include <nemilib/modeling/Modeling.h>
#include <nemilib/modeling/Outline.h>
#include <algorithm>
#include <filesystem>
#include <fstream>

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
using modeling::require;

fs::path projectRoot(const Workspace& ws) {
    require(!ws.project.dir.empty(), "open a project first");
    return fs::weakly_canonical(ws.project.dir);
}
fs::path inside(const fs::path& root, const fs::path& relative) {
    auto p = fs::weakly_canonical(root / relative);
    auto rel = p.lexically_relative(root);
    require(!rel.empty() && *rel.begin() != "..", "path escapes the project");
    return p;
}
fs::path packFile(const Workspace& ws, const std::string& id) { return inside(projectRoot(ws), fs::path("models") / "packs" / (id + ".pack.json")); }
fs::path exportDir(const Workspace& ws, const std::string& id) { return inside(projectRoot(ws), fs::path("Builds") / "packages" / "models" / id); }
std::string readFile(const fs::path &p, size_t limit) {
    require(fs::is_regular_file(p) && !fs::is_symlink(p), "file not found: " + p.filename().string());
    require(fs::file_size(p) <= limit, "file too large: " + p.filename().string());
    std::ifstream f(p, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(f), {});
}
void writeFile(const fs::path &p, const std::string &bytes) {
    fs::create_directories(p.parent_path());
    auto tmp = p;
    tmp += ".writing";
    {
        std::ofstream f(tmp, std::ios::binary);
        f.write(bytes.data(), std::streamsize(bytes.size()));
        require(bool(f), "failed to write " + p.filename().string());
    }
    fs::rename(tmp, p);
}
Json modelDocument(const Workspace &ws, const std::string &name) {
    const auto file = inside(projectRoot(ws), fs::path("models") / "source" / (name + ".model.json"));
    require(fs::is_regular_file(file), "model source '" + name + "' not found (models/source/" + name + ".model.json)");
    auto state = Json::parse(readFile(file, 40u * 1024 * 1024));
    require(state["document"].isObject(), "model source '" + name + "' has no document");
    return state["document"];
}
std::string unbase64(std::string_view text, const char* wrong) {
    std::string out;
    require(data::base64DecodeLenient(text, out, true), wrong);
    return out;
}
std::string previewBytes(const std::string& in) {
    std::string_view text = in;
    if (const auto comma = text.find("base64,"); comma != std::string_view::npos) text.remove_prefix(comma + 7);   // data: URL
    return unbase64(text, "preview is not base64");
}

// ---- packs

Json packOf(const Workspace& ws, const Json& with) {
    return with.has("pack") ? with["pack"] : Json::parse(readFile(packFile(ws, with.getStr("id")), 1024 * 1024));
}
Json packs(const Workspace& ws) {
    const auto dir = projectRoot(ws) / "models" / "packs";
    std::vector<fs::path> files;
    if (fs::is_directory(dir))
        for (auto& e : fs::directory_iterator(dir))
            if (e.is_regular_file() && e.path().filename().string().ends_with(".pack.json")) files.push_back(e.path());
    std::sort(files.begin(), files.end());
    auto all = Json::array();
    for (auto& f : files) {
        auto one = Json::object();
        one.set("file", Json::string(f.filename().string()));
        try {
            one.set("pack", Json::parse(readFile(f, 1024 * 1024)));
            one.set("exported", Json::fromBool(fs::is_regular_file(exportDir(ws, one["pack"].getStr("id")) / "aiverse.package.json")));
        } catch (const std::exception& e) { one.set("error", Json::string(e.what())); }
        all.push(one);
    }
    return all;
}
Json exportPack(const Workspace& ws, const Json& with) {
    const auto raw = packOf(ws, with);
    const auto spec = modeling::assetPackSpec(raw);
    std::vector<modeling::AssetPackInput> inputs;
    for (const auto& m : spec["models"].items()) {
        modeling::AssetPackInput in;
        in.name = m.getStr("name");
        in.document = modelDocument(ws, in.name);
        if (with["previews"][in.name].isString()) in.previewImage = previewBytes(with["previews"].getStr(in.name));
        inputs.push_back(std::move(in));
    }
    auto pack = modeling::buildAssetPack(raw, inputs);
    const auto dir = exportDir(ws, spec.getStr("id"));
    const auto staging = fs::path(dir.string() + ".writing");
    std::error_code ec;
    fs::remove_all(staging, ec);
    for (const auto& f : pack.files) writeFile(staging / fs::path(f.path), f.bytes);
    fs::remove_all(dir, ec);
    fs::create_directories(dir.parent_path());
    fs::rename(staging, dir);
    auto r = pack.report;
    r.set("path", Json::string(ws.relative(dir.string())));
    r.set("manifest", pack.manifest);
    auto files = Json::array();
    for (const auto& f : pack.files) files.push(Json::string(f.path));
    r.set("fileList", files);
    return r;
}

// ---- generators

// Size, triangle count and warnings of a generated document (what an agent compares variants by).
Json summary(const Json& doc) {
    auto built = modeling::build(doc);
    auto d = modeling::describeModel(*built.model);
    auto s = Json::object();
    s.set("size", d["size"]);
    s.set("triangles", built.report["triangles"]);
    s.set("nodes", Json::number(int64_t(doc["nodes"].size())));
    if (d["warnings"].size()) s.set("warnings", d["warnings"]);
    return s;
}
Json variants(const Json& with) {
    auto list = modeling::generatorVariants(with.getStr("kind"), with["parameters"], uint64_t(with["seed"].toDouble()), int(with.getInt("count")), with["options"]);
    auto out = Json::array();
    for (auto& v : list.items()) {
        auto e = Json::object();
        e.set("seed", v["seed"]);
        e.set("parameters", v["parameters"]);
        if (with.getBool("summary")) e.set("summary", summary(v["document"]));
        if (with.getBool("documents")) e.set("document", v["document"]);
        out.push(e);
    }
    return out;
}

// ---- pictures

struct Picture {
    std::vector<uint8_t> rgba;
    int w = 0, h = 0;
};
Picture pictureOf(const Workspace& ws, const Json& with) {
    std::string bytes;
    if (with.has("path")) {
        const auto name = with.getStr("path");
        const auto file = inside(projectRoot(ws), name);
        require(fs::is_regular_file(file), "'" + name + "' not found in the project");
        require(fs::file_size(file) <= (48u << 20), "'" + name + "' is larger than 48 MiB");
        std::ifstream f(file, std::ios::binary);
        bytes.assign(std::istreambuf_iterator<char>(f), {});
    } else {
        const std::string text = with.getStr("picture");
        const size_t data = text.starts_with("data:") ? std::min(text.size(), text.find(',') + 1) : 0;
        bytes = unbase64(std::string_view(text).substr(data), "picture: invalid base64");
    }
    Picture out;
    std::string error;
    require(modeling::decodeReferenceImage(bytes, out.rgba, out.w, out.h, error), error);
    return out;
}
Json pngJson(const std::vector<uint8_t>& rgba, int w, int h) { return Json::string(base64Encode(modeling::encodeRgbaPng(rgba, w, h))); }

Json view(const Workspace& ws, const Json& with) {
    modeling::setModelingProjectRoot(ws.project.dir);
    const auto spec = modeling::viewSpec(with["view"]);
    auto built = modeling::build(with["document"]);
    const auto view = modeling::renderView(*built.model, spec);
    auto r = Json::object();
    r.set("camera", view.camera);
    auto size = Json::array();
    for (float c : {view.high.x - view.low.x, view.high.y - view.low.y, view.high.z - view.low.z}) size.push(Json::number(double(c), 4));
    r.set("size", size);
    r.set("width", Json::number(int64_t(spec.width)));
    r.set("height", Json::number(int64_t(spec.height)));
    r.set("png_base64", pngJson(view.rgba, spec.width, spec.height));
    if (!with.has("match")) return r;
    const auto given = pictureOf(ws, with);
    const auto picture = modeling::extractSilhouette(given.rgba, given.w, given.h, with["mask"]);
    std::vector<uint8_t> overlay;
    r.set("match", modeling::matchSilhouettes(view, picture, with["match"], &overlay));
    r.set("silhouette", modeling::silhouetteSummary(picture));
    if (!overlay.empty()) r.set("overlay_png_base64", pngJson(overlay, spec.width, spec.height));
    return r;
}
Json reference(const Workspace& ws, const Json& with) {
    const auto given = pictureOf(ws, with);
    const auto picture = modeling::extractSilhouette(given.rgba, given.w, given.h, with["mask"]);
    auto r = Json::object();
    r.set("summary", modeling::silhouetteSummary(picture));
    r.set("mask", pngJson(modeling::maskImage(picture), given.w, given.h));
    if (!picture.pixels) return r;
    const float height = modeling::number(with["height"], 1, "height"), tolerance = modeling::number(with["tolerance"], 1.5f, "tolerance");
    r.set("depth", Json::number(double(height) * .1, 4));
    r.set("contours", modeling::silhouetteContours(picture, height, tolerance));
    r.set("profile", modeling::latheProfile(picture, height, int(with.getInt("samples"))));
    return r;
}
} // namespace

std::optional<Json> modelPartAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("modelpart.")) return {};
    const std::string kind = what.substr(10);
    if (kind == "generators") return modeling::generatorCatalog();
    if (kind == "variants") return variants(with);
    if (kind == "view") return view(ws, with);
    if (kind == "reference") return reference(ws, with);
    if (kind == "packs") return packs(ws);
    if (kind == "export") return exportPack(ws, with);
    auto r = Json::object();
    if (kind == "generate") {
        r.set("document", modeling::generateDocument(with.getStr("kind"), with["parameters"], uint64_t(with["seed"].toDouble()), with["options"]));
        r.set("summary", summary(r["document"]));
        return r;
    }
    if (kind == "outline") {
        modeling::setModelingProjectRoot(ws.project.dir);
        if (with.isObject()) r = modeling::outlineInfo(with);
        r.set("fonts", modeling::builtinFonts());
        return r;
    }
    if (kind == "pack") {
        r.set("pack", packOf(ws, with));
        r.set("spec", modeling::assetPackSpec(r["pack"]));
        return r;
    }
    if (kind == "sources") {
        for (const auto& name : with.items()) modelDocument(ws, name.str());
        return r;
    }
    if (kind == "exported") {
        const auto dir = exportDir(ws, with.str());
        return fs::is_regular_file(dir / "aiverse.package.json") ? Json::string(dir.string()) : Json();
    }
    return {};
}
} // namespace nemi::editor

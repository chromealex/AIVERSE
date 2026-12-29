// Models for the operations of apps/editor/fledge/modeling_ops.fdg: files, and what libraries/modeling makes of a document.
#include "ModelingOps.h"
#include "FledgeOps.h"
#include "ModelingPackOps.h"
#include "BrandingOps.h"
#include "PrismaOps.h"
#include "StudioPlugin.h"
#include "engine/fx/SpectraParticleVolumeTexture.h"
#include "engine/render/BspVisibility.h"
#include <nemilib/modeling/Modeling.h>
#include <nemilib/modeling/SculptDocument.h>
#include <nemilib/modeling/Inspector.h>
#include <nemilib/modeling/Joints.h>
#include <nemilib/modeling/Outline.h>
#include "engine/destruction/Preview.h"
#include <filesystem>
#include <fstream>
#include <future>
#include <mutex>
#include <set>
#include <chrono>
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX // windows.h must not define min/max macros (std::min below)
#endif
#include <windows.h>
#endif
namespace nemi::editor {
namespace {
namespace fs = std::filesystem;
using modeling::require;
struct Job {
    std::string id;
    int64_t revision = 0;
    std::shared_ptr<std::atomic<bool>> cancel;
    std::future<Json> result;
    Json finished;
};
struct Service {
    modeling::GeometryCache cache;
    std::mutex mutex;
    std::vector<Job> jobs;
    uint64_t serial = 0;
    ~Service() {
        for (auto &j : jobs)
            j.cancel->store(true);
    }
};
Service& service() {
    static Service s;
    return s;
}
fs::path path(const Workspace &ws, const std::string &name) {
    require(!ws.project.dir.empty(), "open a project first");
    require(!name.empty() && name.size() <= 64 &&
                name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") ==
                    std::string::npos,
            "name must contain 1..64 letters, digits, _ or -");
    auto root = fs::weakly_canonical(ws.project.dir);
    modeling::setModelingProjectRoot(root.string());   // project fonts / SVG files of text and logo geometry
    auto p = fs::weakly_canonical(root / "models" / "source" / (name + ".model.json"));
    auto rel = p.lexically_relative(root);
    require(!rel.empty() && *rel.begin() != "..", "model path escapes project");
    return p;
}
Json read(const fs::path &p) {
    require(fs::is_regular_file(p), "model document not found");
    require(fs::file_size(p) <= 40 * 1024 * 1024, "model history exceeds 40 MiB");
    auto state = Json::parseFile(p.string());
    require(state["document"].isObject() && state["revision"].isNumber(), "invalid authoring state");
    return state;
}
void atomicWrite(const fs::path &p, const std::string &bytes) {
    fs::create_directories(p.parent_path());
    auto tmp = p;
    tmp += ".writing";
    require(!fs::exists(tmp) && !fs::is_symlink(tmp), "temporary output exists; resolve interrupted write first");
    try {
        std::ofstream f(tmp, std::ios::binary);
        f.write(bytes.data(), std::streamsize(bytes.size()));
        f.close();
        require(bool(f), "failed to write asset");
#if defined(_WIN32)
        require(MoveFileExW(tmp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0,
                "failed to replace asset");
#else
        fs::rename(tmp, p);
#endif
    } catch (...) {
        std::error_code ec;
        fs::remove(tmp, ec);
        throw;
    }
}
std::string output(const Workspace &ws, const std::string &name) {
    auto source = path(ws, name);
    auto root = fs::weakly_canonical(ws.project.dir);
    auto dest = fs::weakly_canonical(source.parent_path().parent_path() / (name + ".glb"));
    auto rel = dest.lexically_relative(root);
    require(!rel.empty() && *rel.begin() != "..", "export path escapes project");
    return dest.string();
}

modeling::Build built(const Json& document) { return modeling::build(document, nullptr, &service().cache); }

// The document that `how` makes of another one, and what is to be said of it. It is built once: only what can be built is written.
Json made(const std::string& how, const Json& document, const Json& p) {
    Json out = Json::object();
    const auto next = [&]() -> Json {
        if (how == "same") return document;
        if (how == "empty") return modeling::emptyDocument();
        if (how == "robot") return modeling::robotDocument();
        if (how == "graph") {
            Json doc = document;
            doc.set("graph", p["graph"]);
            return doc;
        }
        if (how == "edit") return modeling::edit(document, p["commands"]);
        if (how == "weights") return modeling::autoWeights(document, p);
        if (how == "duplicate") return modeling::duplicateParts(document, p);
        if (how == "place") return modeling::placeOnSurface(document, p.getStr("node"), p.getStr("onto"), p, &service().cache);
        if (how == "mirror") return modeling::mirrorNode(document, p.getStr("node"), p.getStr("newId"), p.getStr("axis", "x"));
        if (how == "joint") return modeling::setJoint(document, p.getStr("node"), p["joint"]);
        if (how == "pose") return modeling::setJointValues(document, p["values"], p.getBool("clamp", true));
        if (how == "joint-clip") return modeling::jointClip(document, p);
        if (how == "sculpt") return modeling::sculptDocument(document, p.getStr("node"), p["stroke"]);
        if (how == "gizmo")
            return modeling::gizmoEdit(document, p.getStr("node"), p.getStr("mode", "translate"), modeling::number(p["dx"], 0, "dx"),
                                       modeling::number(p["dy"], 0, "dy"), modeling::number(p["yaw"], .65f, "yaw"),
                                       modeling::number(p["pitch"], .4f, "pitch"), p["snap"]);
        require(how == "fracture", "unknown change " + how);
        const Json pieces = modeling::fractureDocument(document, p.getStr("node"), int(p.getInt("pieces", 8)), uint64_t(p.getInt("seed", 1)));
        out.set("pieces", pieces["pieces"]);
        out.set("bonds", pieces["bonds"]);
        return pieces["document"];
    };
    Json doc = next();
    modeling::build(doc);
    out.set("document", std::move(doc));
    return out;
}

Json bodies(const modeling::Model& model, const Json& p) {
    Json options = Json::object();
    options.set("mode", Json::string(p.getStr("mode", "primitives")));
    Json r = modeling::collisionShapes(model, options);
    render::float3 origin{};
    if (const Json& at = p["origin"]; at.isArray() && at.size() == 3)
        origin = {modeling::number(at[0], 0, "origin"), modeling::number(at[1], 0, "origin"), modeling::number(at[2], 0, "origin")};
    r.set("bodies", modeling::physicsBodies(r, p.getStr("prefix", p.getStr("name", "model")), p.getStr("motion", "static"), origin));
    return r;
}

Json bodiesOfJoints(const modeling::Model& model, const Json& document, const Json& p) {
    Json options = Json::object();
    for (const char* key : {"root", "motion", "prefix", "origin", "density"})
        if (p.has(key)) options.set(key, p[key]);
    if (!p.has("prefix")) options.set("prefix", Json::string(p.getStr("name", "model")));
    return modeling::jointPhysics(model, document, options);
}

Json look(const std::string& how, Json document, const Json& p) {
    if (how == "joints") {
        Json r = modeling::jointList(document);
        r.set("catalog", modeling::jointCatalog());
        return r;
    }
    if (how == "posed") {
        Json r = Json::object();
        r.set("posed", modeling::setJointValues(document, p["values"], p.getBool("clamp", true)));
        r.set("joints", modeling::jointList(r["posed"])["joints"]);
        return r;
    }
    if (how == "sweep") return modeling::jointSweep(document, p.getStr("node"), p, &service().cache);
    const Json marks = document["inspector"];
    if (how == "inspect") document.erase("inspector");
    const auto b = built(document);
    const auto& model = *b.model;
    if (how == "inspect") return modeling::inspectModel(model, marks, p);
    if (how == "report") return b.report;
    if (how == "sample") return modeling::sample(model, p);
    if (how == "collision") return bodies(model, p);
    if (how == "physics") return bodiesOfJoints(model, document, p);
    if (how == "snap") return modeling::snapPoint(model, modeling::vector3(p["point"], {}, "point"), p);
    if (how == "describe") {
        Json r = modeling::describeModel(model);
        r.set("triangles", b.report["triangles"]);
        return r;
    }
    require(how == "pick", "unknown look " + how);
    const auto camera = modeling::previewCamera(model, modeling::number(p["yaw"], .65f, "yaw"), modeling::number(p["pitch"], .4f, "pitch"));
    return modeling::pickJson(model, modeling::pickModel(model, camera, modeling::number(p["x"], .5f, "x"), modeling::number(p["y"], .5f, "y")));
}

// A model of the project as the engine loads it.
Json info(const Workspace& ws, const std::string& model) {
    auto root = fs::weakly_canonical(ws.project.dir);
    std::vector<std::string> warnings;
    auto m = render::loadModel(
        model,
        [&](const std::string &relative, std::string &bytes) {
            auto file = fs::weakly_canonical(root / relative);
            auto rel = file.lexically_relative(root);
            if (rel.empty() || *rel.begin() == ".." || !fs::is_regular_file(file) ||
                fs::file_size(file) > 128 * 1024 * 1024)
                return false;
            std::ifstream f(file, std::ios::binary);
            bytes.assign(std::istreambuf_iterator<char>(f), {});
            return bool(f) || f.eof();
        },
        &warnings);
    auto r = Json::object(), nodes = Json::array(), clips = Json::array(), materials = Json::array(),
         notes = Json::array();
    for (auto &n : m->nodes)
        nodes.push(Json::string(n.name));
    for (auto &c : m->clips) {
        auto j = Json::object();
        j.set("name", Json::string(c.name));
        j.set("duration", Json::number(double(c.duration), 6));
        clips.push(j);
    }
    for (auto &mt : m->materials)
        materials.push(Json::string(mt.name));
    for (auto &w : warnings)
        notes.push(Json::string(w));
    r.set("nodes", nodes);
    r.set("clips", clips);
    r.set("materials", materials);
    r.set("warnings", notes);
    if (const auto& bsp=m->bspVisibility) {
        std::set<int> pages;
        size_t illuminated=0;
        for (int page:bsp->lightmapImages)if(page>=0){pages.insert(page);++illuminated;}
        auto info=Json::object();
        info.set("surfaces",Json::number(int64_t(bsp->lightmapImages.size())));
        info.set("lightmappedSurfaces",Json::number(int64_t(illuminated)));
        info.set("lightmapPages",Json::number(int64_t(pages.size())));
        info.set("visibilityClusters",Json::number(int64_t(bsp->rowBytes?bsp->rows.size()/bsp->rowBytes:0)));
        r.set("bsp",std::move(info));
    }
    return r;
}

Json cloud(const Workspace& ws, const Json& p) {
    const fs::path requested(p.getStr("path"));
    require(!ws.project.dir.empty() && !requested.empty() && requested.is_relative() &&
        requested.extension()==".spvt","expected a project-relative .spvt file");
    const auto root=fs::canonical(ws.project.dir);
    const auto file=fs::canonical(root/requested);
    const auto relative=file.lexically_relative(root);
    require(!relative.empty() && *relative.begin()!=".." && fs::is_regular_file(file),
            "density texture outside project");
    const auto size=fs::file_size(file);
    require(size<=spectra::kParticleVolumeTextureMaxBytes,"SPVT size exceeds limit");
    std::string bytes(size, char{});
    std::ifstream stream(file,std::ios::binary);
    require(bool(stream.read(bytes.data(),std::streamsize(size))),"could not read density texture");
    spectra::ParticleVolumeTexture texture;
    std::string error;
    const bool decoded=spectra::decodeParticleVolumeTexture(bytes,texture,error);
    require(decoded,error);
    const double requestedFrame=p.has("frame")?p["frame"].toDouble(-1):0;
    require(std::isfinite(requestedFrame) && requestedFrame==std::floor(requestedFrame) &&
            requestedFrame>=0 && requestedFrame<texture.frames,"invalid SPVT frame");
    const size_t n=texture.dimension, count=n*n*n, start=size_t(requestedFrame)*count;
    Json texels=Json::array();
    texels.itemsMut().reserve(count);
    for(size_t i=0;i<count;++i) texels.push(Json::number(int64_t(texture.density[start+i])));
    auto field=Json::object();
    field.set("op",Json::string("densityTexture"));
    field.set("dimension",Json::number(int64_t(n)));
    field.set("texels",std::move(texels));
    return field;
}

// Small pictures into the reports of baked textures.
Json textures(const Json& document, int thumb) {
    const auto built = editor::built(document);
    Json bakes = built.report.has("textureBakes") ? built.report["textureBakes"] : Json::array();
    require(thumb >= 0 && thumb <= 512, "thumbnail must be 0..512");
    if (thumb > 0) {
        Json out = Json::array();
        for (auto bake : bakes.items()) {
            Json targets = Json::array();
            for (auto target : bake["targets"].items()) {
                Json images = Json::array();
                for (auto image : target["images"].items()) {
                    const auto &im = built.model->images.at(size_t(image.getInt("image")));
                    const int w = (std::min)(thumb, im.width), h = (std::min)(thumb, im.height);
                    std::vector<uint8_t> rgba(size_t(w) * size_t(h) * 4);
                    for (int y = 0; y < h; ++y)
                        for (int x = 0; x < w; ++x) {
                            const size_t sx = size_t(x) * size_t(im.width) / size_t(w), sy = size_t(y) * size_t(im.height) / size_t(h);
                            for (int c = 0; c < 4; ++c)
                                rgba[(size_t(y) * size_t(w) + size_t(x)) * 4 + size_t(c)] =
                                    c == 3 ? 255 : im.rgba[(sy * size_t(im.width) + sx) * 4 + size_t(c)];
                        }
                    image.set("thumbnail", Json::string("data:image/png;base64," + base64Encode(encodePngRgba(w, h, rgba))));
                    images.push(image);
                }
                target.set("images", images);
                targets.push(target);
            }
            bake.set("targets", targets);
            out.push(bake);
        }
        bakes = out;
    }
    return bakes;
}

Json exported(const Workspace& ws, const Json& with) {
    const auto b = modeling::build(with["document"]);
    require(with.getBool("empty") || !b.model->meshes.empty(), "cannot export empty model");
    const auto file = output(ws, with.getStr("name"));
    atomicWrite(file, modeling::exportGlb(*b.model));
    Json r = Json::object();
    r.set("path", Json::string(ws.relative(file)));
    r.set("report", b.report);
    return r;
}

// A packet for LivePatch; its bytes do not go through the operation.
Json packet(const Json& document) {
    const auto b = built(document);
    require(!b.model->meshes.empty(), "cannot send an empty model");
    const auto bytes = modeling::livePatchModelPacket(modeling::exportGlb(*b.model));
    Json r = Json::object(), kept = Json::object();
    r.set("bytes", Json::number(int64_t(bytes.size())));
    r.set("report", b.report);
    kept.set("payload_base64", Json::string(base64Encode(bytes)));
    r.set("kept", std::move(kept));
    return r;
}

Json start(const Json& state) {
    auto& s = service();
    std::lock_guard guard(s.mutex);
    require(s.jobs.size() < 8, "job queue full; collect finished jobs");
    Job j;
    j.id = std::to_string(++s.serial);
    j.revision = state.getInt("revision");
    j.cancel = std::make_shared<std::atomic<bool>>(false);
    j.result = std::async(std::launch::async, [doc = state["document"], cancel = j.cancel, cache = &s.cache] {
        try {
            return modeling::build(doc, cancel.get(), cache).report;
        } catch (const std::exception& e) {
            Json r = Json::object();
            r.set("error", Json::string(e.what()));
            return r;
        }
    });
    s.jobs.push_back(std::move(j));
    return Json::string(s.jobs.back().id);
}

Json job(const Json& with) {
    auto& s = service();
    std::lock_guard guard(s.mutex);
    const auto it = std::find_if(s.jobs.begin(), s.jobs.end(), [&](const auto& j) { return j.id == with.getStr("id"); });
    require(it != s.jobs.end(), "unknown job");
    if (with.getBool("stop")) it->cancel->store(true);
    const bool ready = it->result.wait_for(std::chrono::seconds(0)) == std::future_status::ready;
    Json r = Json::object();
    r.set("running", Json::fromBool(!ready));
    r.set("revision", Json::number(it->revision));
    if (ready) {
        r.set("result", it->result.get());
        s.jobs.erase(it);
    }
    return r;
}

Json shattered(const Json& document, const Json& p, const Json& options) {
    const auto node = p.getStr("node");
    const Json pieces = modeling::fractureDocument(document, node, int(p.getInt("pieces", 8)), uint64_t(p.getInt("seed", 1)));
    Json r = Json::object();
    r.set("asset", modeling::destructionAsset(pieces, node, options));
    modeling::build(pieces["document"]);
    r.set("document", pieces["document"]);
    return r;
}

destruction::Asset breakable(const Workspace& ws, const std::string& name) {
    const auto root = fs::weakly_canonical(ws.project.dir);
    const auto file = fs::weakly_canonical(path(ws, name).parent_path().parent_path() / (name + ".destruction.json"));
    const auto rel = file.lexically_relative(root);
    require(!rel.empty() && *rel.begin() != "..", "asset path escapes project");
    require(fs::is_regular_file(file) && fs::file_size(file) <= 16 * 1024 * 1024, "destruction asset not found (run destruction_bake first)");
    destruction::Asset asset;
    std::string why;
    require(destruction::parseAsset(Json::parseFile(file.string()), asset, &why), "invalid destruction asset: " + why);
    return asset;
}

Json fall(const Workspace& ws, const Json& p) {
    auto asset = breakable(ws, p.getStr("name"));
    if (p["runtimeFracture"].isObject()) {
        Json j = destruction::assetJson(asset);
        j.set("runtimeFracture", p["runtimeFracture"]);
        std::string why;
        require(destruction::parseAsset(j, asset, &why), why);
    }
    std::vector<destruction::PreviewShot> shots;
    for (const Json& s : p["shots"].items()) {
        destruction::PreviewShot shot;
        shot.chunk = s.getStr("chunk");
        shot.amount = s.getInt("amount", 100);
        if (shot.chunk.empty()) {
            const Json& at = s["at"];
            shot.at = {destruction::jsonReal(at[0]), destruction::jsonReal(at[1]), destruction::jsonReal(at[2])};
            if (s.has("radius")) shot.radius = destruction::jsonReal(s["radius"]);
        }
        shots.push_back(shot);
    }
    const auto debris = p.getStr("debris") == "cosmetic" ? destruction::DebrisMode::Cosmetic : destruction::DebrisMode::Gameplay;
    return destruction::previewAsset(asset, shots, uint32_t(p.getInt("ticks", 60)), debris, p["settings"]);
}
} // namespace

std::optional<Json> modelAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("model.")) return {};
    const std::string kind = what.substr(6);
    const Json &document = with["document"], &params = with["params"];
    if (kind == "state") return read(path(ws, with.str()));
    if (kind == "make") return made(with.getStr("how"), document, params);
    if (kind == "clip") return with.getStr("how") == "bake" ? modeling::bake(document, params) : modeling::generateClip(document, params);
    if (kind == "look") return look(with.getStr("how"), document, params);
    if (kind == "stroke") return modeling::sculptScreenStroke(document, params);
    if (kind == "textures") return textures(document, int(with.getInt("thumbnail")));
    if (kind == "shatter") return shattered(document, params, with["options"]);
    if (kind == "pieces") return destruction::inspectAsset(breakable(ws, with.getStr("name")));
    if (kind == "fall") return fall(ws, with);
    if (kind == "export") return exported(ws, with);
    if (kind == "whole") return modeling::evaluateDocument(with);
    if (kind == "packet") return packet(with);
    if (kind == "start") return start(with);
    if (kind == "job") return job(with);
    if (kind == "info") return info(ws, with.str());
    if (kind == "cloud") return cloud(ws, with);
    if (kind == "catalog") return modeling::catalog();
    if (kind == "curve")
        return modeling::curveJson(modeling::sampleCurve(with["curve"], int(with.getInt("dimensions", 3)), with.getBool("closed", false)));
    if (kind == "target") {
        require(modeling::liveModelTarget(with.str()), "target must be model:TYPE[:INDEX]");
        return Json();
    }
    if (kind == "script") {
        Json r = Json::object(), log;
        r.set("document", modeling::runModelingScript(with.getStr("source"), with["parameters"], &log));
        modeling::build(r["document"]);
        r.set("log", log);
        return r;
    }
    return {};
}

void registerModelingOps(Workspace& ws) {
    registerPhotoFoliageOps(ws);
    registerStudioPlugins(ws);
    registerModelingGeneratorOps(ws);
    registerModelingPackOps(ws);   // asset packs for the package catalog
    registerFledgeOps(ws, "modeling");
}
} // namespace nemi::editor

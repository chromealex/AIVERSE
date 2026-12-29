// What the operations of material_ops.fdg need of the engine: what its parts say about a material, the names in a model, made-up pictures, and
// the lock of the project while the library is written (material_library.fdg).
#include "MaterialOps.h"
#include "GraphAssetTransaction.h"
#include "apps/editor/fledge/EditorOps.h"
#include "engine/render/MacroMaterialAuthoring.h"
#include "engine/render/Subsurface.h"
#include "engine/render/TextureGen.h"
#include "engine/render/graph/TriplanarMaterial.h"
#include "engine/render/neural/NeuralSurface.h"
#include "tools/branding/Icons.h"

namespace nemi::editor {
namespace {
namespace fs = std::filesystem;

Json texts(const std::vector<std::string>& list) {
    Json out = Json::array();
    for (const auto& text : list) out.push(Json::string(text));
    return out;
}

// A step of material_library.fdg.
Json step(const char* name, const fs::path& root, Json with = Json::object()) {
    with.set("root", Json::string(root.string()));
    return fledge::editorStep("material_library", name, with)["result"];
}

// One that changes the library, while this holds the lock of the project and of materials.json.
Json changed(Workspace& ws, const char* name, Json with) {
    const fs::path root = ws.project.dir;
    const graph_asset::Transaction held(root / "materials.json", root);
    with.set("lock", Json::string(held.target().string() + ".aiverse-write-lock"));
    Json done = step(name, root, std::move(with));
    if (done.has("note")) ws.note({Change::Rules, 0, 0, -1, -1, -1, done["note"].str()});
    return done["answer"];
}

bool readDisk(const fs::path& path, std::string& out) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return false;
    out.assign(std::istreambuf_iterator<char>(file), {});
    return true;
}

// Names of materials and nodes of a model, without its pictures; what is wrong with the file goes into the answer.
Json modelSummary(const Workspace& ws, const std::string& file) {
    Json out = Json::object();
    out.set("file", Json::string(file));
    try {
        const auto model = render::loadModel(file, [&](const std::string& path, std::string& text) { return readDisk(ws.project.dir + "/" + path, text); }, nullptr);
        Json materials = Json::array(), meshes = Json::array(), nodes = Json::array();
        for (const auto& material : model->materials) materials.push(Json::string(material.name));
        for (const auto& node : model->nodes) {
            nodes.push(Json::string(node.name));
            if (node.mesh >= 0) meshes.push(Json::string(node.name));
        }
        out.set("materials", materials);
        out.set("meshNodes", meshes);
        out.set("nodes", nodes); // "node" of material_apply is one of them with everything under it
    } catch (const std::exception& e) {
        out.set("error", Json::string(e.what()));
    }
    return out;
}

// What the parts of the engine that read these keys say: {key: [text]}.
Json saidOf(const Json& material) {
    Json found = Json::object();
    for (const auto& [key, value] : material.members()) {
        const auto note = [&, &name = key](const std::string& message) {
            if (!found.has(name)) found.set(name, Json::array());
            found.member(name).push(Json::string(message));
        };
        try {
            if (key == "shaderGraph") render::graph::compile(value, "material");
            if (key == "neural") render::neural::fromJson(value);
        } catch (const std::exception& e) { note(e.what()); }
        if (key == "aiverseMacro") {
            render::macro::MaterialProfile profile;
            std::string error;
            if (!render::macro::validateLibraryMacroProfile(value, profile, &error)) note(error);
        }
        if (key == "subsurface") {
            Json fields = value;
            fields.erase("thicknessMap"); // a picture is not read here
            render::Subsurface block;
            render::applySubsurfaceJson(block, fields, note);
        }
    }
    return found;
}

// The view of a type with one block of it changed, or without it: read by the loader, saved, and shown at once.
void setView(Workspace& ws, const Json& with) {
    const Json before = ws.project.rulesJson;
    Json& type = ws.project.rulesJson.member("types").member(with.getStr("type"));
    Json view = type["view"].isObject() ? type["view"] : Json::object();
    if (with["value"].isNull()) view.erase(with.getStr("block"));
    else view.set(with.getStr("block"), with["value"]);
    type.set("view", std::move(view));
    ws.project.rulesDirty = true;
    std::string wrong;
    if (!ws.project.reloadRules()) {
        wrong = ws.project.rulesError;
        ws.project.rulesJson = before;
        ws.project.reloadRules();
        throw std::runtime_error("rules rejected by the loader: " + wrong);
    }
    ws.note({Change::Rules, 0, 0, -1, -1, -1, with.getStr("note")});
    if (!ws.project.saveRules(&wrong)) throw std::runtime_error(wrong);
}

fs::path gameFile(const Workspace& ws, const std::string& relative) {
    const fs::path path = fs::path(relative).lexically_normal();
    if (relative.empty() || path.is_absolute() || path.string().starts_with("..")) throw std::runtime_error("path must be inside the game folder: " + relative);
    return fs::path(ws.project.dir) / path;
}

// A file that a model names, inside the project also behind its links.
fs::path modelPath(const Workspace& ws, const std::string& name) {
    const auto path = fs::weakly_canonical(gameFile(ws, name));
    const auto relative = path.lexically_relative(fs::canonical(ws.project.dir));
    if (relative.empty() || *relative.begin() == "..") throw std::runtime_error("model reference outside the project");
    for (const auto& part : relative)
        if (part == ".git" || part == ".aiverse-cache") throw std::runtime_error("reserved project path");
    return path;
}

// The rules of technique next to a model: {} or {"text"}.
Json sidecar(const Workspace& ws, const std::string& model) {
    const auto path = modelPath(ws, model);
    if (!fs::is_regular_file(path)) throw std::runtime_error("model file missing: " + model);
    const fs::path file = path.string() + ".batching.json";
    Json out = Json::object();
    if (fs::exists(fs::symlink_status(file))) out.set("text", Json::string(readProjectFileBytes(file)));
    return out;
}

// Its materials when the file next to it says `text`.
Json materialsWith(const Workspace& ws, const std::string& name, const std::string& text) {
    const auto model = render::loadModel(name, [&](const std::string& file, std::string& out) {
        if (file == name + ".batching.json") return out = text, true;
        return readDisk(modelPath(ws, file), out);
    });
    Json out = Json::array();
    for (const auto& material : model->materials) out.push(Json::string(material.name));
    return out;
}

void saveTechniques(Workspace& ws, const Json& with) {
    const auto name = with.getStr("model"), after = with.getStr("after");
    const fs::path file = modelPath(ws, name).string() + ".batching.json";
    if (with.has("before")) {
        applyProjectFileEdits(fs::canonical(ws.project.dir), {{file, with.getStr("before"), after}});
    } else {
        const fs::path stage = file.string() + ".stage";
        if (!fs::create_directory(stage)) throw std::runtime_error("material technique publication busy");
        struct Cleanup {
            fs::path path;
            ~Cleanup() { std::error_code ignored; fs::remove_all(path, ignored); }
        } const cleanup{stage};
        std::ofstream stream(stage / "payload", std::ios::binary);
        stream << after;
        stream.close();
        if (!stream) throw std::runtime_error("could not write material technique sidecar");
        fs::create_hard_link(stage / "payload", file); // never over one that has come meanwhile
    }
    ws.note({Change::Rules, 0, 0, -1, -1, -1, "Material techniques: " + name});
}

Json madeTexture(Workspace& ws, const Json& with) {
    const ProjectAssetWriteLock held(ws.project.dir);
    render::Image image;
    render::generateTexture(with["params"], image);
    const fs::path file = gameFile(ws, with.getStr("path"));
    if (!with.getBool("overwrite", true) && fs::exists(file)) throw std::runtime_error("texture already exists; choose another name");
    std::error_code ignored;
    fs::create_directories(file.parent_path(), ignored);
    const auto png = branding::encodePng({image.width, image.height, image.rgba});
    std::ofstream out(file, std::ios::binary);
    out.write(png.data(), std::streamsize(png.size()));
    out.close();
    if (!out) throw std::runtime_error("cannot write " + with.getStr("path"));
    ws.note({Change::Rules, 0, 0, -1, -1, -1, with.getStr("note")}); // materials that use it are read again
    Json made = Json::object();
    made.set("size", Json::number(int64_t(image.width)));
    made.set("bytes", Json::number(int64_t(png.size())));
    return made;
}

} // namespace

std::vector<std::string> checkMaterial(const Json& material) {
    Json with = Json::object();
    with.set("material", material);
    with.set("found", saidOf(material));
    const Json problems = step("check", {}, with);
    std::vector<std::string> out;
    for (const auto& problem : problems.items()) out.push_back(problem.str());
    return out;
}

Json subsurfaceCatalogJson() {
    Json parameters = Json::array();
    for (const auto& p : render::subsurfaceParameters()) {
        Json e = Json::object();
        e.set("key", Json::string(p.key));
        e.set("type", Json::string(p.type));
        if (std::string(p.type) == "number" || std::string(p.type) == "color") {
            e.set("min", Json::number(double(p.min), 4));
            e.set("max", Json::number(double(p.max), 4));
            e.set("default", Json::number(double(p.def), 4));
        }
        if (std::string(p.type) == "bool") e.set("default", Json::fromBool(p.def > 0.5f));
        e.set("description", Json::string(p.description));
        parameters.push(e);
    }
    Json presets = Json::object();
    for (const auto& name : render::subsurfacePresetNames()) {
        Json entry = render::subsurfaceToJson(render::subsurfacePreset(name));
        entry.set("description", Json::string(render::subsurfacePresetCatalog()["presets"][name].getStr("description")));
        presets.set(name, entry);
    }
    Json r = Json::object();
    r.set("parameters", parameters);
    r.set("presets", presets);
    r.set("modes", Json::parse(R"(["none","wrap","thin","volume"])"));
    return r;
}

Json materialFilePaths(const Workspace& ws) { return step("paths", ws.project.dir); }

Json loadMaterialLibrary(const Workspace& ws) { return step("library", ws.project.dir); }

Json resolveMaterialLibraryIndex(const fs::path& root, const Json& index, size_t most) {
    Json with = Json::object();
    with.set("index", index);
    with.set("most", Json::number(int64_t(std::min(most, size_t(1) << 62))));
    return step("resolved", root, with);
}

void migrateInlineMaterials(Workspace& ws) {
    if (step("is old", ws.project.dir).boolean()) changed(ws, "migrate", Json::object());
}

void saveMaterialLibrary(Workspace& ws, const Json& library, const std::string& what, const std::map<std::string, std::string>& relocated) {
    Json with = Json::object(), moved = Json::object();
    for (const auto& [from, to] : relocated) moved.set(from, Json::string(to));
    with.set("library", library);
    with.set("moved", moved);
    with.set("note", Json::string(what));
    changed(ws, "save", with);
}

std::optional<Json> materialAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("material.")) return std::nullopt;
    const auto part = what.substr(9);
    if (part == "found") return saidOf(with);
    if (part == "set" || part == "delete") return changed(ws, part.c_str(), with);
    if (part == "models") {
        Json out = Json::array();
        for (const auto& file : with.items()) out.push(modelSummary(ws, file.str()));
        return out;
    }
    if (part == "view") return setView(ws, with), Json();
    if (part == "sidecar") return sidecar(ws, with.str());
    if (part == "names") return materialsWith(ws, with.getStr("model"), with.getStr("sidecar"));
    if (part == "techniques") return saveTechniques(ws, with), Json();
    if (part == "triplanar") return render::graph::makeTriplanarMaterial(with.getStr("colorMap"), with.getStr("normalMap"), with["repeatMetres"].toDouble(1));
    if (part == "subsurface") return subsurfaceCatalogJson();
    if (part == "patterns") {
        Json out = Json::object();
        out.set("patterns", texts(render::texturePatterns()));
        out.set("help", Json::string(render::texturePatternHelp()));
        return out;
    }
    if (part == "generate") return madeTexture(ws, with);
    return std::nullopt;
}

} // namespace nemi::editor

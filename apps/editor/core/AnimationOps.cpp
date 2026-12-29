#include "AnimationOps.h"
#include "AnimationPreviewSession.h"
#include "engine/animation/AnimationMontage.h"
#include "engine/animation/MotionWeave.h"
#include "engine/render/AnimationGraph.h"
#include "engine/render/ModelClips.h"
#include "libraries/include/nemilib/animation/HumanoidProfile.h"
#include "libraries/include/nemilib/animation/RagdollAsset.h"
#include "libraries/include/nemilib/animation/RootMotionBaker.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace nemi::editor {
namespace fs = std::filesystem;
namespace mw = motionweave;
namespace {

Json nodePaths(const render::Model& model) {
    Json paths = Json::array();
    for (size_t i = 0; i < model.nodes.size(); ++i) paths.push(Json::string(mw::bonePath(model, int(i))));
    return paths;
}

mw::HumanoidAvatar avatarOf(const Json& profile, const render::Model& model) { return mw::HumanoidAvatar::compile(model, mw::readHumanoidProfile(profile)); }

Json suggest(const Workspace& ws, const Json& with) {
    const std::string file = with.getStr("model");
    const auto model = loadAnimationModel(ws, file);
    Json r = Json::object();
    r.set("document", mw::humanoidProfileJson(file, mw::suggestHumanoidRoles(*model)));
    if (with.getBool("includeNodes")) r.set("nodes", nodePaths(*model));
    return r;
}

Json avatar(const Workspace& ws, const Json& document) {
    const auto model = loadAnimationModel(ws, document.getStr("model"));
    const auto made = avatarOf(document, *model);
    Json r = Json::object();
    r.set("mapped", Json::number(int64_t(std::count_if(made.nodes.begin(), made.nodes.end(), [](int n) { return n >= 0; }))));
    return r;
}

Json limbs(const Workspace& ws, const Json& with) {
    const Json &profile = with["profile"], &options = with["options"];
    const auto model = loadAnimationModel(ws, profile.getStr("model"));
    mw::RagdollBuildOptions o;
    o.radiusRatio = float(options["radiusRatio"].toDouble(.17));
    o.density = float(options["density"].toDouble(750));
    o.friction = float(options["friction"].toDouble(.65));
    o.jointLimit = float(options["jointLimit"].toDouble(.85));
    o.collisionGroup = int(options.getInt("collisionGroup", -1));
    o.tickRate = uint32_t(options.getInt("tickRate", 60));
    o.substeps = uint32_t(options.getInt("substeps", 4));
    const auto made = mw::RagdollAsset::compile(avatarOf(profile, *model), {}, o);
    Json r = Json::object();
    r.set("document", made.scene());
    r.set("bodyCount", Json::number(int64_t(made.bindings().size())));
    return r;
}

Json modelInfo(const Workspace& ws, const Json& with) {
    const auto model = loadAnimationModel(ws, with.getStr("model"));
    Json r = Json::object(), clips = Json::array();
    for (const auto& clip : model->clips) {
        Json one = Json::object();
        one.set("name", Json::string(clip.name));
        one.set("duration", Json::number(double(clip.duration)));
        clips.push(std::move(one));
    }
    r.set("clips", std::move(clips));
    r.set("nodes", nodePaths(*model));
    return r;
}

Json bake(const Workspace& ws, const Json& with) {
    const auto model = loadAnimationModel(ws, with.getStr("model"));
    const int clip = model->findClip(with.getStr("clip")), root = render::findNodePath(*model, with.getStr("root"));
    if (clip < 0 || root < 0) throw std::invalid_argument("clip or root bone not found");
    mw::RootMotionTracksResource tracks;
    tracks.clips.push_back(mw::bakeRootMotion(*model, model->clips[size_t(clip)], root, uint32_t(with.getInt("id")), uint32_t(with.getInt("rate")), with.getBool("loop")));
    Json r = Json::object();
    r.set("document", mw::encodeRootMotionTracks(tracks));
    return r;
}

void checkMontage(const Workspace& ws, const Json& document) {
    const auto model = loadAnimationModel(ws, document.getStr("model"));
    mw::MontageDefinition m;
    m.model = model.get();
    m.slot = document.getStr("slot", "UpperBody");
    m.blendIn = float(document["blendIn"].toDouble(.1));
    m.blendOut = float(document["blendOut"].toDouble(.1));
    if (const std::string mask = document.getStr("maskRoot"); !mask.empty()) {
        m.maskRoot = render::findNodePath(*model, mask);
        if (m.maskRoot < 0) throw std::invalid_argument("unknown montage mask bone");
    }
    if (!document["sections"].isArray()) throw std::invalid_argument("montage sections must be an array");
    for (const auto& item : document["sections"].items()) {
        mw::MontageSection s;
        s.name = item.getStr("name");
        s.clip = model->findClip(item.getStr("clip"));
        s.begin = float(item["begin"].toDouble());
        s.end = float(item["end"].toDouble());
        s.next = int(item.getInt("next", -1));
        for (const auto& n : item["notifies"].items()) s.notifies.push_back({float(n["time"].toDouble()), n.getStr("name")});
        m.sections.push_back(std::move(s));
    }
    (void)mw::MontageDefinition::compile(std::move(m));
}

} // namespace

std::unique_ptr<render::Model> loadAnimationModel(const Workspace& ws, const std::string& path) {
    if (path.empty()) throw std::runtime_error("select a model");
    const auto read = [&ws](const std::string& name, std::string& out) {
        if (ws.project.dir.empty()) throw std::runtime_error("open a project first");
        const auto root = fs::weakly_canonical(ws.project.dir), file = fs::weakly_canonical(root / name);
        if (const auto inside = file.lexically_relative(root); inside.empty() || *inside.begin() == "..") throw std::runtime_error("path escapes project");
        std::ifstream f(file, std::ios::binary);
        if (!f) return false;
        out.assign(std::istreambuf_iterator<char>(f), {});
        return true;
    };
    auto model = render::loadModel(path, read);
    if (!model) throw std::runtime_error("cannot load animation model");
    return model;
}

std::optional<Json> animationAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("animation.")) return {};
    const std::string part = what.substr(10);
    if (part == "preview") return ws.animationPreviews->command(ws, with);
    if (part == "suggest") return suggest(ws, with);
    if (part == "avatar") return avatar(ws, with);
    if (part == "limbs") return limbs(ws, with);
    if (part == "model") return modelInfo(ws, with);
    if (part == "bake") return bake(ws, with);
    if (part == "roles") {
        Json roles = Json::array();
        for (const auto& role : mw::humanoidRoleNames()) roles.push(Json::string(role));
        return roles;
    }
    // The others only say whether a document is good.
    if (part == "compile") render::AnimationGraph::compile(*loadAnimationModel(ws, with.getStr("model")), with);
    else if (part == "montage") checkMontage(ws, with);
    else if (part == "root_motion") (void)mw::decodeRootMotionTracks(with);
    else if (part != "ragdoll") return {};
    return Json::fromBool(true);
}

} // namespace nemi::editor

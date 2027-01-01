// Looks at the icons and the first screen of a game and draws them, for apps/editor/fledge/branding_ops.fdg.
#include "BrandingOps.h"
#include "SoundGenOps.h"
#include "apps/editor/fledge/AppIcons.h"
#include "tools/branding/Icons.h"
#include "tools/branding/Splash.h"

#include <algorithm>
#include <filesystem>

namespace nemi::editor {
namespace {
Json strings(const std::vector<std::string>& v) {
    Json a = Json::array();
    for (const auto& s : v) a.push(Json::string(s));
    return a;
}

Json picture(const branding::Image& image) { return Json::string(base64Encode(branding::encodePng(image))); }

// "splash" is an object if the game has a first screen. Throws what is wrong in the settings.
Json look(const Workspace& ws, const Json& icons, const Json& screen, bool files) {
    Json game = ws.project.manifest;
    for (const auto& [key, block] : {std::pair{"icons", &icons}, std::pair{"splash", &screen}}) {
        if (block->isNull()) game.erase(key);
        else game.set(key, *block);
    }
    std::vector<std::string> warnings;
    Json r = Json::object();
    if (files) {
        auto seen = branding::checkIcons(game, ws.project.dir);
        warnings = std::move(seen.warnings);
        r.set("master", Json::string(seen.master));
        r.set("usual", splash::defaultBlock());
    }
    const splash::Spec spec = splash::projectSpec(game["splash"], &warnings);
    if (files) {
        for (const auto& image : spec.images())
            if (!std::filesystem::exists(branding::splashPreviewPath(ws.project.dir, ws.engineDir, image))) warnings.push_back("splash: image not found: " + image);
    }
    const fledge::LaunchLook native = files ? fledge::launchLook(game) : fledge::LaunchLook{};
    if (spec.enabled) {
        Json s = Json::object();
        s.set("layers", Json::number(int64_t(spec.layers.size())));
        s.set("sequence", exactNumber(spec.sequenceLength()));
        s.set("minimum", exactNumber(spec.minimumTime()));
        s.set("images", strings(spec.images()));
        s.set("launchImage", Json::string(native.image));
        s.set("launchColour", Json::string(native.colour));
        r.set("splash", std::move(s));
    }
    r.set("warnings", strings(warnings));
    return r;
}

Json icons(const Workspace& ws, const std::string& platform) {
    std::vector<std::string> warnings;
    Json r = Json::object(), kept = Json::array();
    if (platform.empty()) {
        const auto sheet = branding::iconsContactSheet(ws.project.manifest, ws.project.dir, warnings);
        r.set("width", Json::number(int64_t(sheet.width)));
        r.set("height", Json::number(int64_t(sheet.height)));
        kept = Json::object();
        kept.set("png_base64", picture(sheet));
    } else {
        Json variants = Json::array();
        for (const auto& icon : branding::previewIcons(ws.project.manifest, ws.project.dir, platform, warnings)) {
            Json one = Json::object();
            one.set("label", Json::string(icon.label));
            one.set("size", Json::number(int64_t(icon.image.width)));
            variants.push(std::move(one));
            kept.push(picture(icon.image));
        }
        r.set("variants", std::move(variants));
    }
    r.set("warnings", strings(warnings));
    r.set("kept", std::move(kept));
    return r;
}

Json moments(const Workspace& ws, const Json& with) {
    const splash::Spec spec = splash::projectSpec(ws.project.manifest["splash"]);
    const int w = int(with.getInt("width")), h = int(with.getInt("height"));
    std::vector<float> times;
    for (const auto& t : with["times"].items()) times.push_back(float(t.toDouble()));
    std::vector<std::string> warnings;
    Json r = Json::object(), kept = Json::object();
    if (with.getBool("apart")) {
        auto images = branding::loadSplashImages(spec, ws.project.dir, ws.engineDir);
        warnings = std::move(images.warnings);
        Json frames = Json::array();
        for (float t : times) frames.push(picture(branding::renderSplashFrame(spec, images, t, std::clamp(t / std::max(0.5f, spec.minimumTime()), 0.0f, 1.0f), w, h)));
        kept.set("frames", std::move(frames));
    } else kept.set("png_base64", picture(branding::splashStrip(spec, ws.project.dir, times, w, h, &warnings, ws.engineDir)));
    r.set("warnings", strings(warnings));
    r.set("kept", std::move(kept));
    return r;
}
} // namespace

std::optional<Json> brandingAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "branding.look") return look(ws, with["icons"], with["splash"], true);
    if (what == "branding.splash") return look(ws, ws.project.manifest["icons"], ws.project.manifest["splash"], false);
    if (what == "branding.icons") return icons(ws, with.str());
    if (what == "branding.frames") return moments(ws, with);
    return {};
}

} // namespace nemi::editor

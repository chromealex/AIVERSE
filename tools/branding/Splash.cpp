#include "tools/branding/Splash.h"
#include "apps/editor/fledge/LaunchScreens.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace nemi::branding {

namespace {

const char* const kDensities[] = {"mdpi", "hdpi", "xhdpi", "xxhdpi", "xxxhdpi"};

void save(const std::string& path, const Image& img, Generated& g) {
    std::string err;
    if (writePng(path, img, &err)) g.files.push_back(path); else g.warnings.push_back(err);
}
void saveText(const std::string& path, const std::string& text, Generated& g) {
    std::string err;
    if (writeFile(path, text, &err)) g.files.push_back(path); else g.warnings.push_back(err);
}
bool loadOpt(const std::string& dir, const std::string& rel, Image& out, Generated& g) {
    if (rel.empty()) return false;
    std::string err;
    if (loadImageFile((fs::path(dir) / rel).string(), out, &err)) return true;
    g.warnings.push_back("splash: " + err);
    return false;
}

fledge::Paint paint(const Color& c) { return {c.r, c.g, c.b, c.a}; }

// What the files are about, with the smallest picture of the logo (if there is one).
fledge::LaunchScreen screen(const NativeSplash& n, const Image& logo = {}) {
    return {paint(n.background), paint(n.progress), n.scale, logo.width, logo.height, false, !n.androidIcon.empty()};
}

void saveSizes(const fs::path& res, const char* file, const std::vector<int>& sizes, Generated& g, const auto& drawn) {
    for (size_t i = 0; i < sizes.size(); ++i) save((res / (std::string("drawable-") + kDensities[i]) / file).string(), drawn(sizes[i]), g);
}

} // namespace

NativeSplash nativeSplash(const Json& game) {
    NativeSplash n;
    const Json& j = game["splash"];
    if (!j.isObject()) return n;   // the engine screen or none: the OS default launch screen
    splash::Spec spec;
    try { spec = splash::projectSpec(j); } catch (const std::exception&) {}
    if (!spec.enabled) return n;
    n.enabled = true;
    n.background = spec.background;
    n.progress = spec.progress.color;
    // the logo the engine splash starts with, so the hand-over looks continuous
    for (size_t i = 0; i < spec.layers.size() && n.image.empty(); ++i) {
        const splash::Layer& l = spec.layers[i];
        if (i == 0 && spec.layers.size() > 1 && l.fit == splash::Fit::Cover) continue;   // a full-screen base image: prefer the logo
        n.image = !l.images.empty() ? l.images[0] : l.sheet;
        if (n.image.rfind("engine/", 0) == 0) n.image.clear();   // engine art (base "engine") is not in the project folder
    }
    const Json& nj = j["native"];
    if (nj.isObject()) {
        if (nj.has("image")) n.image = nj.getStr("image");
        splash::parseColor(nj["background"], n.background);
        if (nj["scale"].isNumber()) n.scale = std::clamp(float(nj["scale"].toDouble(0.4)), 0.05f, 1.0f);
        n.androidIcon = nj.getStr("androidIcon");
    }
    return n;
}

std::vector<std::string> splashBaseFiles(const Json& game) {
    std::vector<std::string> v;
    try { v = splash::projectSpec(game["splash"]).images(); } catch (const std::exception&) {}
    NativeSplash n = nativeSplash(game);
    if (!n.image.empty() && std::find(v.begin(), v.end(), n.image) == v.end()) v.push_back(n.image);
    return v;
}

// ------------------------------------------------------------------ files
void generateIOSLaunch(const NativeSplash& n, const std::string& dir, const std::string& xcassets, const std::string& genDir, Generated& g) {
    const fs::path xc(xcassets), images = xc / "LaunchImage.imageset";
    saveText((xc / "LaunchBackground.colorset" / "Contents.json").string(), fledge::launchText("ios colour", screen(n)), g);
    Image logo, smallest;
    if (loadOpt(dir, n.image, logo, g)) {
        const std::vector<int> sizes = fledge::launchSizes("ios", n.scale);
        for (size_t i = 0; i < sizes.size(); ++i) {
            Image img = fitContain(logo, sizes[i], sizes[i]);
            save((images / ("launch@" + std::to_string(i + 1) + "x.png")).string(), img, g);
            if (i == 0) smallest = std::move(img);
        }
        saveText((images / "Contents.json").string(), fledge::launchText("ios images", screen(n)), g);
    }
    saveText((fs::path(genDir) / "LaunchScreen.storyboard").string(), fledge::launchText("ios screen", screen(n, smallest)), g);
}

void generateAndroidLaunch(const NativeSplash& n, const std::string& dir, const std::string& resDir, Generated& g) {
    const fs::path res(resDir);
    saveText((res / "values" / "nemi_splash.xml").string(), fledge::launchText("android colour", screen(n)), g);
    Image logo;
    const bool hasLogo = loadOpt(dir, n.image, logo, g);
    if (hasLogo) saveSizes(res, "nemi_splash_logo.png", fledge::launchSizes("android", n.scale), g, [&](int px) { return fitContain(logo, px, px); });
    auto about = screen(n, logo);
    saveText((res / "drawable" / "nemi_launch.xml").string(), fledge::launchText("android window", about), g);
    // Android 12+ draws its own splash: colour + icon in a 288dp square, visible inside a 192dp circle
    if (!n.androidIcon.empty()) {
        std::ifstream f(fs::path(dir) / n.androidIcon, std::ios::binary);
        std::stringstream ss;
        ss << f.rdbuf();
        about.icon = bool(f);
        if (f) saveText((res / "drawable" / "nemi_splash_icon.xml").string(), ss.str(), g);
        else g.warnings.push_back("splash.native.androidIcon: cannot read " + n.androidIcon);
    }
    if (!about.icon && hasLogo) {
        IconLook l;
        l.padding = 0.25f;   // keeps the logo inside the circle
        saveSizes(res, "nemi_splash_icon.png", fledge::launchSizes("android icon", n.scale), g, [&](int px) { return renderIcon(logo, px, l); });
        about.icon = true;
    }
    saveText((res / "values" / "nemi_themes.xml").string(), fledge::launchText("android theme", about), g);
    saveText((res / "values-v31" / "nemi_themes.xml").string(), fledge::launchText("android 12 theme", about), g);
}

std::string generateWebLaunch(const NativeSplash& n, const std::string& dir, const std::string& outDir, Generated& g) {
    Image logo;
    if (loadOpt(dir, n.image, logo, g))
        save((fs::path(outDir) / "splash-logo.png").string(), fitContain(logo, std::min(512, logo.width), std::min(512, logo.height)), g);
    return fledge::launchText("web head", screen(n, logo));
}

// ------------------------------------------------------------------ CPU preview
std::string splashPreviewPath(const std::string& dir, const std::string& engineDir, const std::string& asset) {
    fs::path path = fs::path(dir) / asset;
    if (!engineDir.empty() && asset.starts_with("engine/branding/") && !fs::exists(path)) {
        const fs::path local = asset.substr(16);
        if (!local.empty() && local == local.filename() && local != "..")
            path = fs::path(engineDir) / "engine/assets/branding" / local;
    }
    return path.string();
}

SplashImages loadSplashImages(const splash::Spec& s, const std::string& dir, const std::string& engineDir) {
    SplashImages r;
    for (auto& l : s.layers) {
        r.frames.emplace_back();
        r.sheets.emplace_back();
        std::string err;
        for (auto& p : l.images) {
            Image img;
            if (!loadImageFile(splashPreviewPath(dir, engineDir, p), img, &err)) r.warnings.push_back("splash: " + err);
            r.frames.back().push_back(std::move(img));
        }
        if (!l.sheet.empty() && !loadImageFile(splashPreviewPath(dir, engineDir, l.sheet), r.sheets.back(), &err)) r.warnings.push_back("splash: " + err);
    }
    return r;
}

Image renderSplashFrame(const splash::Spec& s, const SplashImages& im, float t, float progress, int W, int H) {
    Image out = makeImage(W, H, {s.background.r, s.background.g, s.background.b, 1});
    std::vector<splash::ImageSize> sizes;
    for (size_t i = 0; i < s.layers.size(); ++i) {
        const splash::Layer& l = s.layers[i];
        if (!l.sheet.empty()) sizes.push_back({im.sheets[i].empty() ? 0 : l.frameW, im.sheets[i].empty() ? 0 : l.frameH});
        else if (!im.frames[i].empty() && !im.frames[i][0].empty()) sizes.push_back({im.frames[i][0].width, im.frames[i][0].height});
        else sizes.push_back({});
    }
    const float pixelScale = float(H) / 720.0f;   // previews stand for a 720-point-tall screen
    for (const splash::DrawItem& d : splash::evaluate(s, sizes, t, float(W), float(H), pixelScale)) {
        const splash::Layer& l = s.layers[size_t(d.layer)];
        if (!l.sheet.empty()) {
            const Image& sh = im.sheets[size_t(d.layer)];
            int cols = std::max(1, sh.width / l.frameW), fx = d.frame % cols, fy = d.frame / cols;
            drawQuad(out, sh, d.cx, d.cy, d.w, d.h, d.rotation, d.opacity, float(fx * l.frameW) / sh.width, float(fy * l.frameH) / sh.height,
                     float((fx + 1) * l.frameW) / sh.width, float((fy + 1) * l.frameH) / sh.height);
        } else if (size_t(d.frame) < im.frames[size_t(d.layer)].size()) {
            drawQuad(out, im.frames[size_t(d.layer)][size_t(d.frame)], d.cx, d.cy, d.w, d.h, d.rotation, d.opacity,
                     d.uv[0], d.uv[1], d.uv[2], d.uv[3]);
        }
    }
    float x, y, w, h;
    if (splash::progressRect(s, float(W), float(H), pixelScale, x, y, w, h)) {
        fillRect(out, int(x), int(y), int(w), int(h), s.progress.track);
        int fw = int(std::round(w * std::clamp(progress, 0.0f, 1.0f)));
        if (fw > 0) fillRect(out, int(x), int(y), fw, int(h), s.progress.color);
    }
    flatten(out, s.background);
    return out;
}

Image splashStrip(const splash::Spec& s, const std::string& dir, const std::vector<float>& times, int W, int H, std::vector<std::string>* warnings, const std::string& engineDir) {
    SplashImages im = loadSplashImages(s, dir, engineDir);
    if (warnings) warnings->insert(warnings->end(), im.warnings.begin(), im.warnings.end());
    auto [px, width, height, first, step] = fledge::launchStrip(times, W, H);
    Image strip;
    strip.width = width;
    strip.height = height;
    strip.rgba = std::move(px);
    const float total = std::max(0.5f, s.minimumTime() > 0 ? s.minimumTime() : (times.empty() ? 1.0f : times.back()));
    for (size_t i = 0; i < times.size(); ++i) blit(strip, renderSplashFrame(s, im, times[i], std::min(1.0f, times[i] / total), W, H), first + int(i) * step, first);
    return strip;
}

} // namespace nemi::branding

#include "tools/branding/Splash.h"
#include "apps/editor/fledge/LaunchScreens.h"

#include <algorithm>
#include <cmath>
#include <filesystem>

namespace fs = std::filesystem;

namespace nemi::branding {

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

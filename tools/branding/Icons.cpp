#include "tools/branding/Icons.h"
#include "apps/editor/fledge/AppIcons.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <map>
#include <tuple>

namespace fs = std::filesystem;

namespace nemi::branding {

namespace {

fledge::Pixels pixels(const Image& img) { return {img.rgba, img.width, img.height}; }
fledge::Paint paint(Color c) { return {c.r, c.g, c.b, c.a}; }

fledge::AppIconLook given(const IconLook& l) { return {l.padding, l.margin, l.cornerRadius, paint(l.background), l.hasBackground, l.opaque, l.circle}; }

// The looks in the order of app_icons.fdg.
template <class Spec> auto looksOf(Spec& s) {
    return std::array{&s.ios, &s.macos, &s.windows, &s.web, &s.webMaskable, &s.appleTouch, &s.linux, &s.android.legacy, &s.android.round};
}

std::string pathOf(const std::string& dir, const std::string& rel) { return (fs::path(dir) / rel).string(); }

// The opaque background a look ends up with (its own, else the image's edge colour).
Color backgroundFor(const IconLook& l, const Image& src) { return l.hasBackground ? l.background : edgeColor(src); }

// The pictures of one run: each file is read once, each icon drawn once.
class Studio {
public:
    Studio(const IconSpec& spec, const std::string& dir, std::vector<std::string>* warnings) : spec_(spec), dir_(dir), warnings_(warnings) {}

    const Image& source(const std::string& path) {
        const std::string& p = path.empty() ? spec_.master : path;
        const auto it = sources_.find(p);
        return it != sources_.end() ? it->second : sources_[p] = loadIconSource(dir_, p, warnings_);
    }

    const Image& icon(int what, int look, int size) {
        const auto [it, isNew] = icons_.try_emplace({what, look, size});
        if (isNew) it->second = made(what, look, size);
        return it->second;
    }

private:
    const IconSpec& spec_;
    const std::string& dir_;
    std::vector<std::string>* warnings_;
    std::map<std::string, Image> sources_;
    std::map<std::tuple<int, int, int>, Image> icons_;

    // Android adaptive layers: 108dp squares, the foreground inset so that the art stays in the 66dp safe zone (logos) or fills the
    // 72dp viewport (full-bleed art).
    float inset(const Image& art) const {
        if (spec_.android.foregroundPadding >= 0) return spec_.android.foregroundPadding;
        return cornersTransparent(art) ? 0.19f : 1.0f / 6.0f;
    }

    Image made(int what, int look, int size) {
        const AndroidIcons& a = spec_.android;
        IconLook l;
        switch (what) {
        case 0: return renderIcon(source(looksOf(spec_)[size_t(look)]->image), size, *looksOf(spec_)[size_t(look)]);
        case 1:   // a given foreground is the whole layer unless foregroundPadding says otherwise
            l.padding = a.foreground.empty() ? inset(source("")) : std::max(0.0f, a.foregroundPadding);
            return renderIcon(source(a.foreground), size, l);
        case 2:
            if (!a.backgroundImage.empty()) return fitCover(source(a.backgroundImage), size, size);
            return makeImage(size, size, a.hasBackgroundColor ? a.backgroundColor : edgeColor(source("")));
        case 3: {
            l.padding = inset(source(a.monochrome));
            Image m = renderIcon(source(a.monochrome), size, l);
            for (size_t i = 0; i < m.rgba.size(); i += 4) m.rgba[i] = m.rgba[i + 1] = m.rgba[i + 2] = 255;   // alpha mask, any colour
            return m;
        }
        default: {   // what a launcher shows: the central 72dp of both layers
            const int layer = (size * 3 + 1) / 2;
            Image c = icon(2, look, layer);
            blit(c, icon(1, look, layer), 0, 0);
            Image out = makeImage(size, size);
            blit(out, c, -((layer - size) / 2), -((layer - size) / 2));
            return out;
        }
        }
    }
};

void save(const fs::path& path, const Image& img, Generated& g) {
    std::string err;
    if (writePng(path.string(), img, &err)) g.files.push_back(path.string());
    else g.warnings.push_back(err);
}
void saveText(const fs::path& path, const std::string& text, Generated& g) {
    std::string err;
    if (writeFile(path.string(), text, &err)) g.files.push_back(path.string());
    else g.warnings.push_back(err);
}

void saveIcons(const char* platform, const fs::path& to, const IconSpec& s, Studio& studio, Generated& g, const std::string& program = {}) {
    for (const auto& f : fledge::iconFiles(platform, program, !s.android.backgroundImage.empty(), !s.android.monochrome.empty()))
        save(to / f.file, studio.icon(f.what, f.look, f.size), g);
}

std::string icoOf(const char* platform, Studio& studio) {
    std::vector<Image> images;
    for (const auto& p : fledge::iconParts(platform)) images.push_back(studio.icon(p.what, p.look, p.size));
    return encodeIco(images);
}

} // namespace

IconSpec parseIcons(const Json& game) {
    JsonRows rows;
    const size_t root = rows.object();
    for (const char* name : {"icon", "icons"}) {
        if (!game.has(name)) continue;
        rows.member(root, name);
        rows.add(game[name]);
    }
    const fledge::AppIcons read = fledge::appIcons(rows);
    IconSpec s;
    const auto looks = looksOf(s);
    for (size_t i = 0; i < looks.size(); ++i) {
        const auto& l = read.looks[i];
        *looks[i] = {read.images[i], {l.paint.r, l.paint.g, l.paint.b, l.paint.a}, l.hasPaint, l.opaque, l.circle, l.padding, l.margin, l.corner};
    }
    const auto& layers = read.looks[9];
    s.master = read.images[9];
    s.android.foreground = read.images[10];
    s.android.backgroundImage = read.images[11];
    s.android.monochrome = read.images[12];
    s.android.foregroundPadding = layers.padding;
    s.android.backgroundColor = {layers.paint.r, layers.paint.g, layers.paint.b, layers.paint.a};
    s.android.hasBackgroundColor = layers.hasPaint;
    return s;
}

// The engine's default icon: the dark mark with the orange diamond on white (the master; platform
// looks add their own margins and corners).
Image defaultIcon(int size) {
    Image img = makeImage(size, size);
    img.rgba = fledge::markPicture(size);
    return img;
}

Image loadIconSource(const std::string& dir, const std::string& path, std::vector<std::string>* warnings) {
    if (path.empty()) return defaultIcon(1024);
    Image img;
    std::string err;
    if (!loadImageFile(pathOf(dir, path), img, &err)) {
        if (warnings) warnings->push_back("icons: " + err + " — using the built-in default icon");
        return defaultIcon(1024);
    }
    return img;
}

Image renderIcon(const Image& src, int size, const IconLook& l) {
    if (src.empty()) return renderIcon(makeImage(1, 1), size, l);
    Image out;
    out.width = out.height = std::max(1, size);
    out.rgba = fledge::drawnIcon(pixels(src), out.width, given(l));
    return out;
}

std::vector<std::string> validateIcons(const IconSpec& s, const std::string& dir) {
    std::vector<std::string> w;
    if (s.master.empty()) w.push_back("icons: no master image (icons.default) — the built-in default icon is used");
    std::vector<std::string> images;
    for (const IconLook* l : looksOf(s)) images.push_back(l->image);
    images.insert(images.end(), {s.master, s.android.foreground, s.android.backgroundImage, s.android.monochrome});
    std::string err;
    for (const auto& use : fledge::iconUses(images)) {
        Image img;
        if (!loadImageFile(pathOf(dir, use.path), img, &err)) { w.push_back(use.key + ": " + err); continue; }
        for (std::string& issue : fledge::iconIssues(use, img.width, img.height)) w.push_back(std::move(issue));
    }
    // iOS (and apple-touch) forbid alpha: say what it is flattened on
    Image ios;
    const std::string& path = s.ios.image.empty() ? s.master : s.ios.image;
    if (!path.empty() && loadImageFile(pathOf(dir, path), ios, &err) && hasAlpha(ios))
        w.push_back(fledge::iconText("see through", {path}, paint(backgroundFor(s.ios, ios)), s.ios.hasBackground));
    return w;
}

// ------------------------------------------------------------------ generators
void generateIOS(const IconSpec& s, const std::string& dir, const std::string& xcassets, Generated& g) {
    Studio studio(s, dir, &g.warnings);
    const fs::path set = fs::path(xcassets) / "AppIcon.appiconset";
    saveIcons("ios", set, s, studio, g);
    saveText(set / "Contents.json", fledge::iconText("ios catalogue"), g);
    saveText(fs::path(xcassets) / "Contents.json", fledge::iconText("ios folder"), g);
}

void generateMac(const IconSpec& s, const std::string& dir, const std::string& genDir, Generated& g) {
    Studio studio(s, dir, &g.warnings);
    saveIcons("macos", fs::path(genDir) / "AppIcon.iconset", s, studio, g);
    std::vector<std::pair<std::string, Image>> parts;
    for (const auto& p : fledge::iconParts("macos")) parts.emplace_back(p.file, studio.icon(p.what, p.look, p.size));
    saveText(fs::path(genDir) / "AppIcon.icns", encodeIcns(parts), g);
}

void generateAndroid(const IconSpec& s, const std::string& dir, const std::string& resDir, const std::string& playStore, Generated& g) {
    Studio studio(s, dir, &g.warnings);
    const AndroidIcons& a = s.android;
    const fs::path res(resDir);
    saveIcons("android", res, s, studio, g);
    const Color bg = a.hasBackgroundColor ? a.backgroundColor : edgeColor(studio.source(""));
    saveText(res / "values" / "ic_launcher_background.xml", fledge::iconText("android colour", {}, paint(bg)), g);
    const std::string adaptive = fledge::iconText("android layers", {}, {}, !a.backgroundImage.empty(), !a.monochrome.empty());
    for (const char* name : {"ic_launcher.xml", "ic_launcher_round.xml"}) saveText(res / "mipmap-anydpi-v26" / name, adaptive, g);
    // Play Store listing: 512x512 full square, Google Play applies its own mask
    if (playStore.empty()) return;
    IconLook store;
    store.opaque = store.hasBackground = true;
    store.background = bg;
    save(playStore, a.legacy.image.empty() ? studio.icon(4, 9, 512) : renderIcon(studio.source(a.legacy.image), 512, store), g);
}

void generateWindows(const IconSpec& s, const std::string& dir, const std::string& genDir, Generated& g) {
    Studio studio(s, dir, &g.warnings);
    saveText(fs::path(genDir) / "app.ico", icoOf("windows", studio), g);
    // resource id 1: PlatformWin32 loads it as the window class icon; Explorer shows the first group
    saveText(fs::path(genDir) / "app.rc", "// Generated by nemibuild: application icon\n1 ICON \"app.ico\"\n", g);
}

void generateWeb(const IconSpec& s, const std::string& dir, const std::string& outDir, const GameMeta& m, Generated& g) {
    Studio studio(s, dir, &g.warnings);
    const fs::path out(outDir);
    saveText(out / "favicon.ico", icoOf("web", studio), g);
    saveIcons("web", out, s, studio, g);
    saveText(out / "manifest.webmanifest", fledge::iconText("web manifest", {m.name, m.id, m.orientation, m.backgroundColor, m.themeColor}), g);
}

std::string webIconHead(const GameMeta& m) { return fledge::iconText("web head", {m.backgroundColor, m.themeColor}); }

void generateLinux(const IconSpec& s, const std::string& dir, const std::string& outDir, const GameMeta& m, Generated& g) {
    Studio studio(s, dir, &g.warnings);
    const fs::path share = fs::path(outDir) / "share";
    saveIcons("linux", share / "icons" / "hicolor", s, studio, g, m.exe);
    saveText(share / "applications" / (m.exe + ".desktop"), fledge::iconText("linux entry", {m.name, m.exe}), g);
}

// ------------------------------------------------------------------ previews
std::vector<IconPreview> previewIcons(const IconSpec& s, const std::string& dir, std::vector<std::string>* warnings) {
    Studio studio(s, dir, warnings);
    std::vector<IconPreview> v;
    for (const auto& p : fledge::shownIcons()) {
        Image img = studio.icon(p.what, p.look, p.size);
        if (p.mask >= 0) fledge::maskPicture({img.rgba, img.width, img.height}, fledge::PictureMask(p.mask), float(p.size * p.corner) / 10000.0f);
        v.push_back({p.platform, p.label, std::move(img), p.size});
    }
    return v;
}

Image iconsContactSheet(const IconSpec& s, const std::string& dir, std::vector<std::string>* warnings) {
    const std::vector<IconPreview> all = previewIcons(s, dir, warnings);
    std::vector<std::string> texts;
    std::vector<int32_t> sizes, places;
    for (const IconPreview& p : all) {
        texts.insert(texts.end(), {p.platform, p.label});
        sizes.push_back(p.size);
    }
    Image sheet;
    sheet.rgba = fledge::iconSheet(texts, sizes, places);
    sheet.width = places[0];
    sheet.height = places[1];
    for (size_t i = 0; i < all.size(); ++i) blit(sheet, all[i].image, places[2 + 2 * i], places[3 + 2 * i]);
    return sheet;
}

} // namespace nemi::branding

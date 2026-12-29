// Game wizard, sources: the user's folder is listed and copied, and pictures are read here. What each file becomes by its name, kind
// and size, the request for the icon and the first screen, and the colours are in apps/editor/fledge/wizard_content.fdg.
#include "GameWizardImpl.h"

#include <algorithm>
#include <filesystem>
#include "apps/editor/fledge/Wizard.h"
#include "engine/pack/FileCopy.h"
#include "tools/branding/BrandImage.h"

namespace fs = std::filesystem;

namespace nemi::editor::wiz {

namespace {

struct Found { fs::path path, rel; uintmax_t size; };

std::vector<Found> listFiles(const std::string& dir) {
    std::vector<Found> out;
    std::error_code ec;
    for (auto it = fs::recursive_directory_iterator(dir, fs::directory_options::skip_permission_denied, ec);
         !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        const std::string fname = it->path().filename().string();
        if (!fname.empty() && (fname[0] == '.' || fname == "__MACOSX")) { if (it->is_directory(ec)) it.disable_recursion_pending(); continue; }
        if (!it->is_regular_file(ec)) continue;
        const uintmax_t size = it->file_size(ec);
        if (size > 300ull * 1024 * 1024) continue;
        out.push_back({it->path(), fs::relative(it->path(), dir, ec), size});
        if (out.size() > 5000) break;
    }
    std::sort(out.begin(), out.end(), [](const Found& a, const Found& b) { return a.rel < b.rel; });
    return out;
}

} // namespace

void scanSources(GameMaker::Ctx& c) {
    c.idea = c.spec.idea;
    if (c.sourceDir.empty()) { c.did("контент: папка не задана — арт и звук шаблона"); return; }
    std::error_code ec;
    if (!fs::is_directory(c.sourceDir, ec)) throw std::runtime_error("папка с контентом не найдена: " + c.sourceDir);
    for (auto& f : listFiles(c.sourceDir)) {
        Json one = Json::object();
        one.set("path", Json::string(f.rel.generic_string()));
        one.set("full", Json::string(f.path.string()));
        one.set("size", Json::number(int64_t(f.size)));
        c.files.push(one);
        if (isText(f.path) && f.size < 512 * 1024) c.idea += "\n" + readText(f.path.string());
    }
    const Json pictures = c.run("look")["pictures"];
    size_t next = 0;   // both lists have one order
    for (auto& f : c.files.itemsMut()) {
        if (next == pictures.size() || f["path"].str() != pictures[next].str()) continue;
        ++next;
        branding::Image img;
        if (!branding::loadImageFile(f["full"].str(), img)) continue;
        f.set("w", Json::number(int64_t(img.width)));
        f.set("h", Json::number(int64_t(img.height)));
    }
}

void importContent(GameMaker::Ctx& c) {
    if (c.sourceDir.empty()) return;
    // A file that cannot be copied is left out and all is decided again without it.
    for (bool again = true; again;) {
        again = false;
        const Json made = c.ask("import");
        std::set<std::string> lost;
        for (auto& copy : made["copies"].items()) {
            const fs::path to = c.path(copy[1].str());
            std::error_code ec;
            fs::create_directories(to.parent_path(), ec);
            pack::copyFileReplace(fs::path(c.sourceDir) / copy[0].str(), to, ec);
            if (ec && lost.insert(copy[0].str()).second) c.warn("не скопирован " + copy[0].str() + ": " + ec.message());
        }
        for (auto& f : c.files.itemsMut())
            if (lost.count(f["path"].str())) { f.set("lost", Json::fromBool(true)); again = true; }
        if (again) continue;
        c.apply(made);
        c.art = made["art"];
        c.assigned = made["assigned"];
    }
}

void applyBranding(Workspace& ws, GameMaker::Ctx& c) {
    if (!c.spec.brandingFromArt) return;
    // icon: a 1024 square from the best candidate (cover crop when it isn't square)
    branding::Image img;
    if (const std::string icon = c.art.getStr("icon"); !icon.empty() && branding::loadImageFile(c.path(icon), img)) {
        std::string err;
        if (branding::writePng(c.path("branding/wiz_icon.png"), branding::fitCover(img, 1024, 1024), &err)) c.icon = "branding/wiz_icon.png";
        else c.warn("иконка: " + err);
    }
    if (const std::string key = c.art.getStr("key"); !key.empty() && branding::loadImageFile(c.path(key), img)) {
        const auto edge = branding::edgeColor(img);
        c.edge = Json::array();
        for (float v : {edge.r, edge.g, edge.b}) c.edge.push(Json::number(int64_t(v * 255)));
    }
    const Json r = ws.call("branding_set", c.run("branding")["branding"], "wizard");
    if (r.has("error")) c.warn("иконка/заставка: " + r.getStr("error"));
    else if (c.art.getStr("key").empty() && c.art.getStr("icon").empty()) c.did("иконка и заставка: созданы движком (арта нет)");
    else c.did("иконка " + (c.icon.empty() ? "шаблона" : c.icon) + ", заставка " + c.art.getStr("key", "цветом"));
}

void applyPalette(GameMaker::Ctx& c) {
    const std::string key = c.art.getStr("key");
    branding::Image img;
    if (!c.spec.paletteFromArt || key.empty() || !branding::loadImageFile(c.path(key), img)) return;
    // the menu backdrop: the art under a dimmed screen (RmlUi resolves the image next to ui/skin.rcss)
    const std::string menu = c.art.getStr("menu").empty() ? key : c.art.getStr("menu");
    const std::string backdrop = "wiz_bg" + fs::path(menu).extension().string();
    const branding::Image small = branding::resize(img, 48, 48);
    const std::string made = fledge::wizardSkin({small.px(0, 0), size_t(small.width) * size_t(small.height) * 4}, key, backdrop);
    if (made.empty()) return;
    const Json skin = Json::parse(made);
    std::error_code ec;
    pack::copyFileReplace(c.path(menu), c.path("ui/" + backdrop), ec);
    const std::string file = c.path("ui/skin.rcss");
    writeText(file, readText(file) + skin["css"].str() + (ec ? "" : skin["backdrop"].str()));
    c.did("цвета интерфейса из арта: акцент " + skin["accent"].str());
}

} // namespace nemi::editor::wiz

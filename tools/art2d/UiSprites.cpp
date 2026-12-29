#include "UiSprites.h"
#include "apps/editor/fledge/UiKit.h"
#include <fstream>
#include <random>

namespace nemi::art2d {
namespace paint { // made by EmbedArt.cmake
std::string kingdomsPng();
std::string depthsPng();
std::string stationsPng();
std::string alienPng();
std::string framesPng();
std::string resourcesPng();
} // namespace paint

namespace {
using branding::Image;

template <int Sheet, std::string (*Png)()>
const std::vector<fledge::UiPicture>& cut() {
    static const auto pictures = [] {
        Image art;
        if (!atlas::decodeImageFile(Png(), art)) throw std::runtime_error("Invalid UI artwork");
        return fledge::cutUiSheet({art.rgba, art.width, art.height}, Sheet);
    }();
    return pictures;
}

// The picture that a plan names, -1 for none. A sheet is decoded when it is first wanted, once per host process.
fledge::Pixels artwork(int64_t number) {
    if (number < 0) return {{}, 0, 0};
    static constexpr decltype(&cut<0, paint::kingdomsPng>) kSheets[] = {cut<0, paint::kingdomsPng>, cut<1, paint::depthsPng>, cut<2, paint::stationsPng>,
                                                                       cut<3, paint::alienPng>,    cut<4, paint::framesPng>, cut<5, paint::resourcesPng>};
    const auto& one = kSheets[number / 100]().at(size_t(number % 100));
    return {one.px, one.w, one.h};
}

fledge::Canvas canvas(Image& to) { return {to.rgba, to.width, to.height}; }

Image image(fledge::UiPicture&& from) {
    Image out;
    out.width = from.w;
    out.height = from.h;
    out.rgba = std::move(from.px);
    return out;
}

Json document(const UiRecipe& recipe) {
    Json out = Json::object();
    out.set("style", Json::string(recipe.style));
    out.set("accent", Json::string(recipe.accent));
    out.set("scale", Json::number(int64_t(recipe.scale)));
    if (recipe.seed) out.set("seed", Json::number(int64_t(*recipe.seed)));
    out.set("variant", Json::number(int64_t(recipe.variant)));
    out.set("expanded", Json::fromBool(recipe.expanded));
    if (!recipe.component.isNull()) out.set("component", recipe.component);
    return out;
}

UiSheet baked(const UiRecipe& recipe) {
    const Json asked = document(recipe);
    JsonRows rows;
    rows.add(asked);
    const uint32_t chance = recipe.seed ? *recipe.seed : std::random_device{}();
    const Json plan = Json::parse(fledge::uiPackPlan(rows, chance));
    const auto& art = plan["art"].items();
    UiSheet sheet;
    sheet.image = branding::makeImage(int(plan.getInt("w")), int(plan.getInt("h")));
    if (recipe.component.isNull()) {
        for (size_t i = 0; i < art.size(); ++i) fledge::uiPackDraw(rows, chance, int(i), artwork(art[i].integer()), canvas(sheet.image));
        sheet.manifest = plan["manifest"];
        sheet.rcss = plan.getStr("styles");
        return sheet;
    }
    auto made = fledge::uiPackControl(rows, chance, artwork(art[0].integer()), artwork(art[1].integer()), canvas(sheet.image));
    sheet.manifest = Json::parse(made.manifest);
    sheet.rcss = std::move(made.styles);
    if (sheet.manifest.has("patch")) {
        sheet.patch = image(std::move(made.parts.back()));
        made.parts.pop_back();
    }
    for (auto& part : made.parts) sheet.parts.push_back(image(std::move(part)));
    return sheet;
}
} // namespace

// GPU-TWIN: exempt — bounded offline authoring of a fixed sprite set, never a runtime pass.
UiSheet bakeUiSprites(const UiRecipe& recipe) {
    try {
        return baked(recipe);
    } catch (const std::runtime_error& e) {
        throw std::invalid_argument(e.what());
    }
}

Image bakeUiIllustratedGallery() {
    Image out = branding::makeImage(fledge::kUiGalleryWidth, fledge::kUiGalleryHeight);
    for (int i = 0; i < fledge::kUiGalleryPlaces; ++i) fledge::uiGalleryDraw(i, artwork(fledge::uiGalleryArt(i)), canvas(out));
    return out;
}

void exportUiSprites(const UiSheet& sheet, const std::filesystem::path& directory) {
    namespace fs = std::filesystem;
    const auto png = branding::encodePng(sheet.image);
    if (png.empty()) throw std::runtime_error("Cannot encode sprite sheet");
    auto write = [&](const char* name, const std::string& data) {
        std::ofstream out(directory/name,std::ios::binary);
        out.write(data.data(),std::streamsize(data.size()));
        out.close();
        if (!out) throw std::runtime_error("Cannot write sprite pack");
    };
    std::vector<std::string> names;
    for (const auto& [key,entry] : sheet.manifest["parts"].members()) {
        if (key.empty() || key.size()>64 || key.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")!=std::string::npos ||
            entry.getStr("file")!="part-"+key+".png")
            throw std::invalid_argument("Invalid component filename");
        names.push_back(entry.getStr("file"));
    }
    if (names.size()!=sheet.parts.size()) throw std::invalid_argument("Invalid part count");
    std::error_code ec;
    if (!fs::create_directory(directory,ec))
        throw std::runtime_error("Cannot create sprite pack. Choose a new name in a writable folder.");
    try {
        for (size_t i=0;i<names.size();++i) {
            auto bytes=branding::encodePng(sheet.parts[i]);
            if (bytes.empty()) throw std::runtime_error("Cannot encode component");
            write(names[i].c_str(),bytes);
        }
        if (sheet.patch.width) {
            auto source=branding::encodePng(sheet.patch);
            if (source.empty()) throw std::runtime_error("Cannot encode runtime patch");
            write("patch.png",source);
        }
        write("sprites.png",png);
        write("sprites.rcss",sheet.rcss);
        write("sprites.json",sheet.manifest.dump(2)+"\n");
    } catch (...) {
        for (const auto& name : names) fs::remove(directory/name,ec);
        for (auto name : {"sprites.png","sprites.rcss","sprites.json","patch.png"}) fs::remove(directory/name,ec);
        fs::remove(directory,ec);
        throw;
    }
}
} // namespace nemi::art2d

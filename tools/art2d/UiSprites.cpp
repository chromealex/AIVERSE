#include "UiSprites.h"
#include "UiPaint.h"
#include "UiControls.h"
#include "apps/editor/fledge/UiKit.h"
#include <nemilib/app/Theme.h>
#include <random>
#include <fstream>

namespace nemi::art2d {
namespace {
using branding::Color;
using branding::Image;
using Palette = fledge::UiPalette;

Color color(fledge::Paint c) { return {c.r,c.g,c.b,c.a}; }
fledge::Paint pigment(Color c) { return {c.r,c.g,c.b,c.a}; }

Image picture(std::vector<uint8_t> px, int width, int height) {
    Image out;
    out.width = width;
    out.height = height;
    out.rgba = std::move(px);
    return out;
}

Palette look(const std::string& style) {
    try {
        return fledge::uiPalette(style);
    } catch (const std::runtime_error& e) {
        throw std::invalid_argument(e.what());
    }
}

} // namespace

// GPU-TWIN: exempt — bounded offline authoring of a fixed sprite set, never a runtime pass.
UiSheet bakeUiSprites(const UiRecipe& recipe) {
    const bool painted = recipe.style=="illustrated";
    const bool automatic = recipe.style=="auto" || painted;
    if (!automatic && recipe.seed) throw std::invalid_argument("Seed requires auto or illustrated");
    if (recipe.variant<0 || recipe.variant>100 || (!painted && recipe.variant))
        throw std::invalid_argument("Variants 1..100 require illustrated style");
    const uint32_t seed = recipe.seed ? *recipe.seed : automatic ? std::random_device{}() : 0;
    Palette p = automatic ? fledge::uiDesign(seed) : look(recipe.style);
    Color accent = color(p.accent);
    if (!recipe.accent.empty() && (!lib::app::colorToken(recipe.accent) || !splash::parseColor(recipe.accent,accent)))
        throw std::invalid_argument("Accent must be #RRGGBB");
    p.accent = pigment(accent);
    const int variant = recipe.variant ? recipe.variant : 1+int(seed%100);
    const int s = recipe.scale;
    if (s != 1 && s != 2) throw std::invalid_argument("Scale must be 1 or 2");
    UiSheet sheet;
    auto number = [](int v){ return Json::number(int64_t(v)); };
    sheet.manifest = Json::object();
    sheet.manifest.set("version",number(1));
    sheet.manifest.set("style",Json::string(recipe.style));
    if (automatic) {
        sheet.manifest.set("seed",Json::number(int64_t(seed)));
        if (painted) sheet.manifest.set("variant",number(variant));
        else sheet.manifest.set("design",Json::parse(fledge::uiDesignWords(p)));
    }
    sheet.manifest.set("accent",Json::string(splash::colorHex(accent)));
    sheet.manifest.set("scale",number(s));
    sheet.manifest.set("image",Json::string("sprites.png"));
    if (!recipe.component.isNull()) {
        auto source = [&](const char* name,int w,int h) {
            if (painted) return paint::sprite(name,-1,w,h,2,variant,accent);
            return picture(fledge::uiControl(p,name,w,h,2),2*w,2*h);
        };
        controls::Sources inputs{source("slot",128,128),source("button",160,64),
                                 accent,color(p.base),color(p.trim),painted,recipe.style=="flat"};
        controls::compose(sheet,inputs,recipe.component,s);
        return sheet;
    }
    auto words = fledge::uiSheetWords(recipe.expanded,s);
    sheet.rcss = std::move(words.styles);
    Json sprites = Json::parse(words.sprites);
    const int width = fledge::kUiSheetWidth, height = fledge::uiSheetHeight(recipe.expanded);
    if (painted) {
        sheet.image = branding::makeImage(width*s,height*s);
        int resource = -fledge::kUiSheetControls;
        for (const auto& [id,at] : sprites.members()) {
            auto sprite = paint::sprite(id.substr(4),std::max(resource++,-1),at.getInt("width")/s,at.getInt("height")/s,s,variant,accent);
            branding::blit(sheet.image,sprite,at.getInt("x"),at.getInt("y"));
        }
    } else {
        sheet.image = picture(fledge::uiSheet(p,recipe.expanded,s),width*s,height*s);
    }
    if (recipe.expanded) sheet.manifest.set("expanded",Json::fromBool(true));
    sheet.manifest.set("sprites",std::move(sprites));
    return sheet;
}

Image bakeUiIllustratedGallery() {
    Image out = branding::makeImage(160*5,64*20);
    for (int i=0; i<100; ++i) {
        auto sprite = paint::sprite("button",-1,160,64,1,i+1,color(fledge::uiDesign(uint32_t(i+1)).accent));
        branding::blit(out,sprite,(i%5)*160,(i/5)*64);
    }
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

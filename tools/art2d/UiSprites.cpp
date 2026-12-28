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

Json describe(const Palette& p) {
    Json data = Json::object();
    data.set("contour",Json::string(fledge::kUiContours[p.contour]));
    data.set("surface",Json::string(fledge::kUiSurfaces[p.surface]));
    data.set("ornament",Json::string(fledge::kUiOrnaments[p.ornament]));
    data.set("radius",Json::number(int64_t(p.radius)));
    data.set("stroke",Json::number(int64_t(p.stroke)));
    data.set("lift",Json::number(int64_t(p.lift)));
    data.set("relief",Json::number(int64_t(p.relief)));
    data.set("rays",Json::number(int64_t(p.rays)));
    data.set("crown",Json::number(int64_t(p.crown)));
    data.set("pixel",Json::fromBool(p.pixel != 0));
    data.set("trim",Json::string(splash::colorHex(color(p.trim))));
    data.set("base",Json::string(splash::colorHex(color(p.base))));
    data.set("rim",Json::string(splash::colorHex(color(p.rim))));
    return data;
}

constexpr int columns = 10;
} // namespace

Image controls::glyph(std::string_view name, Color c) { return picture(fledge::uiSign(name,pigment(c)),128,128); }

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
    const auto resources = fledge::uiResources();
    const int count = recipe.expanded ? int(resources.size()) : columns;
    const int height = 160 + 64*(count/columns);
    auto number = [](int v){ return Json::number(int64_t(v)); };
    sheet.manifest = Json::object();
    sheet.manifest.set("version",number(1));
    sheet.manifest.set("style",Json::string(recipe.style));
    if (automatic) {
        sheet.manifest.set("seed",Json::number(int64_t(seed)));
        if (painted) sheet.manifest.set("variant",number(variant));
        else sheet.manifest.set("design",describe(p));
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
    sheet.image = branding::makeImage(640*s,height*s);
    Json sprites = Json::object();
    std::string rules;
    sheet.rcss = "@spritesheet kit {\n  src: sprites.png;\n  resolution: " + std::to_string(s) + "x;\n";
    auto add = [&](std::string name, int x, int y, int w, int h, int border, int resource=-1) {
        if (painted) {
            auto sprite = paint::sprite(name,resource,w,h,s,variant,accent);
            branding::blit(sheet.image,sprite,x*s,y*s);
        } else {
            auto px = border ? fledge::uiControl(p,name,w,h,s) : fledge::uiResource(p,resource,s);
            branding::blit(sheet.image,picture(std::move(px),w*s,h*s),x*s,y*s);
        }
        const std::string id = "kit-" + name;
        auto rect = [&](std::string key, int inset) {
            sheet.rcss += "  " + key + ":";
            for (int value : {x+inset,y+inset,w-2*inset,h-2*inset})
                sheet.rcss += " " + std::to_string(value*s) + "px";
            sheet.rcss += ";\n";
        };
        rect(id,0);
        if (border) rect(id+"-inner",border);
        std::string selector = "." + id;
        if (name=="hover") selector += ", .kit-button:hover";
        if (name=="pressed") selector += ", .kit-button:active";
        if (name=="disabled") selector += ", .kit-button:disabled";
        rules += selector + " { decorator: " + (border ? "ninepatch("+id+", "+id+"-inner)" : "image("+id+" contain)") + "; }\n";
        Json entry = Json::object();
        entry.set("x",number(x*s));
        entry.set("y",number(y*s));
        entry.set("width",number(w*s));
        entry.set("height",number(h*s));
        entry.set("border",number(border*s));
        sprites.set(id,std::move(entry));
    };
    int x = 0;
    for (auto name : {"button","hover","pressed","disabled"}) {
        add(name,x,0,160,64,26);
        x += 160;
    }
    add("panel",0,64,160,96,26);
    add("slot",160,72,80,80,26);
    add("selected",240,72,80,80,26);
    add("track",320,64,320,48,22);
    add("fill",320,112,320,48,22);
    for (int i=0; i<count; ++i)
        add(resources[i],(i%columns)*64,160+(i/columns)*64,64,64,0,i);
    sheet.rcss += "}\n\n" + rules;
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

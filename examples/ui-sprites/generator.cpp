// Thin binding for the offline example. Copy its buffers before the next bake.
#include "tools/art2d/UiSprites.h"
#include <emscripten/emscripten.h>

namespace {
std::string png, manifest, stylesheet;
}
extern "C" {
EMSCRIPTEN_KEEPALIVE int bake(uint32_t seed, int scale, const char* accent, const char* style, int expanded, int variant) {
    auto sheet = aiverse::art2d::bakeUiSprites({style,accent,scale,seed,variant,expanded!=0});
    png = aiverse::branding::encodePng(sheet.image);
    manifest = sheet.manifest.dump(2)+"\n";
    stylesheet = std::move(sheet.rcss);
    return int(png.size());
}
EMSCRIPTEN_KEEPALIVE int gallery() {
    png = aiverse::branding::encodePng(aiverse::art2d::bakeUiIllustratedGallery());
    return int(png.size());
}
EMSCRIPTEN_KEEPALIVE const char* imageBytes() { return png.data(); }
EMSCRIPTEN_KEEPALIVE const char* metadata() { return manifest.c_str(); }
EMSCRIPTEN_KEEPALIVE const char* styles() { return stylesheet.c_str(); }
}

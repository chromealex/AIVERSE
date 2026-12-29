// The page copies imageBytes() immediately after each successful call.
// Keep the active control independent from the gallery and thumbnail requests.
#include "tools/art2d/UiSprites.h"
#include "engine/fledge/Call.h"
#include <emscripten/emscripten.h>
#include <limits>
#include <stdexcept>
#include <string_view>

namespace {
using namespace nemi;
struct Part {
    std::string filename;
    branding::Image pixels;
    std::string png;

    const std::string& encoded() {
        if (png.empty()) {
            png = branding::encodePng(pixels);
            if (png.empty()) throw std::runtime_error("Cannot encode component part");
            pixels = {};
        }
        return png;
    }
};
struct Preview {
    std::string png, manifest, stylesheet, archive;
    Part patch;
    std::vector<Part> parts;
    bool control = false;
};
Preview current;
std::string galleryPng;
std::string_view output;

int expose(std::string_view data) {
    if (data.size() > size_t(std::numeric_limits<int>::max())) return 0;
    output = data;
    return int(data.size());
}

int generate(uint32_t seed, int scale, const char* accent, const char* style,
             bool expanded, int variant, const char* options) {
    output = {};
    current = {};
    try {
        art2d::UiRecipe recipe;
        recipe.style = style;
        recipe.scale = scale;
        recipe.accent = accent;
        recipe.expanded = expanded;
        if (recipe.style == "illustrated" || recipe.style == "auto") recipe.seed = seed;
        if (recipe.style == "illustrated") recipe.variant = variant;
        if (options) {
            recipe.component = Json::parse(options);
            if (!recipe.component.isObject()) return 0;
        }
        auto sheet = art2d::bakeUiSprites(recipe);
        current.png = branding::encodePng(sheet.image);
        if (current.png.empty()) return 0;
        current.manifest = sheet.manifest.dump(2) + "\n";
        current.stylesheet = std::move(sheet.rcss);
        if (options) {
            const auto& parts = sheet.manifest["parts"].members();
            if (parts.size() != sheet.parts.size()) return 0;
            current.parts.resize(parts.size());
            for (const auto& [key, entry] : parts) {
                const auto index = size_t(entry.getInt("index", -1));
                const auto name = entry.getStr("file");
                if (index >= sheet.parts.size() || name.empty() || name.size() > 255 ||
                    name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.") != std::string::npos ||
                    name == "." || name == ".." || !current.parts[index].filename.empty()) return 0;
                current.parts[index] = {name, std::move(sheet.parts[index]), {}};
            }
            if (sheet.patch.width > 0) current.patch = {"patch.png", std::move(sheet.patch), {}};
            current.control = true;
        }
        return expose(current.png);
    } catch (...) {
        current = {};
        return 0;
    }
}

std::string pack(Preview& preview) {
    using namespace nemi::fledge::detail;
    std::vector<std::string> names;
    std::string data;
    std::vector<int32_t> sizes;
    const auto add = [&](const std::string& name, const std::string& bytes) {
        names.push_back(name);
        data += bytes;
        sizes.push_back(int32_t(bytes.size()));
    };
    add("sprites.png", preview.png);
    add("sprites.rcss", preview.stylesheet);
    add("sprites.json", preview.manifest);
    if (!preview.patch.filename.empty()) add(preview.patch.filename, preview.patch.encoded());
    for (auto& item : preview.parts) add(item.filename, item.encoded());
    const ThreadMemory memory;
    const auto zip = nemi_fdg_zip_pack(GivenTexts(names), items(std::span(reinterpret_cast<const uint8_t*>(data.data()), data.size())), items(std::span(sizes)));
    return {reinterpret_cast<const char*>(zip.ptr), size_t(zip.len)};
}
} // namespace

extern "C" {
EMSCRIPTEN_KEEPALIVE int bake(uint32_t seed, int scale, const char* accent, const char* style, int expanded, int variant) {
    return generate(seed, scale, accent, style, expanded != 0, variant, nullptr);
}
EMSCRIPTEN_KEEPALIVE int component(uint32_t seed, int scale, const char* accent, const char* style, int variant,
                                  const char* options) {
    return generate(seed, scale, accent, style, false, variant, options);
}
EMSCRIPTEN_KEEPALIVE int gallery() {
    try {
        if (galleryPng.empty()) galleryPng = nemi::branding::encodePng(nemi::art2d::bakeUiIllustratedGallery());
        return expose(galleryPng);
    } catch (...) { return 0; }
}
EMSCRIPTEN_KEEPALIVE int part(int index) {
    if (!current.control || index < 0 || size_t(index) >= current.parts.size()) return 0;
    try {
        return expose(current.parts[index].encoded());
    } catch (...) { return 0; }
}
EMSCRIPTEN_KEEPALIVE int bundle() {
    if (!current.control) return 0;
    try {
        if (current.archive.empty()) current.archive = pack(current);
        return expose(current.archive);
    } catch (...) { return 0; }
}
EMSCRIPTEN_KEEPALIVE const char* imageBytes() { return output.data(); }
EMSCRIPTEN_KEEPALIVE const char* metadata() { return current.manifest.c_str(); }
EMSCRIPTEN_KEEPALIVE const char* styles() { return current.stylesheet.c_str(); }
}

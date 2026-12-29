#define nemi_view_old 1
#include "engine/view/VisibilityField.h"
#include "engine/render/shaders/generated/fog_sheet.h"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace nemi::view{using namespace render;
namespace {
// The uniform block of engine/render/shaders/fog_sheet.fdg.
struct Uniforms { float viewProj[16]; float color[4]; float p0[4]; float grid[4]; float p1[4]; FogStyleGpu style; float p2[4]; };

void readColor(const Json& c, float (&out)[3]) {
    if (c.size() < 3) return;
    for (int i = 0; i < 3; ++i) {
        double v = c[size_t(i)].toDouble();
        out[i] = float(v > 1.0 ? v / 255.0 : v);       // [8, 10, 14] or [0.03, 0.04, 0.05]
    }
}
void apply(VisibilityLook& L, const Json& j) {
    if (!j.isObject()) return;
    if (j.has("show")) L.show = j.getBool("show", true);
    if (j.has("mode") && (j.getStr("mode") == "none" || j.getStr("mode") == "off")) L.show = false;
    readColor(j["color"], L.color);
    if (j.has("unexplored")) L.unexplored = std::clamp(float(j["unexplored"].toDouble()), 0.0f, 1.0f);
    if (j.has("explored")) L.explored = std::clamp(float(j["explored"].toDouble()), 0.0f, 1.0f);
    if (j.has("style")) {
        std::string s = j.getStr("style");
        L.style = s == "cells" ? VisibilityLook::Cells : s == "grid" ? VisibilityLook::Grid : s == "pattern" ? VisibilityLook::Pattern : VisibilityLook::Smooth;
    }
    if (j.has("softness")) L.softness = std::clamp(int(j["softness"].integer()), 0, 6);
    if (j.has("fade")) L.fade = std::clamp(float(j["fade"].toDouble()), 0.0f, 5.0f);
    if (j.has("noise")) L.noise = std::clamp(float(j["noise"].toDouble()), 0.0f, 1.0f);
    if (j.has("height")) L.height = float(j["height"].toDouble());
    if (j.has("pattern")) {
        const std::string p = j.getStr("pattern");
        L.pattern = p == "clouds" ? VisibilityLook::Clouds : p == "paper" ? VisibilityLook::Paper : p == "tactical" ? VisibilityLook::Tactical
                  : p == "pixel" ? VisibilityLook::Pixel : VisibilityLook::Flat;
    }
    if (j.has("patternScale")) L.patternScale = std::clamp(float(j["patternScale"].toDouble()), 0.05f, 64.0f);
    readColor(j["color2"], L.cover2);
    if (j.has("patternContrast")) L.patternContrast = std::clamp(float(j["patternContrast"].toDouble()), 0.0f, 1.0f);
    if (j["exploredColor"].size() >= 3) { readColor(j["exploredColor"], L.exploredColor); L.exploredColorSet = true; }
    if (const Json& e = j["edge"]; e.isObject()) {
        readColor(e["color"], L.edgeColor);
        if (e.has("strength")) L.edge = std::clamp(float(e["strength"].toDouble()), 0.0f, 1.0f);
        if (e.has("width")) L.edgeWidth = std::clamp(float(e["width"].toDouble()), 0.01f, 1.0f);
    } else if (e.isNumber()) L.edge = std::clamp(float(e.toDouble()), 0.0f, 1.0f);
    if (const Json& g = j["memoryGrade"]; g.isObject()) {   // remembered (explored) ground
        if (g.has("desaturate")) L.desaturate = std::clamp(float(g["desaturate"].toDouble()), 0.0f, 1.0f);
        if (g.has("darken")) L.darken = std::clamp(float(g["darken"].toDouble()), 0.0f, 1.0f);
        if (g.has("scanlines")) L.scanlines = std::clamp(float(g["scanlines"].toDouble()), 0.0f, 1.0f);
        readColor(g["tint"], L.gradeTint);
    }
    if (const Json& v = j["volume"]; v.type() == Json::Type::Bool) L.volume.enabled = v.boolean(false);
    else if (v.isObject()) {                                // 3D fog (PRISMA LocalFog), off by default
        auto num = [&](const char* k, float& out, float lo, float hi) {
            if (v.has(k) && v[k].isNumber()) out = std::clamp(float(v[k].toDouble()), lo, hi);
        };
        L.volume.enabled = v.getBool("enabled", true);
        if (v.has("style")) {
            const std::string st = v.getStr("style");
            if (st == "shroud") {                               // shroud defaults, explicit keys below override
                auto& V = L.volume;
                V.style = VisibilityLook::Volume::Shroud;
                V.height = 1.8f; V.density = 2.6f; V.explored = 0.45f; V.scale = 2.5f; V.coverage = 0.75f;
                V.softness = 0.4f; V.selfShadow = 0; V.ambient = 0.1f; V.edge = 0.5f;
                V.color[0] = 0.02f; V.color[1] = 0.025f; V.color[2] = 0.045f;
                V.wind[0] = 0.25f; V.wind[1] = 0.1f;
            } else L.volume.style = VisibilityLook::Volume::Clouds;
        }
        num("edge", L.volume.edge, 0.0f, 10.0f);
        num("height", L.volume.height, 0.2f, 1000.0f);
        num("density", L.volume.density, 0.0f, 100.0f);
        num("explored", L.volume.explored, 0.0f, 1.0f);
        num("scale", L.volume.scale, 0.1f, 1000.0f);
        num("coverage", L.volume.coverage, 0.0f, 1.0f);
        num("softness", L.volume.softness, 0.01f, 1.0f);
        num("selfShadow", L.volume.selfShadow, 0.0f, 1.0f);
        num("ambient", L.volume.ambient, 0.0f, 10.0f);
        readColor(v["color"], L.volume.color);
        if (const Json& w = v["wind"]; w.isArray() && w.size() >= 2)
            for (size_t i = 0; i < 2; ++i) L.volume.wind[i] = std::clamp(float(w[i].toDouble()), -1000.0f, 1000.0f);
    }
    if (const Json& m = j["memoryLook"]; m.isObject()) {   // ghosts of remembered objects
        readColor(m["tint"], L.memoryTint);
        if (m.has("opacity")) L.memoryOpacity = std::clamp(float(m["opacity"].toDouble()), 0.0f, 1.0f);
        if (m.has("desaturate")) L.memoryDesaturate = std::clamp(float(m["desaturate"].toDouble()), 0.0f, 1.0f);
    }
    const Json& g = j["grid"];
    if (g.isObject()) {
        std::string show = g.getStr("show", "fog");
        L.gridEverywhere = show == "all" || show == "always";
        L.gridAlpha = show == "none" ? 0.0f : std::clamp(float(g["alpha"].toDouble(0.12)), 0.0f, 1.0f);
        readColor(g["color"], L.gridColor);
    } else if (!g.isNull()) {
        L.gridAlpha = g.boolean(false) ? 0.12f : 0.0f;   // "grid": true
    }
}

// Box blur of radius r over a byte image (separable, integer: same result everywhere).
void boxBlur(std::vector<uint8_t>& img, std::vector<uint16_t>& tmp, int w, int h, int r) {
    if (r <= 0) return;
    tmp.assign(img.size(), 0);
    const int n = 2 * r + 1;
    for (int y = 0; y < h; ++y) {
        int sum = 0;
        const uint8_t* row = &img[size_t(y) * size_t(w)];
        for (int x = -r; x <= r; ++x) sum += row[std::clamp(x, 0, w - 1)];
        for (int x = 0; x < w; ++x) {
            tmp[size_t(y) * size_t(w) + size_t(x)] = uint16_t(sum);
            sum += row[std::min(x + r + 1, w - 1)] - row[std::max(x - r, 0)];
        }
    }
    for (int x = 0; x < w; ++x) {
        int sum = 0;
        for (int y = -r; y <= r; ++y) sum += tmp[size_t(std::clamp(y, 0, h - 1)) * size_t(w) + size_t(x)];
        for (int y = 0; y < h; ++y) {
            img[size_t(y) * size_t(w) + size_t(x)] = uint8_t((sum + n * n / 2) / (n * n));
            sum += tmp[size_t(std::min(y + r + 1, h - 1)) * size_t(w) + size_t(x)] - tmp[size_t(std::max(y - r, 0)) * size_t(w) + size_t(x)];
        }
    }
}
// Draped sheet: one vertex per cell corner at the highest neighbouring cell centre, so plateaus never poke
// through; coarser on big maps (the texture carries the detail). One more ring of vertices kFogOfWarMargin past
// every edge (at the edge's height) carries the fog on past the map, where the shader reads it as unexplored.
void sheetMesh(int w, int h, const std::function<float(float, float)>& height, float lift,
               std::vector<float>& v, std::vector<uint32_t>& idx) {
    const int step = std::max(1, std::max(w, h) / 256);
    const int cw = (w + step - 1) / step, ch = (h + step - 1) / step;
    const int nx = cw + 3, nz = ch + 3;                       // inner corners + one outer ring
    auto coord = [&](int i, int n, int size) {
        if (i == 0) return -kFogOfWarMargin;
        if (i == n - 1) return float(size) + kFogOfWarMargin;
        return float(std::min((i - 1) * step, size));
    };
    v.clear(); idx.clear();
    v.reserve(size_t(nx) * size_t(nz) * 3);
    for (int j = 0; j < nz; ++j)
        for (int i = 0; i < nx; ++i) {
            const float x = coord(i, nx, w), z = coord(j, nz, h);
            const float ex = std::clamp(x, 0.0f, float(w)), ez = std::clamp(z, 0.0f, float(h));
            float g = -1e9f;
            for (int dz = -1; dz <= 0; ++dz)
                for (int dx = -1; dx <= 0; ++dx) {
                    const float cx = std::clamp(ex + dx * float(step) + float(step) * 0.5f, 0.5f, float(w) - 0.5f);
                    const float cz = std::clamp(ez + dz * float(step) + float(step) * 0.5f, 0.5f, float(h) - 0.5f);
                    g = std::max(g, height(cx, cz));
                }
            v.push_back(x); v.push_back(g + lift); v.push_back(z);
        }
    idx.reserve(size_t(nx - 1) * size_t(nz - 1) * 6);
    for (int j = 0; j + 1 < nz; ++j)
        for (int i = 0; i + 1 < nx; ++i) {
            const uint32_t a = uint32_t(j * nx + i), b = a + 1, c = a + uint32_t(nx), d = c + 1;
            idx.insert(idx.end(), {a, c, d, a, d, b});
        }
}
} // namespace

FogStyleGpu packFogStyle(const VisibilityLook& L, double time, bool lowTier) {
    FogStyleGpu g{};
    auto put = [](float (&d)[4], const float (&c)[3], float a) { d[0] = c[0]; d[1] = c[1]; d[2] = c[2]; d[3] = a; };
    put(g.cover, L.color, L.unexplored);
    put(g.explored, L.exploredColorSet ? L.exploredColor : L.color, L.explored);
    put(g.edge, L.edgeColor, L.edge);
    // the legacy "pattern" style is the pixel dither over a flat cover
    int pattern = L.pattern == VisibilityLook::Flat && L.style == VisibilityLook::Pattern ? int(VisibilityLook::Pixel) : int(L.pattern);
    g.pattern[0] = float(pattern); g.pattern[1] = L.patternScale; g.pattern[2] = lowTier ? 0.0f : L.noise;
    g.pattern[3] = lowTier ? 0.0f : float(std::fmod(time, 10000.0));
    g.grade[0] = L.desaturate; g.grade[1] = L.darken; g.grade[2] = L.scanlines;
    g.grade[3] = L.style == VisibilityLook::Cells || L.style == VisibilityLook::Grid ? 1.0f : 0.0f;
    put(g.tint, L.gradeTint, L.edgeWidth);
    put(g.cover2, L.cover2, L.patternContrast);
    return g;
}

// Presets: complete looks to start from; any explicit key in the block overrides them.
bool applyFogPreset(VisibilityLook& L, const std::string& name) {
    auto rgb = [](float (&c)[3], int r, int g, int b) { c[0] = float(r) / 255; c[1] = float(g) / 255; c[2] = float(b) / 255; };
    L = VisibilityLook{};
    L.preset = name;
    if (name == "classic" || name.empty()) { L.preset = "classic"; return true; }
    if (name == "memory") {          // greyed, cold memory; live colour only in sight
        rgb(L.color, 6, 7, 10); L.unexplored = 0.95f; L.explored = 0.12f;
        rgb(L.exploredColor, 30, 36, 48); L.exploredColorSet = true;
        L.desaturate = 0.85f; L.darken = 0.2f; L.gradeTint[0] = 0.78f; L.gradeTint[1] = 0.86f; L.gradeTint[2] = 1.0f;
        L.memoryDesaturate = 0.9f; L.memoryOpacity = 0.8f;
        return true;
    }
    if (name == "clouds") {          // clouds over the unknown, haze over the remembered
        rgb(L.color, 214, 218, 228); L.unexplored = 1.0f; L.explored = 0.32f;
        rgb(L.exploredColor, 190, 198, 215); L.exploredColorSet = true;
        L.pattern = VisibilityLook::Clouds; rgb(L.cover2, 130, 138, 156); L.noise = 0.8f; L.softness = 3; L.fade = 0.6f;
        L.desaturate = 0.25f; L.gradeTint[0] = 0.92f; L.gradeTint[1] = 0.95f; L.gradeTint[2] = 1.0f;
        L.memoryTint[0] = 0.9f; L.memoryTint[1] = 0.92f; L.memoryTint[2] = 1.0f; L.memoryDesaturate = 0.4f;
        return true;
    }
    if (name == "paper") {           // parchment map with an ink edge, memory in sepia
        rgb(L.color, 220, 200, 155); L.unexplored = 1.0f; L.explored = 0.22f;
        rgb(L.exploredColor, 205, 185, 140); L.exploredColorSet = true;
        L.pattern = VisibilityLook::Paper; rgb(L.cover2, 120, 95, 60); L.noise = 0.45f; L.softness = 2;
        L.edge = 0.85f; rgb(L.edgeColor, 72, 46, 20); L.edgeWidth = 0.06f;
        L.desaturate = 1.0f; L.darken = 0.05f; L.gradeTint[0] = 1.0f; L.gradeTint[1] = 0.86f; L.gradeTint[2] = 0.62f;
        L.memoryTint[0] = 1.0f; L.memoryTint[1] = 0.9f; L.memoryTint[2] = 0.7f; L.memoryDesaturate = 1.0f;
        return true;
    }
    if (name == "tactical") {        // dark grid over the unknown, hologram memory, glowing sight rim
        rgb(L.color, 8, 16, 36); L.unexplored = 0.96f; L.explored = 0.2f;
        rgb(L.exploredColor, 6, 20, 40); L.exploredColorSet = true;
        L.pattern = VisibilityLook::Tactical; L.patternScale = 4; rgb(L.cover2, 40, 120, 180); L.patternContrast = 0.8f;
        L.edge = 0.7f; rgb(L.edgeColor, 40, 170, 240); L.edgeWidth = 0.05f;
        L.desaturate = 1.0f; L.darken = 0.1f; L.gradeTint[0] = 0.45f; L.gradeTint[1] = 0.9f; L.gradeTint[2] = 1.0f; L.scanlines = 0.25f;
        L.memoryTint[0] = 0.5f; L.memoryTint[1] = 0.9f; L.memoryTint[2] = 1.0f; L.memoryDesaturate = 1.0f; L.memoryOpacity = 0.75f;
        return true;
    }
    if (name == "pixel") {           // hard cells, dithered edges
        L.style = VisibilityLook::Cells; L.pattern = VisibilityLook::Pixel;
        rgb(L.color, 10, 8, 16); L.unexplored = 0.95f; L.explored = 0.55f; L.softness = 1;
        L.gridAlpha = 0.1f; rgb(L.gridColor, 0, 0, 0);
        L.desaturate = 0.3f;
        return true;
    }
    L.preset = "classic";
    return false;
}

VisibilityLook parseVisibilityLook(const Json& baseConfig, const Json& overrides) {
    VisibilityLook L;
    std::string preset = baseConfig.isObject() ? baseConfig.getStr("preset", "classic") : "classic";
    if (overrides.isObject() && overrides.has("preset")) preset = overrides.getStr("preset", preset);
    applyFogPreset(L, preset);
    apply(L, baseConfig);
    apply(L, overrides);
    return L;
}

}
#define OLD
#define SIDE oldSide
#include "side.inc"

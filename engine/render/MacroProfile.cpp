// Calls engine/fledge/macro_profile.fdg.
#include "MacroMaterialAuthoring.h"
#include "MacroFlat.h"

namespace nemi::render::macro {
using namespace fledge::detail;

MacroMaterial flatGrain(const GrainProfile& g) {
    MacroMaterial m{};
    m.seed = g.seed;
    m.cell = g.cellMetres, m.small = g.minDiameter, m.large = g.maxDiameter, m.tall = g.maxHeight;
    m.aspect = g.minAspect, m.layout = g.layoutVersion, m.shade = g.microShadowStrength;
    return m;
}

MacroMaterial flatMaterial(const MaterialProfile& p) {
    const auto& [strength, chroma, first, least, persistence, octaves, grainMix, grainTint, pattern, roughness, anisotropy, ior, coupling] = p.appearance;
    const auto& f = p.fineRelief;
    const auto& t = p.transmission;
    const auto& c = p.coating;
    MacroMaterial m = flatGrain(p.grain);
    m.mode = MacroMode(p.mode);
    m.detail = p.maxDetail;
    m.tile_u = p.tileMetresU, m.tile_v = p.tileMetresV;
    m.relief = p.maxDisplacementMetres;
    m.height = p.heightTex;
    m.density = p.density;
    m.contrast = strength, m.chroma = chroma, m.first = first, m.least = least, m.persist = persistence, m.octaves = octaves;
    m.grain_mix = grainMix, m.grain_tint = grainTint, m.pattern = int32_t(pattern);
    m.roughness = roughness, m.stretch = anisotropy, m.bends = ior, m.couple = coupling;
    m.fine_u = f.subdivisionsU, m.fine_v = f.subdivisionsV, m.fine_tall = f.amplitudeMetres, m.fine_both = f.twoSided;
    m.through = t.strength, m.through_bends = t.ior, m.through_thick = t.thicknessMetres;
    m.absorb_red = t.absorptionR, m.absorb_green = t.absorptionG, m.absorb_blue = t.absorptionB;
    m.coat = int32_t(c.kind), m.coat_cover = c.coverage, m.coat_thick = c.thicknessMetres, m.coat_scale = c.scaleMetres;
    return m;
}

GrainProfile grainOf(const MacroMaterial& m) { return {m.seed, m.cell, m.small, m.large, m.tall, m.aspect, uint8_t(m.layout), m.shade}; }

namespace {

MaterialProfile made(const MacroMaterial& m) {
    MaterialProfile p;
    p.mode = MaterialMode(m.mode);
    p.maxDetail = uint8_t(m.detail);
    p.tileMetresU = m.tile_u, p.tileMetresV = m.tile_v;
    p.maxDisplacementMetres = m.relief;
    p.heightTex = m.height;
    p.density = m.density;
    p.grain = grainOf(m);
    p.appearance = {m.contrast, m.chroma, m.first, m.least, m.persist, uint8_t(m.octaves), m.grain_mix, m.grain_tint, AppearancePattern(m.pattern),
                    m.roughness, m.stretch, m.bends, m.couple};
    p.fineRelief = {uint8_t(m.fine_u), uint8_t(m.fine_v), m.fine_tall, m.fine_both};
    p.transmission = {m.through, m.through_bends, m.through_thick, m.absorb_red, m.absorb_green, m.absorb_blue};
    p.coating = {CoatingKind(m.coat), m.coat_cover, m.coat_thick, m.coat_scale};
    return p;
}

// A seed as text keeps its 64 bits.
Json exact(const Json& j) {
    Json out = j;
    if (j["grain"]["seed"].isNumber()) out.find("grain")->set("seed", Json::string(j["grain"]["seed"].numberLiteral()));
    return out;
}

bool read(const Json& j, int height, bool library, MaterialProfile& out, std::string* error) {
    const ThreadMemory memory;
    const std::string document = exact(j).dump(-1);
    MacroMaterial m{};
    const bool good = !nemi_fdg_macro_read(given(document), height, library, &m);
    if (good) out = made(m);
    if (error) *error = good ? "" : nemi_fdg_error();
    return good;
}

} // namespace

MaterialProfile microstructurePreset(MicrostructurePreset preset) {
    const ThreadMemory memory;
    const auto names = nemi_fdg_macro_presets();
    return size_t(preset) < size_t(names.len) ? made(nemi_fdg_macro_preset(names.ptr[size_t(preset)])) : MaterialProfile{};
}

bool validMaterialProfile(const MaterialProfile& p) noexcept { return p.mode == MaterialMode::Off || nemi_fdg_macro_good(flatMaterial(p)); }

bool validTransmissionProfile(const TransmissionProfile& t) noexcept {
    MaterialProfile p;
    p.transmission = t;
    return nemi_fdg_macro_good_plate(flatMaterial(p));
}

bool validGrainLayoutShape(const GrainProfile& g) noexcept { return nemi_fdg_macro_good_layout(flatGrain(g)); }

bool validMacroLibraryTexturePath(std::string_view path) noexcept {
    const ThreadMemory memory;
    return path.size() <= 1024 && nemi_fdg_macro_good_path(given(path));
}

bool parseMaterialProfile(const Json& j, int heightImage, MaterialProfile& out, std::string* error) { return read(j, heightImage, false, out, error); }

bool validateLibraryMacroProfile(const Json& source, MaterialProfile& out, std::string* error) { return read(source, -1, true, out, error); }

} // namespace nemi::render::macro

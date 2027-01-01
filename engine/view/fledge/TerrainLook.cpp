// Calls of terrain_look.fdg: the block "terrain" of a game and of its rules.
#include "engine/view/game/GameTerrainRender.h"
#include "DocumentRows.h"

#include <cstdio>
#include <iterator>

namespace nemi::game {
using namespace fledge::detail;

namespace {
::Rgb rgb(const render::float3& c) { return {c.x, c.y, c.z}; }
render::float3 color(const ::Rgb& c) { return {c.r, c.g, c.b}; }

// Both ways: `pass(value of the look, value of the row)`.
template <class Pass> void numbers(TerrainLook& l, ::TerrainRow& r, const Pass& pass) {
    pass(l.render, r.visible); pass(l.pbr, r.pbr); pass(l.packedPbr, r.packed); pass(l.pbrRoughness, r.pbr_roughness);
    pass(l.cliffScale, r.cliff_scale); pass(l.slopeStart, r.slope_from); pass(l.slopeEnd, r.slope_to); pass(l.splatStrength, r.splat);
    pass(l.cliffTint, r.cliff_tint); pass(l.water, r.water);
    pass(l.waterColor.x, r.water_colour.r); pass(l.waterColor.y, r.water_colour.g); pass(l.waterColor.z, r.water_colour.b); pass(l.waterColor.w, r.water_alpha);
    pass(l.waterOffset, r.water_offset); pass(l.waterLevelMax, r.water_rise); pass(l.waterRenderer, r.nereid);
    pass(l.lod, r.lod); pass(l.lodRange, r.lod_range); pass(l.smooth, r.smooth); pass(l.detailScale, r.detail);
    pass(l.bevel, r.bevel); pass(l.wobble, r.wobble); pass(l.roughness, r.roughness); pass(l.blendSharpness, r.sharpness); pass(l.macro, r.macro);
    pass(l.detailRange, r.detail_range); pass(l.rockColor, r.rock); pass(l.hasRockColor, r.rock_set);
    TerrainLook::Cover& c = l.cover;
    ::CoverRow& s = r.cover;
    pass(c.color, s.colour); pass(c.iceColor, s.ice_colour); pass(c.lift, s.lift); pass(c.slope, s.slope); pass(c.specular, s.specular);
    pass(c.iceSpecular, s.ice_specular); pass(c.iceTop, s.ice_top); pass(c.iceTopSet, s.ice_top_set); pass(c.physis, s.physis); pass(c.icePhysis, s.ice_physis);
    pass(c.range, s.range); pass(c.iceRange, s.ice_range); pass(c.band[0], s.from); pass(c.band[1], s.to); pass(c.iceBand[0], s.ice_from);
    pass(c.iceBand[1], s.ice_to); pass(c.models, s.models);
}

struct ToRow {
    template <class A, class B> void operator()(const A& from, B& to) const { to = B(from); }
    void operator()(const render::float3& from, ::Rgb& to) const { to = rgb(from); }
};
struct FromRow {
    template <class A, class B> void operator()(A& to, const B& from) const { to = A(from); }
    void operator()(render::float3& to, const ::Rgb& from) const { to = color(from); }
};
} // namespace

const char* cellKindName(int k) {
    static const std::vector<std::string> names = [] {
        const ThreadMemory memory;
        std::vector<std::string> all;
        for (int i = 0; i <= kKindDug + 1; ++i) all.push_back(text(nemi_fdg_look_kind_name(i)));
        return all;
    }();
    return names[k >= 0 && k <= kKindDug ? size_t(k) : names.size() - 1].c_str();
}

int terrainCellKind(uint8_t flags, bool dug) {
    static const std::vector<uint8_t> kinds = [] { // the callers ask for every cell of a map
        const SmallMemory memory;
        std::vector<uint8_t> all;
        for (int i = 0; i < 512; ++i) all.push_back(uint8_t(nemi_fdg_look_cell_kind(i & 255, i > 255)));
        return all;
    }();
    return kinds[flags + (dug ? 256u : 0u)];
}

std::vector<uint8_t> parseMaterialRows(const Json& rows, int w, int h) {
    if (!rows.isArray() || w <= 0 || h <= 0) return {};
    std::vector<uint8_t> out(size_t(w) * size_t(h), 255);
    const DocumentRows doc(rows);
    const ThreadMemory memory;
    nemi_fdg_look_materials(doc.texts(), doc.spots(), w, h, items(std::span(out)));
    return out;
}

void applyTerrainLook(TerrainLook& look, const Json& t) {
    if (!t.isObject()) return;
    if (t.has("groundCover")) look.groundCover = t["groundCover"];
    if (t["water"]["nereid"].isObject()) look.nereid = t["water"]["nereid"];
    ::TerrainRow row{};
    ::GroundKind kinds[kKindDug + 1];
    ::GroundLayer layers[4]{};
    numbers(look, row, ToRow{});
    for (size_t i = 0; i < std::size(kinds); ++i) kinds[i] = {look.cellLayer[i], look.hasColor[i], rgb(look.color[i])};
    std::vector<fl_str> known{given(look.cliffTexture), given(look.cliffNormal), given(look.cover.field), given(look.cover.iceField)};
    for (size_t i = 0; i < look.layers.size() && i < std::size(layers); ++i) {
        const TerrainLook::Layer& l = look.layers[i];
        for (const std::string* s : {&l.id, &l.texture, &l.normal}) known.push_back(given(*s));
        layers[i] = {l.scale, rgb(l.tint), l.stochastic};
    }
    const DocumentRows doc(t);
    const fl_fn_str__void warn{[](void*, fl_str line) { std::fprintf(stderr, "%.*s\n", int(line.len), line.ptr); }, nullptr};
    const ThreadMemory memory;
    std::vector<std::string> now = texts(nemi_fdg_look_terrain({&row, 1}, items(std::span(kinds)), items(std::span(layers)), items(std::span(known)),
                                                                doc.texts(), doc.spots(), warn));
    numbers(look, row, FromRow{});
    for (size_t i = 0; i < std::size(kinds); ++i) {
        look.cellLayer[i] = kinds[i].layer;
        look.hasColor[i] = kinds[i].coloured != 0;
        look.color[i] = color(kinds[i].colour);
    }
    size_t next = 0;
    for (std::string* s : {&look.cliffTexture, &look.cliffNormal, &look.cover.field, &look.cover.iceField}) *s = std::move(now[next++]);
    look.layers.resize((now.size() - next) / 3);
    for (size_t i = 0; i < look.layers.size(); ++i) {
        TerrainLook::Layer& l = look.layers[i];
        for (std::string* s : {&l.id, &l.texture, &l.normal}) *s = std::move(now[next++]);
        l.scale = layers[i].scale;
        l.tint = color(layers[i].tint);
        l.stochastic = layers[i].stochastic != 0;
    }
}

} // namespace nemi::game

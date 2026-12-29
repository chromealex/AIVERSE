// The C++ side of engine/fledge/ground_words.fdg: pictures of the words around the camera and the places of their textures.
#include "engine/fledge/Call.h"
#include "engine/render/TerrainControlFarPages.h"
#include "engine/render/TerrainControlMacroGrains.h"
#include "engine/render/TerrainControlMaterial.h"
#include "engine/render/TerrainControlPbrBinding.h"
#include "engine/render/fledge/GroundPaint.h"

namespace nemi::render {
namespace {
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

struct Cells {
    int64_t list[4];
    int64_t count = 0;
    explicit Cells(const terrain::TerrainControlRect& r) : list{r.minX, r.minZ, r.maxX, r.maxZ}, count(4) {}
    // What changed between two publications.
    Cells(const TerrainControlMap& source, TerrainControlStamp from, TerrainControlStamp to, bool& known) : list{} {
        if (!known || from == to) return;
        const auto& change = source.lastChange();
        known = change && change->before == from && change->after == to;
        if (known && change->dirty) *this = Cells(*change->dirty);
    }
    operator fl_arr_long() { return {list, count}; }
};
fl_arr_int origins(const TerrainControlFarWindow& w) {
    static_assert(sizeof(TerrainControlFarLevel) == 8);
    return {reinterpret_cast<int32_t*>(const_cast<TerrainControlFarLevel*>(w.level.data())), int64_t(w.level.size() * 2)};
}
} // namespace

// ---- the words near the camera

TerrainControlWindow planTerrainControlWindow(const TerrainControlMap& source, int64_t cameraXcm, int64_t cameraZcm, uint32_t side) {
    if (side < 8 || side > kTerrainControlMaxAtlasSide) throw std::invalid_argument("TerrainControl atlas side");
    const auto c = source.cellAt(cameraXcm, cameraZcm);
    const SmallMemory memory;
    const int64_t x = nemi_fdg_ground_window(source.spacingCm(), c.x, side), z = nemi_fdg_ground_window(source.spacingCm(), c.z, side);
    if (x == INT64_MAX) throw std::out_of_range("TerrainControl atlas extent");
    return {&source, source.stamp(), {int32_t(x), int32_t(z)}, side};
}

std::optional<TerrainControlBatch> prepareTerrainControlBatch(const TerrainControlMap& source, const TerrainControlWindow& next,
                                                              const std::optional<TerrainControlWindow>& previous, size_t maxTexels) {
    if (!validTerrainControlWindow(next, source) || next.stamp != source.stamp() || maxTexels > kTerrainControlMaxAtlasTexels)
        throw std::invalid_argument("TerrainControl invalid next window/budget");
    TerrainControlBatch out{previous, next, {}, {}};
    bool known = previous && validTerrainControlWindow(*previous, source) && previous->side == next.side;
    Cells dirty(source, known ? previous->stamp : next.stamp, next.stamp, known);
    if (known && previous->origin == next.origin && !dirty.count) return out;
    int64_t was[2] = {known ? previous->origin.x : 0, known ? previous->origin.z : 0};
    const GroundWords w(source);
    const ThreadMemory memory;
    const auto made = nemi_fdg_ground_near(w.usual, w.keys, w.words, next.origin.x, next.origin.z, int32_t(next.side), {was, known ? 2 : 0}, dirty, int64_t(maxTexels));
    if (!made.len) return std::nullopt;
    const int32_t* at = made.ptr + 1;
    for (int32_t i = 0; i < made.ptr[0]; ++i, at += 5) out.regions.push_back({uint32_t(at[0]), uint32_t(at[1]), uint32_t(at[2]), uint32_t(at[3]), size_t(at[4])});
    const auto* bytes = reinterpret_cast<const uint8_t*>(at); // every machine that the engine runs on is little-endian
    out.bytes.assign(bytes, reinterpret_cast<const uint8_t*>(made.ptr + made.len));
    return out;
}

// ---- and far away

bool validTerrainControlFarWindow(const TerrainControlFarWindow& w, const TerrainControlMap& source) {
    if (w.source != &source || !w.stamp.epoch || !w.levels || w.levels > kTerrainControlFarMaxLevels) return false;
    const SmallMemory memory;
    return nemi_fdg_ground_far_good(source.spacingCm(), origins(w), int32_t(w.levels));
}
TerrainControlFarWindow planTerrainControlFarWindow(const TerrainControlMap& source, int64_t cameraXcm, int64_t cameraZcm, uint32_t levels) {
    if (!levels || levels > kTerrainControlFarMaxLevels) throw std::invalid_argument("TerrainControl far levels");
    const auto c = source.cellAt(cameraXcm, cameraZcm);
    TerrainControlFarWindow out{&source, source.stamp(), levels, {}};
    const SmallMemory memory;
    nemi_fdg_ground_far_origins(c.x, c.z, int32_t(levels), origins(out));
    return out;
}
bool terrainControlFarCovers(const TerrainControlFarWindow& w, const terrain::TerrainControlRect& cells) {
    if (!w.source || !validTerrainControlFarWindow(w, *w.source) || cells.minX > cells.maxX || cells.minZ > cells.maxZ ||
        !w.source->validCell({cells.minX, cells.minZ}) || !w.source->validCell({cells.maxX, cells.maxZ}))
        return false;
    const SmallMemory memory;
    return nemi_fdg_ground_far_covers(origins(w), int32_t(w.levels), Cells(cells));
}
std::optional<uint32_t> terrainControlFarRequiredLevels(const TerrainControlMap& source, int64_t cameraXcm, int64_t cameraZcm,
                                                        const terrain::TerrainControlRect& cells) {
    if (cells.minX > cells.maxX || cells.minZ > cells.maxZ || !source.validCell({cells.minX, cells.minZ}) || !source.validCell({cells.maxX, cells.maxZ}))
        throw std::invalid_argument("TerrainControl far coverage rectangle");
    const auto c = source.cellAt(cameraXcm, cameraZcm);
    const SmallMemory memory;
    const int32_t n = nemi_fdg_ground_far_levels(c.x, c.z, Cells(cells));
    return n ? std::optional(uint32_t(n)) : std::nullopt;
}
std::optional<TerrainControlFarAddress> terrainControlFarAddress(const TerrainControlFarWindow& w, TerrainControlCell cell) {
    if (!w.source || !w.source->validCell(cell) || !w.levels || w.levels > kTerrainControlFarMaxLevels) return {};
    const SmallMemory memory;
    const auto p = nemi_fdg_ground_far_word(origins(w), int32_t(w.levels), cell.x, cell.z);
    if (p.level < 0) return {};
    return TerrainControlFarAddress{{uint32_t(p.level), {p.x, p.z}}, uint32_t(p.at_x), uint32_t(p.at_y)};
}
std::vector<TerrainControlFarPage> terrainControlFarChangedPages(const TerrainControlMap& source, const TerrainControlFarWindow& next,
                                                                 const std::optional<TerrainControlFarWindow>& before) {
    if (!validTerrainControlFarWindow(next, source) || next.stamp != source.stamp()) throw std::invalid_argument("TerrainControl far window");
    bool known = before && validTerrainControlFarWindow(*before, source) && before->levels == next.levels;
    Cells dirty(source, known ? before->stamp : next.stamp, next.stamp, known);
    const ThreadMemory memory;
    const auto pages = nemi_fdg_ground_far_changed(origins(next), int32_t(next.levels), known ? origins(*before) : fl_arr_int{nullptr, 0}, dirty);
    static_assert(sizeof(TerrainControlFarPage) == 12);
    const auto* first = reinterpret_cast<const TerrainControlFarPage*>(pages.ptr);
    return {first, first + pages.len / 3};
}
std::optional<TerrainControlFarBatch> prepareTerrainControlFarBatch(const TerrainControlMap& source, const TerrainControlFarWindow& next,
                                                                    const std::optional<TerrainControlFarWindow>& before, TerrainControlFarBudget budget) {
    if (budget.maxPages > kTerrainControlFarMaxPages || budget.maxOverrideVisits > 64u * 1024u * 1024u || budget.maxHistogramEntries > 2u * 1024u * 1024u)
        throw std::invalid_argument("TerrainControl far work budget");
    TerrainControlFarBatch out{before, next, terrainControlFarChangedPages(source, next, before), {}, 0, 0};
    if (out.pages.size() > budget.maxPages) return {};
    if (out.pages.empty()) return out;
    const GroundWords w(source);
    int64_t done[2] = {};
    const ThreadMemory memory;
    const auto words = nemi_fdg_ground_far(w.usual, w.keys, w.words, origins(next), int32_t(next.levels),
                                           {reinterpret_cast<int32_t*>(out.pages.data()), int64_t(out.pages.size() * 3)}, int64_t(budget.maxOverrideVisits),
                                           int64_t(budget.maxHistogramEntries), {done, 2});
    if (!words.len) return {};
    out.examinedOverrides = size_t(done[0]);
    out.histogramEntries = size_t(done[1]);
    const auto* bytes = reinterpret_cast<const uint8_t*>(words.ptr);
    out.bytes.assign(bytes, bytes + words.len * 4);
    return out;
}
bool terrainControlBytesFit(const TerrainControlMap& source, std::span<const uint8_t> bytes) {
    std::vector<uint32_t> words(bytes.size() / 4);
    if (!words.empty()) std::memcpy(words.data(), bytes.data(), words.size() * 4);
    const SmallMemory memory;
    return nemi_fdg_ground_fits(source.known(), fledge::detail::view(std::span(std::as_const(words))));
}

// ---- from a word to the texture

float terrainControlHeightBlend(float weight, float baseHeight, float overlayHeight, float strength) {
    if (!std::isfinite(weight) || !std::isfinite(baseHeight) || !std::isfinite(overlayHeight) || !std::isfinite(strength) || strength < 0 || strength > 8)
        throw std::invalid_argument("TerrainControl invalid height blending");
    const SmallMemory memory;
    return nemi_fdg_ground_blend(weight, baseHeight, overlayHeight, strength);
}
TerrainControlUvTransform terrainControlUvTransform(uint32_t repeatCm, uint8_t rotation, uint8_t scale, int64_t originXcm, int64_t originZcm) {
    constexpr int64_t limit = terrain::kTerrainControlWorldLimitCm;
    if (!repeatCm || repeatCm > 1000000 || rotation > 15 || scale > 7 || originXcm < -limit || originXcm > limit || originZcm < -limit || originZcm > limit)
        throw std::invalid_argument("TerrainControl UV transform");
    const SmallMemory memory;
    const auto p = nemi_fdg_ground_place(int32_t(repeatCm), rotation, scale, originXcm, originZcm);
    return {{p.xu, p.zu}, {p.xv, p.zv}, {p.patch_u, p.patch_v}, {p.u, p.v}};
}
uint32_t terrainControlDetileHash(int32_t x, int32_t z, uint32_t slot) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_ground_square(x, z, int32_t(slot)));
}
std::vector<std::array<float, 4>> buildTerrainControlPhaseTable(const TerrainControlPhaseKey& key) {
    std::vector<std::array<float, 4>> out(size_t(kTerrainControlPhaseWidth) * kTerrainControlPhaseHeight);
    const ThreadMemory memory;
    nemi_fdg_ground_places(fledge::detail::view(std::span(key.repeats)), key.originXcm, key.originZcm, {out.data()->data(), int64_t(out.size() * 4)});
    return out;
}
void splitTerrainAppearanceAxis(int64_t numeratorCm, uint32_t divisor, float scale, uint32_t& cell, uint32_t& fraction) {
    const SmallMemory memory;
    const auto p = nemi_fdg_ground_chart(numeratorCm, divisor, scale);
    cell = p.cell;
    fraction = p.part;
}
bool splitTerrainMacroGrainAxis(int64_t deltaCm, float cellMetres, uint32_t& cell, float& phase) noexcept {
    if (deltaCm < -2 * kGeometryClipmapLimitCm || deltaCm > 2 * kGeometryClipmapLimitCm || !std::isfinite(cellMetres) || cellMetres < 1e-6f || cellMetres > 1e3f)
        return false;
    const SmallMemory memory;
    const auto p = nemi_fdg_ground_chart(deltaCm, 1, cellMetres);
    if (!p.good) return false;
    cell = p.cell;
    phase = p.rest;
    return true;
}
} // namespace nemi::render

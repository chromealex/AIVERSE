// The C++ side of engine/fledge/ground_words.fdg: the words themselves.
#include "engine/world/TerrainControlMap.h"
#include "engine/fledge/Call.h"
#include <numeric>

namespace nemi::terrain {
namespace {
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

int64_t key(TerrainControlCell c) { return int64_t(c.x) * (int64_t(1) << 32) + int64_t(c.z) + (int64_t(1) << 31); }
TerrainControlCell cell(int64_t key) { return {int32_t(key >> 32), int32_t(int64_t(uint32_t(key)) - (int64_t(1) << 31))}; }
template <class T> auto all(const std::vector<T>& list) { return items(std::span(list)); }
fl_arr_int ints(const std::vector<uint32_t>& list) { return fledge::detail::view(std::span(list)); }
} // namespace

TerrainControlMap::TerrainControlMap(uint32_t spacingCm, TerrainMaterialPalette palette, uint32_t defaultWord)
    : spacingCm_(spacingCm), palette_(std::move(palette)), defaultWord_(defaultWord) {
    if (spacingCm_ < 10 || spacingCm_ > 100000) throw std::invalid_argument("TerrainControl grid spacing");
    validateTerrainMaterialPalette(palette_);
    validateTerrainControlWord(defaultWord_, palette_);
    for (size_t i = 0; i < palette_.size(); ++i)
        if (palette_[i]) known_ |= uint32_t(1) << i;
}

TerrainControlCell TerrainControlMap::cellAt(int64_t xCm, int64_t zCm) const {
    if (xCm < -kTerrainControlWorldLimitCm || xCm >= kTerrainControlWorldLimitCm || zCm < -kTerrainControlWorldLimitCm || zCm >= kTerrainControlWorldLimitCm)
        throw std::out_of_range("TerrainControl world extent");
    return {int32_t(terrainControlFloorDiv(xCm, spacingCm_)), int32_t(terrainControlFloorDiv(zCm, spacingCm_))};
}

uint32_t TerrainControlMap::wordAt(TerrainControlCell c) const {
    if (!validCell(c)) throw std::out_of_range("TerrainControl cell extent");
    if (keys_.empty()) return defaultWord_;
    const SmallMemory memory;
    return uint32_t(nemi_fdg_ground_word(int32_t(defaultWord_), all(keys_), ints(words_), c.x, c.z));
}

TerrainControlChange TerrainControlMap::apply(std::span<const TerrainControlEdit> edits, TerrainControlStamp expected) {
    if (expected != stamp_ || edits.size() > kTerrainControlMaxStroke) throw std::invalid_argument("TerrainControl stale or oversized transaction");
    std::vector<int64_t> cells;
    std::vector<uint32_t> before, after;
    std::vector<int32_t> order(edits.size());
    cells.reserve(edits.size());
    before.reserve(edits.size());
    after.reserve(edits.size());
    for (const auto& e : edits) {
        cells.push_back(key(e.cell));
        before.push_back(e.before);
        after.push_back(e.after);
    }
    TerrainControlChange change{stamp_, stamp_, {}, {}};
    const ThreadMemory memory;
    int64_t out[6] = {};
    const int32_t bad = nemi_fdg_ground_check(spacingCm_, int32_t(defaultWord_), known_, all(keys_), ints(words_), all(cells), ints(before), ints(after), all(order), {out, 6});
    if (bad == 1) throw std::out_of_range("TerrainControl cell extent");
    if (bad == 2) throw std::invalid_argument("TerrainControl duplicate/conflicting edit");
    if (bad == 3) throw std::invalid_argument("TerrainControl reserved bits or unresolved palette slot");
    if (!out[0]) return change;
    if (stamp_.revision == std::numeric_limits<uint64_t>::max()) throw std::overflow_error("TerrainControl revision exhausted");
    if (bad) throw std::length_error("TerrainControl sparse budget");
    for (int64_t i = 0; i < out[0]; ++i) change.edits.push_back(edits[size_t(order[size_t(i)])]);
    change.dirty = TerrainControlRect{int32_t(out[1]), int32_t(out[2]), int32_t(out[3]), int32_t(out[4])};
    change.after.revision++;
    std::vector<int64_t> keys(static_cast<size_t>(out[5]));
    std::vector<uint32_t> words(keys.size());
    nemi_fdg_ground_edit(int32_t(defaultWord_), all(keys_), ints(words_), all(cells), ints(after), all(order), int32_t(out[0]), all(keys), ints(words));
    auto retained = change; // all that may throw comes before the first change
    keys_.swap(keys);
    words_.swap(words);
    stamp_ = change.after;
    last_ = std::move(retained);
    return change;
}

TerrainControlSnapshot TerrainControlMap::snapshot() const {
    TerrainControlSnapshot out;
    out.spacingCm = spacingCm_;
    out.defaultWord = defaultWord_;
    out.palette = palette_;
    out.revision = stamp_.revision;
    out.overrides.reserve(keys_.size());
    for (size_t i = 0; i < keys_.size(); ++i) out.overrides.emplace_back(cell(keys_[i]), words_[i]);
    return out;
}

void TerrainControlMap::restore(const TerrainControlSnapshot& s) {
    if (s.version != kTerrainControlVersion || s.spacingCm != spacingCm_ || s.defaultWord != defaultWord_ || s.palette != palette_ ||
        s.overrides.size() > kTerrainControlMaxOverrides || stamp_.epoch == std::numeric_limits<uint64_t>::max())
        throw std::invalid_argument("TerrainControl incompatible snapshot");
    std::vector<int64_t> cells, keys;
    std::vector<uint32_t> given, words;
    std::vector<int32_t> order(s.overrides.size());
    cells.reserve(order.size());
    given.reserve(order.size());
    for (const auto& [c, word] : s.overrides) {
        cells.push_back(key(c));
        given.push_back(word);
    }
    const ThreadMemory memory;
    if (!nemi_fdg_ground_cells(spacingCm_, int32_t(defaultWord_), known_, all(cells), ints(given), all(order)))
        throw std::invalid_argument("TerrainControl malformed snapshot");
    keys.reserve(order.size());
    words.reserve(order.size());
    for (const int32_t i : order) {
        keys.push_back(cells[size_t(i)]);
        words.push_back(given[size_t(i)]);
    }
    keys_.swap(keys);
    words_.swap(words);
    stamp_ = {stamp_.epoch + 1, s.revision};
    last_.reset();
}
} // namespace nemi::terrain

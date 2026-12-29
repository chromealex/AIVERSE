// Calls ao_covers.fdg for ModelAlpha*.h, LumaWeaveHybridAoAlpha*.h and LumaWeaveHybridAoInstanceAbi.h.
#include "engine/fledge/Call.h"
#include "engine/render/LumaWeaveHybridAoAlphaRegistry.h"
#include "engine/render/LumaWeaveHybridAoInstanceAbi.h"
#include <cstring>

namespace nemi::render {
using namespace fledge::detail;

static fl_arr_u8 bytes(std::span<const uint8_t> from) { return {const_cast<uint8_t*>(from.data()), int64_t(from.size())}; }
static fl_arr_u16 cells(const std::vector<uint16_t>& from) { return {const_cast<uint16_t*>(from.data()), int64_t(from.size())}; }
static CoverPicture picture(const ModelAlphaMipView& v) {
    return {int32_t(std::min(v.width, 65536u)), int32_t(std::min(v.height, 65536u)), int32_t(std::min(v.stride, 5u)), int32_t(std::min(v.alphaOffset, 5u))};
}
static bool goodCopies(const ModelAlphaMipView& base, std::span<const ModelAlphaMipView> mips) {
    if (mips.empty() || mips.size() > 12) return false;
    CoverPicture pictures[13]{picture(base)};
    int64_t sizes[13]{int64_t(base.pixels.size())};
    for (size_t i = 0; i < mips.size(); ++i) {
        pictures[i + 1] = picture(mips[i]);
        sizes[i + 1] = int64_t(mips[i].pixels.size());
    }
    const int64_t n = int64_t(mips.size() + 1);
    return nemi_fdg_ao_good_copies({pictures, n}, {sizes, n});
}

bool buildModelAlphaR8Mips(uint32_t width, uint32_t height, std::span<const uint8_t> base, std::vector<ModelAlphaR8Mip>& out) {
    if (!width || !height || width > 4096 || height > 4096 || base.size() != uint64_t(width) * height) return false;
    std::vector<ModelAlphaR8Mip> next;
    next.reserve(12);
    while (width > 1 || height > 1) {
        const uint32_t w = std::max(1u, width / 2), h = std::max(1u, height / 2);
        ModelAlphaR8Mip mip{w, h, std::vector<uint8_t>(size_t(w) * h)};
        nemi_fdg_ao_half(bytes(base), int32_t(width), int32_t(height), bytes(mip.pixels));
        next.push_back(std::move(mip));
        base = next.back().pixels;
        width = w;
        height = h;
    }
    out = std::move(next);
    return true;
}

bool ModelAlphaSpatialCoverage::valid() const {
    return nemi_fdg_ao_good_cells(render::cells(cells), int32_t(std::min(width, 65536u)), int32_t(std::min(height, 65536u)));
}

ModelAlphaTapRange modelAlphaCellTaps(uint32_t c, uint32_t grid, uint32_t extent) {
    const CoverTaps t = nemi_fdg_ao_taps(int32_t(c), int32_t(grid), int32_t(extent));
    return {t.first, t.last};
}

static void fill(const ModelAlphaMipView& base, std::span<const ModelAlphaMipView> mips, bool repeat, ModelAlphaSpatialCoverage& out) {
    ModelAlphaSpatialCoverage next{};
    next.width = std::min(base.width, kModelAlphaSpatialMaxDimension);
    next.height = std::min(base.height, kModelAlphaSpatialMaxDimension);
    next.cells.resize(size_t(next.width) * next.height);
    nemi_fdg_ao_start(cells(next.cells));
    const auto include = [&](const ModelAlphaMipView& v) {
        nemi_fdg_ao_include(bytes(v.pixels), picture(v), repeat, int32_t(next.width), int32_t(next.height), cells(next.cells));
    };
    include(base);
    for (const auto& v : mips) include(v);
    out = std::move(next);
}

bool buildModelAlphaSpatialCoverage(const ModelAlphaMipView& base, std::span<const ModelAlphaMipView> mips, bool repeat, ModelAlphaSpatialCoverage& out) {
    if (!goodCopies(base, mips)) return false;
    fill(base, mips, repeat, out);
    return true;
}

static CoverLook look(const ModelAlphaMipView& v) {
    if (v.stride == 1) return nemi_fdg_ao_look_one(bytes(v.pixels));
    if (v.alphaOffset == 3) return nemi_fdg_ao_look(bytes(v.pixels));
    CoverLook l{255, 0, 0};
    for (size_t i = v.alphaOffset; i < v.pixels.size(); i += 4) l.low = std::min<int>(l.low, v.pixels[i]), l.high = std::max<int>(l.high, v.pixels[i]);
    return l;
}

void extendModelAlphaEnvelope(std::span<const uint8_t> rgba, uint8_t& lo, uint8_t& hi) {
    const CoverLook l = nemi_fdg_ao_look(bytes(rgba));
    lo = uint8_t(std::min<int>(lo, l.low));
    hi = uint8_t(std::max<int>(hi, l.high));
}

std::shared_ptr<const ModelAlphaCoverage> retainModelAlphaCoverage(uint32_t width, uint32_t height, std::span<const uint8_t> rgba, bool nearest, bool repeat,
                                                                   bool hasMips, uint8_t extraLo, uint8_t extraHi,
                                                                   std::span<const ModelAlphaMipView> exactMips) noexcept {
    const uint64_t pixels = uint64_t(width) * height;
    if (!width || !height || width > 4096 || height > 4096 || pixels > kModelAlphaMaxPixels || rgba.size() != pixels * 4) return {};
    const CoverLook base = nemi_fdg_ao_look(bytes(rgba));
    int low = base.low, high = base.high;
    const size_t count = low == high ? 1 : size_t(pixels);
    // Cells only from the smaller copies that were really given. If the caller knows of bytes outside of them, there are no cells.
    ModelAlphaSpatialCoverage spatial;
    if (!exactMips.empty()) {
        const ModelAlphaMipView whole{width, height, rgba};
        if (!hasMips || !goodCopies(whole, exactMips)) return {};
        for (const auto& v : exactMips) {
            const CoverLook l = look(v);
            low = std::min(low, l.low);
            high = std::max(high, l.high);
        }
        // Without memory for the cells the least and greatest bytes are still right.
        if (extraLo >= low && extraHi <= high) try {
                fill(whole, exactMips, repeat, spatial);
            } catch (...) {
                spatial = {};
            }
    }
    uint64_t charge = count + sizeof(ModelAlphaCoverage) + spatial.cells.capacity() * sizeof(uint16_t);
    uint64_t used = modelAlphaCoverageBytes.load(std::memory_order_relaxed);
    for (;;) {
        if (used > kModelAlphaCoverageBudget || charge > kModelAlphaCoverageBudget - used) {
            if (spatial.cells.empty()) return {};
            spatial = {}; // they only make rays faster
            charge = count + sizeof(ModelAlphaCoverage);
            used = modelAlphaCoverageBytes.load(std::memory_order_relaxed);
            continue;
        }
        if (modelAlphaCoverageBytes.compare_exchange_weak(used, used + charge, std::memory_order_relaxed)) break;
    }
    std::shared_ptr<ModelAlphaCoverage> p;
    try {
        p = std::make_shared<ModelAlphaCoverage>();
        p->charged = charge;
        p->baseRedMax = uint8_t(base.red);
        p->width = width;
        p->height = height;
        p->nearest = nearest;
        p->repeat = repeat;
        p->hasMips = hasMips;
        p->mipLo = uint8_t(std::min<int>(low, extraLo));
        p->mipHi = uint8_t(std::max<int>(high, extraHi));
        p->spatial = std::move(spatial);
        p->alpha.resize(count);
        nemi_fdg_ao_take(bytes(rgba), bytes(p->alpha));
        return p;
    } catch (...) {
        if (!p) modelAlphaCoverageBytes.fetch_sub(charge, std::memory_order_relaxed);
        return {};
    }
}

namespace hybrid {
// Room for `n` more words at the end.
static fl_arr_int room(std::vector<uint32_t>& words, size_t n) {
    const size_t first = words.size();
    words.resize(first + n);
    return {reinterpret_cast<int32_t*>(words.data() + first), int64_t(n)};
}
static bool fits(const HybridAoAlphaAtlas& atlas, size_t n) {
    return n && atlas.texels.size() <= kHybridAoAlphaMaxTexels && n <= kHybridAoAlphaMaxTexels - atlas.texels.size();
}

bool appendHybridAoAlphaTexels(HybridAoAlphaAtlas& atlas, std::span<const uint8_t> lo, std::span<const uint8_t> hi, uint32_t& offset) {
    if (lo.size() != hi.size() || !fits(atlas, lo.size())) return false;
    const size_t first = atlas.texels.size();
    if (!nemi_fdg_ao_pairs(bytes(lo), bytes(hi), room(atlas.texels, lo.size()))) {
        atlas.texels.resize(first);
        return false;
    }
    offset = uint32_t(first);
    return true;
}

bool appendHybridAoAlphaRgba8(HybridAoAlphaAtlas& atlas, std::span<const uint8_t> rgba, uint32_t& offset) {
    if (rgba.size() % 4 || !fits(atlas, rgba.size() / 4)) return false;
    offset = uint32_t(atlas.texels.size());
    nemi_fdg_ao_singles(bytes(rgba), 3, 4, room(atlas.texels, rgba.size() / 4));
    return true;
}

bool HybridAoAlphaSource::valid(uint32_t texels, uint32_t strideWords) const {
    if (!enabled) return true;
    if (!certified) return false;
    CoverSource s{};
    std::memcpy(&s.move_x, uvTransform.data(), sizeof uvTransform);
    s.first = offset, s.width = width, s.height = height, s.uv_word = uvWord;
    s.alpha_word = vertexAlphaWord == UINT32_MAX ? -1 : int64_t(vertexAlphaWord);
    s.factor = factor, s.edge = cutoff, s.uv_error = uvError, s.alpha_error = alphaError, s.flags = int32_t(flags & 0x7fffffffu);
    return !(flags >> 31) && nemi_fdg_ao_good_source(s, texels, strideWords);
}

uint32_t HybridAoAlphaRegistry::spatialPageCount() const {
    uint32_t n = 0;
    for (const auto* pages : {&pages_, &pending_})
        for (const auto& row : *pages) n += (row.second.flags & kHybridAoAlphaSpatialCells) != 0;
    return n;
}

std::optional<HybridAoAlphaPage> HybridAoAlphaRegistry::resolveCoverage(const std::shared_ptr<const ModelAlphaCoverage>& src) {
    if (!active_ || !src || !src->valid()) return std::nullopt;
    Key key(src);
    if (auto it = pages_.find(key); it != pages_.end()) return it->second;
    if (auto it = pending_.find(key); it != pending_.end()) return it->second;
    if (pageCount() >= policy_.maxPages || texelCount() > policy_.maxTexels || serial_ == UINT64_MAX) return std::nullopt;
    const uint32_t remaining = policy_.maxTexels - texelCount();
    const auto& grid = src->spatial;
    CoverAsk ask{};
    ask.points = int64_t(src->alpha.size());
    ask.low = src->mipLo;
    ask.high = src->mipHi;
    ask.copies = src->hasMips;
    ask.first = policy_.mode == HybridAoResourceAlphaMode::BaseLevel;
    ask.fine = policy_.mode == HybridAoResourceAlphaMode::SpatialMipEnvelope && grid.valid();
    ask.cells = ask.fine ? int64_t(grid.cells.size()) : 0;
    ask.varied = ask.fine && nemi_fdg_ao_varied(render::cells(grid.cells), ask.low, ask.high);
    const int how = nemi_fdg_ao_how(ask, remaining); // 0: each point, 1: one word, 2: cells
    const uint32_t count = how == 2 ? uint32_t(grid.cells.size()) : how == 1 ? 1 : uint32_t(src->alpha.size());
    if (count > remaining) return std::nullopt;
    if (!draft_) draft_ = std::make_shared<HybridAoAlphaAtlas>(*current_);
    HybridAoAlphaPage page{uint32_t(draft_->texels.size()), how == 2 ? grid.width : how == 1 ? 1u : src->width, how == 2 ? grid.height : how == 1 ? 1u : src->height,
                           (src->nearest || how ? kHybridAoAlphaNearest : 0u) | (src->repeat ? kHybridAoAlphaRepeatU | kHybridAoAlphaRepeatV : 0u) |
                               (how == 2 ? kHybridAoAlphaSpatialCells : 0u),
                           policy_.uvError, policy_.alphaError, true};
    // All memory first: if there is none, no words are left that belong to no page.
    auto& words = draft_->texels;
    const size_t need = words.size() + count;
    if (need > words.capacity()) words.reserve(std::min<size_t>(policy_.maxTexels, std::max(need, words.capacity() + words.capacity() / 2 + 1)));
    pending_.emplace(key, page);
    if (how == 2) nemi_fdg_ao_words(render::cells(grid.cells), room(words, count));
    else if (how == 1 && src->hasMips && !ask.first) words.push_back(uint32_t(src->mipLo) | uint32_t(src->mipHi) << 8);
    else nemi_fdg_ao_singles(bytes(src->alpha), 0, 1, room(words, count));
    return page;
}

std::optional<HybridAoGpuInstanceBuildRow> hybridAoPrepareInstance(const std::array<float, 16>& world, const float (&origin)[3]) {
    mat4 m;
    static_assert(sizeof m == sizeof world);
    std::memcpy(&m, world.data(), sizeof m);
    const AoPlace p = nemi_fdg_ao_place(m, {origin[0], origin[1], origin[2]});
    if (!p.good) return std::nullopt;
    HybridAoGpuInstanceBuildRow out{};
    const vec3 columns[4]{p.x, p.y, p.z, p.move};
    for (int c = 0; c < 4; ++c) out.forward[0][c] = columns[c].x, out.forward[1][c] = columns[c].y, out.forward[2][c] = columns[c].z;
    const vec4 back[3]{p.back_x, p.back_y, p.back_z};
    std::memcpy(out.record.inverse, back, sizeof back);
    out.record.metrics[0] = p.longest;
    out.record.metrics[1] = 1;
    return out;
}
} // namespace hybrid
} // namespace nemi::render

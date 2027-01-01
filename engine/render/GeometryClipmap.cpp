// Squares of ground around the eye: engine/fledge/ground_rings.fdg and ground_heights.fdg.
#include "ConservativeClipAabb.h"
#include "GroundCalls.h"
#include <algorithm>

namespace nemi::render {
namespace {

constexpr int32_t whole(uint32_t v) { return int32_t(std::min(v, uint32_t(kMost))); }

} // namespace

void validateGeometryClipmapQuarter(uint32_t q) {
    if (!nemi_fdg_clipmap_good_quarter(whole(q))) throw std::invalid_argument("GeometryClipmap quarterCells must be power of two in 4..64");
}

void validateGeometryClipmapSettings(const GeometryClipmapSettings& s) {
    const SmallMemory memory;
    check(nemi_fdg_clipmap_check_settings(whole(s.quarterCells), whole(s.levels), whole(s.baseSpacingCm)));
}

GeometryClipmapTemplates::GeometryClipmapTemplates(uint32_t quarterCells) : q_(quarterCells) {
    validateGeometryClipmapQuarter(q_);
    const size_t n = 4 * size_t(q_) + 1;
    std::vector<uint32_t> memory(std::max(n * n, 96 * size_t(q_) * q_));
    nemi_fdg_clipmap_lattice(int32_t(q_), view(std::span<const uint32_t>(memory)));
    vertices_.resize(n * n);
    for (size_t i = 0; i < vertices_.size(); ++i) vertices_[i] = {uint16_t(memory[i]), uint16_t(memory[i] >> 16)};
    for (size_t shape = 0; shape < indices_.size(); ++shape) {
        const int32_t count = nemi_fdg_clipmap_shape(int32_t(q_), int32_t(shape), view(std::span<const uint32_t>(memory)));
        indices_[shape].assign(memory.begin(), memory.begin() + count);
    }
}

int64_t geometryClipmapFloorSnap(int64_t cm, int64_t step) {
    const SmallMemory memory;
    int64_t out = 0;
    check(nemi_fdg_clipmap_snap(cm, step, &out));
    return out;
}

GeometryClipmapPlan planGeometryClipmap(const GeometryClipmapSettings& s, int64_t cameraXcm, int64_t cameraZcm) {
    const SmallMemory memory;
    GeometryClipmapPlan out;
    check(nemi_fdg_clipmap_plan(whole(s.quarterCells), whole(s.levels), whole(s.baseSpacingCm), cameraXcm, cameraZcm,
                               items(std::span(out.levels))));
    out.count = s.levels;
    out.quarterCells = s.quarterCells;
    return out;
}

GeometryClipmapBlockTemplates::GeometryClipmapBlockTemplates(uint32_t quarterCells) : q_(quarterCells) {
    validateGeometryClipmapQuarter(q_);
    std::vector<uint32_t> indices(96 * size_t(q_) * q_);
    std::vector<GeometryClipmapBlock> blocks(4 * size_t(q_) * q_);
    for (size_t shape = 0; shape < 5; ++shape) {
        const int32_t count = nemi_fdg_clipmap_blocks(int32_t(q_), int32_t(shape), view(std::span<const uint32_t>(indices)), items(std::span(blocks)));
        blocks_.insert(blocks_.end(), blocks.begin(), blocks.begin() + count);
        indices_.insert(indices_.end(), indices.begin(), indices.begin() + blocks_.back().firstIndex + blocks_.back().indexCount);
        starts_[2 * shape + 2] = uint32_t(indices_.size());
        starts_[2 * shape + 3] = uint32_t(blocks_.size());
    }
}

GeometryClipmapVertex GeometryClipmapBlockTemplates::vertex(uint32_t index) const {
    const uint32_t n = 4 * q_ + 1;
    if (index >= n * n) throw std::out_of_range("GeometryClipmap block vertex");
    return {uint16_t(index % n), uint16_t(index / n)};
}

bool geometryClipmapBlockVisible(const GeometryClipmapLevel& level, const GeometryClipmapBlock& block, const GeometryClipmapBlockDraw& draw,
                                 const std::array<float, 16>& vp, GeometryClipmapRenderOriginCm origin, bool zeroToOne) {
    return nemi_fdg_clipmap_seen(value(level), value(block), draw.minHeightCm, draw.maxHeightCm, view(vp), origin.x, origin.y, origin.z, zeroToOne);
}

bool conservativeClipAabbVisible(const double (&xs)[2], const double (&ys)[2], const double (&zs)[2], const float* vp, bool zeroToOne) {
    return nemi_fdg_clipmap_box_seen(xs[0], ys[0], zs[0], xs[1], ys[1], zs[1], view(std::span(vp, 16)), zeroToOne);
}

std::pair<size_t, size_t> geometryClipmapVisibleBlocks(const GeometryClipmapLevel& level, std::span<const GeometryClipmapBlock> blocks,
                                                       std::span<const GeometryClipmapBlockDraw> draws, size_t begin, size_t end, int32_t expandCm,
                                                       int32_t minHeightCm, int32_t maxHeightCm, const std::array<float, 16>& vp,
                                                       GeometryClipmapRenderOriginCm origin, bool zeroToOne) {
    const ivec2 seen = nemi_fdg_clipmap_seen_range(value(level), items(blocks), items(draws), int32_t(begin), int32_t(end), expandCm, minHeightCm,
                                                   maxHeightCm, view(vp), origin.x, origin.y, origin.z, zeroToOne);
    return {size_t(seen.x), size_t(seen.y)};
}

static GeometryClipmapDrawUniforms uniforms(const RingDraw& made, const std::array<float, 16>& vp, const std::array<float, 3>& colour) {
    GeometryClipmapDrawUniforms u;
    u.viewProjection = vp;
    u.level = value(made.level);
    u.atlas = value(made.atlas);
    u.parent = value(made.parent);
    u.options = {made.high, colour[0], colour[1], colour[2]};
    u.mask = value(made.mask);
    return u;
}

GeometryClipmapDrawUniforms makeGeometryClipmapDrawUniforms(const GeometryClipmapPlan& p, uint32_t i, const std::array<float, 16>& vp,
                                                            GeometryClipmapRenderOriginCm origin, float morphCells, std::array<float, 3> colour,
                                                            int64_t maskedTileSpanCm) {
    const SmallMemory memory;
    RingDraw made;
    check(nemi_fdg_clipmap_draw(rings(p), whole(p.quarterCells), whole(i), origin.x, origin.y, origin.z, view(vp), view(colour), morphCells,
                                maskedTileSpanCm, &made));
    return uniforms(made, vp, colour);
}

GeometryClipmapLevelUniforms makeGeometryClipmapLevelUniforms(const GeometryClipmapPlan& p, const std::array<float, 16>& vp,
                                                              GeometryClipmapRenderOriginCm origin, float morphCells, std::array<float, 3> colour,
                                                              int64_t maskedTileSpanCm) {
    const SmallMemory memory;
    std::array<RingDraw, kGeometryClipmapMaxLevels> made;
    check(nemi_fdg_clipmap_draws(rings(p), whole(p.quarterCells), origin.x, origin.y, origin.z, view(vp), view(colour), morphCells, maskedTileSpanCm,
                                 items(std::span(made))));
    GeometryClipmapLevelUniforms out;
    for (uint32_t i = 0; i < p.count; ++i) out[i] = uniforms(made[i], vp, colour);
    return out;
}

float geometryClipmapCoarseHeight(float a, float b, float c, float d, float x, float z) { return nemi_fdg_clipmap_coarse(a, b, c, d, x, z); }

float geometryClipmapMorphWeight(uint32_t x, uint32_t z, uint32_t side, float width) {
    const SmallMemory memory;
    float out = 0;
    check(nemi_fdg_clipmap_weight(whole(x), whole(z), whole(side), width, &out));
    return out;
}

GeometryClipmapHeightPages::GeometryClipmapHeightPages(Sampler sample, size_t maxPages, int64_t worldLimitCm, const void* sourceIdentity)
    : sample_(std::move(sample)), capacity_(maxPages), worldLimit_(worldLimitCm), sourceIdentity_(sourceIdentity) {
    if (!sample_ || !capacity_ || capacity_ > 16384 || worldLimit_ <= 0 || worldLimit_ > kGeometryClipmapLimitCm)
        throw std::invalid_argument("GeometryClipmap height cache configuration");
    room_ = size_t(nemi_fdg_clipmap_room(int32_t(capacity_)));
    pages_ = std::make_unique_for_overwrite<int32_t[]>(room_);
    nemi_fdg_clipmap_clear({pages_.get(), int64_t(room_)}, int32_t(capacity_));
}

void GeometryClipmapHeightPages::advance(GeometryClipmapHeightStamp next, const GeometryClipmapHeightDelta* delta) {
    if (!next.epoch) throw std::invalid_argument("GeometryClipmap zero source epoch");
    if (stamp_ && *stamp_ == next) {
        if (delta && !delta->dirty.empty()) throw std::invalid_argument("GeometryClipmap edits without new revision");
        return;
    }
    if (stamp_ && next.epoch == stamp_->epoch && next.revision < stamp_->revision)
        throw std::invalid_argument("GeometryClipmap rollback requires a new epoch");
    const bool incremental = stamp_ && delta && delta->from == *stamp_ && next.epoch == stamp_->epoch && delta->dirty.size() <= 256;
    std::vector<GeometryClipmapHeightRect> dirty;
    if (incremental) {
        dirty.assign(delta->dirty.begin(), delta->dirty.end());
        for (const auto& r : dirty)
            if (r.minX > r.maxX || r.minZ > r.maxZ || r.minX < -kGeometryClipmapLimitCm || r.maxX > kGeometryClipmapLimitCm ||
                r.minZ < -kGeometryClipmapLimitCm || r.maxZ > kGeometryClipmapLimitCm)
                throw std::invalid_argument("GeometryClipmap invalid height dirty bounds");
    }
    const fl_arr_int pages{pages_.get(), int64_t(room_)};
    if (incremental) {
        nemi_fdg_clipmap_forget(pages, {reinterpret_cast<int64_t*>(dirty.data()), int64_t(dirty.size() * 4)});
        previous_ = stamp_;
    } else {
        nemi_fdg_clipmap_clear(pages, int32_t(capacity_));
        previous_.reset();
    }
    dirty_ = std::move(dirty);
    stamp_ = next;
}

GeometryClipmapHeightStamp GeometryClipmapHeightPages::stamp() const {
    if (!stamp_) throw std::logic_error("GeometryClipmap source not initialized");
    return *stamp_;
}

std::span<const GeometryClipmapHeightRect> GeometryClipmapHeightPages::dirtySince(GeometryClipmapHeightStamp old) const {
    if (!canReuse(old)) throw std::logic_error("GeometryClipmap unknown height delta");
    if (old == *stamp_) return {};
    return dirty_;
}

int32_t GeometryClipmapHeightPages::sampleCm(int64_t spacing, int64_t x, int64_t z) {
    if (!stamp_) (void)stamp();
    const fl_arr_int pages{pages_.get(), int64_t(room_)};
    const int64_t kept = nemi_fdg_clipmap_height(pages, worldLimit_, spacing, x, z);
    if (kept > std::numeric_limits<int32_t>::min()) return int32_t(kept);
    if (kept < std::numeric_limits<int32_t>::min()) throw std::out_of_range("GeometryClipmap height sample range/alignment");
    const int32_t h = sample_(x, z);
    nemi_fdg_clipmap_keep(pages, spacing, x, z, h);
    return h;
}

void validateGeometryClipmapHeightPlan(const GeometryClipmapPlan& p, int64_t limit) {
    const SmallMemory memory;
    check(nemi_fdg_clipmap_check(rings(p), whole(p.quarterCells), limit));
}

uint32_t geometryClipmapHeightTexel(int64_t worldCm, int64_t spacing, uint32_t side) {
    const SmallMemory memory;
    int32_t out = 0;
    check(nemi_fdg_clipmap_texel(worldCm, spacing, whole(side), &out));
    return uint32_t(out);
}

std::optional<GeometryClipmapHeightBatch> prepareGeometryClipmapHeights(GeometryClipmapHeightPages& pages, const GeometryClipmapPlan& plan,
                                                                        const std::optional<GeometryClipmapHeightWindow>& old, size_t maxTexels) {
    validateGeometryClipmapHeightPlan(plan, pages.worldLimitCm());
    if (maxTexels > kGeometryClipmapMaxHeightTexels) throw std::invalid_argument("GeometryClipmap height upload budget");
    const auto stamp = pages.stamp();
    const bool reusable = old && old->plan.count == plan.count && old->plan.quarterCells == plan.quarterCells && pages.canReuse(old->stamp);
    if (reusable) validateGeometryClipmapHeightPlan(old->plan, pages.worldLimitCm());
    const auto dirty = reusable ? pages.dirtySince(old->stamp) : std::span<const GeometryClipmapHeightRect>{};
    const ThreadMemory memory;
    const fl_arr_HeightPatch patches =
        nemi_fdg_clipmap_patches(rings(plan), reusable ? fl_arr_Ring(rings(old->plan)) : fl_arr_Ring{}, int32_t(plan.quarterCells),
                                {reinterpret_cast<int64_t*>(const_cast<GeometryClipmapHeightRect*>(dirty.data())), int64_t(dirty.size() * 4)},
                                int64_t(maxTexels));
    if (patches.len == 1 && patches.ptr[0].first < 0) return std::nullopt;
    GeometryClipmapHeightBatch batch{old, {plan, stamp}, copiedAs<GeometryClipmapHeightUpload>(patches), {}};
    if (batch.uploads.empty()) return batch;
    const auto& last = batch.uploads.back();
    batch.metres.resize(last.firstTexel + size_t(last.width) * last.height);
    GroundMemory g(pages);
    const bool filled = nemi_fdg_clipmap_fill(g.asker.ask(), g.pages, g.limit, rings(plan), int32_t(plan.quarterCells),
                                             items(std::span(batch.uploads)), view(std::span<const float>(batch.metres)));
    g.asker.settle();
    if (!filled) throw std::out_of_range("GeometryClipmap height sample range/alignment");
    return batch;
}

bool checkGeometryClipmapHeights(const GeometryClipmapHeightPages& pages, const GeometryClipmapHeightBatch& batch,
                                 const std::optional<GeometryClipmapHeightWindow>& window) {
    if (window != batch.before || pages.stamp() != batch.after.stamp) return false;
    const auto& plan = batch.after.plan;
    validateGeometryClipmapHeightPlan(plan, pages.worldLimitCm());
    const SmallMemory memory;
    check(nemi_fdg_clipmap_check_patches(items(std::span(batch.uploads)), int32_t(plan.count), int32_t(plan.quarterCells), int64_t(batch.metres.size())));
    return true;
}

} // namespace nemi::render

// Virtual sun shadows for a scene drawn with the host's own shaders: a planet, a voxel world, a crowd of
// instances. Works without Renderer3D on every backend with a persistent depth atlas, WebGL2 included.
//
//   SunVirtualShadows shadows;  shadows.initialize(dev, config);
//   each frame, outside passes:
//     shadows.begin(dev, frame);                        // the eye, the scene's axes and the sun in the world
//     shadows.changed(place, radius);                   // what stands still but is new, gone or different
//     shadows.render(dev, drawStill, movers, drawMoving);
//   in the main pass:  shadows.bind(dev, atlasSlot, tableSlot, uniformSlot);   its shader: sun_own.light(own, p, n, -1.0, atlas, table)
//   after it:          shadows.request(dev, sceneDepth, viewProj);
//
// The clipmap, its page choice, the filter, the residency cache, the page table and the feedback pass are those of
// Renderer3D's virtual sun shadows. New here is only what an own scene needs:
//  - shaders count from the eye in the scene's axes and units, the CPU side in metres. The lattice stands in the world on an anchor this class
//    keeps near the eye in doubles, so a page stays valid however the eye moves and turns on a planet;
//  - a page is as fine as the pixel that reads it, without the renderer's bound in centimetres (hence the far
//    distance in the calls below): the pool then holds the picture, and coarser_ bends to what it holds;
//  - missing pages are drawn together, up to 8x8 of them in one call of the host, and copied to their tiles. A page
//    can be read in the frame it is drawn: writes, the table and the reading are ordered on one queue;
//  - still and moving casters are kept apart: a page that something moves over takes its still depth from a second
//    atlas and only the moving things are drawn again. The shader reads two textures, not four;
//  - the sun moves in steps. The next step is filled beside the shown one and replaces it when it is whole, so
//    nothing blinks. The same is done when the eye has gone far from the anchor.
// Nothing is baked: a page lives while it is seen and nothing in it changed.
//
// GPU-TWIN: exempt — presentation only, the page choice already runs on the GPU. SIMD: exempt — at most a few
// thousand pages a frame.
#pragma once
#include "SunShadowDepthAtlas.h"
#include "SunShadowReceiverFeedback.h"
#include "SunShadowSampling.h"
#include "ShadowPageCards.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace nemi::render {

struct SunVirtualShadowPoint { double x = 0, y = 0, z = 0; };   // metres in the world, any origin

struct SunVirtualShadowsConfig {
    int pages = 1024;               // tiles of 128x128 texels in the pool: 64 MB, twice that with moving casters
    int pagesPerFrame = 256;        // drawn at most in one frame
    int feedbackWidth = 480, feedbackHeight = 270;   // up to 960x540
    bool moving = true;             // false: no second atlas, movers are not drawn
    float sunStepDegrees = .05f;    // the shown sun waits for so much
    double reach = 4096;            // metres from the eye within which things cast and receive, up to 6000
    float normalBias = 1.5f;        // of a texel, along the normal
    SunVsmReceiverProgram asks;     // a scene that squeezes its depth has its own
};

struct SunVirtualShadowsFrame {
    SunVirtualShadowPoint eye;
    float3 x{1,0,0}, y{0,1,0}, z{0,0,1};   // the scene's axes in the world, unit length
    float3 sun{0,1,0};                      // towards it, in the world
    uint64_t world = 1;                     // another number: another world, nothing is kept
    float pixel = .001f;                    // metres one pixel covers one metre away: 2 tan(fov/2) / height
    float unit = 1;                         // metres in one unit of the scene
};

struct SunVirtualShadowMover { SunVirtualShadowPoint centre; double radius = 0; };

/// A rectangle of the light's plane to draw. The viewport and the scissor are set.
struct SunVirtualShadowRegion {
    mat4 clip;                  // units of the scene from the eye, its axes -> clip space of the backend
    gfx::Rect rect;             // of the target
    int level = 0;
    float texel = 0;            // metres: what is smaller casts nothing here
    bool moving = false;        // draw the moving things, not the still ones
    float3 right, up, sun;      // the light's axes in the scene
    float centreX = 0, centreY = 0, halfX = 0, halfY = 0;   // metres from the eye along right and up
    /// Can a ball cast a shadow into this region? p: metres from the eye, scene axes.
    bool touches(float3 p, float radius) const {
        return std::abs(dot(right, p) - centreX) <= halfX + radius && std::abs(dot(up, p) - centreY) <= halfY + radius;
    }
};

struct alignas(16) SunVirtualShadowsUniforms {
    SunVsmSamplingUniforms pages;   // axes are the scene's; towardsSun.w: first layer of the table
    float4 eye;                     // the eye from the anchor in the scene's axes, metres; w: metres per pixel at 1 m
                                    // pages.right.w: metres in a unit of the scene
};
static_assert(sizeof(SunVirtualShadowsUniforms) == (7 + kSunVsmLevels) * 16);

struct SunVirtualShadowsStats {
    size_t requests = 0, resident = 0, missing = 0;   // pages the picture asks for; ready; not yet drawn
    size_t drawn = 0, regions = 0;                    // still pages of this frame and the host's calls for them
    size_t movingPages = 0, movingRegions = 0, merged = 0;
    size_t deferred = 0;                              // did not fit into this frame
    size_t bytes = 0;
    uint64_t steps = 0, cuts = 0;                     // changes of the shown sun or anchor: smooth, and at once
    bool stepping = false;                            // the next one is being filled
    uint64_t answered = 0;                            // submission whose picture the pages were chosen for; 0: none yet
    float coarser = 0;                                // levels by which the picture reads coarser pages to fit the pool
};

namespace sun_virtual_shadows {
inline constexpr int kViews = 2, kBlock = 8, kScratch = 16;     // pages on a side of a region and of the scratch target

struct Page {
    int view = 0;
    SunVsmPage page;
    bool valid() const { return (view == 0 || view == 1) && page.valid(); }
    bool operator==(const Page&) const = default;
    bool operator<(const Page& b) const { return view != b.view ? view < b.view : page < b.page; }
    gfx::VirtualPageKey key() const { auto k = page.key(); if (page.valid()) k.layer += view * kSunVsmLevels; return k; }
};
struct Frame {
    std::array<SunVsmFrame, kViews> views;
    bool valid() const { return views[0].valid() || views[1].valid(); }
    bool contains(const Page& p) const { return p.valid() && views[size_t(p.view)].contains(p.page); }
};
struct Bounds {
    int view = 0;
    SunVsmBounds plane;
    bool valid() const { return plane.valid(); }
    bool touches(const Page& p) const { return p.view == view && plane.touches(p.page); }
};
struct Request { Page page; int priority = 0; };
struct Policy {
    using Page = sun_virtual_shadows::Page;
    using Frame = sun_virtual_shadows::Frame;
    using Bounds = sun_virtual_shadows::Bounds;
    using Request = sun_virtual_shadows::Request;
    static constexpr int tilesX = kSunVsmPagesPerLevel, tilesY = kSunVsmPagesPerLevel, layers = kViews * kSunVsmLevels;
    static void show(const Frame& old, const Frame& next, std::span<VirtualShadowLayer> layers) {
        for (int v = 0; v < kViews; ++v) SunVsmPagePolicy::show(old.views[size_t(v)], next.views[size_t(v)], layers, v * kSunVsmLevels);
    }
    static VirtualShadowWish place(const Page& p) {
        return p.valid() ? VirtualShadowWish{p.view * kSunVsmLevels + p.page.level, int(p.page.x), int(p.page.y), 0} : VirtualShadowWish{};
    }
    static VirtualShadowWish wish(const Frame&, const Page& p, int priority) { auto w = place(p); w.priority = priority; return w; }
    static Page page(const Frame&, int layer, int x, int y) { return {layer / kSunVsmLevels, {layer % kSunVsmLevels, x, y}}; }
    static VirtualShadowArea area(const Frame& f, const Bounds& b) {
        return SunVsmPagePolicy::area(f.views[size_t(b.view)], b.plane, b.view * kSunVsmLevels);
    }
};
using Cache = VirtualShadowPageCache<Policy>;

struct Cell { Page page; int slot = -1, x = -1, y = -1; };      // x, y: pages from the lower left corner of the scratch target
struct Block { int view = 0, level = 0; int64_t x0 = 0, y0 = 0, x1 = 0, y1 = 0; int x = -1, y = -1; };   // pages, x1 and y1 included

// The code of the three is engine/fledge/shadow_wishes.fdg.
/// Pages of one level that stand near each other become one block; blocks are laid on shelves. A cell without a place waits.
void gather(std::span<Cell> cells, std::vector<Block>& blocks);

/// Levels by which the whole picture reads coarser pages, so that what it asks for fits `room`. Pages of the coarsest level
/// cannot become fewer that way: a wide view to the horizon may ask for more of them than there are, and the rest, the
/// least seen first, does without. They never make the ground at the eye coarse: `finer` pages keep half of the room.
float fit(float coarser, double finer, double coarsest, double room);

/// What a view asks for, the most needed first, at most `room`: two levels above every page the picture reads, one that
/// covers it and its neighbours, for what comes into the picture before its own page is drawn; the pages it reads (the
/// first `direct`); then their neighbours, for the filter at the edge of a page. Around the eye the coarsest `eyes`
/// levels always stand, so a quick turn of the head finds shadows there. `scratch`: see VirtualShadowPages.
struct Ask { int view = 0; size_t direct = 0; double eyeX = 0, eyeY = 0; int eyes = 0; size_t room = 0; int more = 0; };
void ask(const Frame& space, std::span<const SunVsmRequest> seen, const Ask& ask, std::vector<int>& scratch, std::vector<Request>& out);

/// The matrix and the axes of a block. `eye`: from the anchor in the world, metres.
SunVirtualShadowRegion region(const SunVsmProjection& light, const Block& block, const SunVirtualShadowsFrame& frame, float3 eye, bool zeroToOne);
} // namespace sun_virtual_shadows

class SunVirtualShadows {
    using Page = sun_virtual_shadows::Page;
    using Cell = sun_virtual_shadows::Cell;
    using Block = sun_virtual_shadows::Block;
public:
    /// Inside a render pass with depth only. Draw every caster of the kind the region asks for that touches it, with
    /// region.clip and an ordinary depth-only pipeline. False: something is missing, the region is drawn again later.
    using Draw = std::function<bool(gfx::Device&, const SunVirtualShadowRegion&)>;

    SunVirtualShadows() = default;
    SunVirtualShadows(const SunVirtualShadows&) = delete;
    SunVirtualShadows& operator=(const SunVirtualShadows&) = delete;

    /// Once, outside passes. False: the device cannot, or the memory budget is spent; keep the ordinary shadow map.
    /// What was made stays until releaseAfterIdle().
    bool initialize(gfx::Device& dev, const SunVirtualShadowsConfig& config) {
        namespace own = sun_virtual_shadows;
        if (dev_) return false;
        config_ = config;
        config_.reach = std::clamp(config.reach, 64.0, 6000.0);
        config_.pagesPerFrame = std::clamp(config.pagesPerFrame, 1, own::kScratch * own::kScratch);
        layout_ = SunVsmAtlasLayout::make(config.pages);
        if (!layout_.valid() || !(config.sunStepDegrees >= 0) || !(config.normalBias >= 0 && config.normalBias <= 4) ||
            !dev.gpuHealthy() || !dev.supportsPersistentDepthAtlas() || !dev.supportsRenderTargetPasses() ||
            !dev.supportsTextureDimension(gfx::TextureDimension::Texture2DArray)) return false;
        const size_t side = size_t(own::kScratch) * kSunVsmPageTexels, quads = size_t(config.pages);
        auto budget = dev.acquireGpuAllocationBudget();
        const size_t bytes = layout_.depthBytes() * (config.moving ? 2 : 1) + side * side * 4 + kTableBytes +
                             quads * (4 * 24 * 2 + 6 * sizeof(uint16_t));
        if (!budget || !budget->reserve(bytes)) return false;
        dev_ = &dev; budget_ = std::move(budget); charged_ = bytes; flip_ = dev.info().renderTargetFlipY;
        if (!cache_.initialize(config.pages) ||
            !table_.initialize(own::Policy::tilesX, own::Policy::tilesY, 1, own::Policy::layers)) return false;
        slots_.resize(size_t(config.pages));
        if (!card_.make(dev, {layout_.columns, layout_.width(), layout_.height(), int(side), flip_}, config.pages, config.moving,
                        own::Policy::tilesX, own::Policy::tilesY, own::Policy::layers)) return false;
        for (auto& v : views_) if (!v.feedback.initialize(dev, config.feedbackWidth, config.feedbackHeight, &config_.asks)) return false;
        ready_ = card_.whole();
        return ready_;
    }
    bool ready() const { return ready_; }

    /// First call of a frame, outside passes, after Device::beginFrame. False: no shadows this frame.
    bool begin(gfx::Device& dev, const SunVirtualShadowsFrame& frame) {
        uniforms_ = {}; begun_ = false;
        if (!ready_ || &dev != dev_ || !dev.gpuHealthy() || !sane(frame)) return false;
        frame_ = frame; frame_.sun = normalize(frame.sun);
        const uint64_t fence = dev.gpuSubmissionFence();
        if (!fence) return false;
        View& shown = views_[size_t(shown_)]; View& next = views_[size_t(1 - shown_)];
        const double far = config_.reach / 4;
        if (!shown.active || frame.world != world_ || away(shown) > far * 2) {
            if (shown.active) ++stats_.cuts;
            world_ = frame.world; next.active = false; changes_.clear();
            start(shown, fence);
        } else if (!next.active) {
            const float turned = length(cross(shown.sun, frame_.sun));
            if (turned > std::sin(config_.sunStepDegrees * .017453293f) || dot(shown.sun, frame_.sun) < 0 || away(shown) > far) start(next, fence);
        }
        for (auto& v : views_) {
            if (!v.active) continue;
            const float r = float(config_.reach * 1.25);
            const float3 eye = local(v, frame_.eye);
            if (!v.feedback.prepare(v.sun, {{-r, -r, -r}, {r, r, r}}, eye, v.epoch)) { v.active = false; continue; }
            // A slow readback must not take away what the last one asked for.
            if (v.feedback.stats().expired) continue;
            v.requests.assign(v.feedback.requests().begin(), v.feedback.requests().end());
            v.direct = v.feedback.stats().receiverRequests;
        }
        fit(fence);
        begun_ = shown.active;
        return begun_;
    }

    /// A place where still casters came, went or changed: loaded ground, a felled tree, a door. Between begin() and render().
    void changed(const SunVirtualShadowPoint& centre, double radius) {
        if (changes_.size() >= 1024) changedAll(); else changes_.push_back({centre, radius});
    }
    void changedAll() { changes_.assign(1, {frame_.eye, 1e9}); }

    /// Outside passes, once after begin(). `movers` are balls around everything drawMoving can draw; whatever moves
    /// must be inside one of them, now. False: nothing to read this frame.
    bool render(gfx::Device& dev, const Draw& drawStill, std::span<const SunVirtualShadowMover> movers = {}, const Draw& drawMoving = {}) {
        namespace own = sun_virtual_shadows;
        if (!begun_ || &dev != dev_) return false;
        begun_ = false;
        const auto steps = stats_.steps, cuts = stats_.cuts;
        stats_ = {}; stats_.steps = steps; stats_.cuts = cuts; stats_.bytes = charged_; stats_.coarser = coarser_;
        own::Frame space;
        for (int i = 0; i < own::kViews; ++i) if (views_[size_t(i)].active) space.views[size_t(i)] = views_[size_t(i)].feedback.frame();
        if (!cache_.setFrame(space)) return false;
        ++serial_;

        for (int v = 0; v < own::kViews; ++v) {
            if (!views_[size_t(v)].active) continue;
            for (const auto& c : changes_) {
                const own::Bounds b = bounds(v, c.centre, c.radius);
                for (auto& s : slots_) if (s.page.valid() && b.touches(s.page)) s.dirty = true;
            }
        }
        changes_.clear();

        ask(space);
        cache_.plan(requests_, size_t(config_.pagesPerFrame), jobs_);
        cells_.clear();
        for (const auto& j : jobs_) cells_.push_back({j.page, j.allocation.physicalSlice});
        size_t missingNext = 0;
        cache_.resolve(requests_, found_);
        for (size_t i = 0; i < requests_.size(); ++i) {
            const auto& r = requests_[i];
            const int slot = found_[i];
            if (slot < 0) { ++stats_.missing; missingNext += r.page.view != shown_; continue; }
            Slot& s = slots_[size_t(slot)];
            s.wanted = serial_;
            if (!s.dirty) continue;
            missingNext += r.page.view != shown_;
            if (cells_.size() < size_t(config_.pagesPerFrame)) cells_.push_back({r.page, slot});
        }

        // Still casters: regions, then their tiles.
        bool written = true;
        if (!cells_.empty()) {
            written = regions(drawStill, false) && tiles(config_.moving, cells_, false);
            good_.clear();
            for (size_t i = 0; i < jobs_.size(); ++i) good_.push_back(written && cells_[i].x >= 0);
            cache_.finish(jobs_, good_);
            for (size_t i = 0; i < cells_.size(); ++i) {
                const Cell& c = cells_[i];
                const bool ok = written && c.x >= 0;
                if (i < jobs_.size() && !good_[i]) continue;
                if (!ok) { ++stats_.deferred; continue; }
                slots_[size_t(c.slot)] = {c.page, serial_, false, false, true};
                ++stats_.drawn;
            }
        }
        // Moving casters over the still depth.
        if (config_.moving) {
            cells_.clear(); tiles_.clear();
            std::array<std::vector<own::Bounds>, own::kViews> over;
            if (drawMoving) for (int v = 0; v < own::kViews; ++v)
                if (views_[size_t(v)].active) for (const auto& m : movers) over[size_t(v)].push_back(bounds(v, m.centre, m.radius));
            for (size_t i = 0; i < slots_.size(); ++i) {
                Slot& s = slots_[i];
                if (s.wanted != serial_ || !s.page.valid()) continue;
                const auto& list = over[size_t(s.page.view)];
                const bool touched = std::any_of(list.begin(), list.end(), [&](const own::Bounds& b) { return b.touches(s.page); });
                if (touched) cells_.push_back({s.page, int(i)});
                else if (s.fresh || s.moved) tiles_.push_back({s.page, int(i)});
            }
            if (!cells_.empty()) {
                stats_.movingPages = cells_.size();
                const bool drawn = regions(drawMoving, true);
                for (auto& c : cells_) {
                    if (!drawn) c.x = c.y = -1;
                    if (c.x >= 0 || slots_[size_t(c.slot)].fresh) tiles_.push_back(c);   // no room: last frame's stay
                    else ++stats_.deferred;
                }
            }
            if (!tiles_.empty()) {
                written = tiles(false, tiles_, true);
                for (const auto& c : tiles_) {
                    Slot& s = slots_[size_t(c.slot)];
                    if (written) { s.fresh = false; s.moved = c.x >= 0; }
                    else s.fresh = true;
                }
                stats_.merged = tiles_.size();
            }
            // A tile without its merged depth must not be read.
            if (!written) { cache_.invalidateAll(); for (auto& s : slots_) s = {}; }
        }

        table_.rebuild(cache_.residency());
        if (table_.pendingRows()) table_.flush(dev, card_.table(), kTableBytes);
        stats_.answered = views_[size_t(shown_)].feedback.stats().consumedFence;
        stats_.requests = requests_.size(); stats_.resident = cache_.stats().resident;
        View& next = views_[size_t(1 - shown_)];
        stats_.stepping = next.active;
        if (next.active) {
            const auto& seen = next.feedback.stats();
            ++next.frames;
            if (seen.consumedFence >= next.since && (!missingNext || next.frames > kPatience)) {
                views_[size_t(shown_)].active = false; shown_ = 1 - shown_; ++stats_.steps;
            }
        }
        if (table_.pendingRows() || !dev.gpuHealthy() || !stats_.resident) return false;
        return pack();
    }

    /// What the shader reads. pages.depthRange.w is 0 when there is nothing: sun_own.light() gives the fallback.
    const SunVirtualShadowsUniforms& uniforms() const { return uniforms_; }
    gfx::TextureHandle atlas() const { return card_.atlas(); }
    gfx::TextureHandle table() const { return card_.table(); }
    /// Inside a pass, also when render() gave false: a sampler needs a texture of its kind.
    void bind(gfx::Device& dev, int atlasSlot, int tableSlot, int uniformSlot) const {
        card_.bind(dev, atlasSlot, tableSlot, uniformSlot, &uniforms_, sizeof uniforms_);
    }

    /// After a pass that wrote the depth of the picture, or of its ground: which pages it needs. The answer comes some
    /// frames later. viewProj: units of the scene from the eye -> clip, as it was drawn.
    bool request(gfx::Device& dev, gfx::TextureHandle depth, const mat4& viewProj) {
        if (!ready_ || &dev != dev_) return false;
        bool any = false;
        for (auto& v : views_)
            if (v.active) any |= v.feedback.capture(depth, viewProj, {frame_.x, frame_.y, frame_.z, local(v, frame_.eye), pixel()}, frame_.unit);
        return any;
    }

    const SunVirtualShadowsStats& stats() const { return stats_; }
    /// The sun the shadows are drawn for, in the world: light with it and they meet their casters exactly.
    float3 shownSun() const { return views_[size_t(shown_)].sun; }

    /// The host has proven the device idle.
    void releaseAfterIdle() {
        for (auto& v : views_) { v.feedback.releaseAfterIdle(); v.active = false; v.requests.clear(); }
        if (dev_) {
            card_.drop(*dev_);
            if (budget_ && charged_) budget_->retire(charged_, 0);
        }
        budget_.reset(); charged_ = 0; cache_.resetAfterGpuRetired(); table_.clear();
        slots_.clear(); changes_.clear(); requests_.clear(); jobs_.clear();
        uniforms_ = {}; stats_ = {}; dev_ = nullptr; ready_ = begun_ = false; shown_ = 0; world_ = 0; coarser_ = 0; coarserSince_ = 0;
    }

private:
    static constexpr size_t kTableBytes = size_t(sun_virtual_shadows::Policy::tilesX) * sun_virtual_shadows::Policy::tilesY *
                                          sun_virtual_shadows::Policy::layers * 4;
    static constexpr int kPatience = 90;        // frames until an unfinished step is shown all the same
    struct Slot { Page page; uint64_t wanted = 0; bool dirty = false, moved = false, fresh = false; };
    struct View {       // one position of the sun and one anchor
        SunShadowReceiverFeedback feedback;
        SunVirtualShadowPoint anchor;
        float3 sun{0,1,0};
        uint64_t epoch = 0, since = 0;
        int frames = 0;
        bool active = false;
        std::vector<SunVsmRequest> requests;    // the first `direct` of them are read, the rest stand beside them
        size_t direct = 0;
    };

    static bool sane(const SunVirtualShadowsFrame& f) {
        const auto unit = [](float3 v) { return sunVsmFinitePoint(v) && std::abs(length(v) - 1) < .01f; };
        return std::isfinite(f.eye.x) && std::isfinite(f.eye.y) && std::isfinite(f.eye.z) && unit(f.x) && unit(f.y) && unit(f.z) &&
               sunVsmFinitePoint(f.sun) && length(f.sun) > 1e-6f && f.world && std::isfinite(f.pixel) && f.pixel > 0 &&
               std::isfinite(f.unit) && f.unit > 0;
    }
    static float3 local(const View& v, const SunVirtualShadowPoint& p) {
        return {float(p.x - v.anchor.x), float(p.y - v.anchor.y), float(p.z - v.anchor.z)};
    }
    double away(const View& v) const {
        return std::sqrt((frame_.eye.x - v.anchor.x) * (frame_.eye.x - v.anchor.x) + (frame_.eye.y - v.anchor.y) * (frame_.eye.y - v.anchor.y) +
                         (frame_.eye.z - v.anchor.z) * (frame_.eye.z - v.anchor.z));
    }
    void start(View& v, uint64_t fence) {
        v.anchor = frame_.eye; v.sun = frame_.sun; v.epoch = ++epoch_; v.since = fence; v.frames = 0; v.active = true; v.requests.clear(); v.direct = 0;
    }
    float3 toScene(float3 v) const { return {dot(v, frame_.x), dot(v, frame_.y), dot(v, frame_.z)}; }
    sun_virtual_shadows::Bounds bounds(int view, const SunVirtualShadowPoint& c, double radius) const {
        const View& v = views_[size_t(view)]; const auto& p = v.feedback.projection();
        const double x = c.x - v.anchor.x, y = c.y - v.anchor.y, z = c.z - v.anchor.z, r = radius + .01;
        const double a = p.right.x * x + p.right.y * y + p.right.z * z, b = p.up.x * x + p.up.y * y + p.up.z * z;
        return {view, {a - r, b - r, a + r, b + r}};
    }
    /// Each of the two views has half of the pool. When the picture asks for more, all of it reads coarser pages, by
    /// as much as it takes, and finer ones again when there is room.
    void fit(uint64_t fence) {
        const View& v = views_[size_t(shown_)];
        if (!v.active || !v.direct || v.feedback.stats().consumedFence < coarserSince_) return;
        size_t finer = 0;
        for (size_t i = 0; i < v.direct; ++i) finer += v.requests[i].page.level < kSunVsmLevels - 1;
        const float now = sun_virtual_shadows::fit(coarser_, double(finer) * 1.25, double(v.direct - finer), double(config_.pages) / kViews());  // with those two levels up
        if (now == coarser_) return;
        coarser_ = now; coarserSince_ = fence;
    }
    static constexpr int kViews() { return sun_virtual_shadows::kViews; }
    float pixel() const { return frame_.pixel * std::exp2(coarser_); }

    /// While the next view is filled each has half of the pool.
    void ask(const sun_virtual_shadows::Frame& space) {
        requests_.clear();
        const size_t room = size_t(config_.pages) / (views_[0].active && views_[1].active ? 2 : 1);
        for (int k = 0; k < kViews(); ++k) {
            const int i = k ? 1 - shown_ : shown_;
            const View& v = views_[size_t(i)];
            if (!v.active) continue;
            const auto q = v.feedback.projection().project(local(v, frame_.eye));
            sun_virtual_shadows::ask(space, v.requests, {i, v.direct, q.x, q.y, config_.pages < 512 ? 2 : 4, room, k ? 0 : 4 << 24}, askScratch_, requests_);
        }
    }

    /// Pages from below in the scratch target -> its pixels from the top.
    gfx::Rect rect(const Block& b) const {
        constexpr int t = kSunVsmPageTexels, side = sun_virtual_shadows::kScratch * t;
        const int w = int(b.x1 - b.x0 + 1) * t, h = int(b.y1 - b.y0 + 1) * t;
        return {b.x * t, side - b.y * t - h, w, h};
    }
    SunVirtualShadowRegion region(const Block& b, bool moving) const {
        const View& v = views_[size_t(b.view)];
        auto out = sun_virtual_shadows::region(v.feedback.projection(), b, frame_, local(v, frame_.eye), dev_->info().clipDepthZeroToOne);
        out.rect = rect(b); out.moving = moving;
        return out;
    }
    /// Lays cells_ out and has the host draw them into the scratch target. A block it refuses loses its place.
    bool regions(const Draw& draw, bool moving) {
        sun_virtual_shadows::gather(cells_, blocks_);
        if (!draw || blocks_.empty()) return false;
        rects_.clear();
        for (const auto& b : blocks_) rects_.push_back(rect(b));
        if (!card_.regions(*dev_, rects_, [&](int i) {
            const auto& b = blocks_[size_t(i)];
            if (!draw(*dev_, region(b, moving)))
                for (auto& c : cells_)
                    if (c.x >= b.x && c.x <= b.x + int(b.x1 - b.x0) && c.y >= b.y && c.y <= b.y + int(b.y1 - b.y0)) c.x = c.y = -1;
        })) return false;
        (moving ? stats_.movingRegions : stats_.regions) = blocks_.size();
        return true;
    }
    /// Copies cells to their tiles of the atlas, or of that of still casters: from the scratch target, or (merge) that over the still depth.
    bool tiles(bool still, std::span<const Cell> cells, bool merge) {
        places_.clear();
        for (const auto& c : cells) places_.push_back({c.slot, c.x, c.y});
        return card_.tiles(*dev_, places_, still, merge);
    }
    bool pack() {
        const View& v = views_[size_t(shown_)]; const auto& p = v.feedback.projection();
        const uint64_t fence = dev_->gpuSubmissionFence();
        const SunVsmDepthBinding binding{card_.atlas(), card_.table(), layout_, v.feedback.frame(), fence, flip_};
        SunVirtualShadowsUniforms u;
        if (!sunVsmPackSampling(binding, p, fence, 1, 1, dev_->info().clipDepthZeroToOne, config_.normalBias, u.pages)) return false;
        const auto turn = [&](float4& a, float w) { const float3 s = toScene({a.x, a.y, a.z}); a = {s.x, s.y, s.z, w}; };
        turn(u.pages.right, frame_.unit); turn(u.pages.up, 0); turn(u.pages.towardsSun, float(shown_ * kSunVsmLevels));
        const float3 eye = toScene(local(v, frame_.eye));
        u.eye = {eye.x, eye.y, eye.z, pixel()};
        uniforms_ = u;
        return true;
    }

    gfx::Device* dev_ = nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    size_t charged_ = 0;
    SunVirtualShadowsConfig config_;
    SunVirtualShadowsFrame frame_;
    SunVsmAtlasLayout layout_;
    sun_virtual_shadows::Cache cache_;
    gfx::VirtualTexturePageTable table_;
    ShadowTilesCard card_;
    std::array<View, sun_virtual_shadows::kViews> views_;
    std::vector<Slot> slots_;
    std::vector<SunVirtualShadowMover> changes_;
    std::vector<sun_virtual_shadows::Request> requests_;
    std::vector<int> askScratch_, found_;
    std::vector<uint8_t> good_;
    std::vector<sun_virtual_shadows::Cache::Job> jobs_;
    std::vector<Cell> cells_, tiles_;
    std::vector<Block> blocks_;
    std::vector<gfx::Rect> rects_;
    std::vector<ShadowTilesCard::Cell> places_;
    SunVirtualShadowsUniforms uniforms_;
    SunVirtualShadowsStats stats_;
    uint64_t serial_ = 0, epoch_ = 0, world_ = 0;
    int shown_ = 0;
    float coarser_ = 0;
    uint64_t coarserSince_ = 0;
    bool ready_ = false, begun_ = false, flip_ = false;
};

} // namespace nemi::render

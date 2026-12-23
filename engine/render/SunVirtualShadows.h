// Virtual sun shadows for a scene drawn with the host's own shaders: a planet, a voxel world, a crowd of
// instances. Works without Renderer3D on every backend with a persistent depth atlas, WebGL2 included.
//
//   SunVirtualShadows shadows;  shadows.initialize(dev, config);
//   each frame, outside passes:
//     shadows.begin(dev, frame);                        // the eye, the scene's axes and the sun in the world
//     shadows.changed(place, radius);                   // what stands still but is new, gone or different
//     shadows.render(dev, drawStill, movers, drawMoving);
//   in the main pass:  shadows.bind(dev, atlasSlot, tableSlot, uniformSlot);   float s=sunVirtualShadow(p,n,-1.0);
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
#include "SunShadowSamplingShaders.h"
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace aiverse::render {

struct SunVirtualShadowPoint { double x = 0, y = 0, z = 0; };   // metres in the world, any origin

struct SunVirtualShadowsConfig {
    int pages = 1024;               // tiles of 128x128 texels in the pool: 64 MB, twice that with moving casters
    int pagesPerFrame = 256;        // drawn at most in one frame
    int feedbackWidth = 480, feedbackHeight = 270;   // up to 960x540
    bool moving = true;             // false: no second atlas, movers are not drawn
    float sunStepDegrees = .05f;    // the shown sun waits for so much
    double reach = 4096;            // metres from the eye within which things cast and receive, up to 6000
    float normalBias = 1.5f;        // of a texel, along the normal
    SunVsmReceiverPoint point;      // for a scene that squeezes its depth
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
    static bool preserves(const Frame& old, const Frame& next, const Page& p) {
        return old.views[size_t(p.view)].spaceRevision == next.views[size_t(p.view)].spaceRevision && next.contains(p);
    }
};
using Cache = VirtualShadowPageCache<Policy>;

struct Cell { Page page; int slot = -1, x = -1, y = -1; };      // x, y: pages from the lower left corner of the scratch target
struct Block { int view = 0, level = 0; int64_t x0 = 0, y0 = 0, x1 = 0, y1 = 0; int x = -1, y = -1; };   // pages, x1 and y1 included

/// Pages of one level that stand near each other become one block; blocks are laid on shelves. A cell without a place waits.
inline void gather(std::span<Cell> cells, std::vector<Block>& blocks) {
    blocks.clear();
    const auto same = [](const Block& b, const Page& p) {
        return b.view == p.view && b.level == p.page.level && sunVsmFloorDiv(b.x0, kBlock) == sunVsmFloorDiv(p.page.x, kBlock) &&
               sunVsmFloorDiv(b.y0, kBlock) == sunVsmFloorDiv(p.page.y, kBlock);
    };
    for (const auto& c : cells) {
        const auto& p = c.page.page;
        auto it = std::find_if(blocks.begin(), blocks.end(), [&](const Block& b) { return same(b, c.page); });
        if (it == blocks.end()) { blocks.push_back({c.page.view, p.level, p.x, p.y, p.x, p.y}); continue; }
        it->x0 = std::min(it->x0, p.x); it->x1 = std::max(it->x1, p.x);
        it->y0 = std::min(it->y0, p.y); it->y1 = std::max(it->y1, p.y);
    }
    std::stable_sort(blocks.begin(), blocks.end(), [](const Block& a, const Block& b) { return a.y1 - a.y0 > b.y1 - b.y0; });
    int x = 0, y = 0, high = 0;
    for (auto& b : blocks) {
        const int w = int(b.x1 - b.x0) + 1, h = int(b.y1 - b.y0) + 1;
        if (x + w > kScratch) { x = 0; y += high; high = 0; }
        if (y + h > kScratch) continue;
        b.x = x; b.y = y; x += w; high = std::max(high, h);
    }
    for (auto& c : cells) {
        const auto it = std::find_if(blocks.begin(), blocks.end(), [&](const Block& b) { return same(b, c.page); });
        c.x = it->x < 0 ? -1 : it->x + int(c.page.page.x - it->x0);
        c.y = it->x < 0 ? -1 : it->y + int(c.page.page.y - it->y0);
    }
    std::erase_if(blocks, [](const Block& b) { return b.x < 0; });
}

/// Levels by which the whole picture reads coarser pages, so that what it asks for fits `room`. Pages of the coarsest level
/// cannot become fewer that way: a wide view to the horizon may ask for more of them than there are, and the rest, the
/// least seen first, does without. They never make the ground at the eye coarse: `finer` pages keep half of the room.
inline float fit(float coarser, double finer, double coarsest, double room) {
    room = std::max(room * .5, room - coarsest);
    if (finer <= room && (coarser <= 0 || finer > room * .45)) return coarser;
    return std::clamp(coarser + float(.5 * std::log2(std::max(finer, room * .1) / (room * .8))), 0.f, float(kSunVsmLevels));
}

inline constexpr char copyVs[] = R"(
layout(location=0) in vec2 a_pos;
layout(location=1) in vec4 a_texels;
out vec4 v_texels;
void main() { v_texels=a_texels; gl_Position=vec4(a_pos,0.0,1.0); }
)";
inline constexpr char copyFs[] = R"(
uniform highp sampler2D tex0;
in vec4 v_texels;
void main() { gl_FragDepth=texelFetch(tex0,ivec2(v_texels.zw),0).r; }
)";
inline constexpr char mergeFs[] = R"(
uniform highp sampler2D tex0;
uniform highp sampler2D tex1;
in vec4 v_texels;
void main() {
    float still=texelFetch(tex0,ivec2(v_texels.xy),0).r;
    float moving=v_texels.z<0.0?1.0:texelFetch(tex1,ivec2(max(v_texels.zw,vec2(0.0))),0).r;
    gl_FragDepth=min(still,moving);
}
)";
inline constexpr char copyMsl[] = R"(
#include <metal_stdlib>
using namespace metal;
struct In { float2 p [[attribute(0)]]; float4 t [[attribute(1)]]; };
struct Out { float4 pos [[position]]; float4 t; };
struct Depth { float z [[depth(any)]]; };
vertex Out vs_main(In v [[stage_in]]) { Out o; o.pos=float4(v.p,0.0,1.0); o.t=v.t; return o; }
fragment Depth fs_main(Out in [[stage_in]], depth2d<float> tex0 [[texture(0)]]) { return {tex0.read(uint2(in.t.zw))}; }
)";
inline constexpr char mergeMsl[] = R"(
#include <metal_stdlib>
using namespace metal;
struct In { float2 p [[attribute(0)]]; float4 t [[attribute(1)]]; };
struct Out { float4 pos [[position]]; float4 t; };
struct Depth { float z [[depth(any)]]; };
vertex Out vs_main(In v [[stage_in]]) { Out o; o.pos=float4(v.p,0.0,1.0); o.t=v.t; return o; }
fragment Depth fs_main(Out in [[stage_in]], depth2d<float> tex0 [[texture(0)]], depth2d<float> tex1 [[texture(1)]]) {
    const float still=tex0.read(uint2(in.t.xy));
    const float moving=in.t.z<0.0?1.0:tex1.read(uint2(max(in.t.zw,float2(0.0))));
    return {min(still,moving)};
}
)";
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
                             quads * (4 * sizeof(Corner) * 2 + 6 * sizeof(uint16_t));
        if (!budget || !budget->reserve(bytes)) return false;
        dev_ = &dev; budget_ = std::move(budget); charged_ = bytes; flip_ = dev.info().renderTargetFlipY;
        if (!cache_.initialize(config.pages) ||
            !table_.initialize(own::Policy::tilesX, own::Policy::tilesY, 1, own::Policy::layers)) return false;
        slots_.resize(size_t(config.pages));
        const auto depth = [&](int w, int h, const char* label) {
            gfx::TextureDesc d; d.width = w; d.height = h; d.format = gfx::PixelFormat::Depth; d.renderTarget = true;
            d.filter = gfx::Filter::Nearest; d.mipLevels = 1; d.label = label;
            return dev.createTexture(d);
        };
        atlas_ = depth(layout_.width(), layout_.height(), "virtual sun shadows");
        if (config.moving) still_ = depth(layout_.width(), layout_.height(), "virtual sun shadows, still casters");
        scratch_ = depth(int(side), int(side), "virtual sun shadows, region");
        tableGpu_ = table_.createGpuTexture(dev, true);
        if (!atlas_.valid() || (config.moving && !still_.valid()) || !scratch_.valid() || !tableGpu_.valid()) return false;
        if (!pipeline(own::copyFs, own::copyMsl, 1, copy_) || (config.moving && !pipeline(own::mergeFs, own::mergeMsl, 2, merge_))) return false;
        std::vector<uint16_t> order;
        for (size_t i = 0; i < quads; ++i) for (int k : {0, 1, 2, 0, 2, 3}) order.push_back(uint16_t(i * 4 + size_t(k)));
        for (auto& b : corners_) {
            gfx::BufferDesc d; d.type = gfx::BufferType::Vertex; d.usage = gfx::Usage::Dynamic; d.size = quads * 4 * sizeof(Corner);
            d.label = "virtual sun shadow tiles"; d.discardOnUpdate = true;
            b = dev.createBuffer(d);
        }
        order_ = dev.createBuffer({gfx::BufferType::Index, gfx::Usage::Immutable, order.size() * sizeof(uint16_t), order.data(), "virtual sun shadow tile order"});
        for (auto& v : views_) if (!v.feedback.initialize(dev, config.feedbackWidth, config.feedbackHeight, &config_.point)) return false;
        ready_ = corners_[0].valid() && corners_[1].valid() && order_.valid();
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
        for (const auto& r : requests_) {
            const auto a = cache_.resolve(r.page);
            if (!a.valid()) { ++stats_.missing; missingNext += r.page.view != shown_; continue; }
            Slot& s = slots_[size_t(a.physicalSlice)];
            s.wanted = serial_;
            if (!s.dirty) continue;
            missingNext += r.page.view != shown_;
            if (cells_.size() < size_t(config_.pagesPerFrame)) cells_.push_back({r.page, a.physicalSlice});
        }

        // Still casters: regions, then their tiles.
        bool written = true;
        if (!cells_.empty()) {
            written = regions(drawStill, false) && tiles(config_.moving ? still_ : atlas_, copy_, 0, cells_, false);
            for (size_t i = 0; i < cells_.size(); ++i) {
                const Cell& c = cells_[i];
                const bool ok = written && c.x >= 0;
                if (i < jobs_.size() && !cache_.finish(jobs_[i], ok)) continue;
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
                written = tiles(atlas_, merge_, 1, tiles_, true);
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
        if (table_.pendingRows()) table_.flush(dev, tableGpu_, kTableBytes);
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

    /// What the shader reads. pages.depthRange.w is 0 when there is nothing: sunVirtualShadow() gives the fallback.
    const SunVirtualShadowsUniforms& uniforms() const { return uniforms_; }
    gfx::TextureHandle atlas() const { return atlas_; }
    gfx::TextureHandle table() const { return tableGpu_; }
    /// Inside a pass, also when render() gave false: a sampler needs a texture of its kind.
    void bind(gfx::Device& dev, int atlasSlot, int tableSlot, int uniformSlot) const {
        dev.setTexture(atlasSlot, atlas_); dev.setTexture(tableSlot, tableGpu_);
        dev.setUniforms(uniformSlot, &uniforms_, sizeof uniforms_);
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

    /// float sunVirtualShadow(vec3 p, vec3 n, float fallback): 1 lit, 0 in shadow, `fallback` where no page is ready.
    /// p: the place from the eye in units of the scene, n: the normal, both in its axes; turn n towards the sun on leaves and grass.
    /// Give -1 to look into another shadow map only where it is needed. Put it after the block of the host.
    static std::string glsl(int atlasSlot, int tableSlot, int uniformSlot) {
        namespace s = sun_vsm_sampling_shader;
        std::string body = s::glslHelpers();
        s::once(body, "texelFetch(table,ivec3(p,l),0)", "texelFetch(table,ivec3(p,l+int(u.towardsSun.w)),0)");
        s::once(body, "retry<3", "retry<8");
        return std::string(s::glslStruct) + body + "uniform highp sampler2D tex" + std::to_string(atlasSlot) +
            ";\nuniform highp sampler2DArray tex" + std::to_string(tableSlot) + ";\nlayout(std140) uniform U" + std::to_string(uniformSlot) +
            " { SunVsmSampleU sunShadowPages; vec4 sunShadowEye; };\n"
            "float sunVirtualShadow(vec3 p,vec3 n,float fallback){\n"
            "    if(sunShadowPages.depthRange.w<.5)return fallback;\n"
            "    p*=sunShadowPages.right.w;\n    float v=sunVsmVisibility(sunShadowPages,p+sunShadowEye.xyz,n,1.e9,length(p)*sunShadowEye.w,tex" + std::to_string(atlasSlot) +
            ",tex" + std::to_string(tableSlot) + ");\n    return v>=0.0?v:fallback;\n}\n";
    }
    /// The same for Metal: float sunVirtualShadow(constant SunVirtualShadowsU& u, float3 p, float3 n, float fallback,
    /// depth2d<float> atlas, texture2d_array<float,access::read> table). The host declares the arguments in its slots.
    static std::string msl() {
        namespace s = sun_vsm_sampling_shader;
        std::string body = s::metalHelpers();
        s::once(body, "table.read(uint2(p),uint(l),0)", "table.read(uint2(p),uint(l+int(u.towardsSun.w)),0)");
        s::once(body, "retry<3", "retry<8");
        return std::string(s::metalStruct) + body + R"(
struct SunVirtualShadowsU { SunVsmSampleU pages; float4 eye; };
inline float sunVirtualShadow(constant SunVirtualShadowsU& u,float3 p,float3 n,float fallback,
                              depth2d<float> atlas,texture2d_array<float,access::read> table){
    if(u.pages.depthRange.w<.5)return fallback;
    p*=u.pages.right.w;
    const float v=sunVsmVisibility(u.pages,p+u.eye.xyz,n,1.e9,length(p)*u.eye.w,atlas,table);
    return v>=0.0?v:fallback;
}
)";
    }

    /// The host has proven the device idle.
    void releaseAfterIdle() {
        for (auto& v : views_) { v.feedback.releaseAfterIdle(); v.active = false; v.requests.clear(); }
        if (dev_) {
            for (auto* p : {&copy_, &merge_}) {
                if (p->pipe.valid()) dev_->destroyPipeline(p->pipe);
                if (p->shader.valid()) dev_->destroyShader(p->shader);
                *p = {};
            }
            for (auto* b : {&corners_[0], &corners_[1], &order_}) { if (b->valid()) dev_->destroyBuffer(*b); *b = {}; }
            for (auto* t : {&atlas_, &still_, &scratch_, &tableGpu_}) { if (t->valid()) dev_->destroyTexture(*t); *t = {}; }
            if (budget_ && charged_) budget_->retire(charged_, 0);
        }
        budget_.reset(); charged_ = 0; cache_.resetAfterGpuRetired(); table_.clear();
        slots_.clear(); changes_.clear(); requests_.clear(); jobs_.clear();
        uniforms_ = {}; stats_ = {}; dev_ = nullptr; ready_ = begun_ = false; cleared_ = {}; shown_ = 0; world_ = 0; coarser_ = 0; coarserSince_ = 0;
    }

private:
    static constexpr size_t kTableBytes = size_t(sun_virtual_shadows::Policy::tilesX) * sun_virtual_shadows::Policy::tilesY *
                                          sun_virtual_shadows::Policy::layers * 4;
    static constexpr int kPatience = 90;        // frames until an unfinished step is shown all the same
    struct Corner { float pos[2], texels[4]; };  // texels: in the atlas, in the scratch target
    struct Pass { gfx::ShaderHandle shader; gfx::PipelineHandle pipe; };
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

    /// What each view asks for, the most needed first: two levels above every page the picture reads, one that covers
    /// it and its neighbours, for what comes into the picture before its own page is drawn; the pages it reads; then
    /// their neighbours, for the filter at the edge of a page. While the next view is filled each has half of the pool.
    void ask(const sun_virtual_shadows::Frame& space) {
        requests_.clear();
        const size_t room = size_t(config_.pages) / (views_[0].active && views_[1].active ? 2 : 1);
        for (int k = 0; k < kViews(); ++k) {
            const int i = k ? 1 - shown_ : shown_;
            const View& v = views_[size_t(i)];
            if (!v.active) continue;
            auto& list = wanted_; list.clear();
            for (size_t n = 0; n < v.requests.size(); ++n) {
                const auto& r = v.requests[n];
                const int rank = n < v.direct ? 2 << 24 : 0;
                list.push_back({{i, r.page}, rank + std::min(r.priority, (1 << 24) - 1)});
                const SunVsmPage up{r.page.level + 2, sunVsmFloorDiv(r.page.x, 4), sunVsmFloorDiv(r.page.y, 4)};
                if (up.level < kSunVsmLevels) list.push_back({{i, up}, rank + (1 << 24)});
            }
            // Around the eye the coarse levels always stand, so a quick turn of the head finds shadows there.
            const float3 eye = local(v, frame_.eye); const auto q = v.feedback.projection().project(eye);
            for (int l = kSunVsmLevels - (config_.pages < 512 ? 2 : 4); l < kSunVsmLevels; ++l) {
                const SunVsmPage at = space.views[size_t(i)].pageAt(q.x, q.y, l);
                if (at.valid()) for (int64_t y = -1; y <= 1; ++y) for (int64_t x = -1; x <= 1; ++x)
                    list.push_back({{i, {l, at.x + x, at.y + y}}, (2 << 24) - 1});
            }
            std::sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.page == b.page ? a.priority > b.priority : a.page < b.page; });
            list.erase(std::unique(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.page == b.page; }), list.end());
            std::erase_if(list, [&](const auto& r) { return !space.contains(r.page); });
            std::sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.priority != b.priority ? a.priority > b.priority : a.page < b.page; });
            if (list.size() > room) list.resize(room);
            for (auto& r : list) { if (!k) r.priority += 4 << 24; requests_.push_back(r); }
        }
    }

    bool pipeline(const char* fs, const char* msl, int textures, Pass& out) {
        gfx::ShaderDesc s;
        s.glslVertex = sun_virtual_shadows::copyVs; s.glslFragment = fs; s.msl = msl;
        s.textureSlots = textures; s.uniformSlots = 0; s.requireLinkedProgram = true; s.label = "virtual sun shadow tiles";
        out.shader = dev_->createShader(s);
        if (!out.shader.valid()) return false;
        gfx::PipelineDesc p;
        p.shader = out.shader; p.attrs[0] = {0, gfx::VertexFormat::Float2, 0}; p.attrs[1] = {1, gfx::VertexFormat::Float4, 8};
        p.attrCount = 2; p.stride = sizeof(Corner); p.depthOnly = true; p.colorWrite = false;
        p.depthTest = p.depthWrite = p.depthAlwaysWrite = true; p.cull = gfx::CullMode::None; p.label = s.label;
        out.pipe = dev_->createPipeline(p);
        return out.pipe.valid();
    }

    /// Pages from below in the scratch target -> its pixels from the top.
    gfx::Rect rect(const Block& b) const {
        constexpr int t = kSunVsmPageTexels, side = sun_virtual_shadows::kScratch * t;
        const int w = int(b.x1 - b.x0 + 1) * t, h = int(b.y1 - b.y0 + 1) * t;
        return {b.x * t, side - b.y * t - h, w, h};
    }
    SunVirtualShadowRegion region(const Block& b, bool moving) const {
        const View& v = views_[size_t(b.view)]; const auto& p = v.feedback.projection();
        const float3 eye = local(v, frame_.eye);
        const auto along = [&](float3 a) { return double(a.x) * eye.x + double(a.y) * eye.y + double(a.z) * eye.z; };
        const double span = sunVsmPageSpan(b.level), ex = along(p.right), ey = along(p.up), ez = along(p.towardsSun);
        const double l = double(b.x0) * span - ex, r = double(b.x1 + 1) * span - ex, d = double(b.y0) * span - ey, u = double(b.y1 + 1) * span - ey;
        SunVirtualShadowRegion out;
        out.rect = rect(b); out.level = b.level; out.texel = float(sunVsmTexel(b.level)); out.moving = moving;
        out.right = toScene(p.right); out.up = toScene(p.up); out.sun = toScene(p.towardsSun);
        out.centreX = float((l + r) / 2); out.centreY = float((d + u) / 2); out.halfX = float((r - l) / 2); out.halfY = float((u - d) / 2);
        const double range = double(p.maxLightZ) - p.minLightZ, zs = dev_->info().clipDepthZeroToOne ? 1 : 2, z0 = zs - 1;
        const auto row = [&](int i, float3 a, double scale, double shift) {
            scale *= frame_.unit;
            out.clip.at(i, 0) = float(a.x * scale); out.clip.at(i, 1) = float(a.y * scale); out.clip.at(i, 2) = float(a.z * scale); out.clip.at(i, 3) = float(shift);
        };
        row(0, out.right, 2 / (r - l), -(r + l) / (r - l));
        row(1, out.up, 2 / (u - d), -(u + d) / (u - d));
        row(2, out.sun, -zs / range, zs * (double(p.maxLightZ) - ez) / range - z0);
        return out;
    }
    /// Lays cells_ out and has the host draw them into the scratch target. A block it refuses loses its place.
    bool regions(const Draw& draw, bool moving) {
        sun_virtual_shadows::gather(cells_, blocks_);
        if (!draw || blocks_.empty()) return false;
        gfx::RenderTargetPassDesc pass;
        pass.depth.texture = scratch_; pass.depth.clear = true; pass.clearDepth = 1; pass.requireLinkedPrograms = true;
        if (!dev_->beginRenderTargets(pass)) return false;
        for (const auto& b : blocks_) {
            const auto r = region(b, moving);
            dev_->setViewport(r.rect); dev_->setScissor(r.rect);
            if (!draw(*dev_, r))
                for (auto& c : cells_)
                    if (c.x >= b.x && c.x <= b.x + int(b.x1 - b.x0) && c.y >= b.y && c.y <= b.y + int(b.y1 - b.y0)) c.x = c.y = -1;
        }
        dev_->setScissor({});
        dev_->endPass();
        (moving ? stats_.movingRegions : stats_.regions) = blocks_.size();
        return true;
    }
    /// Copies cells to their tiles of `target`: from the scratch target, or (merge) that over the still depth.
    bool tiles(gfx::TextureHandle target, const Pass& with, int buffer, std::span<const Cell> cells, bool merge) {
        constexpr int t = kSunVsmPageTexels, side = sun_virtual_shadows::kScratch * t;
        corner_.clear();
        const float w = float(layout_.width()), h = float(layout_.height());
        for (const auto& c : cells) {
            if (c.x < 0 && !merge) continue;
            const auto r = layout_.pageRect(c.slot);
            // Rows of a texture run up on GL and down on the others; a page is stored with its own bottom at the
            // lower edge on the screen in both.
            const float x0 = float(r.x), x1 = x0 + t, low = flip_ ? float(r.y + t) : h - float(r.y + t), high = flip_ ? float(r.y) : low + t;
            const float sx = float(c.x * t), slow = flip_ ? float(side - c.y * t) : float(c.y * t), shigh = flip_ ? slow - t : slow + t;
            const auto put = [&](bool right, bool top) {
                const float x = right ? x1 : x0, y = top ? high : low;
                const float a = c.x < 0 ? -1.f : right ? sx + t : sx, b = c.x < 0 ? -1.f : top ? shigh : slow;
                corner_.push_back({{x / w * 2 - 1, flip_ ? 1 - y / h * 2 : y / h * 2 - 1}, {x, y, a, b}});
            };
            put(false, false); put(true, false); put(true, true); put(false, true);
        }
        if (corner_.empty()) return true;
        dev_->updateBuffer(corners_[size_t(buffer)], corner_.data(), corner_.size() * sizeof(Corner));
        bool& was = cleared_[target == atlas_ ? 0 : 1];
        gfx::RenderTargetPassDesc pass;
        pass.depth.texture = target; pass.depth.clear = !was; pass.clearDepth = 1; pass.requireLinkedPrograms = true;
        if (!dev_->beginRenderTargets(pass)) return false;
        was = true;
        dev_->setViewport({0, 0, layout_.width(), layout_.height()}); dev_->setScissor({0, 0, layout_.width(), layout_.height()});
        bool ok = dev_->setPipelineChecked(with.pipe);
        if (ok) {
            dev_->setVertexBuffer(corners_[size_t(buffer)]); dev_->setIndexBuffer(order_);
            if (merge) { dev_->setTexture(0, still_); dev_->setTexture(1, scratch_); } else dev_->setTexture(0, scratch_);
            ok = dev_->drawIndexedChecked(uint32_t(corner_.size() / 4 * 6), 0, 0, 1, true);
        }
        dev_->setScissor({});
        dev_->endPass();
        return ok;
    }
    bool pack() {
        const View& v = views_[size_t(shown_)]; const auto& p = v.feedback.projection();
        const uint64_t fence = dev_->gpuSubmissionFence();
        const SunVsmDepthBinding binding{atlas_, tableGpu_, layout_, v.feedback.frame(), fence, flip_};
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
    gfx::TextureHandle atlas_, still_, scratch_, tableGpu_;
    Pass copy_, merge_;
    std::array<gfx::BufferHandle, 2> corners_;
    gfx::BufferHandle order_;
    std::array<View, sun_virtual_shadows::kViews> views_;
    std::vector<Slot> slots_;
    std::vector<SunVirtualShadowMover> changes_;
    std::vector<sun_virtual_shadows::Request> requests_, wanted_;
    std::vector<sun_virtual_shadows::Cache::Job> jobs_;
    std::vector<Cell> cells_, tiles_;
    std::vector<Block> blocks_;
    std::vector<Corner> corner_;
    SunVirtualShadowsUniforms uniforms_;
    SunVirtualShadowsStats stats_;
    std::array<bool, 2> cleared_{};
    uint64_t serial_ = 0, epoch_ = 0, world_ = 0;
    int shown_ = 0;
    float coarser_ = 0;
    uint64_t coarserSince_ = 0;
    bool ready_ = false, begun_ = false, flip_ = false;
};

} // namespace aiverse::render

#include "engine/gfx/fledge/PageFeedback.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/gfx/RenderTargetSet.h"
#include "engine/gfx/VirtualTextureFeedbackPass.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::gfx {
using namespace fledge::detail;

// ---- the object

struct PageFeedback::Self {
    explicit Self(Device& device) : door(device) {}
    ~Self() { nemi_fdg_memory_free(memory); }
    DeviceDoor door;
    fl_memory* memory = nemi_fdg_memory_new(0);
    fl_fn_FeedbackOp_long_long__bool object{};
};

PageFeedback::PageFeedback(Device& device) : self_(std::make_unique<Self>(device)) {
    static_assert(sizeof(::Region) == sizeof(VirtualTextureVisibleRegion));
    fl_memory* const before = nemi_fdg_memory_use(self_->memory);
    self_->object = nemi_fdg_feedback_open(self_->door.door(),
        {[](void* p, fl_str why) { static_cast<PageFeedback*>(p)->error = text(why); }, this},
        {[](void* p, fl_arr_Region list) { static_cast<PageFeedback*>(p)->regions = copiedAs<VirtualTextureVisibleRegion>(list); }, this},
        {[](void* p, void* row, void* seen) {
             static_cast<PageFeedback*>(p)->row = static_cast<int64_t*>(row);
             static_cast<PageFeedback*>(p)->seen_ = static_cast<const int64_t*>(seen); }, this});
    nemi_fdg_memory_use(before);
}

PageFeedback::~PageFeedback() = default;

bool PageFeedback::call(int op, int64_t a, int64_t b) {
    fl_memory* const before = nemi_fdg_memory_use(self_->memory);
    const bool ok = self_->object.fn(self_->object.ctx, FeedbackOp(op), a, b);
    nemi_fdg_memory_use(before);
    return ok;
}

bool PageFeedback::open(int width, int height, bool depth, const VirtualTextureFeedbackConfig& seen, const VirtualTexturePrefetchConfig& ask,
                        size_t frames) {
    const auto number = [](size_t n) { return int64_t(std::min(n, kMost)); };
    // Two geometries are one that does not fit.
    const bool same = seen.tilesX == ask.tilesX && seen.tilesY == ask.tilesY && seen.mipLevels == ask.mipLevels && seen.virtualLayers == ask.virtualLayers;
    const int64_t cells[] = {width, height, depth, same ? ask.tilesX : 0, ask.tilesY, ask.mipLevels, ask.virtualLayers, number(ask.maxRegions),
        number(ask.maxCandidates), number(ask.maxExaminedPages), number(ask.maxRequestsPerFrame), ask.pinCoarsest, number(seen.maxReadbackPixels),
        number(seen.maxUniquePages), number(seen.maxVisibleRegions), number(frames)};
    std::copy(std::begin(cells), std::end(cells), row);
    return call(FeedbackOp_OPEN, width != 0 || height != 0);
}

void PageFeedback::arrive() {
    if (pending()) call(FeedbackOp_ARRIVE);
}

// ---- RenderTargetSet

RenderTargetSet::RenderTargetSet() = default;
RenderTargetSet::~RenderTargetSet() { shutdown(); }

bool RenderTargetSet::init(Device& device, const Config& c) {
    shutdown();
    auto object = std::make_unique<PageFeedback>(device);
    const int colors = c.colorCount < 0 || c.colorCount > kMaxRenderTargetColors ? kMaxRenderTargetColors + 1 : c.colorCount;
    const int64_t cells[] = {c.width, c.height, int(c.dimension), c.layers, c.mipLevels, c.sampleCount, c.depth, colors};
    int64_t* format = std::copy(std::begin(cells), std::end(cells), object->row);
    for (int i = 0; i < colors; ++i) *format++ = int(c.perAttachmentFormats && i < kMaxRenderTargetColors ? c.colorFormats[size_t(i)] : c.colorFormat);
    const bool ok = object->call(FeedbackOp_TARGETS_OPEN);
    error_ = std::move(object->error);
    if (!ok) return false;
    object_ = std::move(object);
    config_ = c;
    return true;
}

bool RenderTargetSet::begin(int level, int layer, bool clearColor, bool clearDepth, std::array<float, 4> rgba, float depthClear) {
    if (!object_) return false;
    object_->row[0] = clearColor;
    object_->row[1] = clearDepth;
    for (size_t i = 0; i < 4; ++i) object_->row[2 + i] = std::bit_cast<uint32_t>(rgba[i]);
    object_->row[6] = std::bit_cast<uint32_t>(depthClear);
    return object_->call(FeedbackOp_TARGETS_BEGIN, level, layer);
}

void RenderTargetSet::end() {
    if (active()) object_->call(FeedbackOp_TARGETS_END);
}

void RenderTargetSet::shutdown() {
    if (object_) object_->call(FeedbackOp_CLOSE);
    object_.reset();
    config_ = {};
}

TextureHandle RenderTargetSet::color(int i) const { return object_ ? object_->color(i) : TextureHandle{}; }
TextureHandle RenderTargetSet::sampledColor(int i) const { return object_ ? object_->sampled(i) : TextureHandle{}; }
TextureHandle RenderTargetSet::depth() const { return object_ ? object_->depth() : TextureHandle{}; }
bool RenderTargetSet::active() const { return object_ && object_->active(); }

// ---- VirtualTextureFeedbackRuntime

VirtualTextureFeedbackRuntime::VirtualTextureFeedbackRuntime() = default;
VirtualTextureFeedbackRuntime::~VirtualTextureFeedbackRuntime() { shutdown(); }

bool VirtualTextureFeedbackRuntime::open(Device& device, int width, int height, bool depth, const VirtualTextureFeedbackConfig& feedback,
                                         const VirtualTexturePrefetchConfig& prefetch, size_t frames) {
    shutdown();
    auto object = std::make_unique<PageFeedback>(device);
    const bool ok = object->open(width, height, depth, feedback, prefetch, frames);
    error_ = object->error;
    if (!ok || !planner_.initialize(prefetch)) return false;
    object_ = std::move(object);
    return true;
}

bool VirtualTextureFeedbackRuntime::initialize(Device& device, VirtualTextureFeedbackConfig feedback, VirtualTexturePrefetchConfig prefetch, size_t frames) {
    return open(device, 0, 0, false, feedback, prefetch, frames);
}

bool VirtualTextureFeedbackRuntime::capture(TextureHandle target, TextureReadbackDesc part) {
    if (!object_) {
        error_ = "GPU feedback unavailable, pending or awaiting consumption";
        return false;
    }
    return object_->call(FeedbackOp_READ, target.id, int64_t(part.mipLevel) << 32 | uint32_t(part.arrayLayer));
}

VirtualTexturePrefetchDispatch VirtualTextureFeedbackRuntime::submit(VirtualTextureFileStreamer& stream) {
    VirtualTexturePrefetchDispatch out;
    if (!object_ || !stream.ready()) return out;
    if (!object_->call(FeedbackOp_WANTS)) return out;
    out = prefetchVisibleVirtualPages(stream, planner_, object_->regions);
    object_->call(FeedbackOp_ASKED, out.planning.deferredByBudget == 0 && !out.planning.candidateLimitReached && out.refusedRequests == 0);
    return out;
}

bool VirtualTextureFeedbackRuntime::takeVisibleRegions(std::vector<VirtualTextureVisibleRegion>& out, VirtualTextureFeedbackStats* stats) {
    if (!readyToSubmit()) return false;
    object_->call(FeedbackOp_TAKE);
    out.swap(object_->regions);
    if (stats) *stats = object_->stats();
    return true;
}

bool VirtualTextureFeedbackRuntime::pending() const {
    if (object_) object_->arrive();
    return object_ && object_->pending();
}
bool VirtualTextureFeedbackRuntime::readyToSubmit() const { return object_ && !pending() && object_->fresh(); }
VirtualTextureFeedbackStats VirtualTextureFeedbackRuntime::lastFeedbackStats() const {
    if (object_) object_->arrive();
    return object_ ? object_->stats() : VirtualTextureFeedbackStats{};
}
const std::string& VirtualTextureFeedbackRuntime::lastError() const {
    if (object_) object_->arrive();
    return object_ ? object_->error : error_;
}

void VirtualTextureFeedbackRuntime::shutdown() {
    if (object_) object_->call(FeedbackOp_CLOSE);
    object_.reset();
    planner_.reset();
    error_.clear();
}

// ---- VirtualTextureFeedbackPass

bool VirtualTextureFeedbackPass::said(bool ok) {
    error_ = readback_.object_ ? readback_.object_->error : readback_.error_;
    return ok;
}

bool VirtualTextureFeedbackPass::initialize(Device& device, int width, int height, VirtualTextureFeedbackConfig feedback,
                                            VirtualTexturePrefetchConfig prefetch, size_t frames, bool depth) {
    shutdown();
    // A size of nothing means the reading alone to `open`.
    const bool ok = said(readback_.open(device, width ? width : -1, height ? height : -1, depth, feedback, prefetch, frames));
    device_ = ok ? &device : nullptr;
    return ok;
}

bool VirtualTextureFeedbackPass::resize(int width, int height) {
    if (!readback_.object_) {
        error_ = "feedback pass must be idle and initialized to resize";
        return false;
    }
    const bool ok = said(readback_.object_->call(FeedbackOp_RESIZE, width, height));
    if (!ready()) shutdown();
    return ok;
}

bool VirtualTextureFeedbackPass::begin() {
    if (readback_.object_) return said(readback_.object_->call(FeedbackOp_BEGIN));
    error_ = "feedback target unavailable or previous sample not consumed";
    return false;
}

bool VirtualTextureFeedbackPass::end(bool whole) {
    if (readback_.object_) return said(readback_.object_->call(FeedbackOp_END, whole));
    error_ = "no active feedback render pass";
    return false;
}

bool VirtualTextureFeedbackPass::renderDrawsAndCapture(const std::vector<VirtualTextureFeedbackDraw>& draws) {
    for (const auto& d : draws) {
        if (d.pipeline.valid() && d.vertexBuffer.valid() && d.count && d.instances && (d.indexBuffer.valid() || d.instances == 1)) continue;
        error_ = "invalid virtual texture feedback draw command";
        return false;
    }
    return renderAndCapture([&](Device& device) {
        for (const auto& d : draws) {
            const bool indexed = d.indexBuffer.valid();
            device.setPipeline(d.pipeline);
            device.setVertexBuffer(d.vertexBuffer, d.vertexOffset);
            if (indexed) device.setIndexBuffer(d.indexBuffer, d.indexOffset);
            if (d.prepare && !d.prepare(device)) return false;
            if (indexed) device.drawIndexed(d.count, d.first, d.baseVertex, d.instances);
            else device.draw(d.count, d.first);
        }
        return true;
    });
}

bool VirtualTextureFeedbackPass::renderVisibleAndCapture(VirtualTextureFeedbackDrawSource& source) {
    if (!ready() || active() || pending() || readyToSubmit()) {
        error_ = "feedback pass unavailable for visible draw collection";
        return false;
    }
    std::vector<VirtualTextureFeedbackDraw> draws;
    if (source.collectFeedbackDraws(draws)) return renderDrawsAndCapture(draws);
    error_ = "feedback visible draw collection failed";
    return false;
}

VirtualTextureFeedbackPass::FrameResult VirtualTextureFeedbackPass::updateStreaming(VirtualTextureFileStreamer& streamer, size_t maxNewGpuPages,
                                                                                  const VirtualTextureFileStreamer::CompletionFn& completion) {
    FrameResult out;
    if (!ready() || active() || !streamer.ready()) return out;
    out.visibility = submitVisiblePages(streamer);
    out.stagedGpuPages = streamer.pump(maxNewGpuPages, completion);
    out.streamingReady = streamer.ready();
    return out;
}

bool VirtualTextureFeedbackPass::ready() const { return readback_.object_ && readback_.object_->canDraw(); }
bool VirtualTextureFeedbackPass::active() const { return readback_.object_ && readback_.object_->active(); }
TextureHandle VirtualTextureFeedbackPass::texture() const { return readback_.object_ ? readback_.object_->sampled(0) : TextureHandle{}; }
TextureHandle VirtualTextureFeedbackPass::depthTexture() const { return readback_.object_ ? readback_.object_->depth() : TextureHandle{}; }
int VirtualTextureFeedbackPass::width() const { return readback_.object_ ? readback_.object_->width() : 0; }
int VirtualTextureFeedbackPass::height() const { return readback_.object_ ? readback_.object_->height() : 0; }

void VirtualTextureFeedbackPass::shutdown() {
    readback_.shutdown();
    device_ = nullptr;
}

} // namespace nemi::gfx

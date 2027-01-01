// Nemi game-independent GPU texture residency facade.
// Combines owned, frame-budgeted staging with per-mip/face residency and
// generation-safe upload completions. GPU transfers are render-thread
// operations; this is NOT an independent I/O worker or sparse virtual texture.
// The code is engine/fledge/texture_levels.fdg.
#pragma once

#include "engine/gfx/TextureMipResidency.h"
#include "engine/gfx/TextureStreaming.h"

#include <vector>

namespace nemi::gfx {

// Only complete, contiguous coarse-to-fine mip ranges are sampleable.
// The producer supplies packed texels for an entire single mip/layer
// (or the entire volume mip for Texture3D); the staging queue makes a copy
// before returning. The caller can fetch/decompress data on a separate
// worker but must stage and drain on the graphics-device thread.
class TextureResidentStreamer {
public:
    using FillFn = std::function<bool(TextureMipRequest request,
                                      int width, int height, int depth,
                                      std::vector<uint8_t>& pixels)>;
    using CompletionFn = std::function<void(TextureStreamId resource,
                                            TextureMipRequest request,
                                            bool success)>;

    explicit TextureResidentStreamer(Device& gpu, TextureStreamConfig limits = {})
        : streams_(&gpu, limits) {}
    ~TextureResidentStreamer() { shutdown(); }
    TextureResidentStreamer(const TextureResidentStreamer&) = delete;
    TextureResidentStreamer& operator=(const TextureResidentStreamer&) = delete;
    TextureResidentStreamer(TextureResidentStreamer&&) = delete;
    TextureResidentStreamer& operator=(TextureResidentStreamer&&) = delete;

    // Allocate every mip up front, but expose no sampled handle until the
    // coarsest mip of every layer/face has been uploaded successfully.
    TextureStreamId create(TextureDesc desc);

    // Request the next absent subresource, prioritized by coarsest mip
    // and then face/layer. A producer failure or rejected staging allocation
    // immediately unclaims the mip so it can be retried.
    TextureUploadTicket stageNext(TextureStreamId id, const FillFn& producer);

    // GPU calls are made synchronously inside drain; callbacks run only after
    // the underlying queue finishes this frame's iteration. A failed GPU write
    // quarantines its resource so no stale, partly updated texture is sampled.
    size_t drain(const CompletionFn& completion = {});

    // Cancel a queued (not yet submitted) job, making the same face retryable.
    bool cancel(TextureUploadTicket ticket);
    bool destroy(TextureStreamId id);
    void shutdown();

    // Public handle access is intentionally gated: an undefined coarsest
    // face or a failed transfer cannot accidentally be sampled.
    TextureHandle sampledTexture(TextureStreamId id) const { return sampleable(id) ? streams_.texture(id.value) : TextureHandle{}; }
    bool residentSampler(TextureStreamId id, SamplerDesc requested, SamplerDesc& out) const;
    bool sampleable(TextureStreamId id) const { return finestResidentMip(id) >= 0; }
    bool fullyResident(TextureStreamId id) const { return finestResidentMip(id) == 0; }
    int finestResidentMip(TextureStreamId id) const {
        const int64_t top = streams_.top(id.value);
        return failed(id) ? -1 : int(top & 0xFF) - 1;
    }
    size_t queuedMipCount(TextureStreamId id) const { return size_t(streams_.top(id.value) >> 32); }
    bool failed(TextureStreamId id) const { return streams_.failed(id.value) || streams_.top(id.value) & 0x10000; }
    TextureStreamStats stats() const { return streams_.stats(false); }
    const std::string& lastError() const { return streams_.error; }

private:
    TextureStreams streams_;
};

} // namespace nemi::gfx

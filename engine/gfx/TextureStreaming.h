// Nemi texture streaming: deterministic CPU staging and bounded render-thread uploads.
// Presentation-only; never an authoritative ECS state or a replacement for asynchronous
// native GPU readback. Device::updateTextureRegion MUST copy the supplied bytes during the call.
// The code is engine/fledge/texture_stream.fdg.
#pragma once
#include "engine/gfx/fledge/TextureStreams.h"

namespace nemi::gfx {

struct TextureStreamId {
    uint64_t value = 0;
    bool valid() const { return value != 0; }
    bool operator==(const TextureStreamId&) const = default;
};
struct TextureUploadTicket {
    uint64_t value = 0;
    bool valid() const { return value != 0; }
    bool operator==(const TextureUploadTicket&) const = default;
};

// Owns the GPU resources it creates. A Resource ID is NEVER reused even if a
// backend reuses TextureHandle.id. This prevents a queued write from targeting
// a new resource after the old one has been destroyed.
class TextureStreamQueue {
public:
    // Callback is dispatched after the frame's drain loop has completed,
    // so it may safely queue/cancel/destroy resources for a later frame.
    // It is invoked on the device thread, never a background worker.
    using CompletionFn = std::function<void(TextureUploadTicket, TextureStreamId, bool)>;
    explicit TextureStreamQueue(Device& device, TextureStreamConfig config = {}) : streams_(&device, config), config_(config) {}
    ~TextureStreamQueue() { shutdown(); }

    TextureStreamId createTexture(TextureDesc desc);
    TextureHandle texture(TextureStreamId id) const { return streams_.texture(id.value); }
    bool failed(TextureStreamId id) const { return streams_.failed(id.value); }

    // The source pointer is copied immediately into the CPU staging queue.
    // rowPitchBytes=0 and slicePitchBytes=0 mean tightly packed texels.
    // The texture must have been created through this queue.
    TextureUploadTicket enqueue(TextureStreamId id, TextureUploadDesc upload, const void* source, size_t sourceBytes);
    bool cancel(TextureUploadTicket ticket);
    bool destroy(TextureStreamId id);

    // Call on the graphics device thread, outside a render/compute encoder.
    // Each update is sent in FIFO order with strict byte/upload count budgets.
    // On failure mark that resource failed and cancel its remaining uploads;
    // the caller should destroy/recreate it to recover.
    size_t drain(const CompletionFn& completion = {});

    TextureStreamStats stats() const { return streams_.stats(false); }
    const std::string& lastError() const { return streams_.error; }
    const TextureStreamConfig& configuration() const { return config_; }
    void shutdown();

private:
    TextureStreams streams_;
    TextureStreamConfig config_;
};

} // namespace nemi::gfx

// How long the GPU took, for many users of one gfx::Device: each subscribes and gets the times that it asked for, with its own tags. All
// of it runs on the thread of the device and never waits for the GPU. Who gets what is decided in Fledge: engine/fledge/gpu_times.fdg.
#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::gfx {

class GpuTimingRouter {
public:
    using Subscriber = uint32_t;
    struct Sample {
        uint64_t tag = 0; // as the client gave it
        double milliseconds = 0.0;
        bool valid = false;
    };

    // At most 32 at once; 0 is none.
    Subscriber subscribe();
    void unsubscribe(Subscriber subscriber);
    // The result does not reach this client any more, nor another one.
    void cancel(Subscriber subscriber, uint64_t clientTag);

    // Whether the device will time this frame. It may refuse, and at most 64 requests wait: the client then has the time of the CPU only.
    template<class DeviceLike>
    bool request(DeviceLike& device, Subscriber subscriber, uint64_t clientTag) {
        const uint64_t raw = ask(subscriber, clientTag);
        if (!raw || !device.timeGpuFrame(raw)) return false;
        asked();
        return true;
    }
    // Takes the times from the device: nothing else may do that where a device is shared.
    template<class DeviceLike>
    void poll(DeviceLike& device) {
        for (const auto& t : device.takeGpuTimings()) arrive(t.tag, t.milliseconds, t.valid);
    }
    // Those of one client in the order in which they came. The last 64 are kept.
    std::vector<Sample> take(Subscriber subscriber);

    size_t subscribers() const;
    size_t pendingRequests() const;
    size_t unownedResults() const;
    size_t droppedResults() const;

    // As in gpu_times.fdg.
    struct Time {
        int64_t tag;
        double ms;
        int64_t client;
        bool valid;
    };

private:
    struct Tag { int64_t raw, client, tag; };
    uint64_t ask(Subscriber subscriber, uint64_t clientTag);
    void asked();
    void arrive(uint64_t raw, double milliseconds, bool valid);

    std::vector<int64_t> head_; // empty until somebody subscribes
    std::vector<Tag> tags_;
    std::vector<Time> times_;
    size_t strange_ = 0; // results before anybody has subscribed
};

// The same for parts of a frame. Tags that are not from here belong to older users of the device, who get them with takeLegacy.
class GpuScopeTimingRouter {
public:
    using Sample = GpuTimingRouter::Sample;

    // 0 if the device refuses or too many wait.
    template<class DeviceLike>
    uint64_t begin(DeviceLike& d) {
        const uint64_t tag = open(d.gpuSubmissionFence());
        if (!tag || !d.beginGpuScope(tag)) return 0;
        opened();
        return tag;
    }
    void cancel(uint64_t tag);
    template<class DeviceLike>
    void poll(DeviceLike& d) {
        for (const auto& t : d.takeGpuScopeTimings()) arrive(t.tag, t.milliseconds, t.valid);
        // Clients that are gone do not keep their places for ever.
        if (pending()) expire(d.gpuCompletedFence());
    }
    std::optional<Sample> take(uint64_t tag);
    std::vector<Sample> takeLegacy();
    size_t pending() const { return head_.empty() ? 0 : size_t(head_[1]); }

private:
    struct Part {
        int64_t raw, fence;
        double ms;
        int32_t state;
    };
    void start();
    uint64_t open(uint64_t fence);
    void opened();
    void arrive(uint64_t raw, double milliseconds, bool valid);
    void expire(uint64_t completed);

    std::vector<int64_t> head_; // empty until it is used
    std::vector<Part> parts_;
    std::vector<GpuTimingRouter::Time> old_;
};

} // namespace nemi::gfx

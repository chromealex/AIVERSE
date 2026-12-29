// GPU-safe deferred ownership for LumaWeave offscreen render textures.
// The old Luma branch does not expose gfx::Device submission/completion
// fences; on that RHI a zero token is quarantined until genuine GPU idle.
// Never confuse Luma's compute readback marker with completion of the later
// HDR fullscreen draw or material receiver pass. The code is Fledge: engine/fledge/luma_send.fdg.
#pragma once
#include "../gfx/Gfx.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace nemi::render {

template<class DeviceT>
uint64_t lumaWeaveSubmittedFence(const DeviceT& device) {
    if constexpr (requires(const DeviceT& d) { d.gpuSubmissionFence(); })
        return device.gpuSubmissionFence();
    else return 0;
}

template<class DeviceT>
uint64_t lumaWeaveCompletedFence(const DeviceT& device) {
    if constexpr (requires(const DeviceT& d) { d.gpuCompletedFence(); })
        return device.gpuCompletedFence();
    else return 0;
}

// Deliberately bounded: if an RHI has no real timeline, repeatedly changing
// viewport dimensions MUST fail closed instead of growing VRAM indefinitely.
class LumaWeaveTextureRetirement {
public:
    static constexpr size_t kMaxPending=48;
    size_t pendingCount() const { return count_; }
    size_t unfencedCount() const {
        size_t result=0;
        for(size_t i=0;i<count_;++i)result+=!fences_[i];
        return result;
    }
    bool prepare(size_t additional) const { return additional<=kMaxPending-count_; }
    // Call prepare(count) before any sequence of retires.
    void retire(gfx::TextureHandle& handle,uint64_t submissionFence) {
        if(!handle.valid()||count_==kMaxPending)return;
        textures_[count_]=handle;fences_[count_++]=int64_t(submissionFence);
        handle={};
    }
    // The caller must supply the device's real contiguous GPU-completed
    // timeline, NEVER frameSerial(), elapsed CPU frames or a compute-only
    // callback. A zero submission cannot be collected this way.
    template<class Release>
    size_t collect(uint64_t completedFence,Release&& release) {
        std::array<gfx::TextureHandle,kMaxPending> gone;
        const size_t count=free(completedFence,gone);
        for(size_t i=0;i<count;++i)release(gone[i]);
        return count;
    }
    // Only after the host has proved the ENTIRE graphics queue idle:
    // includes all prior material/scene/composite GPU draws, not just compute.
    template<class Release>
    size_t drainAfterGpuIdle(Release&& release) {
        const size_t count=count_;
        count_=0;
        for(size_t i=0;i<count;++i)release(textures_[i]);
        return count;
    }
private:
    size_t free(uint64_t completedFence,std::array<gfx::TextureHandle,kMaxPending>& gone);
    std::array<gfx::TextureHandle,kMaxPending> textures_{};
    std::array<int64_t,kMaxPending> fences_{};
    size_t count_=0;
};


// Tracks graphics use of still-ACTIVE offscreen targets, pipelines and
// shaders. A completed compute marker alone is never a graphics idle proof.
// The first untracked/zero-token submission keeps release blocked until a
// host-proven FULL GPU idle, even if later draws return a valid token.
class LumaWeaveGraphicsUseGate {
public:
    void markUsed(uint64_t submittedFence);
    bool canRelease(uint64_t completedFence) const {
        return used_<0 || (used_ && completedFence>=uint64_t(used_));
    }
    void afterGpuIdle() { used_=-1; }
    bool hasUnconfirmedWork() const { return used_>=0; }
private:
    int64_t used_=-1; // the last fence, 0: nobody knows, -1: not used
};

} // namespace nemi::render

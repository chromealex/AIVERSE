// Fields of distances that several emitters of one device read from the same memory of the graphics card. On the thread of the device, which
// outlives all who hold a field. Which parts of a page are free is counted in engine/fledge/shared_spans.fdg.
#pragma once
#include "SpectraStaticSdfVolume.h"
#include "engine/gfx/Gfx.h"
#include <memory>
#include <vector>

namespace nemi::spectra {

class SharedSdfGpuPage; // a large buffer for many fields

// Goes when the last who holds it does; the card may read it until the frame of the last `markUsed`.
class SharedSdfGpuPayload final {
public:
    SharedSdfGpuPayload(const SharedSdfGpuPayload&) = delete;
    SharedSdfGpuPayload& operator=(const SharedSdfGpuPayload&) = delete;
    ~SharedSdfGpuPayload();
    gfx::BufferHandle buffer() const;
    size_t bytes() const { return words_.size() * sizeof(uint32_t); }
    uint32_t offsetWords() const { return offset_; }
    bool packed() const { return bool(page_); }
    // In a page: once, in a frame that may upload.
    bool ensureUploaded();
    void markUsed();

private:
    friend class SharedSdfGpuCache;
    SharedSdfGpuPayload(gfx::Device& device, std::shared_ptr<gfx::GpuAllocationBudget> budget, const std::vector<uint32_t>& words)
        : device_(device), budget_(std::move(budget)), words_(words) {}
    gfx::Device& device_;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    std::vector<uint32_t> words_;
    uint64_t lastFence_ = 0;
    gfx::BufferHandle buffer_{}; // of its own, without a page
    bool charged_ = false, uploadUntracked_ = false, uploaded_ = false;
    std::shared_ptr<SharedSdfGpuPage> page_;
    uint32_t offset_ = 0;
};

class SharedSdfGpuCache final {
public:
    explicit SharedSdfGpuCache(gfx::Device& device, bool packedPages = false) : device_(&device), packedPages_(packedPages) {}
    SharedSdfGpuCache(const SharedSdfGpuCache&) = delete;
    SharedSdfGpuCache& operator=(const SharedSdfGpuCache&) = delete;
    // The field with these words, or nothing if they are not right or there is no memory.
    std::shared_ptr<SharedSdfGpuPayload> acquire(gfx::Device& device, const std::shared_ptr<gfx::GpuAllocationBudget>& budget,
                                                 const std::vector<uint32_t>& words);
    size_t livePayloadBytes() const;
    size_t atlasBytes() const;
    size_t atlasPages() const;
    size_t liveBytes() const;
    size_t liveEntries() const;

private:
    bool allocatePacked(SharedSdfGpuPayload& item);
    gfx::Device* device_;
    bool packedPages_ = false;
    std::vector<std::weak_ptr<SharedSdfGpuPayload>> entries_;
    std::vector<std::weak_ptr<SharedSdfGpuPage>> pages_;
};
} // namespace nemi::spectra

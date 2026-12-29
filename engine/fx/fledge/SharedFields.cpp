// Fields of distances in shared memory of the graphics card, over engine/fledge/shared_spans.fdg.
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraSharedSdfGpuCache.h"
#include <algorithm>

namespace nemi::spectra {
using namespace fledge::detail;

namespace {
constexpr size_t kMostEntries = 4096;

gfx::BufferHandle storage(gfx::Device& device, size_t bytes, const void* data, const char* label) {
    gfx::BufferDesc desc;
    desc.type = gfx::BufferType::Storage;
    desc.usage = gfx::Usage::Immutable;
    desc.size = bytes;
    desc.data = data;
    desc.label = label;
    return device.createBuffer(desc);
}
template<class T> void forget(std::vector<std::weak_ptr<T>>& list) {
    std::erase_if(list, [](const auto& e) { return e.expired(); });
}
template<class T, class F> size_t sum(const std::vector<std::weak_ptr<T>>& list, F&& of) {
    size_t all = 0;
    for (const auto& e : list)
        if (const auto item = e.lock()) all += of(*item);
    return all;
}
} // namespace

class SharedSdfGpuPage final {
public:
    SharedSdfGpuPage(gfx::Device& device, std::shared_ptr<gfx::GpuAllocationBudget> budget, size_t bytes)
        : device_(device), budget_(std::move(budget)), bytes_(bytes) {}
    ~SharedSdfGpuPage() {
        if (buffer_.valid()) device_.destroyBuffer(buffer_);
        if (!charged_) return;
        budget_->retire(bytes_, lastFence_);
        budget_->collect(device_.gpuCompletedFence());
    }
    bool initialize() {
        budget_->collect(device_.gpuCompletedFence());
        charged_ = budget_->reserve(bytes_);
        if (!charged_) return false;
        buffer_ = storage(device_, bytes_, nullptr, "SpectraFX packed SDF atlas page");
        nemi_fdg_spans_begin(row(), int64_t(bytes_ / 4));
        return buffer_.valid();
    }
    size_t bytes() const { return bytes_; }
    gfx::BufferHandle buffer() const { return buffer_; }
    bool sameBudget(const std::shared_ptr<gfx::GpuAllocationBudget>& budget) const { return budget_ == budget; }
    bool claim(size_t words, uint32_t& first) {
        const int64_t at = nemi_fdg_spans_claim(row(), int64_t(words), int64_t(device_.gpuCompletedFence()));
        if (at >= 0) first = uint32_t(at);
        return at >= 0;
    }
    void mark(uint64_t fence) { lastFence_ = std::max(lastFence_, fence); }
    void release(uint32_t first, size_t words, uint64_t fence) {
        mark(fence);
        if (size_t(2 + 3 * (spans_[0] + spans_[1] + 1)) > spans_.size()) spans_.resize(spans_.size() * 2);
        static_assert(gfx::GpuAllocationBudget::unknownFence == uint64_t(-1)); // NEVER of shared_spans.fdg
        nemi_fdg_spans_give_back(row(), first, int64_t(words), int64_t(fence), int64_t(device_.gpuCompletedFence()));
    }

private:
    fl_arr_long row() { return {spans_.data(), int64_t(spans_.size())}; }
    gfx::Device& device_;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    size_t bytes_ = 0;
    gfx::BufferHandle buffer_{};
    uint64_t lastFence_ = 0;
    bool charged_ = false;
    std::vector<int64_t> spans_ = std::vector<int64_t>(26);
};

SharedSdfGpuPayload::~SharedSdfGpuPayload() {
    if (page_) page_->release(offset_, words_.size(), lastFence_);
    if (buffer_.valid()) device_.destroyBuffer(buffer_);
    if (!charged_) return;
    // Vulkan may upload before the first frame: then nobody can tell when the card is done with it.
    budget_->retire(bytes(), uploadUntracked_ && !lastFence_ ? gfx::GpuAllocationBudget::unknownFence : lastFence_);
    budget_->collect(device_.gpuCompletedFence());
}

gfx::BufferHandle SharedSdfGpuPayload::buffer() const { return page_ ? page_->buffer() : buffer_; }

bool SharedSdfGpuPayload::ensureUploaded() {
    if (!page_ || uploaded_) return true;
    if (!device_.gpuSubmissionFence() || !device_.canUpdateSharedBuffers() || !device_.gpuHealthy()) return false;
    markUsed(); // even a refused upload may have told the card something
    uploaded_ = device_.updateStorageBufferChecked(page_->buffer(), words_.data(), bytes(), size_t(offset_) * sizeof(uint32_t));
    return uploaded_;
}

void SharedSdfGpuPayload::markUsed() {
    const auto fence = device_.gpuSubmissionFence();
    lastFence_ = fence ? std::max(lastFence_, fence) : gfx::GpuAllocationBudget::unknownFence;
    if (page_) page_->mark(lastFence_);
}

std::shared_ptr<SharedSdfGpuPayload> SharedSdfGpuCache::acquire(gfx::Device& device, const std::shared_ptr<gfx::GpuAllocationBudget>& budget,
                                                                const std::vector<uint32_t>& words) {
    if (&device != device_ || !budget || budget->deviceKey() != &device || words.size() < 9) return {};
    const size_t side = words[4];
    if (side < 3 || side > fx::kStaticSdfMaxDimension || words.size() != 9 + side * side * side || device.acquireGpuAllocationBudget(budget) != budget) return {};
    forget(entries_);
    for (const auto& e : entries_)
        if (auto item = e.lock(); item && item->budget_ == budget && item->words_ == words) return item;
    if (entries_.size() >= kMostEntries || !device.canUpdateSharedBuffers()) return {};
    std::shared_ptr<SharedSdfGpuPayload> item(new SharedSdfGpuPayload(device, budget, words));
    if (!packedPages_ || !allocatePacked(*item)) {
        budget->collect(device.gpuCompletedFence());
        item->charged_ = budget->reserve(item->bytes());
        if (!item->charged_) return {};
        item->buffer_ = storage(device, item->bytes(), item->words_.data(), "SpectraFX shared immutable SDF");
        if (!item->buffer_.valid()) return {};
        if (device.info().backend == gfx::Backend::Vulkan) {
            item->lastFence_ = device.gpuSubmissionFence();
            item->uploadUntracked_ = item->lastFence_ == 0;
        }
    }
    entries_.push_back(item);
    return item;
}

bool SharedSdfGpuCache::allocatePacked(SharedSdfGpuPayload& item) {
    forget(pages_);
    for (const auto& e : pages_)
        if (auto page = e.lock(); page && page->sameBudget(item.budget_) && page->claim(item.words_.size(), item.offset_)) {
            item.page_ = std::move(page);
            return true;
        }
    const int64_t bytes = nemi_fdg_spans_page(int64_t(item.bytes()), int64_t(pages_.size()), int64_t(atlasBytes()));
    if (!bytes) return false;
    auto page = std::make_shared<SharedSdfGpuPage>(*device_, item.budget_, size_t(bytes));
    if (!page->initialize() || !page->claim(item.words_.size(), item.offset_)) return false;
    pages_.push_back(page);
    item.page_ = std::move(page);
    return true;
}

size_t SharedSdfGpuCache::livePayloadBytes() const {
    return sum(entries_, [](const auto& e) { return e.bytes(); });
}
size_t SharedSdfGpuCache::atlasBytes() const {
    return sum(pages_, [](const auto& p) { return p.bytes(); });
}
size_t SharedSdfGpuCache::atlasPages() const {
    return sum(pages_, [](const auto&) { return size_t(1); });
}
size_t SharedSdfGpuCache::liveBytes() const {
    return atlasBytes() + sum(entries_, [](const auto& e) { return e.packed() ? 0 : e.bytes(); });
}
size_t SharedSdfGpuCache::liveEntries() const {
    return sum(entries_, [](const auto&) { return size_t(1); });
}
} // namespace nemi::spectra

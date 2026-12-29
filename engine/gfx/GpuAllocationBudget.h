// How many bytes of a gfx::Device its users have reserved for presentation: what they say, not what a driver measures. On the thread of the
// device only; fences of two devices are never mixed. The counting is in Fledge: engine/fledge/gpu_budget.fdg.
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace nemi::gfx {

struct GpuAllocationBudgetStats {
    size_t limit = 0, active = 0, retiring = 0, peak = 0;
    uint64_t denied = 0;
    size_t charged() const { return active + retiring; }
};

class GpuAllocationBudget final {
public:
    explicit GpuAllocationBudget(size_t limit = 0) { setLimit(limit); }
    const void* deviceKey() const { return device_; }
    // The device does this when it goes, so that the ledger is not taken for that of another one at the same address.
    void closeDevice(const void* device) { if (device_ == device) closed_ = true; }
    bool bind(const void* device) {
        if (closed_ || !device || (device_ && device_ != device)) return false;
        device_ = device;
        return true;
    }
    void setLimit(size_t limit) { row_[0] = number(limit); }
    GpuAllocationBudgetStats stats() const {
        return {size_t(row_[0]), size_t(row_[1]), size_t(row_[2]), size_t(row_[3]), uint64_t(row_[4])};
    }
    // Bytes that wait for it are held as long as the ledger lives.
    static constexpr uint64_t unknownFence = std::numeric_limits<uint64_t>::max();
    void collect(uint64_t completed);
    bool reserve(size_t bytes);
    // Exactly what was reserved; fence 0 if the GPU has never seen it.
    void retire(size_t bytes, uint64_t fence);

private:
    static int64_t number(uint64_t n) { return n > uint64_t(INT64_MAX) ? INT64_MAX : int64_t(n); }
    const void* device_ = nullptr;
    bool closed_ = false;
    int64_t row_[6] = {};       // MEMORY_ROW of gpu_budget.fdg
    std::vector<int64_t> held_; // pairs of a fence and bytes
};

// For a buffer of one transfer: after `submitted` it is held until the fence, else it is given back here.
class GpuTransferReservation final {
public:
    GpuTransferReservation(GpuAllocationBudget& budget, size_t bytes) : budget_(budget), bytes_(budget.reserve(bytes) ? bytes : 0) {}
    ~GpuTransferReservation() { if (bytes_) budget_.retire(bytes_, 0); }
    GpuTransferReservation(const GpuTransferReservation&) = delete;
    GpuTransferReservation& operator=(const GpuTransferReservation&) = delete;
    explicit operator bool() const { return bytes_ != 0; }
    void submitted(uint64_t fence) {
        if (bytes_) {
            budget_.retire(bytes_, fence ? fence : GpuAllocationBudget::unknownFence);
            bytes_ = 0;
        }
    }

private:
    GpuAllocationBudget& budget_;
    size_t bytes_ = 0;
};

} // namespace nemi::gfx

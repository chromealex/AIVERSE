// Released UI geometry buffers kept for reuse. Pure logic (no GPU): UiRenderer owns the device calls.
//
// RmlUi compiles new geometry whenever a text or a layout changes, many times a second in a match, and
// releases the old one. Creating a GL buffer for each costs a checked allocation, and that check is a
// synchronous round trip in WebGL. A released buffer is kept by size class and written again instead.
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

#include "engine/gfx/Gfx.h"

namespace aiverse::ui {

class SpareBuffers {
public:
    static constexpr size_t kMinCapacity = 256;   // bytes; classes double from here
    static constexpr size_t kMaxSpare = 256;      // buffers kept; beyond that the oldest goes back to the caller

    static size_t capacityFor(size_t size) {
        size_t capacity = kMinCapacity;
        while (capacity < size) capacity *= 2;
        return capacity;
    }
    // A kept buffer of exactly this capacity that was released in another frame, or an invalid handle.
    // Not one released in this frame: a draw recorded earlier in the frame may still read it.
    gfx::BufferHandle take(size_t capacity, uint32_t frame) {
        for (size_t i = items_.size(); i-- > 0;) {
            if (items_[i].capacity != capacity || items_[i].frame == frame) continue;
            const gfx::BufferHandle buffer = items_[i].buffer;
            items_.erase(items_.begin() + std::ptrdiff_t(i));
            return buffer;
        }
        return {};
    }
    // Keeps the buffer. Returns the oldest kept buffer when the list is full (the caller destroys it).
    gfx::BufferHandle put(gfx::BufferHandle buffer, size_t capacity, uint32_t frame) {
        gfx::BufferHandle evicted;
        if (items_.size() >= kMaxSpare) { evicted = items_.front().buffer; items_.erase(items_.begin()); }
        items_.push_back({buffer, capacity, frame});
        return evicted;
    }
    // Hands every kept buffer back (shutdown).
    std::vector<gfx::BufferHandle> drain() {
        std::vector<gfx::BufferHandle> all;
        all.reserve(items_.size());
        for (const Item& item : items_) all.push_back(item.buffer);
        items_.clear();
        return all;
    }
    size_t size() const { return items_.size(); }

private:
    struct Item { gfx::BufferHandle buffer; size_t capacity = 0; uint32_t frame = 0; };
    std::vector<Item> items_;
};

} // namespace aiverse::ui

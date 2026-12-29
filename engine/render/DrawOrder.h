#pragma once
// The order in which the parts of models of one pass are drawn, and which of them go together: engine/fledge/draw_order.fdg.
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render {

struct DrawKey {   // DrawKey of draw_order.fdg
    uint64_t page = 0, model = 0, shape = 0;   // addresses
    uint32_t material = 0, palette = 0;        // groups of equal looks
    uint32_t vertices = 0, indices = 0;        // buffers
    uint32_t flags = 0;
    float depth = 0;
    int32_t light = 0, lightPage = 0;
    int32_t bits = 0;
    int32_t spare = 0;
    enum : int32_t { Skinned = 1, Baked = 2, Fades = 4, Clear = 8, Shared = 16 };
};

// Models of one page of memory of the card that look the same.
struct DrawGroup {   // DrawGroup of draw_order.fdg
    uint64_t page = 0;
    uint32_t material = 0, vertices = 0, indices = 0, flags = 0;
    int32_t first = 0;   // row
    int32_t items = 0, apart = 0;
    bool mixed = false;
    bool ready = false;     // worth a common command
    bool allowed = true;    // the caller may take it back
};

struct DrawOrderHow {
    bool backToFront = false, palette = false, buffers = false;
    bool shared = false;       // the groups come first
    uint32_t splitFlags = 0;   // need a draw of their own
};

class DrawOrder {
public:
    enum Mode : uint8_t { Alone = 0, Together = 1, Repeated = 2 };
    struct Found { size_t groups = 0, ready = 0; bool over = false; };

    // A row for each part, in the order of the scene.
    std::vector<DrawKey>& begin(size_t count);
    // A command has at least `least` parts and at most `most`.
    Found findGroups(size_t least, size_t most);
    std::span<DrawGroup> groups() { return {groups_.data(), found_}; }
    // After the groups were allowed or not; the number of parts that go together. `items` are the parts of the rows, of `count` in the scene.
    size_t setModes(std::span<const uint32_t> items, size_t count);
    void clearModes() { active_ = false; }
    Mode modeOf(uint32_t item) const { return active_ && item < modes_.size() ? Mode(modes_[item]) : Alone; }
    void arrange(std::span<uint32_t> items, const DrawOrderHow& how);
    size_t retainedBytes() const;
    void release() { *this = {}; }

private:
    std::vector<DrawKey> rows_;
    std::vector<int32_t> of_;
    std::vector<DrawGroup> groups_;
    std::vector<uint8_t> rowModes_, modes_;   // of the rows, of the parts
    size_t found_ = 0;
    bool active_ = false;
};

} // namespace nemi::render

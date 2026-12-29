// What a game lets push its effects: wind, gravity, turbulence (engine/fledge/fx_surroundings.fdg, `push_at`). Asked once in a frame
// for each effect, on the thread that shows effects; the processor and the graphics card get the same sum.
#pragma once
#include "../render/Math3D.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

namespace nemi::fx {

class SpectraFxAccelerationFields final {
public:
    using Point = render::float3;
    // Metres per second squared at a place; false where the field does not reach.
    using Sampler = std::function<bool(Point,Point&)>;
    static constexpr size_t kMaxProviders=16;
    struct Stats {
        uint32_t consulted=0,accepted=0,outside=0,invalid=0;
    };

    bool bind(uint64_t id,float weight,Sampler callback);
    bool unbind(uint64_t id) {return std::erase_if(entries_,[id](const Entry& e){return e.id==id;})!=0;}
    void clear() {entries_.clear();}
    bool empty() const {return entries_.empty();}
    size_t size() const {return entries_.size();}
    // Bounds: 100 of one field, 1000 of all along an axis. Answers that are no sound numbers are left out.
    bool evaluate(Point position,Point& out,Stats* stats=nullptr) const;

private:
    struct Entry {
        uint64_t id=0;
        float weight=1;
        Sampler sample;
    };
    std::vector<Entry> entries_;
};

} // namespace nemi::fx

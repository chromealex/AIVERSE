// For the .cpp files that call the ground around the eye in Fledge: the types of the engine as those of the library.
#pragma once
#include "GeometryClipmapBakedMorph.h"
#include "GeometryClipmapMaskedCoverage.h"
#include "engine/fledge/Call.h"
#include <exception>
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;

static_assert(sizeof(GeometryClipmapLevel) == sizeof(Ring) && offsetof(GeometryClipmapLevel, spacingCm) == offsetof(Ring, step) &&
              offsetof(GeometryClipmapLevel, topology) == offsetof(Ring, shape));
static_assert(sizeof(GeometryClipmapBlock) == sizeof(GroundBlock) && offsetof(GeometryClipmapBlock, area2) == offsetof(GroundBlock, area) &&
              offsetof(GeometryClipmapBlock, maxX) == offsetof(GroundBlock, x1));
static_assert(sizeof(GeometryClipmapHeightUpload) == sizeof(HeightPatch) && offsetof(GeometryClipmapHeightUpload, height) == offsetof(HeightPatch, tall));

// Errors of the ground code have the types that they always had.
[[noreturn]] inline void refuse() {
    const std::string text = nemi_fdg_error();
    for (const char* place : {"snap range", "outside world extent", "range/alignment", "morph height", "morph parent coverage"})
        if (text.find(place) != text.npos) throw std::out_of_range(text);
    if (text.find("outside profile") != text.npos) throw std::logic_error(text);
    throw std::invalid_argument(text);
}

inline void check(int32_t error) {
    if (error) refuse();
}

inline Items rings(const GeometryClipmapPlan& p) { return items(p.active()); }

// Asks the engine for heights. What it throws must not go through the frames of Fledge.
struct Asker {
    static constexpr int64_t kStopped = -std::numeric_limits<int64_t>::max();
    const GeometryClipmapHeightPages::Sampler* pages = nullptr;
    const GeometryClipmapHeightAt* here = nullptr;
    const clipmap_transition_detail::LevelHeightAt* layer = nullptr;
    std::exception_ptr wrong;

    fl_fn_long_long_long__long ask() {
        return {[](void* self, int64_t spacing, int64_t x, int64_t z) -> int64_t {
                    Asker& a = *static_cast<Asker*>(self);
                    try {
                        return a.pages ? (*a.pages)(x, z) : a.here ? (*a.here)(x, z) : (*a.layer)(spacing, x, z);
                    } catch (...) {
                        a.wrong = std::current_exception();
                        return kStopped;
                    }
                },
                this};
    }
    // Before the result of a call is used.
    void settle() const {
        if (wrong) std::rethrow_exception(wrong);
    }
};

struct GroundMemory {
    Asker asker;
    fl_arr_int pages;
    int64_t limit;

    explicit GroundMemory(GeometryClipmapHeightPages& p)
        : asker{&p.sample_, nullptr, nullptr, {}}, pages{p.pages_.get(), int64_t(p.room_)}, limit(p.worldLimit_) {}
};

} // namespace nemi::render

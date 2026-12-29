// The C++ side of engine/fledge/sea_waves.fdg.
#include "engine/fledge/Call.h"
#include "engine/render/NereidSeaSpectrum.h"
#include <algorithm>
#include <span>
#include <utility>

namespace nemi::render::nereidsea {
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

static ::SeaWind given(const SeaWind& w) {
    return {.gravity = w.gravity, .speed = w.windMS, .swell = w.swell, .heading = w.heading, .seed = int64_t(w.seed)};
}

WaveSum sumWaves(const WaveList& w, std::size_t count, double east, double north, double seconds) {
    const SmallMemory memory;
    static_assert(sizeof(FourWaves) == sizeof(SeaFour));
    const auto groups = std::min((count + 3) / 4, w.fours.size());
    const auto s = nemi_fdg_sea_sum(items(std::span(w.fours)), int32_t(groups), east, north, seconds);
    return {s.east, s.north, s.up};
}

void SeaSpectrum::begin(const SeaWind& wind, int n) {
    const SmallMemory memory;
    wind_ = wind;
    n_ = n;
    at_ = {};
    sums_ = {};
    large_.clear();
    big = {};
    shortest = nemi_fdg_sea_shortest(wind.gravity);
    const auto side = size_t(n);
    start.resize(side * side * kSeaBands * 4);
    one_.resize(side * side * 2);
    far_.resize((side / 2 + 1) * (side / 2 + 1) * 3);
}

bool SeaSpectrum::step(bool all) {
    if (!busy()) return false;
    const ThreadMemory memory;
    if (at_[0] < kSeaBands) {
        const auto more = fledge::detail::copiedAs<Wave>(nemi_fdg_sea_step(given(wind_), n_, all, items(std::span(at_)), items(std::span(one_)),
            items(std::span(far_)), items(std::span(sums_)), items(std::span(start)), items(std::span(scale)), items(std::span(steep))));
        large_.insert(large_.end(), more.begin(), more.end());
        if (!all) return false; // what is left is a step of its own
    }
    int count = 0;
    const auto kept = nemi_fdg_sea_largest(given(wind_), n_, items(std::span(std::as_const(large_))));
    for (const SeaCrest& w : std::span(kept.ptr, size_t(kept.len))) {
        auto& l = big[size_t(w.band)];
        l.add(w.kx, w.ky, w.dx, w.dy, w.pace, w.phase, w.height);
        if (count++ < 800) ++l.near;
    }
    for (auto& b : big) b.near = (b.near + 3) / 4 * 4;
    rest = nemi_fdg_sea_rest(given(wind_), n_);
    n_ = 0;
    return true;
}
} // namespace nemi::render::nereidsea

#pragma once
// The random numbers of the caller (engine/core/Random.h) for a call into Fledge: a stream is its state and its step (chances.fdg).
#include "Call.h"
#include "engine/core/Random.h"

namespace nemi::fledge::detail {

struct Stream {
    Random& from;
    int64_t numbers[2];
    explicit Stream(Random& rng) : from(rng), numbers{int64_t(rng.state()), int64_t(rng.inc())} {}
    ~Stream() { from.restore(uint64_t(numbers[0]), from.inc()); }
    Stream(const Stream&) = delete;
    Stream& operator=(const Stream&) = delete;
    operator Items() { return items(std::span<int64_t, 2>(numbers)); }
};

} // namespace nemi::fledge::detail

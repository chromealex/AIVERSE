// The moment of the match that the client draws, between network snapshots. Snapshots come 20 times a second at
// uneven frames; drawing the newest one, or restarting the blend at each arrival, moves everything in steps.
// Presentation only: positions for drawing, never the simulation, prediction or commands.
// GPU-TWIN: exempt — a few additions a frame.
#pragma once
#include "engine/net/authority/Session.h"
#include <algorithm>
#include <cmath>
#include <utility>

namespace aiverse::client {

class SnapshotView {
public:
    // Once per drawn frame. `newest` may be the same snapshot as before.
    void update(const net::authority::Snapshot& newest, uint32_t tickRate, uint32_t snapshotRate, double dt) {
        const double interval = double(tickRate) / std::max(1u, snapshotRate);
        const double delay = interval + 1.5;   // one snapshot, and a frame or two of uneven arrival
        dt = std::clamp(dt, 0.0, 0.25);
        const double step = dt * tickRate;
        sinceArrival_ += step;
        if (!started_ || newest.tick < last_.tick) {   // first snapshot, or another match
            before_ = previous_ = last_ = newest;
            sinceArrival_ = 0; started_ = true; tick_ = double(newest.tick) - delay;
        } else if (newest.tick != last_.tick) {
            before_ = std::move(previous_); previous_ = std::move(last_); last_ = newest;
            sinceArrival_ = 0;
        }
        // Run at the speed of the match and drift slowly to the place behind the newest snapshot.
        const double error = double(last_.tick) + sinceArrival_ - delay - (tick_ + step);
        tick_ += step + (std::abs(error) > 3 * interval ? error : error * std::min(1.0, 2 * dt));
        tick_ = std::min(tick_, double(last_.tick));
    }
    double tick() const { return tick_; }
    const net::authority::Snapshot& from() const { return tick_ < double(previous_.tick) ? before_ : previous_; }
    const net::authority::Snapshot& to() const { return tick_ < double(previous_.tick) ? previous_ : last_; }
    float blend() const {
        const double a = from().tick, b = to().tick;
        return b > a ? float(std::clamp((tick_ - a) / (b - a), 0.0, 1.0)) : 1.0f;
    }
    // The same object in both snapshots around the drawn moment; null where it is absent.
    template <class T, class Same>
    std::pair<const T*, const T*> around(const std::vector<T> net::authority::Snapshot::* list, Same same) const {
        const auto find = [&](const net::authority::Snapshot& s) -> const T* {
            for (const T& item : s.*list) if (same(item)) return &item;
            return nullptr;
        };
        return {find(from()), find(to())};
    }

private:
    net::authority::Snapshot before_, previous_, last_;
    double tick_ = 0, sinceArrival_ = 0;
    bool started_ = false;
};

} // namespace aiverse::client

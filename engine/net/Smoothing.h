// Presentation smoothing for rollback corrections (float OK: never feeds the simulation).
//
// After a rollback the re-simulated position of a remote hero can differ from what was drawn a
// frame ago. Drawing the jump looks like teleporting. RollbackSession::setRollbackHook() calls the
// game right before a rollback and right after the re-simulation, both at the same tick: the
// difference of an object's position between the two calls is exactly the correction. Feed it to
// correct(); draw at sim position + offset(); the offset decays with a half-life, so corrections
// blend in over ~100 ms. Large ones (respawn, teleport) snap.
#pragma once
#include <cstdint>
#include <vector>

namespace nemi::net {

struct SmoothingConfig {
    float halfLifeMs = 50.0f;      // the offset halves every this many ms
    float snapDistance = 4.0f;     // world units: corrections larger than this are not smoothed
};

class CorrectionSmoother {
public:
    explicit CorrectionSmoother(SmoothingConfig cfg = {}) : cfg_(cfg) {}
    // before - after of one object across a rollback (id: packed entity or any stable key).
    void correct(uint64_t id, float dx, float dy);
    // Once per rendered frame.
    void advance(float dtMs);
    // Draw position = sim (interpolated) position + this.
    void offset(uint64_t id, float& dx, float& dy) const;
    size_t active() const { return offsets_.size(); }
    void clear() { offsets_.clear(); }
private:
    struct Offset { uint64_t id = 0; float x = 0, y = 0; };
    SmoothingConfig cfg_;
    std::vector<Offset> offsets_;    // by id
};

} // namespace nemi::net

#pragma once
namespace aiverse::platform::detail {
// Consecutive failed recreations AND swaps share the budget. A successful
// make-current alone cannot break an endless swap/recreate cycle.
struct SurfaceRecovery {
    int failures = 0;
    bool pending = false;
    bool failed(bool contextLost) {
        pending = !contextLost && ++failures <= 3;
        return pending;
    }
    int delayMs() const { return pending ? 50 * failures : -1; }
    void presented() { failures = 0; pending = false; }
};
}

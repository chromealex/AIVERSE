// MotionWeave worker pool: the engine WorkerPool (engine/core/WorkerPool.h) with MotionWeave's cap of 7 workers.
// Workers persist across animation frames; one caller thread participates.
// This scheduler is owned by a presentation host, never the simulation World.
#pragma once
#include "engine/core/WorkerPool.h"
#include <algorithm>
#include <cstddef>

namespace nemi::lib::animation {
class MotionWeaveWorkerPool final : public ::nemi::WorkerPool {
public:
    static constexpr size_t kMaxWorkers = 7;
    static size_t recommendedWorkers() noexcept { return ::nemi::WorkerPool::recommendedWorkers(kMaxWorkers); }
    explicit MotionWeaveWorkerPool(size_t workers = recommendedWorkers())
        : ::nemi::WorkerPool(std::min(workers, kMaxWorkers)) {}
};
} // namespace nemi::lib::animation

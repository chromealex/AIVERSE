#include "Tasks.h"
#include "Call.h"

namespace nemi::lib {

using namespace fledge::detail;

namespace {
std::optional<size_t> placeOf(int32_t i) { return i < 0 ? std::nullopt : std::optional<size_t>(size_t(i)); }
} // namespace

std::optional<size_t> claimTask(std::span<Task> tasks, int64_t worker, int64_t (*eligible)(void*, int64_t), void* context) {
    const SmallMemory memory;
    return placeOf(nemi_fdg_job_claim_if(items(tasks), worker, {eligible, context}));
}
std::optional<size_t> claim(std::span<Task> tasks, int64_t worker) {
    const SmallMemory memory;
    return placeOf(nemi_fdg_job_claim(items(tasks), worker));
}
void releaseWorker(std::span<Task> tasks, int64_t worker) {
    const SmallMemory memory;
    nemi_fdg_job_release(items(tasks), worker);
}
bool finish(Task& task, int64_t worker) {
    const SmallMemory memory;
    return nemi_fdg_job_finish(items(std::span(&task, 1)), worker);
}

} // namespace nemi::lib

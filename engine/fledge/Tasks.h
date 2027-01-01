#pragma once
// Jobs for workers (work_items.fdg). Ids of tasks are unique, those of workers positive; whoever has the tasks saves them.
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>

namespace nemi::lib {

enum class TaskStatus : int64_t { Pending, Active, Done };
struct Task {
    int64_t id = 0, priority = 0, worker = 0;
    TaskStatus status = TaskStatus::Pending;
};
std::optional<size_t> claimTask(std::span<Task> tasks, int64_t worker, int64_t (*eligible)(void*, int64_t), void* context);
// The task that the worker has, or else the waiting one of the highest priority (then of the lowest id) that `eligible` allows.
template <class Eligible> std::optional<size_t> claim(std::span<Task> tasks, int64_t worker, Eligible eligible) {
    struct Context {
        std::span<Task> tasks;
        Eligible& eligible;
    } context{tasks, eligible};
    return claimTask(tasks, worker, [](void* c, int64_t i) -> int64_t { return static_cast<Context*>(c)->eligible(std::as_const(static_cast<Context*>(c)->tasks[size_t(i)])) ? 1 : 0; }, &context);
}
std::optional<size_t> claim(std::span<Task> tasks, int64_t worker);
void releaseWorker(std::span<Task> tasks, int64_t worker); // its tasks wait for others
bool finish(Task& task, int64_t worker);

} // namespace nemi::lib

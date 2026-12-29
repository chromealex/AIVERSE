// What the users of a device share: memory, work and times of the GPU (gpu_budget.fdg, gpu_times.fdg).
#include "engine/gfx/GpuAllocationBudget.h"
#include "engine/gfx/GpuBackgroundWorkBudget.h"
#include "engine/gfx/GpuPresentationWorkBudget.h"
#include "engine/gfx/GpuTimingRouter.h"
#include "engine/fledge/Call.h"
#include <utility>

namespace nemi::gfx {
using namespace fledge::detail;

namespace {
// None of these functions makes anything, so there is no memory to give back.
int64_t number(uint64_t n) { return n > uint64_t(INT64_MAX) ? INT64_MAX : int64_t(n); }
fl_arr_long row(std::vector<int64_t>& v) { return {v.data(), int64_t(v.size())}; }
template<size_t N> fl_arr_long row(int64_t (&v)[N]) { return {v, int64_t(N)}; }

// Places in the heads of gpu_times.fdg.
enum { TAGS = 2, TIMES, STRANGE, DROPPED, COUNT, HEAD = 39 };
enum { PARTS = 1, OLD_COUNT = 3, SCOPE_HEAD };
constexpr size_t kWaiting = 64, kKept = 64, kOld = 128;
} // namespace

// ---- memory

void GpuAllocationBudget::collect(uint64_t completed) {
    if (completed && row_[5]) nemi_fdg_gpu_collect(row(row_), row(held_), number(completed));
}

bool GpuAllocationBudget::reserve(size_t bytes) {
    if (!closed_) return nemi_fdg_gpu_reserve(row(row_), number(bytes), number(std::numeric_limits<size_t>::max()));
    ++row_[4];
    return false;
}

void GpuAllocationBudget::retire(size_t bytes, uint64_t fence) {
    while (!nemi_fdg_gpu_retire(row(row_), row(held_), number(bytes), number(fence))) held_.resize(held_.size() * 2 + 8);
}

// ---- work

GpuBackgroundWorkBudget::Result GpuBackgroundWorkBudget::reserve(uint64_t frame, uint64_t fence, uint64_t completed, uint64_t work, uint64_t bytes) {
    return Result(nemi_fdg_gpu_background(row(row_), number(frame), number(fence), number(completed), number(work), number(bytes)));
}

GpuPresentationWorkBudget::Result GpuPresentationWorkBudget::reserve(uint64_t frame, uint64_t fence, uint64_t completed, const Work& w) {
    return Result(nemi_fdg_gpu_picture_work(row(row_), number(frame), number(fence), number(completed), w.items, w.commandSlots, number(w.nodeVisits),
                                            number(w.rangePairs)));
}

// ---- times

GpuTimingRouter::Subscriber GpuTimingRouter::subscribe() {
    if (head_.empty()) {
        head_.resize(HEAD);
        tags_.resize(kWaiting);
        head_[STRANGE] = int64_t(std::exchange(strange_, 0));
    }
    return Subscriber(nemi_fdg_times_subscribe(row(head_)));
}

void GpuTimingRouter::unsubscribe(Subscriber s) {
    if (!head_.empty()) nemi_fdg_times_unsubscribe(row(head_), items(std::span(tags_)), items(std::span(times_)), s);
}

void GpuTimingRouter::cancel(Subscriber s, uint64_t tag) {
    if (pendingRequests()) nemi_fdg_times_cancel(row(head_), items(std::span(tags_)), s, int64_t(tag));
}

uint64_t GpuTimingRouter::ask(Subscriber s, uint64_t tag) {
    return head_.empty() ? 0 : uint64_t(nemi_fdg_times_ask(row(head_), items(std::span(tags_)), s, int64_t(tag)));
}

void GpuTimingRouter::asked() { ++head_[TAGS]; }

void GpuTimingRouter::arrive(uint64_t raw, double ms, bool valid) {
    if (head_.empty()) {
        ++strange_;
        return;
    }
    if (size_t(head_[TIMES]) == times_.size()) times_.resize(times_.size() * 2 + 8);
    nemi_fdg_times_arrive(row(head_), items(std::span(tags_)), items(std::span(times_)), int64_t(raw), ms, valid);
}

std::vector<GpuTimingRouter::Sample> GpuTimingRouter::take(Subscriber s) {
    std::vector<Sample> out;
    if (head_.empty() || !head_[TIMES]) return out;
    Time got[kKept];
    const int n = nemi_fdg_times_take(row(head_), items(std::span(times_)), items(std::span(got)), s);
    out.reserve(size_t(n));
    for (int i = 0; i < n; ++i) out.push_back({uint64_t(got[i].tag), got[i].ms, got[i].valid});
    return out;
}

size_t GpuTimingRouter::subscribers() const { return head_.empty() ? 0 : size_t(head_[COUNT]); }
size_t GpuTimingRouter::pendingRequests() const { return head_.empty() ? 0 : size_t(head_[TAGS]); }
size_t GpuTimingRouter::unownedResults() const { return head_.empty() ? strange_ : size_t(head_[STRANGE]); }
size_t GpuTimingRouter::droppedResults() const { return head_.empty() ? 0 : size_t(head_[DROPPED]); }

void GpuScopeTimingRouter::start() {
    if (!head_.empty()) return;
    head_.resize(SCOPE_HEAD);
    parts_.resize(kWaiting);
    old_.resize(kOld);
}

uint64_t GpuScopeTimingRouter::open(uint64_t fence) {
    if (!fence) return 0;
    start();
    return uint64_t(nemi_fdg_scope_begin(row(head_), items(std::span(parts_)), number(fence)));
}

void GpuScopeTimingRouter::opened() { ++head_[PARTS]; }

void GpuScopeTimingRouter::cancel(uint64_t tag) {
    if (pending()) nemi_fdg_scope_drop(row(head_), items(std::span(parts_)), int64_t(tag));
}

void GpuScopeTimingRouter::arrive(uint64_t raw, double ms, bool valid) {
    start();
    nemi_fdg_scope_arrive(row(head_), items(std::span(parts_)), items(std::span(old_)), int64_t(raw), ms, valid);
}

void GpuScopeTimingRouter::expire(uint64_t completed) { nemi_fdg_scope_expire(row(head_), items(std::span(parts_)), number(completed)); }

std::optional<GpuTimingRouter::Sample> GpuScopeTimingRouter::take(uint64_t tag) {
    GpuTimingRouter::Time got[1];
    if (!pending() || !nemi_fdg_scope_take(row(head_), items(std::span(parts_)), items(std::span(got)), int64_t(tag))) return std::nullopt;
    return Sample{tag, got[0].ms, got[0].valid};
}

std::vector<GpuTimingRouter::Sample> GpuScopeTimingRouter::takeLegacy() {
    std::vector<Sample> out;
    if (head_.empty() || !head_[OLD_COUNT]) return out;
    GpuTimingRouter::Time got[kOld];
    const int n = nemi_fdg_scope_old(row(head_), items(std::span(old_)), items(std::span(got)));
    out.reserve(size_t(n));
    for (int i = 0; i < n; ++i) out.push_back({uint64_t(got[i].tag), got[i].ms, got[i].valid});
    return out;
}

} // namespace nemi::gfx

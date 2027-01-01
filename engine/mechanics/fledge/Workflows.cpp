// The C++ side of workflows.fdg.
#include "engine/mechanics/fledge/Workflows.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {

using namespace detail;

#define SHEET(s) s.horizon, items(LifeWords(s.pools)), items(LifeWords(s.changes)), items(LifeWords(s.jobs)), items(LifeWords(s.steps)), items(LifeWords(s.more)), items(LifeWords(s.kept))

} // namespace

const char* workFault(int32_t wrong) {
    switch (wrong) {
    case 0: return "";
    case 1: return "process scenario limits";
    case 2: return "invalid or duplicate pool";
    case 3: return "invalid capacity calendar";
    case 4: return "process calendar budget";
    case 5: return "invalid or duplicate job";
    case 6: return "invalid or duplicate retained pool";
    case 7: return "duplicate stochastic step key";
    case 8: return "invalid process step";
    case 9: return "process claim budget";
    case 10: return "invalid or duplicate step pool";
    case 11: return "retained and step pools must be disjoint";
    case 12: return "process dispatch budget";
    case 20: return "optimizer limits";
    case 21: return "invalid optimizer dimension";
    case 22: return "optimizer combination budget";
    case 23: return "invalid optimizer option";
    case 24: return "invalid optimizer calendar";
    case 25: return "optimizer simulation budget";
    case 30: return "comparison horizon, population or budget";
    case 31: return "comparison requires matching arrivals";
    case 40: return "holdout limits";
    case 41: return "holdout simulation budget";
    default: return "process";
    }
}

int32_t soundWork(const WorkSheet& sheet, int64_t& work) {
    const ThreadMemory memory;
    std::array<int32_t, 1> wrong{};
    work = nemi_fdg_workflows_work(SHEET(sheet), items(std::span(wrong)));
    return wrong[0];
}
int64_t workTime(std::span<const int64_t, 5> step, int32_t index, uint64_t seed, int64_t job) {
    const SmallMemory memory;
    return nemi_fdg_workflows_duration(items(step), index, seed, job);
}
int32_t runWork(const WorkSheet& sheet, uint64_t seed, std::span<int64_t> jobs, std::span<int64_t> pools, std::span<int64_t, 4> sums) {
    const ThreadMemory memory;
    return nemi_fdg_workflows_run(SHEET(sheet), seed, items(jobs), items(pools), items(sums));
}
int32_t compareWork(const WorkSheet& a, const WorkSheet& b, int64_t repeats, uint64_t seed, std::span<int64_t> runs, std::span<int64_t, 4> sums) {
    const ThreadMemory memory;
    return nemi_fdg_workflows_compare(SHEET(a), SHEET(b), repeats, seed, items(runs), items(sums));
}
bool workBefore(LifeWords a, LifeWords b, int64_t first) { return nemi_fdg_workflows_before(items(a), items(b), first); }
int32_t searchWork(const WorkSheet& sheet, LifeWords choices, LifeWords options, LifeWords changes, std::span<const int64_t, 9> limits, uint64_t seed, std::span<int64_t, 5> counts, LifeRow& found) {
    const ThreadMemory memory;
    std::array<int32_t, 1> wrong{};
    const fl_arr_long got = nemi_fdg_workflows_search(SHEET(sheet), items(choices), items(options), items(changes), items(limits), seed, items(counts), items(std::span(wrong)));
    found.assign(got.ptr, got.ptr + got.len);
    return wrong[0];
}
bool workDemand(LifeWords ids, LifeWords comes, int64_t horizon, std::span<const int64_t, 3> trial, uint64_t seed, bool peak, std::span<int64_t> out) {
    const SmallMemory memory;
    return nemi_fdg_workflows_demand(items(ids), items(comes), horizon, items(trial), seed, peak, items(out));
}
int32_t soundTrial(const WorkSheet& sheet, std::span<const int64_t, 9> limits, std::span<const int64_t, 3> trial) {
    const ThreadMemory memory;
    return nemi_fdg_workflows_sound_trial(SHEET(sheet), items(limits), items(trial));
}
int32_t tryWork(const WorkSheet& sheet, std::span<const int64_t, 9> limits, std::span<const int64_t, 3> trial, uint64_t seed, std::span<int64_t, 24> out) {
    const ThreadMemory memory;
    return nemi_fdg_workflows_trial(SHEET(sheet), items(limits), items(trial), seed, items(out));
}

} // namespace nemi::fledge

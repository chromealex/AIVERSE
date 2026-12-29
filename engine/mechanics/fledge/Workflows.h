#pragma once
// Jobs that wait for places in pools, asked what would happen: rows of numbers for workflows.fdg, which says what stands where.
#include "engine/mechanics/fledge/Life.h"

namespace nemi::fledge {

struct WorkSheet {
    int64_t horizon;
    LifeRow &pools, &changes, &jobs, &steps, &more, &kept;
    WorkSheet(LifeRoom& room, int64_t until) : horizon(until), pools(room.row()), changes(room.row()), jobs(room.row()), steps(room.row()), more(room.row()), kept(room.row()) {}
};
// All that give an int32_t tell what is wrong, or 0.
const char* workFault(int32_t wrong);
int32_t soundWork(const WorkSheet& sheet, int64_t& work);
int64_t workTime(std::span<const int64_t, 5> step, int32_t index, uint64_t seed, int64_t job);
int32_t runWork(const WorkSheet& sheet, uint64_t seed, std::span<int64_t> jobs, std::span<int64_t> pools, std::span<int64_t, 4> sums);
int32_t compareWork(const WorkSheet& a, const WorkSheet& b, int64_t repeats, uint64_t seed, std::span<int64_t> runs, std::span<int64_t, 4> sums);
bool workBefore(LifeWords a, LifeWords b, int64_t first);
int32_t searchWork(const WorkSheet& sheet, LifeWords choices, LifeWords options, LifeWords changes, std::span<const int64_t, 9> limits, uint64_t seed, std::span<int64_t, 5> counts, LifeRow& found);
bool workDemand(LifeWords ids, LifeWords comes, int64_t horizon, std::span<const int64_t, 3> trial, uint64_t seed, bool peak, std::span<int64_t> out);
int32_t soundTrial(const WorkSheet& sheet, std::span<const int64_t, 9> limits, std::span<const int64_t, 3> trial);
int32_t tryWork(const WorkSheet& sheet, std::span<const int64_t, 9> limits, std::span<const int64_t, 3> trial, uint64_t seed, std::span<int64_t, 24> out);

} // namespace nemi::fledge

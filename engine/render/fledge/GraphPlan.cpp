// Plans of graphs of textures: which places are needed for how long, which shaders work them out and where the values stand
// (graph_plan.fdg).
#include "engine/fledge/Call.h"
#include "engine/render/graph/TextureGraphDagLowering.h"
#include "engine/render/graph/TextureGraphFusion.h"
#include "engine/render/graph/TextureGraphIncremental.h"
#include "engine/render/graph/TextureGraphOutputReuse.h"
#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

namespace nemi::render::texture_graph {
using namespace nemi::fledge::detail;
namespace {

int32_t small(size_t v) { return int32_t(std::min(v, kMost)); }
int64_t large(size_t v) { return int64_t(std::min(v, size_t(std::numeric_limits<int64_t>::max()))); }

// Lists of numbers for one call, one after another in memory that stays for the next call. One at a time on a thread.
struct Numbers {
    std::vector<int32_t>& all = kept();
    std::array<size_t, 8> ends;
    size_t count = 0;

    Numbers() { all.clear(); }
    static std::vector<int32_t>& kept() {
        static thread_local std::vector<int32_t> memory;
        return memory;
    }
    void end() { ends[count++] = all.size(); }
    void add(const std::vector<size_t>& list) {
        for (const size_t v : list) all.push_back(small(v));
        end();
    }
    // Two lists: where the items of each list start, and the items.
    template <class List, class Of> void lists(const List& from, Of of) {
        const size_t first = all.size();
        all.resize(first + from.size() + 1);
        int32_t at = 0;
        size_t i = first;
        for (const auto& x : from) all[i++] = at, at += int32_t(of(x).size());
        all[i] = at;
        end();
        all.reserve(all.size() + size_t(at));
        for (const auto& x : from)
            for (const size_t v : of(x)) all.push_back(small(v));
        end();
    }
    void lists(const std::vector<std::vector<size_t>>& from) {
        lists(from, [](const auto& x) -> const auto& { return x; });
    }
    Items operator[](size_t i) const {
        const size_t from = i ? ends[i - 1] : 0;
        return items(std::span<const int32_t>(all).subspan(from, ends[i] - from));
    }
};

// Sizes as Fledge takes them.
struct Sizes {
    std::array<int64_t, 64> room;
    std::vector<int64_t> more;
    fl_arr_long list;
    explicit Sizes(const std::vector<size_t>& from) {
        int64_t* to = room.data();
        if (from.size() > room.size()) more.resize(from.size()), to = more.data();
        for (size_t i = 0; i < from.size(); ++i) to[i] = large(from[i]);
        list = {to, int64_t(from.size())};
    }
};

[[noreturn]] void refuse() { throw std::invalid_argument(nemi_fdg_error()); }

} // namespace

DagLifetimePlan planDagLifetime(const std::vector<std::vector<size_t>>& inputs, const std::vector<size_t>& order, const std::vector<size_t>& targets) {
    Numbers given;
    given.lists(inputs), given.add(order), given.add(targets);
    const size_t n = order.size();
    std::vector<int32_t> room(3 * n + 3);
    const SmallMemory memory;
    int32_t steps = 0;
    if (nemi_fdg_graph_lifetime(given[0], given[1], given[2], given[3], items(std::span(room)), &steps)) refuse();
    DagLifetimePlan plan;
    plan.peakLive = size_t(room[0]), plan.retainedOutputs = size_t(room[1]);
    const int32_t *starts = &room[2 + n], *freed = starts + n + 1;
    plan.steps.resize(size_t(steps));
    for (size_t k = 0; k < plan.steps.size(); ++k) plan.steps[k] = {size_t(room[2 + k]), {freed + starts[k], freed + starts[k + 1]}};
    return plan;
}

namespace gpu {

FusionPlan planPointwiseFusion(const std::vector<std::vector<size_t>>& inputs, const std::vector<size_t>& order, const std::vector<size_t>& targets,
                               const std::vector<bool>& pointwise, size_t nodeLimit) {
    Numbers given;
    given.lists(inputs), given.add(order), given.add(targets);
    given.add(std::vector<size_t>(pointwise.begin(), pointwise.end()));
    const ThreadMemory memory;
    fl_arr_int out{};
    if (nemi_fdg_graph_regions(given[0], given[1], given[2], given[3], given[4], small(nodeLimit), &out)) refuse();
    const int32_t* at = out.ptr;
    const auto list = [&] {
        const size_t count = size_t(*at++);
        at += count;
        return std::vector<size_t>(at - count, at);
    };
    FusionPlan plan;
    plan.reachable = size_t(*at++), plan.passes = size_t(*at++);
    for (size_t i = 0; i < inputs.size(); ++i) {
        FusionRegion& region = plan.regions.emplace_back();
        region.nodes = list(), region.inputs = list();
        plan.edges.push_back(region.inputs);
    }
    return plan;
}

MaterializedDagPlan lowerDagSlots(const std::vector<std::vector<size_t>>& inputs, const std::vector<size_t>& order, const std::vector<size_t>& targets,
                                  const std::vector<size_t>& nodeBytes, size_t budget, size_t maxInputs, bool retainAll) {
    Numbers given;
    given.lists(inputs), given.add(order), given.add(targets);
    const Sizes bytes(nodeBytes);
    const size_t n = order.size();
    std::vector<int64_t> room(3 + 4 * n);
    const SmallMemory memory;
    int32_t steps = 0;
    if (nemi_fdg_graph_stores(given[0], given[1], given[2], given[3], bytes.list, large(budget), small(maxInputs), retainAll, {room.data(), int64_t(room.size())}, &steps))
        refuse();
    MaterializedDagPlan plan;
    plan.allocatedBytes = size_t(room[0]), plan.peakLive = size_t(room[1]);
    const int64_t *sizes = &room[3], *nodes = sizes + n, *places = nodes + n, *of = places + n;
    plan.schedule.slotBytes.assign(sizes, sizes + room[2]);
    plan.schedule.passes.resize(size_t(steps));
    for (size_t k = 0; k < plan.schedule.passes.size(); ++k) {
        ScheduledPass& pass = plan.schedule.passes[k];
        pass.pipeline = size_t(nodes[k]), pass.output = size_t(places[k]);
        pass.inputs.reserve(inputs[pass.pipeline].size());
        for (const size_t from : inputs[pass.pipeline]) pass.inputs.push_back(size_t(of[from]));
    }
    for (const size_t target : targets) plan.outputSlots.push_back(size_t(of[target]));
    plan.schedule.resultSlot = plan.outputSlots.back();
    return plan;
}

namespace {
void flatten(Numbers& out, const PassSchedule& schedule) {
    for (const ScheduledPass& pass : schedule.passes) out.all.push_back(small(pass.pipeline));
    out.end();
    for (const ScheduledPass& pass : schedule.passes) out.all.push_back(small(pass.output));
    out.end();
    out.lists(schedule.passes, [](const ScheduledPass& pass) -> const auto& { return pass.inputs; });
}
} // namespace

bool validPassSchedule(const PassSchedule& schedule, size_t budget) {
    static thread_local std::vector<int64_t> row;
    size_t reads = 0;
    for (const ScheduledPass& pass : schedule.passes) reads += pass.inputs.size();
    row.resize(4 + schedule.slotBytes.size() + schedule.externalReady.size() + 3 * schedule.passes.size() + reads);
    int64_t* to = row.data();
    const auto put = [&](size_t v) { *to++ = large(v); };
    put(schedule.slotBytes.size()), put(schedule.externalReady.size()), put(schedule.passes.size()), put(schedule.resultSlot);
    for (const size_t v : schedule.slotBytes) put(v);
    for (const size_t v : schedule.externalReady) put(v);
    for (const ScheduledPass& pass : schedule.passes) {
        put(pass.pipeline), put(pass.output), put(pass.inputs.size());
        for (const size_t v : pass.inputs) put(v);
    }
    const SmallMemory memory;
    return nemi_fdg_graph_runs({row.data(), int64_t(row.size())}, large(budget));
}

bool canKeepNodes(const PassSchedule& schedule) {
    Numbers given;
    flatten(given, schedule);
    const SmallMemory memory;
    return nemi_fdg_graph_keeps(small(schedule.slotBytes.size()), small(schedule.externalReady.size()), given[1], given[2], given[3]);
}

std::vector<bool> incrementalDirty(const std::vector<IncrementalNodeKey>& previous, const std::vector<IncrementalNodeKey>& current, size_t count) {
    if (previous.size() != count || current.size() != count || count > 64 || !count) return std::vector<bool>(count, true);
    Numbers given;
    given.lists(current, [](const IncrementalNodeKey& key) -> const auto& { return key.inputs; });
    std::vector<int32_t> same(count), again(count);
    for (size_t i = 0; i < count; ++i) same[i] = previous[i] == current[i];
    const SmallMemory memory;
    nemi_fdg_graph_stale(items(std::span(same)), given[0], given[1], items(std::span(again)));
    return {again.begin(), again.end()};
}

OutputKeys outputDependencyKeys(const std::vector<std::vector<size_t>>& inputs, const std::vector<size_t>& order, const std::vector<std::string>& nodeKeys,
                                const std::map<std::string, size_t>& outputs, std::string_view configuration) {
    Numbers given;
    given.lists(inputs), given.add(order);
    std::vector<size_t> targets;
    for (const auto& [name, target] : outputs) targets.push_back(target);
    given.add(targets);
    GivenTexts names(nodeKeys);
    const ThreadMemory memory;
    fl_arr_str out{};
    if (configuration.size() > outputKeyBudget) return {};
    if (nemi_fdg_graph_keys(given[0], given[1], given[2], names, given[3], fledge::detail::given(configuration), &out)) refuse();
    OutputKeys result;
    if (out.len == int64_t(outputs.size())) {
        size_t i = 0;
        for (const auto& [name, target] : outputs) result.emplace(name, text(out.ptr[i++]));
    }
    return result;
}

} // namespace gpu
} // namespace nemi::render::texture_graph

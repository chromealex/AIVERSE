#include "engine/compute/ComputeReport.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <span>
#include <stdexcept>

namespace nemi::compute {
using namespace fledge::detail;

void applyComputeAction(ComputeRuntime& rt, const std::string& action, const std::string& twin, const std::string& mode, uint32_t frames) {
    const int at = computeTwinIndex(twin);
    ComputeMode to;
    {
        const SmallMemory memory;
        const std::string why = text(nemi_fdg_compute_refused(given(action), given(twin), given(mode), at >= 0 || twin == "*", frames));
        if (!why.empty()) throw std::runtime_error(why);
        to = ComputeMode(nemi_fdg_compute_mode(given(mode)));
    }
    if (action == "mode") at < 0 ? rt.policy().setAllModes(to) : rt.policy().setMode(at, to);
    if (action == "capture") rt.profiler().start(frames);
    if (action == "stop") rt.profiler().stop();
}

std::string computeReportText(ComputeRuntime* rt) {
    static_assert(sizeof(ComputeRuntime::HistoryFrame) == 4 * sizeof(float));
    std::vector<::ComputeRow> rows;
    std::vector<fl_str> texts;
    std::array<TwinFrameStats, kComputeTwinCount> captured{};
    ::ComputeState state{};
    std::string device;
    std::vector<ComputeRuntime::HistoryFrame> history;
    std::vector<ComputeSwitch> switches;
    if (rt) {
        const ComputeProfiler& p = rt->profiler();
        captured = p.totals();
        state.runs = true;
        state.frames = int64_t(rt->frames());
        state.dropped = int64_t(p.droppedGpuScopes());
        state.cpu = p.lastFrame().cpuFrameMs;
        state.gpu = p.lastFrame().gpuFrameMs;
        state.target = int32_t(p.target());
        state.captured = int32_t(p.frames().size());
        state.capturing = p.capturing();
        state.device = rt->deviceCreated();
        if (state.device) device = rt->device()->info().name;
        history = rt->history();
        switches = rt->policy().switches();
    }
    for (size_t i = 0; i < kComputeTwinCount; ++i) {
        const TwinInfo& t = computeTwins()[i];
        ::ComputeRow row{};
        row.switchable = t.switchableLive();
        if (rt) {
            const int k = int(i);
            const ComputePolicy& p = rt->policy();
            row.last = std::bit_cast<::ComputeStats>(rt->profiler().lastFrame().twins[i]);
            row.captured = std::bit_cast<::ComputeStats>(captured[i]);
            row.cpu = p.cpuCostPerElement(k);
            row.gpu = p.gpuCostPerElement(k);
            row.average_cpu = rt->averageCpuMs(k);
            row.average_gpu = rt->averageGpuMs(k);
            row.elements = p.lastElements(k);
            row.mode = uint8_t(p.mode(k));
            row.path = uint8_t(p.running(k));
            row.live = rt->seen(k);
            row.available = p.gpuAvailable(k);
        }
        rows.push_back(row);
        for (const std::string_view s : {t.id, t.area, twinCheckName(t.check), t.cpu, t.gpu}) texts.push_back(given(s));
    }
    const SmallMemory memory;
    return text(nemi_fdg_compute_report(items(std::span(&state, 1)), given(device), items(std::span(rows)), items(std::span(texts)),
                                        {history.empty() ? nullptr : &history[0].cpuFrameMs, int64_t(4 * history.size())}, items(std::span(switches))));
}

} // namespace nemi::compute

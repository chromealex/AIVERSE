// sun_costs.fdg for the renderer and its benchmark.
#include "engine/render/SunVsmResidentCostPolicy.h"
#include "engine/render/SunVsmResidentRasterPolicy.h"
#include "engine/fledge/Call.h"
#include <cstddef>

namespace nemi::render {
using fledge::detail::items;
using fledge::detail::SmallMemory;
static_assert(sizeof(SunVsmCostSample) == sizeof(CostSample) && offsetof(SunVsmCostSample, mode) == offsetof(CostSample, way) &&
              offsetof(SunVsmCostSample, cpuMs) == offsetof(CostSample, cpu) && offsetof(SunVsmCostSample, retainedRecords) == offsetof(CostSample, records) &&
              offsetof(SunVsmCostSample, qualityApproved) == offsetof(CostSample, approved));

bool SunVsmCostWindow::add(const SunVsmCostSample& s) noexcept {
    return nemi_fdg_sun_cost_add(items(std::span(samples_)), items(std::span(counts_)), items(std::span(last_)), workload_, serial_,
                                 {s.workload, s.frame, uint8_t(s.mode), s.cpuMs, s.gpuMs, s.cameraTriangles, s.retainedRecords, s.gpuValid, s.matched, s.admitted,
                                  s.clean, s.qualityApproved});
}

SunVsmCostSummary SunVsmCostWindow::summary(SunVsmCostMode mode) const noexcept {
    const SmallMemory memory;
    const CostMean m = nemi_fdg_sun_cost_mean(items(std::span(samples_)), items(std::span(counts_)), int(mode));
    return {m.cpu, m.gpu, m.triangles, size_t(m.records), m.ready};
}

uint64_t SunVsmCostWindow::firstFrame() const noexcept { return nemi_fdg_sun_cost_first(items(std::span(samples_)), items(std::span(counts_))); }
uint64_t SunVsmCostWindow::lastFrame() const noexcept { return nemi_fdg_sun_cost_last(items(std::span(last_))); }

SunVsmCostMode SunVsmCostPolicy::evaluate(const SunVsmCostWindow& w, bool nativeApproved, uint64_t nowFrame) noexcept {
    const SmallMemory memory;
    const CostState s = nemi_fdg_sun_cost_next({state_.workload, state_.serial, state_.frame, state_.now, state_.wanted, state_.streak, state_.hold},
                                               items(std::span(w.samples_)), items(std::span(w.counts_)), items(std::span(w.last_)), w.workload_, w.serial_,
                                               nativeApproved, nowFrame);
    state_ = {s.workload, s.serial, s.frame, s.now, s.wanted, s.streak, s.hold};
    return current();
}

SunVsmResidentBenchmarkPolicy sunVsmResidentBenchmarkPolicy(bool fixedTerrain, bool checked, bool resident, bool experiment, std::string_view mode,
                                                            std::string_view pixels) noexcept {
    const SmallMemory memory;
    const RasterWish w = nemi_fdg_sun_raster_wish(fixedTerrain && checked && resident && experiment, fledge::detail::given(mode), fledge::detail::given(pixels));
    return {SunVsmResidentSelection(w.way < 0 ? 0 : w.way), w.pixels, w.way < 0};
}

bool sunVsmResidentRasterAllowed(SunVsmResidentRasterRole role, int phase, bool mainView, bool auxiliary, bool primaryReceiverCapture) noexcept {
    return nemi_fdg_sun_role_drawn(int(role), phase, mainView, auxiliary, primaryReceiverCapture);
}

SunVsmResidentRasterPass sunVsmResidentRasterPass(int phase, bool mainView, bool auxiliary, bool far, bool probe, bool mirror, bool material,
                                                  bool surface) noexcept {
    return SunVsmResidentRasterPass(nemi_fdg_sun_role_pass(phase, mainView, auxiliary, far, probe, mirror, material, surface));
}
} // namespace nemi::render

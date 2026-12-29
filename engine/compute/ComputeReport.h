// JSON view of a host's ComputeRuntime for Studio (Compute Profiler panel), MCP and tests: where each catalogued
// algorithm runs now (CPU reference or GPU twin), why it switched, what it costs, and how the frame is loaded.
// Also applies the panel's actions (mode per algorithm, bounded capture). Host thread only, like ComputeRuntime.
// The document and the rules are in engine/fledge/compute_report.fdg.
#pragma once
#include "ComputeRuntime.h"
#include "engine/data/Json.h"
#include <string>

namespace nemi::compute {

// Applies one action: "status" (none), "mode" {twin: id or "*", mode: auto|cpu|gpu}, "capture" {frames 1..600},
// "stop". Throws std::runtime_error on invalid input.
void applyComputeAction(ComputeRuntime& rt, const std::string& action, const std::string& twin, const std::string& mode, uint32_t frames);

// The full report. `rt` may be null (no match yet): then only the catalogue is listed.
std::string computeReportText(ComputeRuntime* rt);
inline Json computeReportJson(ComputeRuntime* rt) { return Json::parse(computeReportText(rt)); }

}  // namespace nemi::compute

#pragma once
// What the Studio draws of a recording of signals (docs/time-series.md). The code is Fledge (time_series.fdg).
#include <string>
#include <string_view>

namespace nemi::fledge {

// JSON with timeUs, channels and the recording as it is written. Throws for a recording that is wrong or too large to draw.
std::string timeSeriesPreview(std::string_view recording);

} // namespace nemi::fledge

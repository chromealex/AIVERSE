#pragma once
#include "engine/core/TimeSeries.h"
#include "engine/data/Json.h"
#include <functional>

namespace aiverse::medical {
// Host callbacks deliver decoded landmarks or instrument channels, never patient identifiers.
// Capture is the only boundary that polls hardware. Replay consumes the returned value.
using ReadSample = std::function<bool(int64_t& localUs, Json& payload)>;
Json capture(std::string id, std::string kind, const Json& sync, const ReadSample& read);
Json exampleSession();
struct Stream {
    std::string id, kind;
    int64_t offsetUs = 0, residualUs = 0;
    std::vector<int64_t> times;
    std::vector<Json> poses;
    series::Recording signals;
    size_t missing = 0;
};
std::vector<Stream> synchronize(const Json& session, int64_t maxGapUs);
Json analyze(const Json& request);
} // namespace aiverse::medical

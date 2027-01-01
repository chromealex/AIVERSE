// Calls of traffic_net.fdg.
#include "TrafficNet.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<Real> roadStreets(std::span<const Real> net, std::span<const std::string> kinds, int32_t wide, int32_t high, Real lane, int32_t parking,
                              std::span<const Real> decks, std::span<int32_t> pieceAt, std::span<int32_t> junctionAt, std::span<uint8_t> sidewalk) {
    std::vector<fl_str> names;
    for (const std::string& name : kinds) names.push_back(given(name));
    const ThreadMemory memory;
    return copiedAs<Real>(pick<Real>(nemi_fdg_road_streets, nemi_fdg_road_streets_float)(items(net), items(std::span(names)), wide, high, value(lane), parking,
                                                                                         items(decks), items(pieceAt), items(junctionAt), items(sidewalk)));
}

} // namespace nemi::fledge

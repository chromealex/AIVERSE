// Zones behind doors (engine/strategy/ZoneGraph.h) over zone_graph.fdg.
#include "engine/fledge/Call.h"
#include "engine/strategy/ZoneGraph.h"

namespace nemi::lib::strategy {
using namespace fledge::detail;
namespace {

struct Given { // a graph as Fledge has it
    std::vector<ZoneRoom> zones;
    fl_arr_ZoneDoor doors;
    explicit Given(const ZoneGraph& g) : doors(items(std::span(g.doors))) {
        zones.reserve(g.zones.size());
        for (const auto& z : g.zones) zones.push_back({int32_t(z.grants), z.checkpoint, z.final});
    }
    fl_arr_ZoneRoom rooms() { return items(std::span(zones)); }
};
static_assert(sizeof(ZoneDoor) == sizeof(::ZoneDoor) && offsetof(ZoneDoor, required) == offsetof(::ZoneDoor, needs));

std::vector<int32_t> row(const ZoneState& s) {
    std::vector<int32_t> out{int32_t(s.zone), int32_t(s.checkpoint), int32_t(s.abilities)};
    out.insert(out.end(), s.visited.begin(), s.visited.end());
    return out;
}
bool taken(ZoneState& s, const fl_arr_int& row) {
    if (row.len == 0) return false;
    s.zone = uint32_t(row.ptr[0]);
    s.checkpoint = uint32_t(row.ptr[1]);
    s.abilities = uint32_t(row.ptr[2]);
    s.visited.assign(row.ptr + 3, row.ptr + row.len);
    return true;
}

} // namespace

bool valid(const ZoneGraph& g) {
    const ThreadMemory memory;
    Given given(g);
    return nemi_fdg_zones_fit(given.rooms(), given.doors);
}
bool valid(const ZoneState& s) {
    auto state = row(s);
    return nemi_fdg_zones_state_fits(items(std::span(state)));
}
bool compatible(const ZoneGraph& g, const ZoneState& s) {
    const ThreadMemory memory;
    Given given(g);
    auto state = row(s);
    return nemi_fdg_zones_belong(given.rooms(), given.doors, items(std::span(state)));
}
std::optional<ZoneState> beginZones(const ZoneGraph& g, uint32_t start, uint32_t abilities) {
    const ThreadMemory memory;
    Given given(g);
    ZoneState s;
    if (!taken(s, nemi_fdg_zones_begin(given.rooms(), given.doors, int32_t(start), int32_t(abilities)))) return {};
    return s;
}
bool moveZone(const ZoneGraph& g, ZoneState& s, uint32_t target, uint64_t sequence) {
    if (sequence <= s.lastCommand) return false;
    const ThreadMemory memory;
    Given given(g);
    auto state = row(s);
    if (!taken(s, nemi_fdg_zones_move(given.rooms(), given.doors, items(std::span(state)), int32_t(target)))) return false;
    s.lastCommand = sequence;
    return true;
}
bool respawnZone(const ZoneGraph& g, ZoneState& s, uint64_t sequence) {
    if (sequence <= s.lastCommand) return false;
    const ThreadMemory memory;
    Given given(g);
    auto state = row(s);
    if (!taken(s, nemi_fdg_zones_respawn(given.rooms(), given.doors, items(std::span(state))))) return false;
    s.lastCommand = sequence;
    return true;
}
ZoneProof proveZones(const ZoneGraph& g, const ZoneState& start, bool respawn, size_t budget) {
    const ThreadMemory memory;
    Given given(g);
    auto state = row(start);
    const auto said = nemi_fdg_zones_prove(given.rooms(), given.doors, items(std::span(state)), respawn, int64_t(std::min<size_t>(budget, kMost)));
    ZoneProof out;
    if (said.len < 2) return out;
    out.status = ZoneProofStatus(said.ptr[0]);
    out.explored = size_t(said.ptr[1]);
    for (int64_t i = 2; i + 2 < said.len; i += 3) out.path.push_back({uint32_t(said.ptr[i]), uint32_t(said.ptr[i + 1]), uint32_t(said.ptr[i + 2])});
    return out;
}

} // namespace nemi::lib::strategy

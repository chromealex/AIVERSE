// The C++ side of engine/fledge/room_sight.fdg.
#include "engine/buildings/BuildingRoomSight.h"
#include "engine/fledge/Call.h"
#include <map>

namespace nemi::building {
using namespace fledge::detail;

BuildingPortalVisibility buildingPortalVisibility(const BuildingStructureGraph& g, PortalPoint eye, size_t budget) {
    BuildingPortalVisibility out;
    for (const auto& r : g.rooms) out.visibleRooms.insert(r.id);
    if (!g || g.rooms.empty() || !g.sockets.empty() || !g.removedDamage.empty() || !g.visualPrisms.empty() || !g.balconies.empty() || !g.terraces.empty()) return out;
    std::map<std::string_view, int32_t> numbers;
    std::vector<float> rooms;
    for (const auto& r : g.rooms) {
        if (!numbers.emplace(r.id, int32_t(numbers.size())).second) return out;
        rooms.insert(rooms.end(), {r.x0, r.y0, r.z0, r.x1, r.y1, r.z1});
    }
    std::vector<RoomDoor> doors;
    for (const auto& c : g.connections) {
        const auto from = numbers.find(c.from), to = numbers.find(c.to);
        const bool acrossX = c.id.starts_with("passage/x/");
        if (c.kind != BuildingConnectionKind::Passage || from == numbers.end() || to == numbers.end() || (!acrossX && !c.id.starts_with("passage/z/")) || c.width <= 0 ||
            c.height <= 0)
            return out;
        RoomDoor d{};
        d.from = from->second, d.to = to->second, d.across_x = acrossX;
        d.x = c.x, d.y = c.y, d.z = c.z, d.wide = c.width, d.high = c.height;
        doors.push_back(d);
    }
    std::vector<uint8_t> seen(g.rooms.size(), 0);
    const ThreadMemory memory;
    if (!nemi_fdg_room_sight(items(std::span(rooms)), items(std::span(doors)), items(std::span(eye)), int64_t(std::min<size_t>(budget, 1u << 30)), items(std::span(seen))))
        return out;
    out.conservativeFallback = false;
    for (const auto& [id, number] : numbers)
        if (!seen[size_t(number)]) out.visibleRooms.erase(std::string(id));
    return out;
}

} // namespace nemi::building

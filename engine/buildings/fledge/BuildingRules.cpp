// The C++ side of the rules in engine/buildings/BuildingRules.h.
#include "engine/buildings/BuildingRules.h"
#include "engine/fledge/Call.h"
#include <cstring>
#include <exception>

namespace nemi::building::rules {
using namespace fledge::detail;

namespace {
std::span<const Real> reals(std::span<const world::Bounds> list) { return {list.empty() ? nullptr : &list.data()->min.x, 6 * list.size()}; }
template <class T, class Array> std::vector<T> copied(const Array& a) { return {a.ptr, a.ptr + a.len}; }

struct Asked {
    Asker to;
    std::exception_ptr thrown;
    static int64_t at(void* user, int32_t what, int32_t a, int32_t b) {
        auto& self = *static_cast<Asked*>(user);
        if (self.thrown) return 0;
        try {
            return self.to.answer(self.to.user, what, a, b);
        } catch (...) {
            self.thrown = std::current_exception();
            return 0;
        }
    }
};
template <class Step> void stepped(Step step, Row& row, Asker ask) {
    Asked asked{ask, {}};
    {
        const ThreadMemory memory;
        step(items(std::span(row)), {&Asked::at, &asked});
    }
    if (asked.thrown) std::rethrow_exception(asked.thrown);
}
}

#define NEMI_REAL_CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

void stepWalker(Row& row, Asker ask) { stepped(nemi_fdg_walker_step, row, ask); }
void stepRider(Row& row, Asker ask) { stepped(nemi_fdg_rider_step, row, ask); }

const char* walkerFault(int64_t fault) {
    static constexpr const char* text[] = {"", "Physical actor motor blocked", "AI command sequence exhausted", "Unknown entry socket", "Invalid lift route",
        "No native path to lift landing", "No path to stair landing", "Stair waypoint budget", "No actual corridor to destination room",
        "Lost lift passenger binding"};
    return text[size_t(fault)];
}
const char* riderFault(int64_t fault) {
    static constexpr const char* text[] = {"", "Restore interrupted threshold traversal; motor reconciliation required", "Restored rider binding missing",
        "Lost authored rider binding", "Missing rider before supported exit"};
    return text[size_t(fault)];
}

bool standsAt(Vec3 here, Vec3 place, Real aside, Real up) {
    const SmallMemory memory;
    const std::array<Real, 2> slack{aside, up};
    return NEMI_REAL_CALL(walker_at)(items(std::span<const Real>(&here.x, 3)), items(std::span<const Real>(&place.x, 3)), items(std::span(slack)));
}

News news(uint64_t latest, uint64_t revision, uint32_t waiting, uint32_t domains, bool alike) {
    const SmallMemory memory;
    return News(nemi_fdg_link_news(latest, revision, int32_t(waiting), int32_t(domains), alike));
}

uint32_t tellOwners(uint32_t waiting, uint32_t ready, void* user, bool (*take)(void*, int32_t)) {
    struct Told {
        void* user;
        bool (*take)(void*, int32_t);
        std::exception_ptr thrown;
    } told{user, take, {}};
    uint32_t refused = 0;
    {
        const ThreadMemory memory;
        refused = uint32_t(nemi_fdg_link_tell(int32_t(waiting), int32_t(ready), {[](void* at, int32_t domain) {
            auto& t = *static_cast<Told*>(at);
            try {
                return t.take(t.user, domain);
            } catch (...) {
                t.thrown = std::current_exception();
                return false;
            }
        }, &told}));
    }
    if (told.thrown) std::rethrow_exception(told.thrown);
    return refused;
}

std::vector<int32_t> joinRooms(size_t rooms, std::span<const int32_t> ends, std::span<const uint8_t> open) {
    const ThreadMemory memory;
    return copied<int32_t>(nemi_fdg_link_joined(int32_t(rooms), items(ends), items(open)));
}
std::vector<int32_t> changedRooms(std::span<const int32_t> before, std::span<const int32_t> after, size_t rooms) {
    const ThreadMemory memory;
    return copied<int32_t>(nemi_fdg_link_changed(items(before), items(after), int32_t(rooms)));
}
bool roomReaches(std::span<const int32_t> near, size_t rooms, size_t from, size_t to) {
    const ThreadMemory memory;
    return nemi_fdg_link_reaches(items(near), int32_t(rooms), int32_t(from), int32_t(to));
}

Touched touchedGridCells(const world::Bounds& b, int32_t width, int32_t depth, uint32_t most, std::array<int32_t, 4>& cells) {
    const SmallMemory memory;
    return Touched(nemi_fdg_link_cells(b.min.x.floorInt(), b.min.z.floorInt(), b.max.x.floorInt(), b.max.z.floorInt(), width, depth, int64_t(most),
        items(std::span(cells))));
}
std::vector<int32_t> shownGridCells(std::span<const int32_t> cells, std::span<const int32_t> blocks, int32_t width, int32_t depth, int32_t block) {
    const ThreadMemory memory;
    return copied<int32_t>(nemi_fdg_link_shown(items(cells), items(blocks), width, depth, block));
}

bool navGridFits(int32_t width, int32_t depth, int32_t tile, uint32_t spans, Real cell, Real x, Real z, Real height) {
    const SmallMemory memory;
    const std::array<Real, 4> numbers{cell, x, z, height};
    return NEMI_REAL_CALL(house_grid_fits)(width, depth, tile, int64_t(spans), items(std::span(numbers)));
}
std::vector<Real> standingHeights(Real x0, Real z0, Real x1, Real z1, Real height, std::span<const world::Bounds> boxes, std::span<const uint8_t> carries) {
    std::vector<Real> out(carries.size());
    if (out.empty()) return out;
    const SmallMemory memory;
    const std::array<Real, 5> cell{x0, z0, x1, z1, height};
    out.resize(size_t(NEMI_REAL_CALL(house_stands)(items(std::span(cell)), items(reals(boxes)), items(carries), items(std::span(out)))));
    return out;
}

int32_t breaking(uint8_t part) { return nemi_fdg_house_breaks(int32_t(part)); }
void breakable(std::span<const uint8_t> parts, std::span<const float> corners, std::span<world::Bounds> boxes, std::span<Piece> pieces) {
    static_assert(sizeof(Piece) == 7 * sizeof(int32_t));
    if (parts.empty()) return;
    const SmallMemory memory;
    NEMI_REAL_CALL(house_pieces)(items(parts), items(corners), items(std::span<Real>(&boxes.data()->min.x, 6 * boxes.size())),
        items(std::span<int32_t>(&pieces.data()->anchored, 7 * pieces.size())));
}
std::vector<uint8_t> staysUp(std::span<const world::Bounds> boxes, std::span<const uint8_t> kinds, Real tolerance) {
    std::vector<uint8_t> marks(kinds.size());
    if (marks.empty()) return marks;
    const ThreadMemory memory;
    NEMI_REAL_CALL(house_stays)(items(reals(boxes)), items(std::span<const Real>(&tolerance, 1)), items(kinds), items(std::span(marks)));
    return marks;
}

std::vector<std::array<float, 6>> cabinBoxes(float width, float depth, float thickness, float headroom) {
    const ThreadMemory memory;
    const auto row = nemi_fdg_cabin_boxes(width, depth, thickness, headroom);
    std::vector<std::array<float, 6>> out(size_t(row.len / 6));
    std::memcpy(out.data(), row.ptr, size_t(row.len) * sizeof(float));
    return out;
}
float cabinRoom(std::span<const int64_t> floorsMm, float thickness) {
    const SmallMemory memory;
    return nemi_fdg_cabin_room(items(floorsMm), thickness);
}
bool moveCorners(std::span<uint32_t> corners, uint32_t base, size_t points) {
    const SmallMemory memory;
    return nemi_fdg_moved_corners(items(corners), int64_t(base), int64_t(points));
}
} // namespace nemi::building::rules

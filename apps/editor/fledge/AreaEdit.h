// Areas and handles of world processes that Studio drags: area_edit.fdg.
#pragma once
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// One axis of an area in whole centimetres. No half: the change is refused.
struct AreaSpan {
    int64_t center = 0, half = -1;
    explicit operator bool() const { return half >= 0; }
};
struct AreaScale {
    int64_t pivot = 0, numerator = 1, denominator = 1;
};

int64_t middleOf(std::span<const int64_t> centres);
AreaSpan scaledArea(const AreaSpan& s, const AreaScale& by, bool aroundItself);
// Within the world and the sizes that an area may have.
bool areaIsInside(int64_t center, int64_t half);
// side: 0 the centre moves, 1 or -1 that edge does; both: the opposite edge moves as much, else it stays.
AreaSpan draggedArea(const AreaSpan& s, int side, int64_t to, bool both);
// Four numbers for each area: centre and half along x, then along z. Empty: one of them would leave the world or its sizes.
std::vector<int64_t> scaledAreas(std::span<const int64_t> rows, const AreaScale& x, const AreaScale& z, bool aroundThemselves);

struct AreaSnap {
    int row = -1;
    double edge = 0, start = 0, end = 0; // the edge, and where the two areas overlap across it
};
// `to` and the edge are counted from zero. A row is centre and half of a neighbour along the dragged axis, then across it.
AreaSnap snappedEdge(double ownCenter, double ownHalf, double zero, std::span<const double> rows, std::span<const std::string_view> names, double to, double reach);

// What a handle says when the mouse is at x, z (metres); NaN: it has no length. Kinds: worldprocess_edit::Handle::Mode.
float pulledHandle(int kind, float size, float x, float z, float ownerX, float ownerZ);

// Points are x, y pairs. Numbers of those not farther than reach, the nearest first.
std::vector<int> nearPoints(std::span<const float> points, double x, double y, double reach);

} // namespace nemi::fledge

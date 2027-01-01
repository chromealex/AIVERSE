// Which models a map needs before its first picture and in which order the others come (load_plan.fdg).
#pragma once
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace nemi::fledge::loading {

struct Kind { // of things in the rules
    float reach = 0;
    bool loaded = false;
};
struct Thing {
    float x, z;
    int kind;
};
struct Look { // where the camera looks and how far it sees; the first ring is wider, without one all is loaded at once
    float x = 0, z = 0, ring = 0, seen = 0;
    bool planet = false;
};
float reach(float streaming, float wide, float high);
float far(float x, float z, float reach); // from the camera

inline constexpr int kNear = 1, kPresent = 2, kFirst = 4; // near: before the map shows, first: in its first picture
void marks(std::span<const Thing> things, std::span<const Kind> kinds, const Look& look, std::span<int> out); // adds to what is there

enum class Task : int32_t { None, Load, Later, Warm };
std::vector<Task> tasks(std::span<const int> marks, std::span<const Kind> kinds, const Look& look, bool warm);

// The place in `waiting` of the kind that stands nearest to the camera, -1 when none waits.
int nearest(std::span<const Thing> things, std::span<const Kind> kinds, const Look& look, std::span<const int> waiting);
int warmup(std::string_view word, int other); // of shader programs: 0 all, 1 visible, 2 after the first frame
float progress(size_t done, float part, size_t all, bool shadersReady);

} // namespace nemi::fledge::loading

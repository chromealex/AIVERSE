#include "engine/physics/fledge/BodyRules.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
static_assert(sizeof(BodyAsked) == sizeof(::BodyAsked) && offsetof(BodyAsked, spin) == offsetof(::BodyAsked, spin) && offsetof(BodyAsked, falls) == offsetof(::BodyAsked, falls) &&
              offsetof(BodyAsked, policy) == offsetof(::BodyAsked, policy) && offsetof(BodyAsked, sensor) == offsetof(::BodyAsked, sensor));
static_assert(sizeof(PushAsked) == sizeof(::PushAsked) && offsetof(PushAsked, moves) == offsetof(::PushAsked, moves) && offsetof(PushAsked, mass) == offsetof(::PushAsked, mass));
static_assert(sizeof(RayFound) == sizeof(::RayFound) && offsetof(RayFound, body) == offsetof(::RayFound, body));
static_assert(sizeof(BoxWish) == sizeof(::BoxWish) && offsetof(BoxWish, x) == offsetof(::BoxWish, x) && offsetof(BoxWish, owner) == offsetof(::BoxWish, owner));
struct Point { float x, y, z; };
struct Turn { float x, y, z, w; };
template <class T> Items rows(const float* from, size_t count) { return items(std::span(reinterpret_cast<const T*>(from), count)); }
}

bool straightTurn(float* turn) { return nemi_fdg_body_straight(rows<Turn>(turn, 1)); }
bool bodyPossible(const BodyAsked& body) { return nemi_fdg_body_possible(value(body)); }
bool meshPossible(const float* points, size_t count, std::span<const int32_t> corners, float leastArea) {
    return nemi_fdg_body_mesh(rows<Point>(points, count), items(corners), leastArea);
}
bool pushedBody(const PushAsked& push, float* impulse) { return nemi_fdg_body_pushed(value(push), rows<Point>(impulse, 1)); }
std::vector<int> firstHits(std::span<const RayFound> hits) {
    const ThreadMemory memory;
    return copiedAs<int>(nemi_fdg_body_firsts(items(hits)));
}
Vec3 weatherForce(Vec3 wind, Vec3 pull, Vec3 own, Real mass, Real falls) {
    return value(pick<Real>(nemi_fdg_body_weather, nemi_fdg_body_weather_float)(value(wind), value(pull), value(own), value(mass), value(falls)));
}
double magnetLimit(double mass, double fastest, size_t others, double own) { return nemi_fdg_body_magnet_limit(mass, fastest, int64_t(others), own); }
BoxChanges boxChanges(std::span<const BoxWish> wanted, std::span<const BoxWish> held) {
    const ThreadMemory memory;
    BoxChanges out{false, std::vector<int>(wanted.size()), std::vector<uint8_t>(held.size())};
    out.valid = nemi_fdg_body_reconcile(items(wanted), items(held), items(std::span(out.order)), items(std::span(out.gone)));
    return out;
}

} // namespace nemi::fledge

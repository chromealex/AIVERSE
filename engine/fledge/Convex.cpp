#include "Convex.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {

// Corners lie one after another in memory.
std::span<const double> flat(std::span<const std::array<double, 3>> corners) {
    static_assert(sizeof(std::array<double, 3>) == 3 * sizeof(double));
    return {corners.empty() ? nullptr : corners[0].data(), corners.size() * 3};
}

} // namespace

ConvexPair convexPair(std::span<const std::array<double, 3>> a, std::span<const std::array<double, 3>> b, double tolerance,
                      double depthTolerance, int rounds) {
    ConvexPair out;
    if (a.size() > kMost / 3 || b.size() > kMost / 3) return out;
    const ThreadMemory memory;
    const auto found = nemi_fdg_convex(items(flat(a)), items(flat(b)), tolerance, depthTolerance, rounds);
    out.state = Convex(int(found.ptr[0]));
    const auto at = [&](int i) { return std::array<double, 3>{found.ptr[i], found.ptr[i + 1], found.ptr[i + 2]}; };
    if (out.state == Convex::Apart || out.state == Convex::Together) out.distance = found.ptr[1];
    if (out.state == Convex::Apart) {
        out.a = at(2);
        out.b = at(5);
    }
    if (out.state == Convex::Together) out.normal = at(2);
    return out;
}

} // namespace nemi::fledge

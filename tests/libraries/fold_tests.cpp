#include <aiverselib/mechanics/portals-rewind/Fold.h>
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <limits>

using namespace aiverse;
using namespace aiverse::lib::mechanics;

int main() {
    Portal a, b;
    a.id = b.link = 3;
    a.link = b.id = 8;
    a.center = {5_fx, 1_fx, 2_fx};
    b.center = {14_fx, 0_fx, 8_fx};
    b.normal = {1_fx, {}, {}};
    PortalSet portals{{a.id, a}, {b.id, b}};
    const Vec3 point{Real::fromRatio(1, 2), 1_fx, {}};
    auto mapped = mapFoldPoint(portals, 3, point);
    AIVERSE_TEST_CHECK(mapped && mapped->surface == 8);
    AIVERSE_TEST_CHECK(mapped->world.x == 14_fx && mapped->world.y == 1_fx);
    AIVERSE_TEST_CHECK(mapped->world.z == Real::fromRatio(17, 2));
    AIVERSE_TEST_CHECK(mapped->local.x == -point.x && mapped->local.y == point.y);
    auto verify = [&](Vec3 local) {
        const auto out = mapFoldPoint(portals, 3, local);
        AIVERSE_TEST_CHECK(out);
        const auto back = mapFoldPoint(portals, out->surface, out->local);
        AIVERSE_TEST_CHECK(back && back->surface == 3);
        AIVERSE_TEST_CHECK(policyBounded(back->local - local, Real{}));
        AIVERSE_TEST_CHECK(policyBounded(back->world - (a.center + fromPortalLocal(a, local)), Real{}));
        const auto crossing = portalTransformPoint(a, portals.at(8), back->world);
        AIVERSE_TEST_CHECK(policyBounded(out->world - crossing, fold::tolerance));
    };
    verify({});
    verify({-a.halfWidth, a.halfHeight, {}});
    verify(point);
    const auto eighth = Real::fromRatio(1, 8);
    portals.at(8).normal = {fxSinTurns(eighth), {}, fxCosTurns(eighth)};
    verify(point);
    portals.at(8) = b;
    AIVERSE_TEST_CHECK(!mapFoldPoint(portals, 9, point));
    AIVERSE_TEST_CHECK(!mapFoldPoint(portals, 3, {2_fx, {}, {}}));
    AIVERSE_TEST_CHECK(!mapFoldPoint(portals, 3, {{}, {}, 1_fx}));
    auto reject = [&](Portal invalid) {
        portals.at(8) = invalid;
        AIVERSE_TEST_CHECK(!mapFoldPoint(portals, 3, point));
        AIVERSE_TEST_CHECK(!mapFoldPoint(portals, 8, {}));
        portals.at(8) = b;
    };
    Portal bad = b;
    bad.link = 9; reject(bad);
    bad = b; bad.id = 1; reject(bad);
    bad = b; bad.up = bad.normal; reject(bad);
    bad = b; bad.normal = {}; reject(bad);
    bad = b; bad.halfWidth = {}; reject(bad);
    bad = b; bad.halfHeight = 1_fx; reject(bad);
    bad = b; bad.speedScale = 2_fx; reject(bad);
    bad = b; bad.open = false; reject(bad);
    bad = b; bad.center = a.center; reject(bad);
    bad = b; bad.center.y = kPolicyCoordLimit; reject(bad);
#if AIVERSE_NUMERIC_FLOAT
    bad = b; bad.normal.y = Real::fromDouble(std::numeric_limits<double>::quiet_NaN()); reject(bad);
#endif
    portals.erase(8);
    AIVERSE_TEST_CHECK(!mapFoldPoint(portals, 3, point));
    std::cout << "FOLD local and world round trips, corners, missing, closed and degenerate seams passed\n";
}

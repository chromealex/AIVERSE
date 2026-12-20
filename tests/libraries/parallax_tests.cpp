#include <aiverselib/mechanics/Parallax.h>
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <limits>

using namespace aiverse;
using namespace aiverse::lib::mechanics;

int main() {
    CarryableDef plank;
    plank.id = 7;
    plank.half = {2_fx, Real::fromRatio(1, 8), Real::fromRatio(1, 2)};
    const CarryObjectPose pose{7, {1_fx, 2_fx, 7_fx}};
    ParallaxView from;
    from.eye = {1_fx, 2_fx, 3_fx};
    auto to = from;
    to.yaw = Real::fromRatio(1, 4);
    const auto proposal = previewParallax(plank, pose, from, to, 12_fx);
    AIVERSE_TEST_CHECK(proposal && proposal->object == 7 && proposal->scale == 3_fx);
    AIVERSE_TEST_CHECK(proposal->half.x == 6_fx && proposal->center.x == 13_fx);
    AIVERSE_TEST_CHECK(fxAbs(proposal->center.z - 3_fx) < Real::fromRatio(1, 1000));
    AIVERSE_TEST_CHECK(plank.half.x == 2_fx && pose.position.z == 7_fx);
    const auto again = previewParallax(plank, pose, from, to, 12_fx);
    AIVERSE_TEST_CHECK(again && again->scale.bits() == proposal->scale.bits());
    to.verticalFov = Real::fromRatio(1, 6);
    auto narrow = previewParallax(plank, pose, from, to, 4_fx);
    // tan(30 degrees) / tan(45 degrees), allowing the Q16 turn quantisation.
    AIVERSE_TEST_CHECK(narrow && fxAbs(narrow->scale - Real::fromRatio(57735, 100000)) < Real::fromRatio(1, 1000));
    to = from;
    ParallaxLimits limits{1_fx, 8_fx, Real::fromRatio(1, 4), 2_fx};
    AIVERSE_TEST_CHECK(previewParallax(plank, pose, from, to, 1_fx, limits));
    AIVERSE_TEST_CHECK(previewParallax(plank, pose, from, to, 8_fx, limits));
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 9_fx, limits));
    limits.maxScale = 1_fx;
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 8_fx, limits));
    limits.minScale = 2_fx;
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 4_fx, limits));
    AIVERSE_TEST_CHECK(!previewParallax(plank, {8, pose.position}, from, to, 4_fx));
    AIVERSE_TEST_CHECK(!previewParallax(plank, {7, {}}, from, to, 4_fx));
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 0_fx));
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 1001_fx));
    to.eye.z = kPhysCoordLimit - 4_fx;
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 4_fx));
    to = from;
    to.verticalFov = Real::fromRatio(1, 2);
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 4_fx));
#if AIVERSE_NUMERIC_FLOAT
    to.verticalFov = Real::fromDouble(std::numeric_limits<double>::quiet_NaN());
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, to, 4_fx));
#endif
    plank.half.x = kPhysMaxExtent;
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, from, 8_fx));
    plank.half.z = 4_fx;
    AIVERSE_TEST_CHECK(!previewParallax(plank, pose, from, from, 4_fx));
    std::cout << "PARALLAX scale, turn, depth, bounds, clipping, repeatability passed\n";
}

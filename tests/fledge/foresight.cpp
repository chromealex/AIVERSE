// What a player's machine foresees in the world of the server (Foresight.h).
#include "engine/spatial/fledge/Foresight.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <limits>

using namespace nemi;
using fledge::Stand;
using fledge::Turned;

namespace {
bool near(float a, float b, float by = 1e-4f) { return std::abs(a - b) <= by; }

void bodies() {
    const Turned unit = fledge::unitTurn({0, 3, 0, 4});
    NEMI_TEST_CHECK(near(unit.y, .6f) && near(unit.w, .8f));
    NEMI_TEST_CHECK(fledge::unitTurn({0, 0, 0, 0}).w == 1);
    const Stand now{{1, 2, 3}, {}};
    const auto next = fledge::onward(now, {2, 0, 0}, {0, 1, 0}, .5f);
    NEMI_TEST_CHECK(next.at.x == 2 && next.at.y == 2 && near(next.turn.y, std::sin(.25f), .01f));
    NEMI_TEST_CHECK(near(fledge::turnSpeed(now.turn, next.turn, .5f).y, 1, .03f));
    NEMI_TEST_CHECK(fledge::turnSpeed(now.turn, next.turn, 0).y == 0);
    const auto box = fledge::bodyBulk(0, {2, 3, 6}, 10), ball = fledge::bodyBulk(1, {2, 0, 0}, 1);
    NEMI_TEST_CHECK(box.mass == 360 && box.extent == 3.5f && near(ball.mass, 33.51f, .01f) && ball.extent == 2);
    const auto shove = fledge::shoveFrom({0, 1, 0}, 0, 2, 1);
    NEMI_TEST_CHECK(shove.ahead.z == -1 && shove.centre.z == -2 && shove.centre.y == 1.5f && shove.way.y == .34f);
    NEMI_TEST_CHECK(near(fledge::liftAt({0, 0, 0}, {0, 4, 0}, 2, 60, 1.f / 60).y, 4) && fledge::liftAt({5, 0, 0}, {0, 4, 0}, 2, 0, 1).y == 0);
}

void others() {
    const auto ahead = fledge::guessedSteps({0, 0, -8}, 0, 4.5f, 8);
    NEMI_TEST_CHECK(ahead.run && ahead.ahead == 1 && near(ahead.right, 0));
    const auto still = fledge::guessedSteps({.1f, 0, 0}, 0, 4.5f, 8);
    NEMI_TEST_CHECK(!still.run && still.ahead == 0 && still.right == 0);
    NEMI_TEST_CHECK(near(fledge::guessedTurn(3.1f, -3.1f, 1), -.08319f)); // over the end of the circle
    NEMI_TEST_CHECK(fledge::guessedTurn(2, 0, 1) == .2f && fledge::guessedTurn(1, 0, 0) == 0 && fledge::guessedTurn(1, 0, 16) == 0);
}

void guesses() {
    const Stand none{}, before{{1, 0, 0}, {}}, now{{0, 0, 0}, {}};
    const auto slip = fledge::slipped(none, before, now);
    NEMI_TEST_CHECK(slip.wrong && slip.off.at.x == 1);
    NEMI_TEST_CHECK(fledge::slipFaded(slip.off, 50).at.x == .5f);
    NEMI_TEST_CHECK(fledge::slipped(none, {{9, 0, 0}, {}}, now).off.at.x == 0); // too far: it jumps
    NEMI_TEST_CHECK(fledge::slipped(none, {{std::numeric_limits<float>::quiet_NaN(), 0, 0}, {}}, now).off.at.x == 0);
    const auto close = fledge::bodySight({{5, 0, 0}, {}}, now, slip.off, {0, 0, 0}, 10);
    NEMI_TEST_CHECK(close.seen && close.stand.at.x == 1);
    const auto edge = fledge::bodySight({{5, 0, 0}, {}}, now, slip.off, {0, 0, 9.5f}, 10); // half of the server's place
    NEMI_TEST_CHECK(edge.seen && edge.stand.at.x == 3);
    NEMI_TEST_CHECK(!fledge::bodySight({{5, 0, 0}, {}}, now, slip.off, {0, 0, 10}, 10).seen);
}
} // namespace

int main() {
    bodies();
    others();
    guesses();
    std::puts("foresight: passed");
}

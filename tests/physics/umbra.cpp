#include "engine/mechanics/Umbra.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace aiverse;
using namespace aiverse::lib::mechanics::umbra;

static void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

template<class S> void testProjection() {
    const S one = S::fromInt(1);
    const S two = S::fromInt(2);
    BasicProjection<S> p;
    p.source = {{},two,{}};
    p.caster = {{{{},one,{}},{one,one,{}},{{},one,one}}};
    const BasicContour<S> expected{{{{},{}},{two,{}},{{},two}}};
    const auto server = project(p);
    check(server == expected, "known footprint");
    p.source.x = one;
    check(project(p)->at(0).x == -one, "source motion");
    p.source.x = {};
    p.receiverY = one;
    check(project(p)->at(1).x == one, "raised support");
    p.receiverY = {};
    p.caster[0].y = two;
    check(!project(p), "vertex at source");
    p.caster[0].y = -one;
    check(!project(p), "behind receiver");
    p.caster[0].y = S::fromRatio(31,16);
    check(!project(p), "excess magnification");
    p.caster[0].y = one;
    check(project(p) == server, "replay");
    p.caster[0] = p.caster[1];
    check(!project(p), "collapsed contour");
    p.source.y = {};
    check(!valid(p), "source on receiver");
}

int main() {
    testProjection<Fixed>();
    testProjection<FloatReal>();
    BasicProjection<Fixed> p;
    p.source.y = Fixed::fromRaw(INT64_MIN);
    check(!project(p), "extreme value");
    BasicProjection<FloatReal> q;
    q.source.y = FloatReal::fromDouble(std::numeric_limits<double>::quiet_NaN());
    check(!project(q), "nonfinite source");
    std::cout << "UMBRA headless projection and replay passed in both modes\n";
}

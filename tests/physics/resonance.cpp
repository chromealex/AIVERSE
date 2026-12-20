#include "engine/mechanics/Resonance.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace aiverse;
using namespace aiverse::lib::mechanics::resonance;

static void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

template<class S> void testEnvelope() {
    const S one = S::fromInt(1);
    const BasicDrive<S> on{S::fromInt(80),one};
    const BasicDrive<S> off{};
    BasicResonator<S> body{on.frequencyHz,S::fromInt(5),S::fromRatio(1,4),S::fromRatio(3,4)};
    const BasicDrive<S> outside{S::fromInt(130),one};
    S level{}, detuned{};
    int edges = 0;
    for (int tick = 0; tick < 64; ++tick) {
        const auto next = advance(on,body,level);
        const auto weak = advance(outside,body,detuned);
        check(next.level >= level && next.level <= one, "bounded rise");
        check(!weak.crossed && weak.level < S::fromRatio(1,100), "off-band isolation");
        if (next.crossed) ++edges;
        level = next.level;
        detuned = weak.level;
    }
    check(level == one && edges == 1, "saturated receiver triggers once");
    const auto saved = level;
    for (int tick = 0; tick < 64; ++tick) {
        const auto next = advance(off,body,level);
        check(!next.crossed && next.level >= S{} && next.level <= level, "ring down");
        level = next.level;
    }
    check(level == S{}, "rest");
    check(advance(off,body,saved).level == body.threshold, "resume from snapshot");
    body.damping = one;
    check(advance(on,body,level).crossed, "rearmed after release");
    for (int hz : {75,85}) {
        const BasicDrive<S> half{S::fromInt(hz),one};
        check(advance(half,body,level).level == S::fromRatio(1,2), "symmetric half-width");
    }
    body.halfWidthHz = {};
    check(!valid(on,body,saved) && advance(on,body,saved).level == saved, "bad width");
    body.halfWidthHz = S::fromInt(20000);
    body.naturalHz = S::fromInt(20000);
    check(advance(off,body,saved).level == S{}, "maximum detuning");
    body.damping = {};
    check(!valid(on,body,saved), "no damping");
}

int main() {
    testEnvelope<Fixed>();
    testEnvelope<FloatReal>();
    const FloatReal nan = FloatReal::fromDouble(std::numeric_limits<double>::quiet_NaN());
    check(!valid(BasicDrive<FloatReal>{nan,{}}, BasicResonator<FloatReal>{}, FloatReal{}), "NaN drive");
    std::cout << "RESONANCE rise, detuning, threshold and decay passed in both modes\n";
}

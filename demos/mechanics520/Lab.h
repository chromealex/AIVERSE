#pragma once
#include "demos/shared/Shapes.h"
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <string>

namespace lab {
using namespace nemi;
struct Text {
    const char* ru;
    const char* en;
    const char* get(bool russian) const { return russian ? ru : en; }
};
// What a scene shows: solids in metres around the middle of a paved place. demos/shared/fledge makes them, main.cpp draws them.
struct Set : demo::Shapes {
    double seconds = 0;
};
struct Exhibit {
    const char* id;
    Text title, hint, primary, secondary;
    void (*setup)(Simulation&);
    void (*act)(Simulation&, int); // 0 primary, 1 secondary. Only a validated live command calls this.
    std::string (*status)(const World&, bool ru);
    void (*draw)(const World&, Set&);
};
inline float num(Real v) { return float(v.toDouble()); }
extern const Exhibit chronos, nexus, polaris, palimpsest, oath, resonance, parallax, forensics, umbra, fold, glyph;
} // namespace lab

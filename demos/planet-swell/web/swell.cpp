#include "engine/world/nereid/NereidSphereSwell.h"
#include "engine/render/NereidWaveShaders.h"
#include <emscripten/emscripten.h>
using namespace aiverse;
namespace nw = aiverse::lib::nereid;
extern "C" EMSCRIPTEN_KEEPALIVE const char* swell_source() {
    return AIVERSE_NEREID_SWELL("vec3","vec4");
}
extern "C" EMSCRIPTEN_KEEPALIVE const float* swell_frame(int tick, int cm) {
    nw::WaterSphereWavesComponent w;
    w.amplitude = Fixed::fromRatio(cm, 100);
    w.period = 6_fx;
    w.cycles = 5_fx;
    const auto time = Fixed::fromRatio(tick, 60);
    const auto k = nw::sphereSwellFrame(w, time);
    const Fixed h = nw::sphereWaveOffset(&w, Vec3{{},1_fx,{}}, time);
    static float values[6];
    values[0]=k.x; values[1]=k.y; values[2]=k.z;
    values[3]=k.phase; values[4]=k.amplitude; values[5]=float(h.toDouble());
    return values;
}

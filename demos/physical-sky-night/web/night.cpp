#include "engine/render/PhysicalSky.h"
#include "engine/render/PhysicalSkyShaders.h"
#include <emscripten/emscripten.h>

using namespace aiverse::render;

extern "C" EMSCRIPTEN_KEEPALIVE const char* night_source() {
    return physicalsky::helpers;
}

extern "C" EMSCRIPTEN_KEEPALIVE const float* night_frame(float phase, float latitude) {
    PhysicalSkySettings s;
    s.moonPhase=phase;
    s.latitude=latitude;
    s.starRotation=90;
    const auto sky=evaluatePhysicalSkyCelestial(s,normalize(float3{.2f,-.45f,-1.f}));
    static std::array<float,14> out;
    out={sky.axisX.x,sky.axisX.y,sky.axisX.z,sky.axisY.x,sky.axisY.y,sky.axisY.z,
         sky.pole.x,sky.pole.y,sky.pole.z,sky.moonDir.x,sky.moonDir.y,sky.moonDir.z,
         sky.moonRadius,sky.moonIllumination};
    return out.data();
}

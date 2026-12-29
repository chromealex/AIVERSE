#include "engine/render/MacroAnalytic.h"
#include "engine/render/shaders/generated/macro_chart.h"
#include <emscripten/emscripten.h>
#include <string>

namespace macro = nemi::render::macro;
namespace chart = nemi::render::macro_chart;

// The rays through the grains and the numbers of a material are those of the models. The page gives them a flat piece of it.
static const char* whole(const char* text, std::string& kept) {
    if (kept.empty()) kept = std::string("#version 300 es\nprecision highp float;precision highp int;\n") + text;
    return kept.c_str();
}
extern "C" EMSCRIPTEN_KEEPALIVE const char* material_vertex_shader() {
    static std::string kept;
    return whole(chart::kVertex, kept);
}
extern "C" EMSCRIPTEN_KEEPALIVE const char* material_shader() {
    static std::string kept;
    return whole(chart::kFragment, kept);
}

extern "C" EMSCRIPTEN_KEEPALIVE const macro::AnalyticGpuParams* material_params(int index) {
    constexpr macro::MicrostructurePreset presets[] = {macro::MicrostructurePreset::Sand,
        macro::MicrostructurePreset::Snowflakes,macro::MicrostructurePreset::PorousStone};
    if(index<0||index>=3)return nullptr;
    static macro::AnalyticGpuParams params;
    const auto material=macro::microstructurePreset(presets[index]);
    return macro::packAnalyticGpu(material,{0,0,1},true,false,params)?&params:nullptr;
}

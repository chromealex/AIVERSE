#include "engine/render/MacroAnalyticShaders.h"
#include <emscripten/emscripten.h>

namespace macro = aiverse::render::macro;

// Both the ray kernel and the packed material parameters are shared with the
// native model renderer. The browser host supplies a flat metric test chart.
extern "C" EMSCRIPTEN_KEEPALIVE const char* material_shader() {
    static const std::string source = std::string(
        "#version 300 es\nprecision highp float;precision highp int;\n") +
        macro::kAppearanceGlsl + macro::kAnalyticGlsl + R"GLSL(
uniform vec2 viewport;
uniform float spanMetres, sunAngle;
uniform bool showRelief;
uniform highp sampler2D support;
uniform vec3 pigment;
uniform vec4 grain, shape, viewData, pigmentData;
out vec4 colour;
void main(){
    vec2 xy=(gl_FragCoord.xy-viewport*0.5)*spanMetres/viewport.x;
    vec3 position=vec3(xy,0), normal=vec3(0,0,1);
    vec2 uv=xy/macro_metric.xy+0.5;
    vec2 ux=dFdx(uv), uy=dFdy(uv);
    vec3 dx=dFdx(position),dy=dFdy(position);
    vec3 light=normalize(vec3(cos(sunAngle),sin(sunAngle),0.55));
    float visibility=1.0;
    gl_FragDepth=0.5;
    if(showRelief){
        mat4 clip=mat4(1);clip[2][2]=-100.0;
        MacroRayHit hit=macroTraceGrains(position,normal,uv,dx,dy,ux,uy,
            viewData.xyz,true,0.5,clip,macro_metric,macro_keys,grain,shape,viewData,
            light,pigmentData.z,support,vec2(0));
        if(hit.hit){normal=hit.normal;uv=hit.uv;gl_FragDepth=hit.depth;}
        visibility=hit.sunVisibility;
    }
    vec3 base=macroRefineAlbedo(pigment,uv,ux,uy,macro_metric,macro_detail,macro_keys);
    float diffuse=max(dot(normal,light),0.0)*visibility;
    vec3 linear=base*(0.23+1.35*diffuse);
    colour=vec4(pow(linear/(1.0+linear),vec3(1.0/2.2)),1);
}
)GLSL";
    return source.c_str();
}

extern "C" EMSCRIPTEN_KEEPALIVE const macro::AnalyticGpuParams* material_params(int index) {
    constexpr macro::MicrostructurePreset presets[] = {macro::MicrostructurePreset::Sand,
        macro::MicrostructurePreset::Snowflakes,macro::MicrostructurePreset::PorousStone};
    if(index<0||index>=3)return nullptr;
    static macro::AnalyticGpuParams params;
    const auto material=macro::microstructurePreset(presets[index]);
    return macro::packAnalyticGpu(material,{0,0,1},true,false,params)?&params:nullptr;
}

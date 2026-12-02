#include "engine/render/Subsurface.h"
#include "engine/render/SubsurfaceShaders.h"

#include <fstream>
#include <iomanip>
#include <iostream>

int main(int argc, char** argv) {
    using namespace aiverse::render;
    if (argc != 3) return 1;
    Subsurface material;
    if (!applySubsurfaceJson(material, aiverse::Json::parseFile(argv[1]))) return 1;
    const auto rows = gpuPackSubsurface(material, 1);
    std::ofstream out(argv[2]);
    out << "#version 300 es\nprecision highp float;\n" << AIVERSE_GLSL_SUBSURFACE_CORE
        << "\nconst AiverseSss sss = AiverseSss(" << std::fixed << std::setprecision(9);
    for (int i = 0; i < 5; ++i) {
        const auto& row = rows.v[i];
        if (i) out << ",";
        out << "vec4(" << row[0] << "," << row[1] << "," << row[2] << "," << row[3] << ")";
    }
    out << R"GLSL();
uniform sampler2D pigment;
uniform sampler2D normals;
uniform sampler2D thicknessMap;
uniform float angle;
uniform bool enabled;
uniform vec2 chartScale;
in vec2 pos;
out vec4 fragColor;
void main(){
    vec2 uv=pos*chartScale+0.5;
    if(any(lessThan(uv,vec2(0)))||any(greaterThan(uv,vec2(1)))) discard;
    vec4 leaf=texture(pigment,uv);
    if(leaf.a<0.5) discard;
    vec3 n=normalize(texture(normals,uv).xyz*2.0-1.0);
    vec3 L=vec3(sin(angle),0.0,cos(angle)), V=vec3(0,0,1);
    vec3 sun=vec3(1.0,.95,.85)*2.8;
    float ndv=max(dot(n,V),0.0001),ndl=max(dot(n,L),0.0),backNdl=max(-dot(n,L),0.0),sh=1.0;
    float thin=enabled?aiverseSssThin(sss,0.0):0.0;
    float sss_thickness=texture(thicknessMap,uv).r;
    vec4 m_sss4=sss.c4,m_sss2=sss.c2;
    vec3 direct=sun*ndl;
)GLSL" << subsurface::kGlslDirectNew << R"GLSL(
    vec3 scatter=enabled?aiverseSssSunScatter(sss,n,L,ndl,sh,aiverseSssBack(sss,n,L),vec3(1),sss_through):vec3(0);
    vec3 col=pow(leaf.rgb,vec3(2.2))*(vec3(.16)+direct+sun*sss.c0.rgb*scatter);
    fragColor=vec4(pow(clamp(col,0.0,1.0),vec3(1.0/2.2)),1);
}
)GLSL";
    return out.good() ? 0 : 1;
}

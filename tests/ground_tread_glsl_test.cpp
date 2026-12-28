// The vertex GLSL of trodden plants (engine/render/GroundTread.h) compiles in the renderer's SG_VERTEX context on GL 3.3,
// ES 3.00 and 4.50. Its result is compared with TreadField::bend() on frames, not here.
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/render/GroundTread.h"
#include <cstdio>
static bool compile(const char* label, const std::string& src, int version, EProfile profile) {
    glslang::TShader sh(EShLangVertex);
    const char* s = src.c_str();
    sh.setStrings(&s, 1);
    const bool ok = sh.parse(GetDefaultResources(), version, profile, false, true, EShMsgDefault);
    std::printf("%s: %s\n%s", label, ok ? "OK" : "FAILED", ok ? "" : sh.getInfoLog());
    return ok;
}
int main() {
    glslang::InitializeProcess();
    const auto& g = nemi::render::treadGraph();
    const std::string body = std::string(R"(
uniform sampler2D tex13;
layout(location = 0) in vec3 a_pos;
layout(location = 2) in vec2 a_uv;
struct Inst { mat4 model; vec4 anim; };
uniform U1 { Inst u_inst[1]; };
#define I u_inst[0]
void main() {
  vec4 p = vec4(a_pos, 1.0);
  {
  vec2 sg_uv0 = a_uv; vec4 sg_anim = I.anim;
  vec3 sg_object=p.xyz, sg_world=(I.model*p).xyz;
  vec3 sg_c0=I.model[0].xyz,sg_c1=I.model[1].xyz,sg_c2=I.model[2].xyz;
#define SG_TEXEL0(x,y) texelFetch(tex13,ivec2(x,y),0)
)") + g->vertexGlsl + "\n  p.xyz += " + g->outputs.at("vertexOffset") + ".xyz;\n  }\n  gl_Position = I.model * p;\n}\n";
    bool ok = compile("GLSL 330 core", "#version 330 core\n" + body, 330, ECoreProfile);
    ok = compile("GLSL ES 300", "#version 300 es\nprecision highp float;\nprecision highp int;\n" + body, 300, EEsProfile) && ok;
    ok = compile("GLSL 450", "#version 450\n" + body, 450, ECoreProfile) && ok;
    for (const auto* s : {&g->vertexGlsl, &g->vertexMsl})
        if (s->find('%') != std::string::npos) { std::puts("unreplaced word"); ok = false; }
    if (g->vertexMsl.find("vec") != std::string::npos) { std::puts("GLSL type in MSL"); ok = false; }
    glslang::FinalizeProcess();
    return ok ? 0 : 1;
}

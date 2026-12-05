// Compiles the shared light GLSL (AIVERSE_GLSL_LIGHTS: static light grid, baked cube shadows with
// normal offset, seam-continued tent and B-spline PCF, interior volumes) with the vendored glslang front end as GL 3.3, GLSL ES 3.00
// and Vulkan-style 4.50 fragment shaders. MSL twin (AIVERSE_MSL_LIGHTS) needs the Metal compiler (Mac).
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/render/LightShaders.h"
#include <cstdio>
#include <string>
static bool compile(const char* label, const std::string& src, int version, EProfile profile) {
    glslang::TShader sh(EShLangFragment);
    const char* s = src.c_str();
    sh.setStrings(&s, 1);
    const bool ok = sh.parse(GetDefaultResources(), version, profile, false, true, EShMsgDefault);
    std::printf("%s: %s\n%s", label, ok ? "OK" : "FAILED", ok ? "" : sh.getInfoLog());
    return ok;
}
int main() {
    glslang::InitializeProcess();
    const std::string body = std::string(AIVERSE_GLSL_LIGHTS) + R"(
in vec3 v_wpos; in vec3 v_nrm;
out vec4 o_color;
void main() {
  vec3 n = normalize(v_nrm), V = normalize(-v_wpos);
  vec3 dd, ds; float ambient;
  gridLight(v_wpos, n, V, 0.4, dd, ds, ambient, 1.0);
  float hard = gridVisibility(1, v_wpos, n, 0.5, 1);
  float smoothPcf = gridVisibility(1, v_wpos, n, 0.5, 6);      // 6x6 B-spline PCF
  vec3 pd, ps; float interior;
  dynLight(v_wpos, n, V, 0.4, pd, ps, interior, 1.0);          // interior volumes (interiorSky)
  o_color = vec4(dd + ds + pd + ps + vec3(hard * smoothPcf * ambient * interior * interiorSky(v_wpos, n)), 1.0);
}
)";
    bool ok = compile("GLSL 330 core", "#version 330 core\n" + body, 330, ECoreProfile);
    ok = compile("GLSL ES 300", "#version 300 es\nprecision highp float;\nprecision highp int;\n" + body, 300, EEsProfile) && ok;
    ok = compile("Vulkan-style GLSL 450", "#version 450\n" + body, 450, ECoreProfile) && ok;
    // The GLES client build: the static light grid body is compiled out (GameClient.cpp).
    ok = compile("GLSL ES 300, AIVERSE_NO_LIGHT_GRID", "#version 300 es\nprecision highp float;\nprecision highp int;\n#define AIVERSE_NO_LIGHT_GRID 1\n" + body, 300, EEsProfile) && ok;
    glslang::FinalizeProcess();
    return ok ? 0 : 1;
}

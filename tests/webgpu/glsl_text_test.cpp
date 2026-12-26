// CPU test of the GLSL text translation shared by the Vulkan and WebGPU backends (engine/gfx/vulkan/VkGlslText.h).
#include "engine/gfx/vulkan/VkGlslText.h"

#include <cstdio>
#include <string>

using aiverse::gfx::vk::scaleUByte4Inputs;
using aiverse::gfx::vk::translateGlsl;

static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++g_fail; } } while (0)

static bool has(const std::string& s, const char* what) { return s.find(what) != std::string::npos; }
static int count(const std::string& s, const std::string& what) {
    int n = 0;
    for (size_t p = s.find(what); p != std::string::npos; p = s.find(what, p + what.size())) ++n;
    return n;
}

int main() {
    // Every name of a sampler list gets the binding of its own slot, with the precision of the list.
    uint32_t shadows = 0;
    const std::string list = translateGlsl("uniform highp sampler2D tex2, tex4 ,tex11;\nuniform lowp sampler2DShadow tex5,tex6;\nvoid main() {}\n", false, false, &shadows);
    CHECK(count(list, "uniform highp sampler2D") == 3 && count(list, "uniform lowp sampler2DShadow") == 2);
    for (const char* b : {"binding = 10) uniform highp sampler2D tex2", "binding = 12) uniform highp sampler2D  tex4", "binding = 19) uniform highp sampler2D tex11",
                          "binding = 13) uniform lowp sampler2DShadow tex5", "binding = 14) uniform lowp sampler2DShadow tex6"})
        CHECK(has(list, b));
    CHECK(shadows == ((1u << 5) | (1u << 6)));
    // The text around a list, and a declaration of one name, stay as they were: the text is the key of the WGSL pack.
    CHECK(has(list, ";\nvoid main() {}\n"));
    CHECK(has(translateGlsl("uniform sampler2D tex3;\nvec2 f(vec2 a, vec2 b);\n", false, false), "layout(set = 0, binding = 11) uniform sampler2D tex3;\nvec2 f(vec2 a, vec2 b);\n"));
    // One main() per preprocessor branch: all are renamed and one new main() calls the branch that is compiled.
    const char* two = "#ifdef A\nvoid main() { gl_Position=vec4(0); }\n#else\nvoid main ( ) { gl_Position=vec4(1); }\n#endif\nint mainly;\n";
    const std::string vert = translateGlsl(two, true, false);
    CHECK(count(vert, "void aiverse_user_main") == 2 && count(vert, "void main") == 1 && has(vert, "int mainly;"));
    const std::string scaled = scaleUByte4Inputs(std::string("layout(location = 1) in vec4 aBone;\n") + two, 1u << 1);
    CHECK(count(scaled, "void aiverse_ub4_main") == 2 && count(scaled, "void main") == 1);
    if (!g_fail) std::puts("glsl_text_test: ok");
    return g_fail ? 1 : 0;
}

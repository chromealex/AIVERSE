// Shader text for Vulkan and WebGPU (engine/gfx/vulkan/VkGlslText.h). The recorded result is that of the C++ that the Fledge code took
// the place of. The packs of the WebGPU backend are found by the hash of this text, so it may not change by one byte.
#include "engine/gfx/vulkan/VkGlslText.h"
#include <cinttypes>
#include <cstdio>
using namespace nemi::gfx::vk;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static const char* const kPieces[] = {
    "uniform ", "uniform", " sampler2D ", " sampler2DShadow ", "highp ", " mediump ", "lowp", "tex", "tex3", "tex31", "tex32", "tex7, tex9", ",", ";",
    "U0", "U7", "U9", " Scene ", " { vec4 a; };", "{", "}", ")", "layout", "layout(std140) uniform U2 {", "layout(binding = 3, std430)",
    "layout(set=1)", "layout( location = 1 ) in vec4 bone;", "layout(location=4)in vec4 w ;", "layout(location = 2) in vec3 n;", "void main() {",
    "void main ( ) {}", "main", "void", "int mainly;", "gl_VertexID", "gl_InstanceID", "xgl_VertexID", "\n", "\n#ifdef A\n", "#endif\n", " ", "\t",
    "//", "/*", "*/", "/", "*", "image2D", "0", "a", "\r", "\v", "std140", "in", "vec4", "location=", "location = 03", "-1", "\xd0\x90"};

int main() {
    uint64_t hash = 0;
    int moved = 0;
    const auto add = [&](const std::string& text) { hash = hash * 31 + glslTextHash(text); };
    for (int round = 0; round < 20000; ++round) {
        std::string body;
        for (uint64_t left = next() % 40; left > 0; --left) body += kPieces[next() % (sizeof(kPieces) / sizeof(*kPieces))];
        if (body.find("uniform U2 {)") != std::string::npos) continue; // brackets around a declaration: the C++ repeated a piece of the text
        uint32_t shadow = 0;
        add(translateGlsl(body, round & 1, round & 2, &shadow));
        hash = hash * 31 + shadow;
        const std::string scaled = scaleUByte4Inputs(body, uint32_t(next()));
        moved += scaled != body;
        add(scaled);
    }
    const uint64_t expected = 0x5a58e1cd2b321716;
    if (hash != expected || moved < 10000) {
        std::fprintf(stderr, "FAIL: %016" PRIx64 ", %d changed\n", hash, moved);
        return 1;
    }
    std::puts("glsl text: ok");
    return 0;
}

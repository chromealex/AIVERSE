// The program nemi_glsl_webgpu_spv, of computers that build games; what it does is in fledge/nemi_shader_tool_fdg.fdg.
#include "tools/webgpu/fledge/generated/nemi_shader_tool_fdg.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#ifdef NEMI_FLEDGE_DLL
#include "engine/gfx/fledge/GlslangHost.h"
#include <glslang/Include/glslang_c_interface.h>
#include <glslang/Public/resource_limits_c.h>
#endif

int main(int argc, char** argv) {
#ifdef NEMI_FLEDGE_DLL
#define NEMI_X(result, name, parameters, arguments) reinterpret_cast<result(*) parameters>(&glslang_##name),
#define NEMI_V(name, parameters, arguments) reinterpret_cast<void(*) parameters>(&glslang_##name),
    static const nemi_glslang_host table = {NEMI_GLSLANG_HOST(NEMI_X, NEMI_V)};
    nemi_glslang_bind(&table);
#endif
    std::vector<fl_str> args;
    for (int i = 1; i < argc; ++i) args.push_back({argv[i], int64_t(std::strlen(argv[i]))});
    const fl_fn_str__void note{[](void*, fl_str s) { std::fwrite(s.ptr, 1, size_t(s.len), stderr); }, nullptr};
    return nemi_shader_tool({argv[0], int64_t(std::strlen(argv[0]))}, {args.data(), int64_t(args.size())}, std::getenv("NEMI_WEBGPU_RAW") != nullptr, note);
}

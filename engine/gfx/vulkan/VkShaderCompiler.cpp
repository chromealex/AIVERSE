// The compiler of shaders for C++. Its work is Fledge code (engine/gfx/fledge/vulkan/shaders.fdg).
#include "VkShaderCompiler.h"

#if INTPTR_MAX == INT64_MAX   // as the device
#include "engine/gfx/fledge/Arguments.h"
#include "engine/gfx/fledge/CallerMemory.h"
#include <cstdio>
#include <cstdlib>
#include <thread>
#ifdef NEMI_FLEDGE_DLL
#include "engine/gfx/fledge/GlslangHost.h"
#include <glslang/Include/glslang_c_interface.h>
#include <glslang/Public/resource_limits_c.h>
#endif
#ifndef ENABLE_OPT
#define ENABLE_OPT 0
#endif

namespace nemi::gfx::vk {
namespace {

using Answer = Row<6>;   // ROW_* of shaders.fdg

fl_str text(const std::string& s) { return {s.data(), int64_t(s.size())}; }

void* translated(void*, fl_str body, bool vertex, bool linear, void* shadow) {
    thread_local std::string kept[2];
    uint32_t slots = 0;
    kept[vertex] = translateGlsl({body.ptr, size_t(body.len)}, vertex, linear, &slots);
    *static_cast<int64_t*>(shadow) |= slots;
    return kept[vertex].data();
}

#ifdef NEMI_FLEDGE_DLL
void bindGlslang() {
#define NEMI_X(result, name, parameters, arguments) reinterpret_cast<result(*) parameters>(&glslang_##name),
#define NEMI_V(name, parameters, arguments) reinterpret_cast<void(*) parameters>(&glslang_##name),
    static const nemi_glslang_host table = {NEMI_GLSLANG_HOST(NEMI_X, NEMI_V)};
#undef NEMI_X
#undef NEMI_V
    nemi_glslang_bind(&table);
}
#else
void bindGlslang() {}
#endif

void say(void*, fl_str line) { std::fprintf(stderr, "%.*s\n", int(line.len), line.ptr); }

int64_t call(ShaderOp op, const std::string& a, const std::string& b, Answer& row) {
    // Made by a thread that never gives its memory back, as the function is there until the program ends.
    static const auto compiler = [] {
        bindGlslang();
        const int cores = int(std::thread::hardware_concurrency());
        fl_fn_ShaderOp_str_str_ptr__long made{};
        std::thread([&] {
            made = nemi_gfx_fdg_shaders({translated, nullptr}, {say, nullptr}, cores - 1, ENABLE_OPT != 0);
            nemi_gfx_fdg_keep();
        }).join();
        return made;
    }();
    const CallerMemory memory;
    return compiler.fn ? compiler.fn(compiler.ctx, op, text(a), text(b), row.data()) : 0;
}

std::string message(const Answer& row) {
    char* why = reinterpret_cast<char*>(intptr_t(row[5]));
    if (!why) return "the shader compiler failed";
    std::string out = why;
    std::free(why);
    return out;
}

bool compute(int64_t kind, const std::string& glsl, std::vector<uint32_t>& spirv, std::string& error) {
    Answer row(kind);
    if (!call(ShaderOp_COMPUTE, glsl, {}, row)) { error = message(row); return false; }
    uint32_t* words = reinterpret_cast<uint32_t*>(intptr_t(row[0]));
    spirv.assign(words, words + row[1] / 4);
    std::free(words);
    return true;
}

} // namespace

std::string shaderTranslatorBuildId() {
    const uint64_t h = glslTextHash(__DATE__ " " __TIME__);
    char out[20];
    std::snprintf(out, sizeof out, "%016llx", static_cast<unsigned long long>(h));
    return out;
}

void setShaderCacheDir(const std::string& dir) {
    Answer row;
    call(ShaderOp_FOLDER, dir, {}, row);
}

bool compileProgram(const std::string& vertex, const std::string& fragment, bool linearTarget, SpirvProgram& out) {
    Answer row(linearTarget);
    out = {};
    if (!call(ShaderOp_PROGRAM, vertex, fragment, row)) { out.error = message(row); return false; }
    const auto words = [&](size_t at) {
        return std::span(reinterpret_cast<const uint32_t*>(intptr_t(row[at])), size_t(row[at + 1]) / 4);
    };
    out.vertex = words(0);
    out.fragment = words(2);
    out.shadowSlots = uint32_t(row[4]);
    return true;
}

bool compileComputeProgram(const std::string& body, std::vector<uint32_t>& spirv, std::string& error) {
    spirv.clear();
    error.clear();
    return compute(1, body, spirv, error);
}

bool compileRayQueryComputeProgram(const std::string& body, std::vector<uint32_t>& spirv, std::string& error) {
    spirv.clear();
    error.clear();
    return compute(2, body, spirv, error);
}

bool compileComputeProgram(const std::string& source, std::vector<uint32_t>& spirv, std::string* error) {
    std::string own;
    if (error) error->clear();
    return compute(0, source, spirv, error ? *error : own);
}

} // namespace nemi::gfx::vk

#else

namespace nemi::gfx::vk {
namespace {
constexpr const char* kNo = "Vulkan: needs a 64-bit program";
}

std::string shaderTranslatorBuildId() { return {}; }
void setShaderCacheDir(const std::string&) {}
bool compileProgram(const std::string&, const std::string&, bool, SpirvProgram& out) { out = {}; out.error = kNo; return false; }
bool compileComputeProgram(const std::string&, std::vector<uint32_t>&, std::string& error) { error = kNo; return false; }
bool compileRayQueryComputeProgram(const std::string&, std::vector<uint32_t>&, std::string& error) { error = kNo; return false; }
bool compileComputeProgram(const std::string&, std::vector<uint32_t>&, std::string* error) {
    if (error) *error = kNo;
    return false;
}

} // namespace nemi::gfx::vk

#endif

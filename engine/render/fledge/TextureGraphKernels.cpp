// Shaders of single places of texture graphs (engine/fledge/texture_shaders.fdg), without the graphs.
#include "engine/fledge/Call.h"
#include "engine/render/graph/TextureGraphKernelSource.h"
#include "engine/render/shaders/generated/macro_morph.h"
#include "engine/render/shaders/generated/texture_formula.h"
#include "engine/render/shaders/generated/texture_patterns.h"
#include <stdexcept>

namespace nemi::render::texture_graph::gpu {
using namespace nemi::fledge::detail;
namespace {

// The functions of engine/render/shaders that a shader calls stand in its text as lines like these.
std::string withFunctions(std::string s, const char* morph, const char* patterns, const char* formula) {
    const std::pair<std::string_view, const char*> lines[] = {{"//use macro_morph\n", morph}, {"//use texture_patterns\n", patterns}, {"//use texture_formula\n", formula}};
    for (const auto& [line, with] : lines)
        if (const size_t at = s.find(line); at != std::string::npos) s.replace(at, line.size(), with);
    return s;
}

Source sourceOf(int32_t failed, const fl_arr_str& out) {
    if (failed) throw std::invalid_argument(nemi_fdg_error());
    return {metalSource(text(out.ptr[0])), {}, glslSource(text(out.ptr[1]))};
}

Source pack(int form, int n, size_t rowTexels) {
    const ThreadMemory memory;
    fl_arr_str out{};
    const int32_t failed = nemi_fdg_texture_shader_pack(form, n, int32_t(rowTexels), &out);
    return sourceOf(failed, out);
}

} // namespace

std::string metalSource(std::string s) { return withFunctions(std::move(s), macro_morph::kMetal, texture_patterns::kMetal, texture_formula::kMetal); }
std::string glslSource(std::string s) { return withFunctions(std::move(s), macro_morph::kGlsl, texture_patterns::kGlsl, texture_formula::kGlsl); }

Source materializedKernel(KernelValue output, const std::vector<KernelValue>& inputs, int n, const std::string& body, const std::string& common, bool imageSource) {
    std::vector<int32_t> forms;
    for (const KernelValue v : inputs) forms.push_back(int32_t(v));
    const ThreadMemory memory;
    fl_arr_str out{};
    const int32_t failed = nemi_fdg_texture_shader_kernel(int32_t(output), items(std::span(forms)), n, given(body), given(common), imageSource, &out);
    return sourceOf(failed, out);
}

Source packMaterializedKernelAt(KernelValue input, int n, size_t rowTexels, bool radiancePreview) {
    if (input == KernelValue::PackedBytes) throw std::invalid_argument("already packed");
    return pack(radiancePreview ? 2 : int(input), n, rowTexels);
}

Source packRadianceFloatKernel(int n) { return pack(3, n, 0); }

TextureTransferPack packRadianceTextureKernel(int n, size_t bpp) {
    if (n < 8 || n > 1024 || (bpp != 8 && bpp != 16)) throw std::invalid_argument("invalid HDR texture transfer layout");
    const auto layout = gfx::rgbaCopyLayout(n, n, bpp);
    return {pack(bpp == 16 ? 3 : 4, n, layout.rowPitchBytes / bpp), {n, n, 0, layout.rowPitchBytes, false, bpp}, layout.bytes};
}

TextureTransferPack packMaterializedTextureKernel(KernelValue input, int n) {
    if (n < 8 || n > 1024) throw std::invalid_argument("invalid texture transfer extent");
    const auto layout = gfx::rgba8CopyLayout(n, n);
    return {packMaterializedKernelAt(input, n, layout.rowPitchBytes / 4), {n, n, 0, layout.rowPitchBytes}, layout.bytes};
}

} // namespace nemi::render::texture_graph::gpu

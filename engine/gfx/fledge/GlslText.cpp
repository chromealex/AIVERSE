#include "engine/gfx/ColorSpace.h"
#include "engine/gfx/GlesComputeSource.h"
#include "engine/gfx/vulkan/VkGlslText.h"
#include "engine/fledge/Call.h"

namespace nemi::gfx::vk {
using namespace fledge::detail;

std::string translateGlsl(const std::string& body, bool vertex, bool linearTarget, uint32_t* shadowSlots) {
    const std::string head = colorShaderPrefix(false, linearTarget);
    int64_t shadow = 0;
    const ThreadMemory memory;
    std::string out = text(nemi_fdg_glsl_translated(given(body), given(head), vertex, {&shadow, 1}));
    if (shadowSlots) *shadowSlots |= uint32_t(shadow);
    return out;
}

std::string scaleUByte4Inputs(const std::string& vertexBody, uint32_t locations) {
    if (!locations) return vertexBody;
    const ThreadMemory memory;
    return text(nemi_fdg_glsl_scaled_bytes(given(vertexBody), locations));
}

uint64_t glslTextHash(const std::string& glsl) {
    return nemi_fdg_glsl_hash({reinterpret_cast<uint8_t*>(const_cast<char*>(glsl.data())), int64_t(glsl.size())});
}

} // namespace nemi::gfx::vk

std::string nemi::gfx::makeGlesComputeSource(std::string_view source, bool mixed, uint32_t buffers, uint32_t sampled, bool rgba16fOutput) {
    using namespace nemi::fledge::detail;
    const ThreadMemory memory;
    return text(nemi_fdg_gles_compute(given(source), mixed, int(buffers), int(sampled), rgba16fOutput));
}

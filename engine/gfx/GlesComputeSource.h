#pragma once
#include <cstdint>
#include <string>
#include <string_view>

namespace nemi::gfx {
// A compute shader of the engine for GLES 3.1, in Fledge: engine/fledge/gles_compute.fdg. Empty for what is outside the portable part:
// storage buffers, one std140 block, sampler2D inputs and, if asked for, one rgba16f image2D that is only written. `buffers` and
// `sampled` are masks of the slots in use.
std::string makeGlesComputeSource(std::string_view source, bool mixed, uint32_t buffers, uint32_t sampled, bool rgba16fOutput = false);
}

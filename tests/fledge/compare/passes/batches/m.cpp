// The old comparison of materials, with the test's answer to which heights a material can use: aliases of models have no real proof here.
#include "engine/render/MacroReliefGpu.h"
extern int testHeight;
namespace nemi::render::macro { static gfx::TextureHandle plainHeight(const Model&, const Material& m) { return heightReliefMaterialEnabled(m) ? gfx::TextureHandle{uint32_t(testHeight)} : gfx::TextureHandle{}; } }
#define resolvedHeightReliefTexture plainHeight
#include "engine/render/GpuMaterialState.cpp"

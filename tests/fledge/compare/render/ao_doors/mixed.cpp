#include "engine/render/fledge/MixedRays.cpp"
using namespace nemi;
namespace nemi::render::hybrid { int32_t x_mixed_of(gfx::Device& d, int32_t w, int32_t n) { return int32_t(made(d, w, uint32_t(n)).id); } }
int32_t x_mixed_kernel(gfx::Device& d, int32_t w, int32_t n) { return nemi::render::hybrid::x_mixed_of(d, w, n); }

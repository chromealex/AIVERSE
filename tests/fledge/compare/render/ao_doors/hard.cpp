#include "engine/render/fledge/AoHardware.cpp"
using namespace nemi;
namespace nemi::render::hybrid { int32_t x_hard_of(gfx::Device& d, int32_t w) { return int32_t(made(d, w).id); } }
int32_t x_hard_kernel(gfx::Device& d, int32_t w) { return nemi::render::hybrid::x_hard_of(d, w); }

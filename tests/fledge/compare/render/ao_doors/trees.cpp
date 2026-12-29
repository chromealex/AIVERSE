#include "engine/render/fledge/AoTrees.cpp"
using namespace nemi;
namespace nemi::render::hybrid { int32_t x_trees_of(gfx::Device& d, int32_t w) { return int32_t(made(d, w).id); } }
int32_t x_trees_kernel(gfx::Device& d, int32_t w) { return nemi::render::hybrid::x_trees_of(d, w); }

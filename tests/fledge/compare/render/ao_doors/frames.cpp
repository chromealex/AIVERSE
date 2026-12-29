#include "engine/render/fledge/AoFrames.cpp"
using namespace nemi;
namespace nemi::render::hybrid { int32_t x_frames_of(gfx::Device& d, int32_t w) { return int32_t(made(d, w).id); } }
int32_t x_frames_kernel(gfx::Device& d, int32_t w) { return nemi::render::hybrid::x_frames_of(d, w); }
int32_t x_moved_kernel(gfx::Device& d) { return int32_t(nemi::render::hybrid::createHybridAoRigidMotion(d).id); }

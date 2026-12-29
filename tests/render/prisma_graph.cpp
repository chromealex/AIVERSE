// Contracts of PRISMA's shader texts and texture places. Those of the graph of a frame are in engine/fledge/frame_plan.fdg and frame_graph.fdg.
#include "engine/render/PrismaCompositeTextureLayout.h"
#include "engine/render/shaders/generated/object_cover.h"
#include "engine/render/shaders/generated/object_motion.h"
#include <cstdio>
#include <string>
using namespace nemi::render;

namespace {
int errors = 0;
void check(bool ok, const char* message) {
    if (!ok) { ++errors; std::fprintf(stderr, "FAIL: %s\n", message); }
}
} // namespace

// The joints of a vertex are whole numbers, and Metal reads such a vertex format as them only. ssr_shader_compile compiles the programs.
void posedMotionContract() {
    using namespace nemi::render;
    for (const std::string metal : {object_motion::posed::kMetal, object_motion::clip::kMetal,
                                    object_cover::posed::kMetal, object_cover::clip::kMetal}) {
        check(metal.find("uchar4 joints [[attribute(5)]]") != std::string::npos,
              "joints are bytes in the Metal text");
        check(metal.find("float4(in_.joints)") != std::string::npos,
              "joints become numbers of the shader");
    }
}

void compositeTextureLayoutContract() {
    using Layout = nemi::render::PrismaCompositeTextureLayout;
    for (size_t n=0; n<=4; ++n) {
        const auto withoutAE=Layout::plan(n,false);
        const auto withAE=Layout::plan(n,true);
        check(withoutAE.valid && withAE.valid,
              "bounded ShaderGraph texture count admitted");
        check(withAE.exposureSlot == 9,
              "AutoExposure keeps slot 9 behind the graph textures");
        check(withAE.textureSlots == 10,
              "HDR exposure ShaderDesc sampler capacity covers its slot");
        check(withoutAE.textureSlots == 5 + int(n),
              "no-AutoExposure variant does not allocate extra sampler");
    }
    check(!Layout::plan(5,true).valid && !Layout::plan(5,false).valid,
          "fifth independent ShaderGraph texture rejected");
}
int main() {
    posedMotionContract();
    compositeTextureLayoutContract();
    std::printf("PRISMA texts: %d failures\n",errors);
    return errors ? 1 : 0;
}

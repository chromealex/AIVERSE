// Contracts of PRISMA's shader texts. Those of texture places are in engine/fledge/post_programs.fdg, of the graph of a frame in frame_plan.fdg and
// frame_graph.fdg.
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

int main() {
    posedMotionContract();
    std::printf("PRISMA texts: %d failures\n",errors);
    return errors ? 1 : 0;
}

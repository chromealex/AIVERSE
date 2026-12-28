// nemi_twin_bench (OpenGL ES 3.1, EGL surfaceless): CPU reference vs GPU twin timings and parity. Exit 77 = no GLES 3.1.
#include "GlesHeadless.h"
#include "TwinBenchReport.h"
int main(int argc, char** argv) {
    nemi::twinbench::BenchArgs args;
    if (!nemi::twinbench::parseArgs(argc, argv, args)) return 2;
    nemi::twinbench::Context context;
    if (!nemi::twinbench::gles31Ready(context)) return 77;
    auto d = nemi::gfx::createGLDevice(nemi::gfx::Backend::GLES3);
    if (!d) return 1;
    auto cases = nemi::twinbench::makeTwinBenchCases();
    return nemi::twinbench::report(*d, nemi::compute::runTwinBench(*d, cases, args.options), args);
}

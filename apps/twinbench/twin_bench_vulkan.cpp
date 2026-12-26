// nemi_twin_bench (Vulkan): CPU reference vs GPU twin timings and parity. Exit 77 = no Vulkan device.
#include "TwinBenchReport.h"
#include "engine/gfx/vulkan/Vulkan.h"
int main(int argc, char** argv) {
    nemi::twinbench::BenchArgs args;
    if (!nemi::twinbench::parseArgs(argc, argv, args)) return 2;
    std::string error;
    auto d = nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{}, &error);
    if (!d) { std::printf("SKIP Vulkan unavailable: %s\n", error.c_str()); return 77; }
    auto cases = nemi::twinbench::makeTwinBenchCases();
    return nemi::twinbench::report(*d, nemi::compute::runTwinBench(*d, cases, args.options), args);
}

// Runtime CPU/GPU switch of the game's ORCA solve on Vulkan: checksums must not depend on the path. Exit 77 = no Vulkan.
// As in the game client, the compute device is a second Vulkan device next to a first ("render") one: the first must
// keep working after the second loaded its entry points (engine/gfx/fledge/vulkan/open.fdg).
#include "GameOrcaGpuCheck.h"
#include "engine/gfx/vulkan/Vulkan.h"
int nemiMain(int, char**) {   // entry point of nemi_runtime (PlatformLinux.cpp)
    std::string error;
    auto render = nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{}, &error);
    if (!render) { std::printf("SKIP Vulkan unavailable: %s\n", error.c_str()); return 77; }
    auto d = nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{}, &error);
    if (!d) { std::printf("FAIL second Vulkan device: %s\n", error.c_str()); return 1; }
    const int rc = nemi::compute_check::runGameOrcaGpuCheck(*d, "Vulkan", [] {   // a third device, owned by a ComputeRuntime
        std::string e;
        return nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{}, &e);
    });
    for (int i = 0; i < 3; ++i) { render->beginFrame(64, 64); render->endFrame(); }
    if (!render->waitForSubmittedGpuWork() || !render->gpuHealthy()) { std::printf("FAIL first device broken by the second\n"); return 1; }
    std::printf("OK first device still renders next to the compute device\n");
    return rc;
}

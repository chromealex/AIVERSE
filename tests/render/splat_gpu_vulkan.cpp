#include "splat_scene_fixture.h"
#include "engine/gfx/vulkan/Vulkan.h"
int nemiMain(int, char**) {
    std::string error;
    auto d = nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{}, &error);
    if (!d) { std::cout << "SKIP Vulkan unavailable: " << error << '\n'; return 77; }
    const int rc = nemi::render::splat::test::run(*d);
    if (rc) return rc;
    try { nemi::render::splat::test::runScene(*d); }
    catch (const std::exception& e) { std::cerr << "FAIL " << e.what() << '\n'; return 1; }
    return 0;
}

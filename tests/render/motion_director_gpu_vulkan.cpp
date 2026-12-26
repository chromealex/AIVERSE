// Motion Director GPU twin on Vulkan (CI: Mesa lavapipe; SKIP 77 without a driver).
#include "motion_director_gpu_fixture.h"
#include "engine/gfx/vulkan/Vulkan.h"
namespace nemi::platform { bool readContentFile(const std::string&, std::string& out) { out.clear(); return false; } }
int main() {
    std::string error;
    auto d = nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{}, &error);
    if (!d) { std::cout << "SKIP Vulkan unavailable: " << error << '\n'; return 77; }
    if (!nemi::spatial::GpuFlatQuery::supported(*d)) return 77;
    return nemi::computegpu::test::runMotionDirectorGpu(*d);
}

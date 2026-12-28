#include "spatium_gpu_fixture.h"
#include "engine/gfx/vulkan/Vulkan.h"
int nemiMain(int,char**) {
    std::string error;
    auto d=nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{},&error);
    if(!d){std::cout<<"SKIP Vulkan unavailable: "<<error<<'\n';return 77;}
    if(!nemi::spatial::GpuFlatQuery::supported(*d))return 77;
    return nemi::spatial::test::run(*d);
}

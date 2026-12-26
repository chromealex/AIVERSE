#include "engine/gfx/vulkan/Vulkan.h"
#include "texture_graph_gpu_copy_rhi.h"
int main(){
    std::string error;
    auto dev=nemi::gfx::createVulkanDevice(nemi::gfx::VulkanWindow{},&error);
    if(!dev){std::fprintf(stderr,"FAIL Vulkan device: %s\n",error.c_str());return 1;}
    return nemi::tests::textureGraphGpuCopyAcceptance(*dev,nemi::gfx::Backend::Vulkan);
}

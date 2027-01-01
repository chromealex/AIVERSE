#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "engine/compute/shaders/generated/bounced_light.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>
int main() {
    std::vector<uint32_t> words;std::string error;
    const bool ok=nemi::gfx::vk::compileComputeProgram(nemi::compute::bounced_light::bounce().glsl,words,&error);
    if(!ok)std::fprintf(stderr,"%s\n",error.c_str());
    NEMI_TEST_CHECK(ok && words.size()>5 && words[0]==0x07230203);
    NEMI_TEST_CHECK(!nemi::gfx::vk::compileComputeProgram("invalid shader",words,error));
    NEMI_TEST_CHECK(words.empty() && !error.empty());
}

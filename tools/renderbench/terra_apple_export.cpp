// Bake the example from TerraWeave's native apple preset and organic branch curves.
// Emit little-endian 32-bit words for the standalone Python scene generator.
#include "engine/world/TerraWeaveBotanicalAppearance.h"
#include <bit>
#include <cstdint>
#include <cstdio>

int main() {
    using namespace aiverse::terraweave;
    const auto& preset=*findBotanicalPreset("apple");
    PlantEnvironment environment;
    environment.ageTicks=55; environment.matureTicks=100;
    const auto skeleton=generateTree(treeProfileAtAge(preset,environment),2718,TreeLOD::High);
    const auto mesh=buildArborMesh(skeleton,botanicalArborMeshSettings(preset));
    auto word=[](uint32_t x){
        const unsigned char bytes[]={static_cast<unsigned char>(x),static_cast<unsigned char>(x>>8),
            static_cast<unsigned char>(x>>16),static_cast<unsigned char>(x>>24)};
        std::fwrite(bytes,1,4,stdout);
    };
    word(uint32_t(mesh.vertices.size()));word(uint32_t(mesh.indices.size()));
    for(const auto& v:mesh.vertices){
        for(float x:{v.x*.01f,v.y*.01f,v.z*.01f,v.nx,v.ny,v.nz,v.u,v.v})word(std::bit_cast<uint32_t>(x));
        word(v.material);word(uint32_t(v.owner));
    }
    for(auto i:mesh.indices)word(i);
    return std::ferror(stdout)?1:0;
}

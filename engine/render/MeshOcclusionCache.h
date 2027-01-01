#pragma once
#include "MeshOcclusion.h"
#include <string>
#include <string_view>
namespace nemi::render {
// Portable mesh AO cache "AVA3" (mesh_open.fdg). The exact key covers only integer data: topology, vertex colors,
// material flags and bake settings. Loaded floats are not hashed: compilers contract normal
// normalization into FMA differently (clang arm64 vs gcc x86), so bit-exact float keys rejected the
// same asset on another platform. Geometry is checked with a tolerance instead: per 4096-vertex block,
// position/normal sums and one sample vertex. This detects replaced or edited assets, not 1-ulp noise.
// "AVA2" files, without the back-face AO of double-sided cloth, are still read.
uint64_t meshOcclusionKey(const Model& model,float radius,int samples);
std::string encodeMeshOcclusion(const Model& model,uint64_t key);
void decodeMeshOcclusion(Model& model,std::string_view bytes,uint64_t key);
}

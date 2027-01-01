// Compute shaders of a texture graph. CPU graph remains authoritative.
// Fused pointwise DAG: no GPU-side recursive graph or per-node texture allocation.
// The texts come from engine/fledge/texture_shaders.fdg.
#pragma once
#include "TextureGraph.h"
#include "TextureGraphDagLowering.h"
#include "TextureGraphIncremental.h"
#include "TextureGraphFusion.h"
#include "TextureGraphKernelSource.h"
#include "engine/gfx/Gfx.h"

namespace nemi::render::texture_graph::gpu {
inline constexpr int maxPreviewSize=256,maxBakeSize=1024;
inline constexpr size_t readbackBlockBytes=64*1024;
std::string literal(float v); // of a shader
Source compile(const Program& p,size_t target,int n,bool floatHeight=false);
// Explicit two-pass plan for a terminal neighborhood operation. Scratch
// contains one float per pixel, reused by the second pass, never quantized.
struct PassPlan {Source first,second;bool twoPass=false;size_t scratchBytes=0;};
// Only a scalar output that is also the input of the declared normal
// output benefits from materializing the shared float-height closure.
bool sharesNormalInput(const Program& p,size_t target);
PassPlan plan(const Program& p,size_t target,int n,bool shareScalar=false);
// CPU-side materialized execution estimate. Scalar storage uses float32;
// RGB/packed/normal use an explicitly padded float4 (not float3 ABI).
inline constexpr size_t materializedBudgetBytes=32u*1024u*1024u;
MaterializedDagPlan planMaterializedDag(const Program& p,
        const std::vector<size_t>& targets,int n,size_t budget=materializedBudgetBytes,bool retainAll=false);
inline KernelValue materializedValue(Kind kind){
    return kind==Kind::Scalar?KernelValue::Scalar:KernelValue::Vector;
}
Source compileMaterializedNode(const Program& p,size_t target,int n);
// Only the known pointwise operations participate. Neighborhood,
// sampling or side-effect operations remain materialization boundaries.
bool fusionPointwise(const Node& node);
struct MaterializedSources {
    MaterializedDagPlan plan;
    std::vector<Source> nodes; // indexed by source node; unreachable entries empty
    std::vector<std::vector<size_t>> regionMembers; // authored node indices by pass root
    std::vector<Source> packs; // target order; shared result buffer reused
    size_t resultBytes=0,resultCapacityBytes=0,totalBytes=0,imageSourceBytes=0;
    size_t reachableNodes=0,fusedNodes=0;
};
MaterializedSources compileMaterializedDag(const Program& p,const std::vector<size_t>& targets,
        int n,size_t budget=materializedBudgetBytes,bool fusePointwise=false,bool paddedResult=false,bool incremental=false,bool rawRadiance=false,size_t residentRadianceBpp=0);
} // namespace nemi::render::texture_graph::gpu

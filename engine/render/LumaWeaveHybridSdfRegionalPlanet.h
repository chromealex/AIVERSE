#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_make.h"
#include "LumaWeaveHybridSdfPlanetPrecision.h"
#include "LumaWeaveHybridSdfHeightDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfRegionalPlanetParams {
 float originVoxel[4],radial[4],offset[4];
 float right[4],up[4],forward[4]; // local basis in planet axes
 float grid[4]; // face UV origin xy, UV spacing, angular slope
 float settings[4]; // minimum radius, total conservative error
 uint32_t counts[4]; // side, samples, width, height
 uint32_t face[4];
};
static_assert(sizeof(SdfRegionalPlanetParams)==160);
inline gfx::ComputeHandle createSdfRegionalPlanetPipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::field_make::planetRegion(),"Regional planet SDF");
}
inline bool dispatchSdfRegionalPlanet(gfx::Device& dev,gfx::ComputeHandle p,const SdfHeightBuffers& b,const SdfRegionalPlanetParams& u,uint64_t budget){
 uint64_t n=u.counts[0],w=u.counts[2],h=u.counts[3];
 if(!p.valid()||!dev.supportsCompute()||!dev.gpuHealthy()||!b.heights.valid()||!b.output.valid()||b.heights.id==b.output.id||
 n<7||n>35||w<2||h<2||w*h>UINT32_MAX||w*h>b.heightBytes/4||n*n*n!=u.counts[1]||u.counts[1]>budget||u.counts[1]>b.outputBytes/8||u.face[0]>5)return false;
 for(auto a:{u.originVoxel,u.radial,u.offset,u.right,u.up,u.forward,u.grid,u.settings})for(unsigned i=0;i<4;++i)if(!std::isfinite(a[i]))return false;
 if(u.originVoxel[3]<=0||u.radial[3]<=0||u.grid[2]<=0||u.grid[3]<0||u.settings[0]<=0||u.settings[1]<0)return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeBuffer(0,b.heights);dev.setComputeBuffer(1,b.output);dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(u.counts[1]);
}
}

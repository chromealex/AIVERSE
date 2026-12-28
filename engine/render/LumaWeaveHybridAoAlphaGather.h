#pragma once
#include "LumaWeaveHybridAoGpuBuild.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridAoGpuAlphaGather(gfx::Device& d){
 return compute::createPipeline(d,compute::ao_tree::gatherHoles(),"Hybrid AO cutout gather");
}
inline bool encodeHybridAoGpuAlphaGather(gfx::Device& d,gfx::ComputeHandle p,
 const HybridAoGpuIndexedSource& src,const float (&origin)[3],
 HybridLightingBuffer triangles,uint32_t offset,uint32_t total,
 HybridLightingBuffer metadata,uint32_t metaBase,uint32_t metaCapacity,uint32_t atlasTexels){
 if(!p.valid()||!src.alpha.enabled||!src.valid(d,d.gpuSubmissionFence())||
    !src.alpha.valid(atlasTexels,src.vertexStrideWords)||!total||total>4000000||
    !metaCapacity||metaCapacity>4000000||offset>total||metaBase>metaCapacity||
    src.indexCount/3>total-offset||src.indexCount/3>metaCapacity-metaBase)return false;
 const HybridLightingBuffer b[]={src.vertices,src.indices,triangles,metadata};
 const uint64_t minimum[]={src.vertices.bytes,src.indices.bytes,uint64_t(total)*48,uint64_t(metaCapacity)*64};
 for(unsigned i=0;i<4;++i){
  gfx::BufferInfo info{};
  if(!b[i].handle.valid()||b[i].bytes<minimum[i]||!d.bufferInfo(b[i].handle,info)||info.logicalBytes<minimum[i])return false;
  for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;
 }
 HybridAoGpuAlphaGatherParams u{};
 u.geometry={{src.vertexOffsetWords,src.vertexStrideWords,src.vertexCount,src.firstIndex},
  {src.indexCount/3,offset,total,src.firstValidVertex},{},{origin[0],origin[1],origin[2],0}};
 for(unsigned row=0;row<3;++row)for(unsigned col=0;col<4;++col)u.geometry.rows[row][col]=src.world[col*4+row];
 const auto& a=src.alpha;
 u.alphaRange[0]=a.offset;u.alphaRange[1]=a.width;u.alphaRange[2]=a.height;u.alphaRange[3]=a.uvWord;
 u.alphaFlags[0]=a.flags;u.alphaFlags[1]=a.vertexAlphaWord;u.alphaFlags[2]=metaBase;
 std::copy_n(a.uvTransform.begin(),3,u.uvRow0);std::copy_n(a.uvTransform.begin()+3,3,u.uvRow1);
 u.alphaControl[0]=a.factor;u.alphaControl[1]=a.cutoff;u.alphaControl[2]=a.uvError;u.alphaControl[3]=a.alphaError;
 if(!d.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 if(!bindHybridAoGpuGatherInputs(d,src))return false;
 d.setComputeBuffer(2,triangles.handle);d.setComputeBuffer(3,metadata.handle);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(src.indexCount/3);
}
}

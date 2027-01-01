#pragma once
// voxel-mesh (presentation): CPU meshes for one chunk - hidden-face culling, greedy merging of equal faces,
// per-vertex ambient occlusion, smooth sky/block light, and three layers (opaque, cutout, translucent) for the
// renderer's passes. Cross blocks (plants, torches) become two double-sided quads; fluids lower their top by level.
// Positions are local to the chunk origin (0..16): add the chunk origin relative to the camera origin in Fixed
// before converting to float (engine/world relativeTo). UVs are in blocks, so use a texture array with repeat
// (or fract() in the shader for an atlas). Safe on a worker thread over a copied neighbourhood (VoxelMeshInput).
#include "engine/toolkit/voxel/VoxelWorld.h"
#include <cstring>
namespace nemi::lib::systems {
struct VoxelVertex{float x=0,y=0,z=0,u=0,v=0;std::uint16_t texture=0,blockId=0;std::int8_t nx=0,ny=0,nz=0;std::uint8_t ao=3,sky=15,block=0;};
struct VoxelMeshLayer{std::vector<VoxelVertex> vertices;std::vector<std::uint32_t> indices;std::size_t quads()const{return indices.size()/6;}};
enum VoxelLayerIndex{kVoxelOpaque=0,kVoxelCutout=1,kVoxelTranslucent=2};
struct VoxelChunkMesh{ChunkPos chunk;std::uint32_t revision=0;std::array<VoxelMeshLayer,3> layers;bool empty()const{return layers[0].indices.empty()&&layers[1].indices.empty()&&layers[2].indices.empty();}};
struct VoxelMeshOptions{bool greedy=true,ambientOcclusion=true,smoothLight=true,unloadedOpaque=true;};
// A copy of the chunk and a one-block border (18^3): the only input meshing needs. Build it on the owner thread.
struct VoxelMeshInput{
    ChunkPos chunk;std::uint32_t revision=0;
    std::array<BlockId,18*18*18> blocks{};std::array<std::uint8_t,18*18*18> meta{},light{};std::array<bool,18*18*18> loaded{};
    static int at(int x,int y,int z){return ((y+1)*18+(z+1))*18+(x+1);}
};
inline VoxelMeshInput voxelMeshInput(const VoxelWorld& w,ChunkPos c){
    VoxelMeshInput in;in.chunk=c;if(auto* self=w.chunk(c))in.revision=self->revision;
    for(int cy=-1;cy<=1;++cy)for(int cz=-1;cz<=1;++cz)for(int cx=-1;cx<=1;++cx){
        auto* n=w.chunk({c.x+cx,c.y+cy,c.z+cz});if(!n)continue;
        int x0=cx<0?15:0,x1=cx>0?0:15,y0=cy<0?15:0,y1=cy>0?0:15,z0=cz<0?15:0,z1=cz>0?0:15;
        for(int y=y0;y<=y1;++y)for(int z=z0;z<=z1;++z)for(int x=x0;x<=x1;++x){
            int i=VoxelMeshInput::at(x+cx*16,y+cy*16,z+cz*16);auto s=static_cast<std::size_t>(voxelIndex(x,y,z));auto d=static_cast<std::size_t>(i);
            in.blocks[d]=n->blocks[s];in.meta[d]=n->meta[s];in.light[d]=n->light[s];in.loaded[d]=true;}}
    return in;
}
inline VoxelChunkMesh meshChunk(const VoxelMeshInput& in,const BlockRegistry& r,const VoxelMeshOptions& o={}){
    VoxelChunkMesh out;out.chunk=in.chunk;out.revision=in.revision;
    std::vector<std::int32_t> kinds;kinds.reserve(r.defs.size()*9); // rows of voxel_faces.fdg
    for(const auto& d:r.defs){kinds.insert(kinds.end(),{static_cast<std::int32_t>(d.shape),static_cast<std::int32_t>(d.layer),d.fluid});kinds.insert(kinds.end(),d.textures.begin(),d.textures.end());}
    static_assert(sizeof(VoxelVertex)==32);
    fledge::voxelPicture({in.blocks,in.meta,in.light,in.loaded,kinds,o.greedy,o.ambientOcclusion,o.smoothLight,o.unloadedOpaque},&out,
        [](void* to,int layer,const void* corners,std::size_t count,std::span<const std::uint32_t> triangles){
            auto& L=static_cast<VoxelChunkMesh*>(to)->layers[static_cast<std::size_t>(layer)];
            L.vertices.resize(count);std::memcpy(static_cast<void*>(L.vertices.data()),corners,count*sizeof(VoxelVertex));L.indices.assign(triangles.begin(),triangles.end());});
    return out;
}
inline VoxelChunkMesh meshChunk(const VoxelWorld& w,const BlockRegistry& r,ChunkPos c,const VoxelMeshOptions& o={}){return meshChunk(voxelMeshInput(w,c),r,o);}
// Translucent quads sorted back to front for a camera at `eye` (chunk-local units); call when the camera moves.
inline void sortTranslucent(VoxelMeshLayer& L,float ex,float ey,float ez){
    L.indices=fledge::voxelSorted(L.vertices.data(),L.vertices.size(),L.indices,ex,ey,ez);}
}

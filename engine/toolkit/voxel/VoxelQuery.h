#pragma once
// voxel-world: deterministic queries in Fixed world units (1 unit = 1 block): ray to the first matching block
// (picking, line of sight) and axis-separated box movement against solid blocks (players, mobs, items).
// Unloaded chunks are solid by default, so nothing falls through a world that is still streaming in.
#include "engine/toolkit/voxel/VoxelWorld.h"
#include "engine/core/Fixed.h"
#include <array>
namespace nemi::lib::systems {
inline Real voxelAxis(Vec3 v,int a){return a==0?v.x:a==1?v.y:v.z;}

struct VoxelRayHit{bool hit=false,unloaded=false;BlockPos block;BlockPos before;int face=-1;Real t;};
// Walks cells along start..start+delta (t in [0,1]) and stops at the first block for which stop(id, def) is true.
// face is the entered face of the hit block (index into kFaceDir), -1 when the start cell already matches.
template<class Stop>
VoxelRayHit voxelRaycast(const VoxelWorld& w,const BlockRegistry& r,Vec3 start,Vec3 delta,Stop stop,int maxSteps=1024){
    VoxelRayHit out;
    auto test=[&](std::int32_t x,std::int32_t y,std::int32_t z)->bool{auto b=w.block({x,y,z});if(!b){out.unloaded=true;return true;}return stop(*b,r[*b]);};
    const auto m=fledge::voxelLine(start,delta,maxSteps,fledge::voxelAsk(test));
    out.t=m.t;out.hit=m.met&&!out.unloaded;
    if(out.hit||(m.met&&m.side<0)){out.block={m.at[0],m.at[1],m.at[2]};out.before={m.before[0],m.before[1],m.before[2]};}
    if(out.hit)out.face=m.side;
    return out;
}
inline VoxelRayHit voxelRaycastSolid(const VoxelWorld& w,const BlockRegistry& r,Vec3 start,Vec3 delta){
    return voxelRaycast(w,r,start,delta,[](BlockId id,const BlockDef& d){return id!=kAir&&(d.solid||d.shape==BlockShape::Cross);});}

struct VoxelBox{Vec3 min,max;};
struct VoxelMove{Vec3 delta;bool hit[3]{false,false,false};bool grounded=false,ceiling=false,tooFar=false;};
inline bool voxelSolidAt(const VoxelWorld& w,const BlockRegistry& r,BlockPos p,bool unloadedSolid){auto b=w.block(p);return b?r[*b].solid:unloadedSolid;}
inline bool voxelOverlapsSolid(const VoxelWorld& w,const BlockRegistry& r,VoxelBox b,bool unloadedSolid=true){
    auto solid=[&](std::int32_t x,std::int32_t y,std::int32_t z){return voxelSolidAt(w,r,{x,y,z},unloadedSolid);};
    const std::array<Real,6> box{b.min.x,b.min.y,b.min.z,b.max.x,b.max.y,b.max.z};
    return fledge::voxelBlocked(box,fledge::voxelAsk(solid));
}
// Moves a box by delta: Y first, then X, then Z, clipping each axis against solid unit blocks it would enter.
// A box already overlapping a block can leave it. Components above maxStep blocks are rejected (tooFar): sub-step.
inline VoxelMove voxelMoveBox(const VoxelWorld& w,const BlockRegistry& r,VoxelBox box,Vec3 delta,bool unloadedSolid=true,Real maxStep=16_fx){
    VoxelMove out;
    auto solid=[&](std::int32_t x,std::int32_t y,std::int32_t z){return voxelSolidAt(w,r,{x,y,z},unloadedSolid);};
    std::array<Real,6> b{box.min.x,box.min.y,box.min.z,box.max.x,box.max.y,box.max.z};std::array<Real,3> by{delta.x,delta.y,delta.z};
    const auto hit=fledge::voxelGo(b,by,maxStep,fledge::voxelAsk(solid));
    out.tooFar=(hit&8)!=0;out.delta={by[0],by[1],by[2]};
    for(int a=0;a<3;++a)out.hit[a]=(hit>>a&1)!=0;
    out.grounded=out.hit[1]&&delta.y < Real{};out.ceiling=out.hit[1]&&delta.y > Real{};
    return out;
}
// Standing check: is there solid ground within `probe` below the box.
inline bool voxelGrounded(const VoxelWorld& w,const BlockRegistry& r,VoxelBox box,Real probe=fromQ16(64),bool unloadedSolid=true){
    return voxelMoveBox(w,r,box,{Real{},-probe,Real{}},unloadedSolid).grounded;}
}

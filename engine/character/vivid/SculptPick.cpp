#include "SculptGpuPickContract.h"
#include "SculptPickBvh.h"
#include "SculptSkinningPlan.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cmath>

namespace nemi::vivid {
using namespace fledge::detail;
using namespace render;
namespace {
constexpr std::size_t kNone=std::numeric_limits<std::size_t>::max();

bool finite(float3 p) noexcept {return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);}
bool finite(std::span<const mat4> list) noexcept {
    for(const auto& matrix:list)for(float x:matrix.m)if(!std::isfinite(x))return false;
    return true;
}

// A direction of length 1, else zero.
float3 unit(float3 direction) noexcept {
    const float size=length(direction);
    return size>1.e-8f&&std::isfinite(size)?direction*(1.f/size):float3{};
}
int most(std::size_t count) {return int(std::min<std::size_t>(count,kMost));}

// The corners of all triangles of a mesh; false when a range or an index is wrong.
bool trianglesOf(const Model& model,std::size_t mesh,std::vector<std::uint32_t>& out) {
    for(const auto& part:model.meshes[mesh].primitives) {
        const std::size_t first=part.firstIndex;
        if(first>model.indices.size()||part.indexCount>model.indices.size()-first||part.indexCount%3)return false;
        const auto begin=model.indices.begin()+std::ptrdiff_t(first);
        out.insert(out.end(),begin,begin+part.indexCount);
    }
    return std::all_of(out.begin(),out.end(),[&](std::uint32_t id){return id<model.vertices.size();});
}

SculptPick picked(const SkinTouch& touch,std::span<const std::uint32_t> triangles,std::span<const float3> world,
                  std::span<const std::uint32_t> authorIds) {
    SculptPick out;
    if(touch.corner<0) {
        if(touch.corner==-2)out.rayDistance=0;
        return out;
    }
    const auto id=triangles[std::size_t(touch.triangle)*3+std::size_t(touch.corner)];
    out.hit=true;
    out.rayDistance=touch.away;
    out.vertex=authorIds.empty()?id:authorIds[id];
    out.worldPosition=world[id];
    return out;
}
SculptPick firstOf(std::span<const float3> world,std::span<const std::uint8_t> used,std::span<const std::uint32_t> triangles,float3 origin,float3 way,
                   std::size_t sourceVertexCount,std::span<const std::uint32_t> authorIds) {
    const SmallMemory memory;
    return picked(nemi_fdg_skin_first_of(items(world),items(used),items(triangles),items(authorIds),most(sourceVertexCount),value(origin),value(way)),
                  triangles,world,authorIds);
}
bool usable(const Model& model,const SkinnedWeightSurface& surface,std::span<const std::uint32_t> authorIds) noexcept {
    return surface.ready&&surface.mesh<model.meshes.size()&&surface.world.size()==model.vertices.size()&&
        surface.included.size()==model.vertices.size()&&(authorIds.empty()||authorIds.size()==model.vertices.size());
}
bool included(const SkinnedWeightSurface& surface,std::span<const std::uint32_t> triangles) noexcept {
    return std::all_of(triangles.begin(),triangles.end(),[&](std::uint32_t id){return surface.included[id]!=0;});
}
} // namespace

SculptPick pickSculptVertex(const Model& model,std::size_t meshId,std::span<const mat4> nodeWorld,float3 origin,float3 direction,
                            std::size_t sourceVertexCount) noexcept {
    SculptPick best;
    const float3 way=unit(direction);
    std::vector<std::uint32_t> triangles;
    if(meshId>=model.meshes.size()||nodeWorld.size()!=model.nodes.size()||sourceVertexCount>model.vertices.size()||
       dot(way,way)==0||!finite(origin)||!trianglesOf(model,meshId,triangles))return best;
    std::vector<float3> world(model.vertices.size());
    const std::vector<std::uint8_t> used(world.size(),1);
    for(std::size_t node=0;node<model.nodes.size();++node) {
        if(model.nodes[node].mesh!=int(meshId))continue;
        if(!finite(nodeWorld.subspan(node,1)))return {};
        for(std::size_t i=0;i<world.size();++i)world[i]=nodeWorld[node].transformPoint(model.vertices[i].pos);
        const auto hit=firstOf(world,used,triangles,origin,way,sourceVertexCount,{});
        if(hit.hit&&hit.rayDistance<best.rayDistance)best=hit;
    }
    return best;
}

bool prepareSkinnedWeightSurface(const Model& model,std::size_t meshId,std::span<const mat4> nodeWorld,SkinnedWeightSurface& out,
                                 std::span<const float3> deformedBindPositions,SkinnedWeightScratch* scratch) {
    if(scratch && &scratch->staging==&out)return false;
    SculptSkinningPlan plan;
    SkinnedWeightSurface local;
    return plan.build(model,meshId)&&
        plan.evaluate(model,nodeWorld,deformedBindPositions,out,scratch?scratch->staging:local);
}

SculptPick pickSkinnedWeightVertex(const Model& model,const SkinnedWeightSurface& surface,float3 origin,float3 direction,
                                   std::size_t sourceVertexCount,std::span<const std::uint32_t> authorVertexIds) noexcept {
    const float3 way=unit(direction);
    if(!usable(model,surface,authorVertexIds)||dot(way,way)==0)return {};
    SculptPick best;
    for(const auto& part:model.meshes[surface.mesh].primitives) {
        const std::size_t first=part.firstIndex;
        if(first>model.indices.size()||part.indexCount>model.indices.size()-first)return {};
        const auto triangles=std::span(model.indices).subspan(first,part.indexCount/3*3);
        const auto hit=firstOf(surface.world,surface.included,triangles,origin,way,sourceVertexCount,authorVertexIds);
        if(hit.rayDistance==0)return {}; // a vertex that does not belong to the surface
        if(hit.hit&&hit.rayDistance<best.rayDistance)best=hit;
    }
    return best;
}

SculptPick resolveSculptGpuTriangle(const Model& model,const SkinnedWeightSurface& surface,std::uint32_t triangleOrdinal,float3 origin,
                                    float3 direction,std::size_t sourceVertexCount,std::span<const std::uint32_t> authorIds) noexcept {
    const float3 way=unit(direction);
    if(!usable(model,surface,authorIds)||sourceVertexCount==0||sourceVertexCount>model.vertices.size()||!finite(origin)||
       !finite(direction)||dot(way,way)==0)return {};
    std::size_t ordinal=triangleOrdinal;
    for(const auto& part:model.meshes[surface.mesh].primitives) {
        const std::size_t first=part.firstIndex,count=part.indexCount/3;
        if(first>model.indices.size()||part.indexCount>model.indices.size()-first||part.indexCount%3)return {};
        if(ordinal>=count){ordinal-=count;continue;}
        const auto one=std::span(model.indices).subspan(first+ordinal*3,3);
        for(const auto id:one)
            if(id>=surface.world.size()||!surface.included[id]||!finite(surface.world[id]))return {};
        return firstOf(surface.world,surface.included,one,origin,way,sourceVertexCount,authorIds);
    }
    return {};
}

void SculptPickBvh::clear() noexcept {
    triangles_.clear();
    corners_.clear();
    ids_.clear();
    nodes_.clear();
    mesh_=kNone;
    vertices_=0;
    stats_={};
}

bool SculptPickBvh::build(const Model& model,std::size_t meshId) {
    if(meshId>=model.meshes.size()||model.vertices.empty()||model.vertices.size()>1000000u)return false;
    std::vector<std::uint32_t> triangles;
    if(!trianglesOf(model,meshId,triangles)||triangles.empty()||triangles.size()/3>1000000u)return false;
    std::vector<float3> points;
    points.reserve(model.vertices.size());
    for(const auto& vertex:model.vertices)points.push_back(vertex.pos);
    const std::size_t count=triangles.size()/3;
    std::vector<Node> nodes(count*2);
    std::vector<std::uint32_t> corners(triangles.size());
    std::vector<std::int32_t> ids(count);
    const ThreadMemory memory;
    const int made=nemi_fdg_surface_grow(items(std::span(nodes)),items(std::span(points)),items(std::span(corners)),
                                         items(std::span(ids)),items(std::span(triangles)));
    if(made<=0)return false; // a place that is not finite
    nodes.resize(std::size_t(made));
    triangles_.swap(triangles);
    corners_.swap(corners);
    ids_.swap(ids);
    nodes_.swap(nodes);
    mesh_=meshId;
    vertices_=model.vertices.size();
    stats_={};
    stats_.triangles=count;
    return true;
}

bool SculptPickBvh::refit(const SkinnedWeightSurface& surface) noexcept {
    if(!ready()||!surface.ready||surface.mesh!=mesh_||surface.world.size()!=vertices_||surface.included.size()!=vertices_||
       !included(surface,triangles_))return false;
    const SmallMemory memory;
    nemi_fdg_surface_fit(items(std::span(nodes_)),items(std::span(surface.world)),items(std::span(corners_)),items(std::span(ids_)));
    return true;
}

SculptPick SculptPickBvh::pick(const SkinnedWeightSurface& surface,float3 origin,float3 direction,std::size_t sourceVertexCount,
                               std::span<const std::uint32_t> authorIds) {
    stats_.visitedNodes=stats_.testedTriangles=0;
    const float3 way=unit(direction);
    if(!ready()||!surface.ready||surface.mesh!=mesh_||surface.world.size()!=vertices_||surface.included.size()!=vertices_||
       (!authorIds.empty()&&authorIds.size()!=vertices_)||!finite(origin)||!finite(direction)||dot(way,way)==0)return {};
    const SmallMemory memory;
    const SkinTouch touch=nemi_fdg_skin_first_in(items(std::span(nodes_)),items(std::span(surface.world)),items(std::span(corners_)),
                                                 items(std::span(ids_)),items(authorIds),most(sourceVertexCount),value(origin),value(way));
    stats_.visitedNodes=std::size_t(touch.nodes);
    stats_.testedTriangles=std::size_t(touch.triangles);
    return picked(touch,triangles_,surface.world,authorIds);
}

void SculptSkinningPlan::clear() noexcept {
    vertices_.clear();
    included_.clear();
    transforms_.clear();
    mesh_=owner_=skin_=kNone;
    ready_=false;
}

bool SculptSkinningPlan::build(const Model& model,std::size_t meshId) {
    if(meshId>=model.meshes.size()||model.vertices.empty()||model.vertices.size()>1000000u)return false;
    std::size_t owner=kNone;
    for(std::size_t i=0;i<model.nodes.size();++i) {
        if(model.nodes[i].mesh!=int(meshId))continue;
        if(owner!=kNone)return false;
        owner=i;
    }
    if(owner==kNone)return false;
    const Skin* skin=nullptr;
    if(model.nodes[owner].skin>=0) {
        if(std::size_t(model.nodes[owner].skin)>=model.skins.size())return false;
        skin=&model.skins[std::size_t(model.nodes[owner].skin)];
        if(skin->joints.empty()||skin->joints.size()!=skin->inverseBind.size()||skin->joints.size()>65536||!finite(skin->inverseBind))return false;
        for(const int joint:skin->joints)
            if(joint<0||std::size_t(joint)>=model.nodes.size())return false;
    }
    std::vector<SkinPart> parts;
    std::vector<std::int32_t> palettes;
    for(const auto& part:model.meshes[meshId].primitives) {
        if(part.firstIndex>kMost||part.indexCount>kMost)return false;
        parts.push_back({int(part.firstIndex),int(part.indexCount),int(palettes.size()),int(part.jointPalette.size())});
        palettes.insert(palettes.end(),part.jointPalette.begin(),part.jointPalette.end());
    }
    std::vector<Hold> vertices(model.vertices.size());
    std::vector<std::uint8_t> used(model.vertices.size());
    const ThreadMemory memory;
    if(!nemi_fdg_skin_holds(items(std::span(model.vertices)),items(std::span(model.indices)),items(std::span(parts)),items(std::span(palettes)),
                            skin?int(skin->joints.size()):0,items(std::span(used)),items(std::span(vertices))))return false;
    vertices_.swap(vertices);
    included_.swap(used);
    transforms_.assign(skin?skin->joints.size():1,{});
    mesh_=meshId;
    owner_=owner;
    skin_=skin?std::size_t(model.nodes[owner].skin):kNone;
    ready_=true;
    return true;
}

bool SculptSkinningPlan::evaluate(const Model& model,std::span<const mat4> nodeWorld,std::span<const float3> bindPositions,
                                  SkinnedWeightSurface& output,SkinnedWeightSurface& staging) {
    if(!ready_||&output==&staging||mesh_>=model.meshes.size()||vertices_.size()!=model.vertices.size()||
       nodeWorld.size()!=model.nodes.size()||(!bindPositions.empty()&&bindPositions.size()!=vertices_.size())||!finite(nodeWorld))return false;
    if(skin_==kNone)transforms_[0]=nodeWorld[owner_];
    else {
        if(skin_>=model.skins.size())return false;
        const Skin& skin=model.skins[skin_];
        if(skin.joints.size()!=transforms_.size()||skin.inverseBind.size()!=transforms_.size())return false;
        for(std::size_t i=0;i<transforms_.size();++i) {
            const int joint=skin.joints[i];
            if(joint<0||std::size_t(joint)>=nodeWorld.size())return false;
            transforms_[i]=nodeWorld[std::size_t(joint)]*skin.inverseBind[i];
        }
        if(!finite(transforms_))return false;
    }
    std::vector<float3> bind;
    if(bindPositions.empty()) {
        bind.reserve(model.vertices.size());
        for(const auto& vertex:model.vertices)bind.push_back(vertex.pos);
        bindPositions=bind;
    }
    staging.ready=false;
    staging.mesh=mesh_;
    staging.world.resize(vertices_.size());
    staging.included=included_;
    const SmallMemory memory;
    if(!nemi_fdg_skin_pose(items(std::span(vertices_)),items(std::span(included_)),items(bindPositions),
                           items(std::span(transforms_)),items(std::span(staging.world))))return false;
    staging.ready=true;
    std::swap(output,staging);
    return true;
}
} // namespace nemi::vivid

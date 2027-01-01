#include "SkinSeamAnalysis.h"
#include "SkinWeightAuthoring.h"
#include "SkinWeightLodTransfer.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
void check(int state) { // the numbers of skin_weights.fdg
    switch(state) {
        case 0: return;
        case 1: throw std::invalid_argument("VIVID skin weights: vertex is not on the skinned mesh");
        case 2: throw std::invalid_argument("VIVID skin weights: shared vertex has conflicting palettes; split seam first");
        case 3: throw std::invalid_argument("VIVID skin weights: invalid palette joint or influence slot");
        case 4: throw std::invalid_argument("VIVID skin weights: bone missing or ambiguous in primitive palette");
        case 5: throw std::invalid_argument("VIVID skin weights: no joint left to hold the vertex");
        default: throw std::invalid_argument("VIVID skin weights: budget exceeded");
    }
}

enum class Rigid {Skip,Keep,Throw}; // what becomes of parts without a palette

// The skinned parts of meshes with the node of each palette slot.
struct Pieces {
    std::vector<SkinPiece> list;
    std::vector<std::int32_t> palettes;
    std::vector<std::int64_t> keys; // mesh, primitive
    void add(const render::Model& model,std::size_t mesh,int skinId,Rigid rigid) {
        if(mesh>=model.meshes.size()||skinId<0||std::size_t(skinId)>=model.skins.size())
            throw std::invalid_argument("VIVID skin weights: invalid model mesh/skin reference");
        const auto& joints=model.skins[std::size_t(skinId)].joints;
        const auto& primitives=model.meshes[mesh].primitives;
        for(std::size_t p=0;p<primitives.size();++p) {
            const auto& part=primitives[p];
            const std::size_t first=part.firstIndex;
            if(first>model.indices.size()||part.indexCount>model.indices.size()-first||model.indices.size()>kMost)
                throw std::invalid_argument("VIVID skin weights: invalid primitive range");
            for(std::size_t i=first;i<first+part.indexCount;++i)
                if(model.indices[i]>=model.vertices.size())throw std::invalid_argument("VIVID skin weights: vertex index out of bounds");
            if(part.jointPalette.empty()) {
                if(rigid==Rigid::Throw)throw std::invalid_argument("VIVID skin weights: rigid primitive in skinned mesh");
                if(rigid==Rigid::Skip)continue;
            }
            list.push_back({int(first),int(part.indexCount),int(palettes.size()),int(part.jointPalette.size()),skinId});
            keys.push_back(std::int64_t(mesh)<<32|std::int64_t(p));
            for(const auto joint:part.jointPalette) {
                const int node=joint<joints.size()?joints[joint]:-1;
                palettes.push_back(node>=0&&std::size_t(node)<model.nodes.size()?node:-1);
            }
        }
    }
};
// The skin of the only node that shows a mesh.
int skinOf(const render::Model& model,std::size_t mesh) {
    int skin=-1,owners=0;
    for(const auto& node:model.nodes)
        if(node.mesh==int(mesh)){skin=node.skin;++owners;}
    if(owners!=1||skin<0)throw std::invalid_argument("VIVID skin weights: ambiguous/unskinned mesh owner");
    return skin;
}
bool uploaded(const render::Model& model) {
    return model.vb.valid()||model.ib.valid()||model.geometryPoolPage||model.geometry;
}
void write(render::Model& model,std::size_t vertex,const SkinBytes& bytes) {
    auto& v=model.vertices[vertex];
    std::memcpy(v.joints,&bytes.joints,4);
    std::memcpy(v.weights,&bytes.weights,4);
}
} // namespace

std::vector<SkinSeamConflict> SkinSeamAnalysis::detect(const render::Model& model,std::size_t maxConflicts) {
    Pieces pieces;
    for(const auto& node:model.nodes)
        if(node.mesh>=0&&node.skin>=0)pieces.add(model,std::size_t(node.mesh),node.skin,Rigid::Skip);
    if(std::find(pieces.palettes.begin(),pieces.palettes.end(),-1)!=pieces.palettes.end())
        throw std::invalid_argument("VIVID skin seam: invalid palette joint");
    const ThreadMemory memory;
    std::int32_t state[1]={-1};
    const auto found=nemi_fdg_skin_seams(int(model.vertices.size()),items(std::span(model.indices)),items(std::span(pieces.list)),
        items(std::span(pieces.palettes)),items(std::span(pieces.keys)),int(std::min(maxConflicts,kMost)),items(std::span(state)));
    check(state[0]);
    std::vector<SkinSeamConflict> out;
    out.reserve(std::size_t(found.len));
    for(std::int64_t i=0;i<found.len;++i) {
        const auto& seam=found.ptr[i];
        const auto first=pieces.keys[std::size_t(seam.first)],other=pieces.keys[std::size_t(seam.other)];
        out.push_back({std::uint32_t(seam.vertex),std::size_t(first>>32),std::size_t(first&0xffffffff),
                       std::size_t(other>>32),std::size_t(other&0xffffffff)});
    }
    return out;
}

SkinWeightLodTransfer::Stats SkinWeightLodTransfer::apply(render::Model& model,std::size_t sourceMesh,std::size_t targetMesh,
                                                          const MorphLodMapping& mapping,std::span<const std::uint32_t> sourceIndices) {
    if(uploaded(model)||sourceMesh>=model.meshes.size()||targetMesh>=model.meshes.size()||sourceMesh==targetMesh)
        throw std::invalid_argument("VIVID skin LOD: requires distinct pre-upload CPU meshes");
    mapping.validate();
    if(mapping.targetVertexIds.empty()||mapping.samples.size()!=mapping.targetVertexIds.size()||
       sourceIndices.size()!=std::size_t(mapping.sourceTriangles)*3)
        throw std::invalid_argument("VIVID skin LOD: invalid correspondence");
    if(mapping.sourceVertices>model.vertices.size())
        throw std::invalid_argument("VIVID skin LOD: source/target vertex count mismatch");
    Pieces pieces;
    pieces.add(model,sourceMesh,skinOf(model,sourceMesh),Rigid::Throw);
    const std::size_t from=pieces.list.size();
    pieces.add(model,targetMesh,skinOf(model,targetMesh),Rigid::Throw);
    std::vector<render::float3> sourcePositions;
    sourcePositions.reserve(mapping.sourceVertices);
    for(std::size_t i=0;i<mapping.sourceVertices;++i)sourcePositions.push_back(model.vertices[i].pos);
    if(MorphLodMapping::fingerprint(sourcePositions,sourceIndices)!=mapping.sourceFingerprint)
        throw std::invalid_argument("VIVID skin LOD: source geometry fingerprint mismatch");
    // The mapping names exactly the vertices of the target mesh.
    std::vector<std::uint32_t> used;
    for(std::size_t i=from;i<pieces.list.size();++i) {
        const auto begin=model.indices.begin()+pieces.list[i].first;
        used.insert(used.end(),begin,begin+pieces.list[i].count);
    }
    std::sort(used.begin(),used.end());
    used.erase(std::unique(used.begin(),used.end()),used.end());
    if(used!=mapping.targetVertexIds)throw std::invalid_argument("VIVID skin LOD: target vertex set mismatch");
    const ThreadMemory memory;
    std::int32_t state[1]={-1};
    const auto bytes=nemi_fdg_skin_carry(items(std::span(model.vertices)),items(std::span(model.indices)),items(std::span(pieces.list)),
        items(std::span(pieces.palettes)),int(from),items(std::span(mapping.samples)),items(sourceIndices),items(std::span(mapping.targetVertexIds)),
        items(std::span(state)));
    check(state[0]);
    for(std::size_t i=0;i<std::size_t(bytes.len);++i)write(model,mapping.targetVertexIds[i],bytes.ptr[i]);
    return {std::size_t(bytes.len)};
}

float SkinWeightAuthoring::weightAt(const render::Model& model,std::size_t meshIndex,std::uint32_t vertex,const std::string& joint) {
    if(meshIndex>=model.meshes.size()||vertex>=model.vertices.size())
        throw std::invalid_argument("VIVID skin brush: missing mesh/vertex");
    Pieces pieces;
    pieces.add(model,meshIndex,skinOf(model,meshIndex),Rigid::Keep);
    const int node=model.findNode(joint);
    if(node<0)throw std::invalid_argument("VIVID skin brush: unknown bone");
    const ThreadMemory memory;
    std::int32_t state[1]={-1};
    const std::uint32_t asked[1]={vertex};
    const auto found=nemi_fdg_skin_weights(items(std::span(model.vertices)),items(std::span(model.indices)),items(std::span(pieces.list)),
        items(std::span(pieces.palettes)),items(std::span(asked)),node,items(std::span(state)));
    check(state[0]);
    return found.ptr[0];
}

bool SkinWeightAuthoring::brush(const render::Model& model,std::size_t meshIndex,std::uint32_t center,const std::string& joint,
                                float target,float radius,float strength,bool mirrorX,bool recordHistory) {
    if(meshIndex>=model.meshes.size()||center>=model.vertices.size()||!std::isfinite(target)||target<0||target>1||
       !std::isfinite(radius)||radius<=0||radius>10||!std::isfinite(strength)||strength<=0||strength>1||(recordHistory&&strokeStart_))return false;
    const int node=model.findNode(joint);
    if(node<0)return false;
    Pieces pieces;
    try {pieces.add(model,meshIndex,skinOf(model,meshIndex),Rigid::Keep);}
    catch(const std::invalid_argument&) {return false;}
    std::vector<SkinWish> known;
    for(const auto& [vertex,edit]:edits_)
        if(edit.joint==joint&&vertex<model.vertices.size())known.push_back({int(vertex),node,edit.weight});
    const ThreadMemory memory;
    std::int32_t state[1]={-1};
    const auto painted=nemi_fdg_skin_paint(items(std::span(model.vertices)),items(std::span(model.indices)),items(std::span(pieces.list)),
        items(std::span(pieces.palettes)),items(std::span(known)),int(center),node,target,radius,strength,mirrorX,4096,items(std::span(state)));
    if(state[0]!=0||painted.len==0)return false; // entire stroke rejected, no partial edits
    auto next=edits_;
    for(std::int64_t i=0;i<painted.len;++i) {
        const auto id=std::uint32_t(painted.ptr[i].vertex);
        if(next.size()>=65536&&!next.count(id))return false;
        next[id]={id,joint,painted.ptr[i].weight};
    }
    if(recordHistory)publish(std::move(next));
    else edits_=std::move(next);
    return true;
}

SkinWeightAuthoring::Result SkinWeightAuthoring::apply(render::Model& model) const {
    if(uploaded(model)||model.vertices.empty())
        throw std::invalid_argument("VIVID skin weights: requires private pre-upload CPU mesh");
    Pieces pieces;
    for(const auto& node:model.nodes)
        if(node.mesh>=0&&node.skin>=0)pieces.add(model,std::size_t(node.mesh),node.skin,Rigid::Skip);
    std::vector<SkinWish> wishes;
    for(const auto& [vertex,edit]:edits_) {
        const int node=model.findNode(edit.joint);
        if(node<0)throw std::invalid_argument("VIVID skin weights: unknown named joint");
        if(vertex>=model.vertices.size())check(1);
        wishes.push_back({int(vertex),node,edit.weight});
    }
    const ThreadMemory memory;
    std::int32_t state[1]={-1};
    const auto bytes=nemi_fdg_skin_set(items(std::span(model.vertices)),items(std::span(model.indices)),items(std::span(pieces.list)),
        items(std::span(pieces.palettes)),items(std::span(wishes)),items(std::span(state)));
    check(state[0]);
    for(std::size_t i=0;i<wishes.size();++i)write(model,std::size_t(wishes[i].vertex),bytes.ptr[i]);
    return {wishes.size(),pieces.list.size()};
}
} // namespace nemi::vivid

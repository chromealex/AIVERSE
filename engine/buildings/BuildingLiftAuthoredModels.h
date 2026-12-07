#pragma once
// Strict synthetic reference GLB adapter. Reuse the engine glTF loader;
// never retain the reference node translation in the movable CPU model.
#include "engine/buildings/BuildingLiftAuthoredCollision.h"
#include "engine/buildings/BuildingLiftRenderState.h"
#include "engine/render/Model.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <set>
#include <string>

namespace aiverse::building {
inline bool loadAuthoredLiftModels(const std::string& glb,const Json& resource,
                                  uint32_t feature,BuildingLiftRenderState::AuthoredModels& out,
                                  std::string* error=nullptr){
    auto fail=[&](const std::string& why){if(error)*error=why;return false;};
    if(glb.size()<28||glb.size()>32u*1024u*1024u||
       !BuildingLiftAuthoredCollision::planIds(resource,feature,1,4096))
        return fail("Invalid reference GLB or collision layout budget");
    auto u32=[&](size_t o){
        return uint32_t(uint8_t(glb[o]))|(uint32_t(uint8_t(glb[o+1]))<<8)|
               (uint32_t(uint8_t(glb[o+2]))<<16)|(uint32_t(uint8_t(glb[o+3]))<<24);
    };
    if(u32(0)!=0x46546c67u||u32(4)!=2||u32(8)!=glb.size())
        return fail("Expected complete GLB v2");
    const size_t jsonSize=u32(12);
    if(jsonSize>glb.size()-28||jsonSize%4||u32(16)!=0x4e4f534au||
       u32(24+jsonSize)!=0x004e4942u||u32(20+jsonSize)!=glb.size()-28-jsonSize)
        return fail("Expected one JSON and one BIN chunk");
    try{
        const auto json=Json::parse(glb.substr(20,jsonSize));
        const auto& motion=resource["motion"];
        const auto& nodes=json["nodes"];
        const auto& declared=motion["nodes"];
        if(!json["extras"]["synthetic"].boolean()||!nodes.isArray()||
           nodes.size()!=declared.size()||json["meshes"].size()!=nodes.size()||
           json["scenes"].size()!=1||json["scenes"][size_t(0)]["nodes"].size()!=nodes.size()||
           json["scene"].integer()!=0||json["buffers"].size()!=1||
           json["buffers"][size_t(0)].has("uri")||json["images"].size()||
           json["textures"].size()||json["animations"].size()||json["skins"].size()||
           json["extensionsUsed"].size()||json["extensionsRequired"].size())
            return fail("Unsupported synthetic reference model structure");
        const auto& anchor=json["extras"]["sourceAnchorM"];
        if(anchor.size()!=3)return fail("Missing reference anchor");
        for(size_t i=0;i<3;++i)
            if(!anchor[i].isNumber()||anchor[i].toDouble()!=motion["sourceAnchorM"][i].toDouble())
                return fail("Reference anchor differs from collision resource");
        std::map<std::string,const Json*> expected;
        for(const auto& n:declared.items())expected.emplace(n["id"].str(),&n);
        std::set<std::string> seen;
        std::set<int64_t> meshes,roots;
        for(const auto& root:json["scenes"][size_t(0)]["nodes"].items()){
            const auto idx=root.integer(-1);
            if(!root.isNumber()||idx<0||size_t(idx)>=nodes.size()||!roots.insert(idx).second)
                return fail("Invalid reference root inventory");
        }
        for(const auto& n:nodes.items()){
            const auto id=n["name"].str();
            const auto it=expected.find(id);
            const auto mesh=n["mesh"].integer(-1);
            if(it==expected.end()||!seen.insert(id).second||
               mesh<0||size_t(mesh)>=nodes.size()||!meshes.insert(mesh).second||
               n.has("matrix")||n.has("rotation")||n.has("scale")||n.has("children")||
               n.has("skin")||n.has("weights")||n.has("extensions")||
               n["translation"].size()!=3)
                return fail("Unexpected reference node: "+id);
            for(size_t i=0;i<3;++i)
                if(!n["translation"][i].isNumber()||
                   std::abs(n["translation"][i].toDouble()-(*it->second)["closedMm"][i].integer()/1000.)>1e-6)
                    return fail("Reference translation mismatch: "+id);
        }
        std::vector<std::string> warnings;
        auto model=render::loadGltf("authored-lift.glb",glb,
            [](const std::string&,std::string&){return false;},&warnings);
        if(!model||!warnings.empty()||model->nodes.size()!=nodes.size()||
           model->vertices.size()>500000||model->indices.size()>1500000||
           !model->images.empty()||!model->skins.empty()||!model->clips.empty())
            return fail("Reference GLB decode rejected or exceeds geometry budget");
        std::map<std::string,std::array<double,6>> bounds;
        for(const auto& row:resource["boxes"].items()){
            std::array<double,6> b{1e30,1e30,1e30,-1e30,-1e30,-1e30};
            for(const auto& box:row["boundsMm"].items())for(size_t i=0;i<3;++i){
                b[i]=std::min(b[i],box[i].integer()/1000.);
                b[i+3]=std::max(b[i+3],box[i+3].integer()/1000.);
            }
            bounds.emplace(row["id"].str(),b);
        }
        BuildingLiftRenderState::AuthoredModels staged;
        for(const auto& node:model->nodes){
            if(node.parent>=0||!node.children.empty()||node.mesh<0||
               size_t(node.mesh)>=model->meshes.size()||node.skin>=0||node.light>=0||
               !expected.contains(node.name))return fail("Decoded node inventory differs");
            const auto& mesh=model->meshes[size_t(node.mesh)];
            if(mesh.primitives.empty()||mesh.deformable||!mesh.lods.empty()||
               !mesh.materialBatches.empty()||mesh.shadowBatch.indexCount)
                return fail("Unsupported reference mesh");
            const auto& b=bounds.at(node.name);
            const std::array<double,6> actual{mesh.boundsMin.x,mesh.boundsMin.y,mesh.boundsMin.z,
                                              mesh.boundsMax.x,mesh.boundsMax.y,mesh.boundsMax.z};
            for(size_t i=0;i<6;++i)
                if(!std::isfinite(actual[i])||std::abs(actual[i]-b[i])>0.001)
                    return fail("Reference mesh/collision bounds mismatch: "+node.name);
            auto part=std::make_unique<render::Model>();
            part->path="authored-lift/"+node.name;
            part->materials=model->materials;
            render::MeshDef local;
            local.name=node.name;
            for(const auto& p:mesh.primitives){
                if(!p.indexCount||p.indexCount%3||!p.vertexCount||p.morphTargets||
                   !p.jointPalette.empty()||!p.variantMaterial.empty()||p.material<0||
                   size_t(p.material)>=part->materials.size()||
                   uint64_t(p.firstVertex)+p.vertexCount>model->vertices.size()||
                   uint64_t(p.firstIndex)+p.indexCount>model->indices.size())
                    return fail("Invalid rigid mesh primitive");
                auto copy=p;
                copy.firstVertex=uint32_t(part->vertices.size());
                copy.firstIndex=uint32_t(part->indices.size());
                part->vertices.insert(part->vertices.end(),model->vertices.begin()+p.firstVertex,
                    model->vertices.begin()+p.firstVertex+p.vertexCount);
                for(uint32_t i=0;i<p.indexCount;++i){
                    const auto idx=model->indices[p.firstIndex+i];
                    if(idx<p.firstVertex||idx-p.firstVertex>=p.vertexCount)
                        return fail("Reference primitive index escapes local vertex span");
                    part->indices.push_back(copy.firstVertex+idx-p.firstVertex);
                }
                local.primitives.push_back(std::move(copy));
            }
            part->meshes.push_back(std::move(local));
            render::Node localNode;localNode.name=node.name;localNode.mesh=0;localNode.runtimeMutable=true;
            part->nodes.push_back(std::move(localNode)); // identity bind transform
            part->batching.autoLod=false;
            part->batching.mergeRigid=false;
            part->batching.geometryPoolPolicy=render::Model::Batching::GeometryPoolPolicy::Dedicated;
            part->finalize();
            if(!staged.emplace(node.name,std::move(part)).second)
                return fail("Duplicate decoded node");
        }
        if(staged.size()!=expected.size())return fail("Missing decoded reference nodes");
        out=std::move(staged);
        if(error)error->clear();return true;
    }catch(const std::exception& e){return fail(e.what());}
}
} // namespace aiverse::building

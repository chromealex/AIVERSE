#pragma once
#include "engine/buildings/BuildingMaterialAssets.h"
#include "engine/buildings/BuildingRoomSight.h"
#include "engine/toolkit/BuildingInstances.h"
#include "engine/buildings/BuildingVisualGroups.h"
#include <set>
#include <map>
namespace nemi::building {
using namespace lib::systems;
// Each triangle belongs wholly to the shell or to one authored interior
// item. Split index streams, share the original vertices and materials.
// No extra geometry, collision, or duplicated textures.
inline std::unique_ptr<render::Model> runtimeRoomPartitionedBuildingModel(
    const StyledStructure& building,const BuildingImageByGuid& resolve,
    const std::string& name,std::string* error=nullptr,BuildingSurfaceCache* surfaces=nullptr){
    // This optional representation uses per-room frustum culling instead
    // of the monolithic authored LOD chain.
    auto base=building;base.visualLods.clear();
    auto model=runtimeTexturedBuildingModel(base,resolve,name,error,surfaces);
    if(!model||building.roomVisualRanges.empty())return model;
    const auto groups=buildingVisualGroups(building,building.mesh);
    model->meshes.clear();model->indices.clear();model->nodes.clear();
    auto append=[&](const BuildingVisualGroup& group){
        if(group.indices.empty())return;
        const auto& id=group.name;
        render::MeshDef mesh;mesh.name=id;
        for(const auto& [material,indices]:group.indices){
            render::Primitive p;p.material=material;p.firstIndex=uint32_t(model->indices.size());
            p.indexCount=uint32_t(indices.size());p.firstVertex=0;p.vertexCount=uint32_t(model->vertices.size());
            model->indices.insert(model->indices.end(),indices.begin(),indices.end());mesh.primitives.push_back(std::move(p));
        }
        render::Node node;node.name=id;node.mesh=int(model->meshes.size());
        model->meshes.push_back(std::move(mesh));model->nodes.push_back(std::move(node));
    };
    for(const auto& group:groups)append(group);
    for(size_t i=0;i<building.lights.size();++i){
        const auto& l=building.lights[i];render::Node node;node.name=l.id;node.light=int(i);
        node.t={l.position[0],l.position[1],l.position[2]};model->nodes.push_back(std::move(node));
    }
    model->batching.mergeRigid=false;model->batching.autoLod=false;model->finalize();
    return model;
}
// All-pass mask: use ONLY if the host explicitly certifies this view has
// no auxiliary shadow/reflection/capture requirements. Otherwise use the
// normal Renderer3D per-node frustum culling without a mask.
inline std::vector<uint8_t> buildingRoomNodeMask(const render::Model& model,const BuildingPortalVisibility& visibility){
    std::vector<uint8_t> mask(model.nodes.size(),1);
    if(visibility.conservativeFallback)return mask;
    for(size_t i=0;i<model.nodes.size();++i){
        const auto& n=model.nodes[i];if(n.mesh>=0&&n.name.rfind("room/",0)==0&&!visibility.visibleRooms.contains(n.name))mask[i]=0;
    }
    return mask;
}
} // namespace nemi::building

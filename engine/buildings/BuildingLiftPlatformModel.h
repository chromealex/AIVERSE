#pragma once
// CPU model for ONE movable lift platform. The static building generator
// omits that platform in runtime mode; the renderer owner creates this
// dedicated model once and moves its instance transform with platformPose().
#include "engine/buildings/BuildingRules.h"
#include "engine/buildings/RuntimeBuildingModel.h"
#include <engine/toolkit/BuildingCirculationRuntime.h>
#include <memory>
#include <stdexcept>
#include <string>

namespace nemi::building {
// Geometry is authored at (0,0,0); use buildingLiftPlatformWorldBounds or
// buildingLocalToWorld(pose.x0, yMm/1000, pose.z0, ...) to place its instance.
// Never regenerate/upload the platform per tick. Keep this model resident
// and advance only the game-owned instance transform.
namespace detail {
inline std::unique_ptr<render::Model> makeLiftMesh(
    const lib::systems::BuildingLiftPlatformPose& pose,
    const lib::systems::BuildingStyle& style,
    const std::string& name,float headroom){
    using namespace lib::systems;
    const float w=pose.x1-pose.x0,d=pose.z1-pose.z0;
    if(!(w>0.1f)||!(d>0.1f)||!(pose.thickness>0.05f))
        throw std::invalid_argument("Invalid lift platform extent");
    const int material=style.structure.plate>=0?
        style.structure.plate:style.shell;
    if(material<0||size_t(material)>=style.materials.size())
        throw std::invalid_argument("Lift platform material unavailable");
    buildingStyleDetail::Mesher mesh(1);
    // Keep the threshold open. All frame pieces share the deck material,
    // batch and transform. Thin trim follows the inside of the shaft.
    const auto boxes=rules::cabinBoxes(w,d,pose.thickness,headroom);
    for(const auto& b:boxes)mesh.box(0,b[0],b[1],b[2],b[3],b[4],b[5]);
    const float top=boxes.back()[4];
    StyledStructure geometry;
    geometry.mesh.materials={style.materials[size_t(material)]};
    geometry.mesh.vertices=std::move(mesh.v);
    geometry.mesh.parts.push_back({0,std::move(mesh.perMaterial[0])});
    geometry.mesh.boundsMin[0]=0;geometry.mesh.boundsMin[1]=0;
    geometry.mesh.boundsMin[2]=0;
    geometry.mesh.boundsMax[0]=w;geometry.mesh.boundsMax[1]=top;
    geometry.mesh.boundsMax[2]=d;
    auto model=runtimeBuildingModel(geometry,name);
    // Dynamic platform is never a candidate for merged rigid static
    // geometry: the owning game will move its render instance each tick.
    model->batching.mergeRigid=false;
    model->batching.geometryPoolPolicy=
        render::Model::Batching::GeometryPoolPolicy::Dedicated;
    model->batching.autoLod=false;
    if(!model->nodes.empty())model->nodes[0].runtimeMutable=true;
    return model;
}
} // namespace detail

inline std::unique_ptr<render::Model> runtimeLiftPlatformModel(
    const lib::systems::BuildingLiftPlatformPose& pose,
    const lib::systems::BuildingStyle& style,
    const std::string& name="procedural-lift-platform"){
    return detail::makeLiftMesh(pose,style,name,0.f);
}

inline std::unique_ptr<render::Model> runtimeLiftCabinModel(
    const lib::systems::BuildingLiftController& lift,
    const lib::systems::BuildingStyle& style,const std::string& name){
    const auto pose=lift.platformPose();
    std::vector<int64_t> floors;
    for(uint32_t floor=0;floor<lift.floorCount();++floor){
        const auto height=lift.floorHeightMm(floor);
        if(!height)return runtimeLiftPlatformModel(pose,style,name);
        floors.push_back(*height);
    }
    // Low service lifts keep their bare deck rather than reducing clearance.
    return detail::makeLiftMesh(pose,style,name,rules::cabinRoom(floors,pose.thickness));
}
} // namespace nemi::building

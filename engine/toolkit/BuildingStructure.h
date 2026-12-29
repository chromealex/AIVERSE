#pragma once
// Structures: a whole building as one armoured hull (unit bases, outposts, depots, landing platforms) rather
// than floors with windows. The style file's `structures` block describes kinds (size, hull height and taper,
// side modules, a superstructure tower, gates, landing legs, thrusters, roof props); `structure` names the
// materials (hull, plates, team-coloured plates, dark parts, pad, glow, beacons, exhaust, slit windows).
// dressStructure() builds the mesh and simple collision boxes for one structure.
//
// Presentation (float), deterministic per kind + style + seed. Front (gates) = -Z; origin = the footprint's
// minimum corner on the ground; quarter-turn yaw as building-gen.
#include "BuildingStyle.h"
namespace nemi::lib::systems {
// All zero preserves legacy style dimensions. Explicit dimensions are the final envelope,
// including projecting components, props, foundations and gates in the mesh.
struct StructureSize{float width=0,height=0,depth=0;};
struct StyledBuildingLight {std::string id;std::array<float,3> position,color;float intensity=1,range=0;};
struct StyledBuildingLod {uint32_t detailLevel=0;float maxPixels=0;StyledMesh mesh;};
struct BuildingRoomVisualRange {std::string roomId;uint32_t firstVertex=0,vertexCount=0;};
struct StyledStructure{StyledMesh mesh;std::vector<BuildingBox> boxes;std::vector<Vec3> gates;
    StructureSize constructionSize{}; // actual authored body dimensions, before any rigid translation
    StructureSize fitResidual{}; // signed unsatisfied W/H/D after last attempt
    std::string fitError; // empty when successful; intended for Studio diagnostics
    uint32_t fitIterations=0;
    std::vector<StyledBuildingLight> lights;
    std::vector<BuildingRoomVisualRange> roomVisualRanges;
    std::vector<StyledBuildingLod> visualLods; // no collision or gameplay data
};   // gates: ground points in front of each gate
// A structure whose body has the size `body` (engine/fledge/house_hull.fdg); what stands out of it comes on top.
StyledStructure dressStructureGeometry(const BuildingStyle& st,const std::string& kindId,uint64_t seed,Vec3 origin={},uint32_t yaw=0,StructureSize body={},BuildingGenerationOptions opts={});
// The requested Width/Height/Depth are bounds on the complete finished mesh.
// Solve the *construction* dimensions, never scale the output geometry.
// Door leaves, hazard strips, support thicknesses and roof props therefore
// retain their world-space dimensions. Unachievable requests fail explicitly.
StyledStructure dressStructure(const BuildingStyle& st,const std::string& kindId,uint64_t seed,Vec3 origin={},uint32_t yaw=0,StructureSize size={},BuildingGenerationOptions opts={});
// Backwards-compatible overloads accepting a bare BuildingDetailMode.
inline StyledStructure dressStructureGeometry(const BuildingStyle& st,const std::string& kindId,uint64_t seed,Vec3 origin,uint32_t yaw,StructureSize body,BuildingDetailMode detail){
    return dressStructureGeometry(st,kindId,seed,origin,yaw,body,BuildingGenerationOptions{detail,0,0.f});
}
inline StyledStructure dressStructure(const BuildingStyle& st,const std::string& kindId,uint64_t seed,Vec3 origin,uint32_t yaw,StructureSize size,BuildingDetailMode detail){
    return dressStructure(st,kindId,seed,origin,yaw,size,BuildingGenerationOptions{detail,0,0.f});
}
// Semantic LOD1..LOD3 chain for dressStructure() presets: packed into base.visualLods
// so BuildingGlbWriter::addSemanticLods() emits ONE unified .glb with shared textures
// and extras.aiverseLods (never used for STRATA single-LOD0 assets).
void generateStructureVisualLods(const BuildingStyle& st,const std::string& kindId,uint64_t seed,Vec3 origin,uint32_t yaw,StructureSize size,StyledStructure& base,BuildingGenerationOptions opts={});
}

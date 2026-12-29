#pragma once
// CPU-only functional layout graph: exact openings, structural wall segments,
// movable panels, and semantic sockets. No style/material, game, editor, ECS
// or renderer dependency. Distances are metres. Side coordinates run +X on
// front/back and +Z on left/right (building-local axes).
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::lib::systems {

enum class BuildingFeatureKind : uint8_t {
    LargeGate, SmallGate, PersonnelDoor, SlidingRoof, Window, Stairs, Elevator, FireEscape, Ladder
};
enum class BuildingFeatureSide : uint8_t { Front, Back, Left, Right };
enum class BuildingBalconySupport : uint8_t { Cantilever, Columns };
enum class BuildingStairKind : uint8_t { Switchback = 0, PublicU = 1, Straight = 2, Spiral = 3 };
enum class BuildingStairMaterial : uint8_t { Concrete = 0, Steel = 1, Timber = 2, Stone = 3 };
enum class BuildingElevatorShaftKind : uint8_t { Open = 0, Concrete = 1, SteelFrame = 2, Glass = 3 };
inline const char* buildingStairKindName(BuildingStairKind k){
    constexpr const char* n[]={"switchback","public-u","straight","spiral"};
    return uint8_t(k)<4?n[uint8_t(k)]:"unknown";
}
inline const char* buildingStairMaterialName(BuildingStairMaterial m){
    constexpr const char* n[]={"rc","steel","timber","stone"};
    return uint8_t(m)<4?n[uint8_t(m)]:"unknown";
}
inline const char* buildingElevatorShaftName(BuildingElevatorShaftKind s){
    constexpr const char* n[]={"open","concrete","steel-frame","glass"};
    return uint8_t(s)<4?n[uint8_t(s)]:"unknown";
}
struct BuildingFeature {
    BuildingFeatureKind kind=BuildingFeatureKind::PersonnelDoor;
    BuildingFeatureSide side=BuildingFeatureSide::Front;
    uint32_t count=1;
    float width=1.2f,height=2.4f,depth=0.f;
    float open=0.f;
    // Negative means automatic placement. For wall features, position is the
    // group centre along that wall; count>1 repeats with 'spacing' clear gap.
    // For roof: position = X centre, positionZ = Z centre.
    float position=-1.f,positionZ=-1.f,spacing=0.35f;
    uint32_t floor=0;
    float sill=0.9f;
    // -1 = original outer envelope facade. Otherwise a room-grid line.
    int wallLine=-1;
    // Optional deck projecting from an upper personnel door into an empty grid cell.
    float balconyDepth=0.f;
    BuildingBalconySupport balconySupport=BuildingBalconySupport::Cantilever;
    // ARCHON vertical circulation & tactical exterior climb options (append-only defaults).
    BuildingStairKind stairKind=BuildingStairKind::Switchback;
    BuildingStairMaterial stairMaterial=BuildingStairMaterial::Concrete;
    BuildingElevatorShaftKind shaftKind=BuildingElevatorShaftKind::Open;
    bool safetyCage=true;
    bool roofAccess=true;
    float landingDepth=0.f; // 0 = automatic ARCHON landing (1.2m residential, 1.8m public-u)
    // Windows only (append-only default): a runtime-operable sash. The lower
    // sash slides up behind the fixed upper pane; `open` is its initial pose.
    // Doors, gates and the sliding roof are always runtime-operable.
    bool operable=false;
};
enum class FunctionalRoofProfile : uint8_t { Flat, Gable, Shed, Barrel, Hip, Dome, Terrace, Pagoda };
enum class BuildingInteriorProfile : uint8_t { None, Residential, Office, Industrial, Commercial, Mixed };
enum class BuildingRoomUse : uint8_t { Lounge, Bedroom, Kitchen, Office, Meeting, Workshop, Storage, Retail, Circulation, Empty };
enum class BuildingFurnitureKind : uint8_t { Sofa, Bed, Desk, Table, Cabinet, Bench, Counter, Machine, Shelf, Crate };
inline const char* buildingInteriorProfileName(BuildingInteriorProfile p){
    constexpr const char* names[]={"none","residential","office","industrial","commercial","mixed"};
    return uint8_t(p)<6?names[uint8_t(p)]:"unknown";
}
inline const char* buildingRoomUseName(BuildingRoomUse p){
    constexpr const char* names[]={"lounge","bedroom","kitchen","office","meeting","workshop","storage","retail","circulation","empty"};
    return uint8_t(p)<10?names[uint8_t(p)]:"unknown";
}
inline const char* buildingFurnitureName(BuildingFurnitureKind p){
    constexpr const char* names[]={"sofa","bed","desk","table","cabinet","bench","counter","machine","shelf","crate"};
    return uint8_t(p)<10?names[uint8_t(p)]:"unknown";
}
struct BuildingRoomUseOverride {
    uint32_t floor=0,x=0,z=0;BuildingRoomUse use=BuildingRoomUse::Empty;
    // Legacy aggregate initialization still explicitly overrides use.
    // -1 inherits the building default; boolean overrides are 0 or 1.
    bool overrideUse=true;
    int8_t furnitureDensity=-1,lighting=-1,decor=-1;
};
enum class BuildingDamageKind : uint8_t { Wall, Window, Roof };
inline const char* buildingDamageKindName(BuildingDamageKind kind){
    switch(kind){case BuildingDamageKind::Wall:return "wall";case BuildingDamageKind::Window:return "window";case BuildingDamageKind::Roof:return "roof";}
    return "unknown";
}
struct BuildingDamageZone {
    BuildingDamageKind kind=BuildingDamageKind::Wall;
    std::array<float,3> minimum{},maximum{};
};
struct FunctionalBuildingRecipe {
    float width=16.f,height=8.f,depth=12.f;
    uint64_t seed=1;
    uint32_t floors=1,roomsX=1,roomsZ=1;
    std::vector<BuildingFeature> features;
    // Final height includes the optional cap. Existing recipes remain flat.
    FunctionalRoofProfile roofProfile=FunctionalRoofProfile::Flat;
    float roofRise=0.f;
    // Row-major occupancy, front to back; empty means legacy full rectangle.
    std::vector<std::string> footprint;
    // Optional explicit masks, one per storey. Upper cells require support below.
    std::vector<std::vector<std::string>> floorFootprints;
    bool walkableSetbacks=false;
    // Front-left, front-right, back-right, back-left cut distances in metres.
    std::array<float,4> cornerChamfers{};
    BuildingInteriorProfile interiorProfile=BuildingInteriorProfile::None;
    uint32_t furnitureDensity=3;
    bool interiorLighting=false,interiorDecor=false;
    std::vector<BuildingRoomUseOverride> roomUses;
    std::vector<BuildingDamageZone> damageZones;
    // Opt-in ARCHON structural exterior shell dressing, sub-grade foundation skirt & STRATA detail scaling.
    bool pgsExterior=false;
    float footingDepth=0.f;
    uint8_t detailMode=0; // 0=standard, 1=strata
    uint32_t targetTriangles=0;
    std::string facadeSign;
    bool roofParapet=false;
};
inline const char* functionalRoofProfileName(FunctionalRoofProfile profile){
    switch(profile){
      case FunctionalRoofProfile::Flat:return "flat";
      case FunctionalRoofProfile::Gable:return "gable";
      case FunctionalRoofProfile::Shed:return "shed";
      case FunctionalRoofProfile::Barrel:return "barrel";
      case FunctionalRoofProfile::Hip:return "hip";
      case FunctionalRoofProfile::Dome:return "dome";
      case FunctionalRoofProfile::Terrace:return "terrace";
      case FunctionalRoofProfile::Pagoda:return "pagoda";
    }
    return "unknown";
}
enum class BuildingGraphPart : uint8_t {
    Floor, Wall, Trim, DoorLeaf, Roof, RoofPanel, WindowPane, Partition,
    StairTread, StairLanding, ElevatorPlatform, ElevatorGuide,
    StairStringer, StairRailing, LadderRail, LadderRung, ShaftWall
};
struct BuildingGraphSolid {
    BuildingGraphPart part=BuildingGraphPart::Wall;
    float x0=0,y0=0,z0=0,x1=0,y1=0,z1=0;
    uint32_t featureIndex=UINT32_MAX;
    // Optional graph-authored corner heights in x0z0,x1z0,x1z1,x0z1 order.
    std::array<float,4> roofTop{-1.f,-1.f,-1.f,-1.f};
    bool collisionOnly=false;
    uint32_t furnitureIndex=UINT32_MAX;
    bool damageCut=false;
};
struct BuildingGraphSocket {
    std::string id; // stable within one recipe: entrance/<feature>/<copy> or roof/<feature>
    BuildingFeatureKind kind=BuildingFeatureKind::PersonnelDoor;
    BuildingFeatureSide side=BuildingFeatureSide::Front;
    uint32_t featureIndex=0,repeatIndex=0;
    float x=0,y=0,z=0;
    float width=0,height=0,depth=0,open=0;
    // Actual local facade plane; negative retains legacy outer bounds.
    float wallPlane=-1.f;
    uint32_t floor=0;
    float openingBottom=.24f; // closed door lower edge in building-local metres
    bool operable=false;      // window with a runtime sash (doors/gates/roof are implicit)
};
inline float buildingSocketWallPlane(const BuildingGraphSocket& s,float W,float D){
    if(s.wallPlane>=0.f)return s.wallPlane;
    return s.side==BuildingFeatureSide::Back?D:s.side==BuildingFeatureSide::Right?W:0.f;
}
struct BuildingGraphRoom {std::string id;uint32_t floor=0,x=0,z=0;float x0=0,y0=0,z0=0,x1=0,y1=0,z1=0;};
enum class BuildingConnectionKind : uint8_t { Passage, Stair, Elevator, Ladder };
struct BuildingGraphConnection {std::string id,from,to;uint32_t floor=0;float x=0,y=0,z=0,width=1.2f,height=2.2f;
    BuildingConnectionKind kind=BuildingConnectionKind::Passage;
};
// Authored aperture overlap with a ground-floor room, not a clearance guarantee.
struct BuildingExteriorAperture {std::string socketId,roomId;float start=0,end=0;};
struct BuildingGraphTerrace {uint32_t floor=0,x=0,z=0;float x0=0,y=0,z0=0,x1=0,z1=0;};
struct BuildingGraphBalcony {std::string socketId;uint32_t floor=0,x=0,z=0;float x0=0,y=0,z0=0,x1=0,z1=0;BuildingBalconySupport support=BuildingBalconySupport::Cantilever;};
struct BuildingTerraceAccess {std::string socketId,roomId;uint32_t floor=0,x=0,z=0;};
struct BuildingRoofSection {float x0=0,z0=0,x1=0,z1=0,base=0,rise=0;bool ridgeAlongX=false;};
struct BuildingGraphVisualPrism {BuildingGraphPart part;float y0,y1;std::vector<std::array<float,2>> polygon;};
struct BuildingGraphRoomUse {std::string roomId;BuildingRoomUse use;};
struct BuildingGraphFurniture {std::string id,roomId;uint32_t floor;BuildingFurnitureKind kind;float x0,y0,z0,x1,y1,z1;};
enum class BuildingFurnitureAction : uint8_t { Sit, Rest, Work, Inspect, Store, Operate };
inline const char* buildingFurnitureActionName(BuildingFurnitureAction a){
    constexpr const char* names[]={"sit","rest","work","inspect","store","operate"};return uint8_t(a)<6?names[uint8_t(a)]:"unknown";
}
struct BuildingFurnitureSocket {std::string id,furnitureId,roomId;uint32_t floor;BuildingFurnitureAction action;float x,y,z,targetX,targetY,targetZ;};
struct BuildingGraphInteriorLight {std::string id,roomId;uint32_t floor;float x,y,z,ceiling;std::array<float,3> color;float intensity,range;};
struct BuildingGraphDecor {std::string id,roomId;uint32_t floor;float x0,y0,z0,x1,y1,z1;};
struct BuildingRemovedDamage {uint32_t zone=0;BuildingGraphSolid solid;};
struct BuildingStairMetrics {
    uint32_t featureIndex=0,floor=0;
    BuildingStairKind kind=BuildingStairKind::Switchback;
    BuildingStairMaterial material=BuildingStairMaterial::Concrete;
    int totalSteps=0;
    float riser=0.15f,tread=0.30f,blondelSum=0.60f,landingDepth=1.2f;
    float centerX=0.f,centerZ=0.f,radius=0.f,bottomY=0.f,topY=0.f;
    float wellX0=0.f,wellZ0=0.f,wellX1=0.f,wellZ1=0.f;
};
struct BuildingExteriorAccess {
    std::string id;
    BuildingFeatureKind kind=BuildingFeatureKind::FireEscape;
    BuildingFeatureSide side=BuildingFeatureSide::Front;
    uint32_t featureIndex=0,floorFrom=0,floorTo=1;
    float entryX=0.f,entryY=0.f,entryZ=0.f;
    float exitX=0.f,exitY=0.f,exitZ=0.f;
    float width=1.f;
    bool safetyCage=false;
};
struct BuildingStructureGraph {
    std::vector<BuildingGraphSolid> solids;
    std::vector<BuildingGraphSocket> sockets;
    std::vector<BuildingGraphRoom> rooms;
    std::vector<BuildingGraphConnection> connections;
    std::string error;
    std::vector<BuildingExteriorAperture> exteriorApertures;
    std::vector<BuildingGraphTerrace> terraces;
    std::vector<BuildingTerraceAccess> terraceAccess;
    std::vector<BuildingGraphBalcony> balconies;
    std::vector<BuildingRoofSection> roofSections;
    std::vector<BuildingGraphVisualPrism> visualPrisms;
    std::vector<std::array<float,2>> footprintPolygon;
    std::vector<BuildingGraphRoomUse> roomUses;
    std::vector<BuildingGraphFurniture> furniture;
    std::vector<BuildingFurnitureSocket> furnitureSockets;
    std::vector<BuildingGraphInteriorLight> interiorLights;
    std::vector<BuildingGraphDecor> interiorDecor;
    std::vector<BuildingRemovedDamage> removedDamage;
    std::vector<BuildingStairMetrics> stairs;
    std::vector<BuildingExteriorAccess> exteriorAccess;
    explicit operator bool() const noexcept {return error.empty();}
};
inline const char* buildingFeatureName(BuildingFeatureKind kind) {
    switch(kind){
      case BuildingFeatureKind::LargeGate:return "large-gate";
      case BuildingFeatureKind::SmallGate:return "small-gate";
      case BuildingFeatureKind::PersonnelDoor:return "personnel-door";
      case BuildingFeatureKind::SlidingRoof:return "sliding-roof";
      case BuildingFeatureKind::Window:return "window";
      case BuildingFeatureKind::Stairs:return "stairs";
      case BuildingFeatureKind::Elevator:return "elevator";
      case BuildingFeatureKind::FireEscape:return "fire-escape";
      case BuildingFeatureKind::Ladder:return "ladder";
    }
    return "unknown";
}
inline const char* buildingFeatureSideName(BuildingFeatureSide side) {
    switch(side){
      case BuildingFeatureSide::Front:return "front";
      case BuildingFeatureSide::Back:return "back";
      case BuildingFeatureSide::Left:return "left";
      case BuildingFeatureSide::Right:return "right";
    }
    return "unknown";
}
// What is wrong with a recipe; empty if it can be built.
std::string validateFunctionalRecipe(const FunctionalBuildingRecipe& recipe);
// Rooms, walls, openings, stairs, roofs, furniture and lights of a recipe (engine/fledge/house_rooms.fdg).
BuildingStructureGraph buildFunctionalStructureGraph(const FunctionalBuildingRecipe& recipe);
} // namespace nemi::lib::systems

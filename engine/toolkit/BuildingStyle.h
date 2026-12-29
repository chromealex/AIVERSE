#pragma once
// Building styles: the look of a generated building (building-gen) as data. A style file says which
// materials the building uses and how its outside is dressed - wall cladding panels, floor bands with light
// strips, a plinth, corner pillars, window and door frames with glass, a parapet, roof blocks and roof props.
// The code knows only these generic elements; a setting (sci-fi, medieval, wasteland, ...) is a style file,
// so a new setting is new data, not new code. dressBuilding() turns the same definition + seed that
// building-gen uses for collision into a presentation mesh that matches it: every window, the door and the
// walls are exactly where the collision has them, so what the player sees is what they can walk through.
//
// Presentation only (float); the decoration is still deterministic per definition + style + seed (engine
// Random), so every client builds the same mesh. Output: vertices (position, normal, world-metre UV) and one
// index list per used material, ready for a Model or a glTF export (tools/buildings).
#include "engine/toolkit/BuildingGen.h"
#include "BuildingSurfacePattern.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <string>
#include <vector>
namespace nemi::lib::systems {
using StyleRgb=std::array<float,3>;
struct StyleTextureGuidSlots {
    std::string baseColor,metallicRoughness,normal,occlusion,emissive;
    bool operator==(const StyleTextureGuidSlots&)const=default;
};
struct StyleMaterial{
    std::string id;StyleRgb color{0.5f,0.5f,0.5f};float metallic=0,roughness=0.8f;
    StyleRgb emissive{0,0,0};float emissiveStrength=1;
    StyleTextureGuidSlots textures;
    std::array<float,2> uvScale{1.f,1.f},uvOffset{0.f,0.f};
    float uvRotation=0.f; // radians, shared by all PBR texture channels
    float normalScale=1.f,occlusionStrength=1.f;
    // Append new fields to preserve positional aggregate initializers across
    // native tools and existing game clients.
    std::string surfacePattern; uint32_t surfaceSeed=0; int surfaceResolution=128;
    std::string signText; // optional Cyrillic/Latin procedural signage texture override
    bool operator==(const StyleMaterial&)const=default;
};
struct StyleRange{float lo=0,hi=0;};
struct StyleLight{int material=-1;float height=0.06f,chance=0;};   // an emissive strip; material -1 = none
struct BuildingStyleProp{enum Kind{Box,Mast,Tank,Stack,Dish}kind=Box;int material=-1;uint32_t min=0,max=0;StyleRange x{0.6f,1.2f},y{0.4f,1},z{0.6f,1.2f};StyleLight tip;};
// A whole structure (hull-style building: one armoured hull, not floors): sizes in metres, fractions of the hull.
// Shared geometric grammar, orthogonal to setting and gameplay role.
enum class StructureMassing : uint8_t { Bastion, Spire, TwinBay, Terraced };
// Large authored shapes, in footprint-relative units. Materials come from the
// style palette; no engine/gameplay function name appears in this geometry API.
struct StructureForm {
    enum class Kind : uint8_t { Pod, Silo, Pylon, Gantry, Arch, Dome, SweptHull };
    Kind kind=Kind::Pod;
    float x=0.5f,z=0.5f,width=0.25f,height=0.25f,depth=0.25f;
    float level=0.8f,taper=0.1f,chance=1.f;
    float stepX=0.f,stepZ=0.f;
    uint32_t repeat=1;
    int material=-1;
};
enum class StructureBody : uint8_t { Armour, Gable, Spire, Barrel, Stacked, Facet, Bulb, Shed, Flat, Ziggurat, Pyramid, Pagoda, Greenhouse, Terrace, Dome };
enum class FoundationKind : uint8_t { Pad, Plinth, Slab, Piles, None };
enum class PortalKind : uint8_t { Shutter, TimberArch, Storefront, Industrial, Scrap };
enum class WindowArch : uint8_t { None, Round, Pointed };
enum class StructuralSystem : uint8_t { None, Masonry, Timber, RcFrame, SteelFrame, ScrapFrame };
enum class BuildingDetailMode : uint8_t { Standard = 0, Strata = 1, Lod1 = 2, Lod2 = 3, Lod3 = 4 };
enum class WindowLightingMode : uint8_t { Day = 0, EveningZones = 1, AllLit = 2 };
struct BuildingGenerationOptions {
    BuildingDetailMode detail=BuildingDetailMode::Standard;
    uint32_t targetTriangles=0; // 0 = mode default; >0 scales STRATA physical detail toward requested triangle budget
    float footingDepth=0.f;     // sub-grade foundation skirt/pile depth below y=0 for sloped TerraWeave terrain
    WindowLightingMode windowLighting=WindowLightingMode::Day; // coherent room/storey lighting (no random stickers in daylight)
    std::string facadeSign{};   // optional override Cyrillic/Latin signage text for billboards/facia signs
};
struct StructureKind{
    StructureBody body=StructureBody::Armour;
    std::string id;StructureMassing massing=StructureMassing::Bastion;float width=12,depth=12;StyleRange height{6,8};float taper=0.15f,chamfer=1.6f,roofRise=0.7f,teamChance=0.25f;uint32_t bands=3;
    uint32_t modulesMin=0,modulesMax=0;StyleRange moduleWidth{0.25f,0.4f},moduleDepth{0.4f,0.7f},moduleHeight{0.45f,0.7f};
    float towerChance=0;StyleRange towerWidth{0.25f,0.4f},towerDepth{0.25f,0.4f},towerHeight{2,3.5f};
    float doorWidth=0.4f,doorHeight=0.55f;uint32_t doors=1;bool legs=false;uint32_t thrusters=0;float pad=1.2f;
    std::vector<BuildingStyleProp> props;
    std::vector<StructureForm> forms; // major structure composition, before small props
    // Role-authored façade rhythm and roof scale for primary architecture.
    float facadeBay=4.f,facadeStorey=3.1f,glazingFraction=.65f,profileRoofScale=1.f;
    // Optional per-kind architectural overrides (-1 = inherit style setting).
    int wallMaterial=-1,roofMaterial=-1;
    float jetty=-1.f,cantileverStep=-1.f;
    int8_t timberFrame=-1,quoinsFullHeight=-1,buttresses=-1,battlements=-1;
    int8_t chimney=-1,dormers=-1,shutters=-1,windowArch=-1,parapet=-1;
    int8_t structuralSystem=-1,foundationKind=-1,portalKind=-1;
    int8_t diagridFacade=-1,rooftopBillboard=-1;
    std::string facadeSign;
};
enum class InteriorForm : uint8_t { Plain, Layered, Monumental, Ribbed, Faceted, Organic, Pressure };
enum class InteriorSupport : uint8_t { Legs, Trestle, Buttress, Pipe, Rail, Pedestal, Organic, Salvage, Column, Plinth, Sled };
enum class InteriorFixture : uint8_t { Panel, Lantern, Ring, Strip, Cage, Orb, Layered };
enum class InteriorDecor : uint8_t { Plain, Vessel, Crystal, Gauge, Terminal, Plant, Relic, Stack };
struct BuildingInteriorGrammar {
    InteriorForm form=InteriorForm::Plain;
    InteriorSupport support=InteriorSupport::Legs;
    InteriorFixture fixture=InteriorFixture::Panel;
    InteriorDecor decor=InteriorDecor::Plain;
    int finish=-1,frame=-1,accent=-1,emitter=-1;
    StyleRgb lightTint{1,1,1};
    float lightGain=1;
};
struct BuildingStyle{
    std::string id,name;
    std::vector<StyleMaterial> materials;
    std::vector<std::map<int,StyleRgb>> palettes;   // seeded colour sets: material -> colour (and emissive for lights)
    int shell=-1,interior=-1,roof=-1;               // collision boxes: outer walls, everything inside, the roof slab
    struct Panels{int material=-1,accent=-1;float width=2,height=0,gap=0.05f,accentChance=0;StyleRange depth{0.03f,0.06f};}panels;
    struct Base{int material=-1;float height=0.6f,depth=0.15f;}base;
    struct Band{int material=-1;float height=0.3f,depth=0.12f;StyleLight light;}band;
    struct Corners{int material=-1;float width=0.5f,depth=0.12f,chamfer=0;}corners;   // chamfer > 0: heavy cut-corner blocks
    struct Window{
        int frame=-1,glass=-1,lit=-1;float width=0.1f,depth=0.1f,litChance=0,hood=0;StyleLight strip;
        float recess=0.f,sillDepth=0.f,lintelHeight=0.f;
        int mullionCols=1,mullionRows=1;
        bool shutters=false;int shutterMaterial=-1;
        WindowArch arch=WindowArch::None;
    }window;   // hood > 0: armoured lid over each window
    struct Door{int frame=-1;float width=0.15f,depth=0.15f;StyleLight light;int canopy=-1;float canopyDepth=1.2f,canopyHeight=0.2f;}door;
    struct Parapet{int material=-1;float height=0.7f,width=0.3f;StyleLight light;}parapet;
    struct RoofBlocks{int material=-1;uint32_t min=0,max=0;StyleRange width{0.2f,0.4f},depth{0.2f,0.4f},height{1.5f,3};StyleLight light;}roofBlocks;
    using Prop=BuildingStyleProp;
    std::vector<Prop> props;
    struct StructureMaterials{int hull=-1,plate=-1,team=-1,dark=-1,pad=-1,glow=-1,beacon=-1,exhaust=-1,window=-1;}structure;
    std::vector<StructureKind> structures;
    const StructureKind* structureKind(const std::string& id)const{for(const auto& k:structures)if(k.id==id)return &k;return nullptr;}
    struct Crown{int material=-1;float height=0.8f,out=0.6f;StyleLight light;}crown;   // slanted visor round the top, mitred corners
    struct Skirt{int material=-1;float height=2,out=1,plate=2.4f,gap=0.08f;}skirt;   // sloped armour round the ground floor
    struct Buttresses{int material=-1;float width=0.7f,out=1.1f,height=0.5f,chance=1;}buttresses;   // wedges between window columns; height = fraction of the walls
    struct Pipes{int material=-1,bracket=-1;float radius=0.14f,chance=0.3f;}pipes;   // down pipes between window columns, bent over the parapet
    struct Hazard{int material=-1,back=-1;float stripe=0.3f,height=0.4f;}hazard;   // diagonal stripes over the door and on its canopy
    struct Ribs{int material=-1;float width=0.18f,depth=0.25f,chance=0;StyleLight light;}ribs;            // vertical fins between window columns
    struct Sign{int material=-1,frame=-1;float chance=0,width=0.6f,depth=0.45f;StyleRange height{0.4f,0.7f};}sign;   // vertical light sign on a corner
    // Proportions a setting implies (ribbon windows, tall floors); applyBuildingStyle() writes them into a BuildingDef.
    BuildingInteriorGrammar interiorGrammar;
    struct Foundation{
        FoundationKind kind=FoundationKind::Pad;
        int material=-1,capMaterial=-1,beamMaterial=-1;
        float height=0.55f,out=0.22f,pileRadius=0.28f,footingDepth=0.f;
        bool beacons=true;
    }foundation;
    struct Engineering{
        StructuralSystem system=StructuralSystem::None;
        float columnGridMin=5.0f,columnGridMax=6.5f;
        float beamSpanRatio=10.f,trussSpanRatio=9.f;
        float columnBaseSize=0.42f,cantileverStep=0.f,scrapIrregularity=0.f;
        bool spiderGlazing=false,corrugatedCladding=false,crossBracing=false,exposedTrusses=false;
        bool diagridFacade=false,rooftopBillboard=false;
        int frameMaterial=-1,secondaryMaterial=-1,claddingMaterial=-1;
    }engineering;
    struct Portal{
        PortalKind kind=PortalKind::Shutter;
        int frame=-1,leaf=-1,canopy=-1,steps=-1,accent=-1;
        float porchDepth=0.95f;
        bool hasPorch=true,hasSteps=true;
    }portal;
    struct Facade{
        int groundMaterial=-1,upperMaterial=-1,corbelMaterial=-1;
        float jetty=0.f;
        bool timberFrame=false,timberBraces=true,timberOnGround=false;
        int timberMaterial=-1;
        float timberWidth=0.18f,timberDepth=0.07f;
        bool quoins=false,quoinsUpper=false;
        int quoinMaterial=-1;
        float quoinWidth=0.55f,quoinHeight=0.38f,quoinDepth=0.08f;
        bool pilasters=false;
        int pilasterMaterial=-1;
        float pilasterWidth=0.28f,pilasterDepth=0.14f;
        int corniceMaterial=-1;
        float corniceHeight=0.22f,corniceOut=0.18f;
        bool buttresses=false;
        int buttressMaterial=-1;
        float buttressWidth=0.55f,buttressOut=0.70f;
    }facade;
    struct RoofStyle{
        float eaveOverhang=0.f,gableOverhang=0.f,thickness=0.22f;
        int trimMaterial=-1,gableMaterial=-1,chimneyMaterial=-1,parapetMaterial=-1,copingMaterial=-1;
        bool bargeboard=false,ridgeBeam=false,rafterTails=false,gableTimber=false;
        bool chimney=false,dormers=false,parapet=false,battlements=false;
        float parapetHeight=0.75f;
    }roofStyle;
    struct Proportions{bool window=false,door=false,floorHeight=false;uint32_t minFloors=1,maxFloors=10;Real windowWidth,windowHeight,windowSill,windowSpacing,doorWidth,doorHeight,floor;}proportions;
};
// Writes the style's proportions into the definition; keeps the definition unchanged when the result would not
// fit (the caller's footprint and agent win). Returns whether the style's proportions were applied.
bool applyBuildingStyle(BuildingDef& d,const BuildingStyle& s);
struct StyledVertex{float pos[3],nrm[3],uv[2];};
struct StyledPart{int material=0;std::vector<uint32_t> indices;};
struct StyledMesh{
    std::vector<StyledVertex> vertices;std::vector<StyledPart> parts;std::vector<StyleMaterial> materials;   // materials after the palette
    float boundsMin[3]{0,0,0},boundsMax[3]{0,0,0};
    size_t triangles()const{size_t n=0;for(const auto& p:parts)n+=p.indices.size()/3;return n;}
};
namespace buildingStyleDetail {
// Boxes with an index list for every material, for small models made of a few boxes.
struct Mesher{
    std::vector<std::vector<uint32_t>> perMaterial;std::vector<StyledVertex> v;
    explicit Mesher(size_t materials):perMaterial(materials){}
    // Faces get UVs in metres (tiling textures line up). skip: bit mask of faces not to emit (+X 1, -X 2, +Y 4, -Y 8, +Z 16, -Z 32).
    void box(int mat,float x0,float y0,float z0,float x1,float y1,float z1,unsigned skip=0);
};
}
// Places the mesh like generateBuilding places the boxes: origin = minimum corner after yaw (quarter turns).
StyledMesh dressBuilding(const BuildingDef& d,const BuildingStyle& st,uint64_t seed,Vec3 origin={},uint32_t yaw=0);
// Style file (engine/assets/building-styles/<id>.json): metres and linear colours. Every element is optional;
// elements name materials by id. Errors: JsonError("<path>.<key>: ...").
// The reader is engine/fledge/style_file.fdg.
BuildingStyle readBuildingStyle(const Json& j,const std::string& path="style");
}

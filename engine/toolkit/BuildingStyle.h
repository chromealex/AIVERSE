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
inline bool applyBuildingStyle(BuildingDef& d,const BuildingStyle& s){
    auto t=d;const auto& p=s.proportions;
    if(p.window){t.windowWidth=p.windowWidth;t.windowHeight=p.windowHeight;t.windowSill=p.windowSill;t.windowSpacing=p.windowSpacing;}
    if(p.door){t.doorWidth=p.doorWidth;t.doorHeight=p.doorHeight;}
    t.floors=std::clamp(t.floors,p.minFloors,p.maxFloors);
    if(p.floorHeight)t.floorHeight=p.floor;
    if(!valid(t))return false;d=t;return true;
}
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
inline BuildingStyle readBuildingStyle(const Json& j,const std::string& path="style"){
    if(!j.isObject())throw JsonError(path+": expected object");
    auto allow=[](const Json& o,const std::string& p,std::initializer_list<const char*> keys){
        if(!o.isObject())throw JsonError(p+": expected object");
        for(const auto& [k,v]:o.members()){(void)v;if(std::none_of(keys.begin(),keys.end(),[&](const char* n){return k==n;}))throw JsonError(p+": unknown key '"+k+"'");}};
    allow(j,path,{"id","name","materials","palettes","shell","interior","roof","panels","base","band","corners","window","door","parapet","roofBlocks","props","ribs","sign","proportions","crown","skirt","buttresses","pipes","hazard","structure","structures","interiorGrammar","foundation","portal","facade","roofStyle","engineering"});
    BuildingStyle s;s.id=j["id"].str();s.name=j["name"].str(s.id);
    if(s.id.empty())throw JsonError(path+".id: expected string");
    auto num=[](const Json& v,const std::string& p){if(!v.isNumber())throw JsonError(p+": expected number");return float(v.fx().toDouble());};
    auto rgb=[&](const Json& v,const std::string& p){if(!v.isArray()||v.size()!=3)throw JsonError(p+": expected [r, g, b]");StyleRgb c{};for(size_t i=0;i<3;++i)c[i]=num(v[i],p+"["+std::to_string(i)+"]");return c;};
    if(!j["materials"].isObject()||j["materials"].members().empty())throw JsonError(path+".materials: expected object of materials");
    std::map<std::string,int> ids;
    for(const auto& [k,v]:j["materials"].members()){
        auto p=path+".materials."+k;allow(v,p,{"color","metallic","roughness","emissive","emissiveStrength","textures","uvScale","uvOffset","uvRotation","normalScale","occlusionStrength","surfacePattern","surfaceSeed","surfaceResolution"});
        StyleMaterial mt;mt.id=k;if(v.has("color"))mt.color=rgb(v["color"],p+".color");if(v.has("metallic"))mt.metallic=num(v["metallic"],p+".metallic");
        if(v.has("roughness")){mt.roughness=num(v["roughness"],p+".roughness");}if(v.has("emissive"))mt.emissive=rgb(v["emissive"],p+".emissive");
        if(v.has("emissiveStrength"))mt.emissiveStrength=num(v["emissiveStrength"],p+".emissiveStrength");
        auto uvPair=[&](const char* name,std::array<float,2>& dest){
            if(!v.has(name))return;
            const auto& value=v[name];
            if(!value.isArray()||value.size()!=2)
                throw JsonError(p+"."+name+": expected [u,v]");
            for(size_t index=0;index<2;++index){
                if(!value[index].isNumber()||
                   !std::isfinite(value[index].toDouble())||
                   std::abs(value[index].toDouble())>1024.)
                    throw JsonError(p+"."+name+": UV component out of range");
                dest[index]=float(value[index].toDouble());
            }
        };
        uvPair("uvScale",mt.uvScale);
        uvPair("uvOffset",mt.uvOffset);
        for(const char* key:{"uvRotation","normalScale","occlusionStrength"})
            if(v.has(key)){
                if(!v[key].isNumber()||!std::isfinite(v[key].toDouble()))
                    throw JsonError(p+"."+key+": expected finite number");
                const double n=v[key].toDouble();
                const double low=std::string(key)=="uvRotation"?-6.283186:0.;
                const double high=std::string(key)=="uvRotation"?6.283186:
                                  std::string(key)=="normalScale"?16.:1.;
                if(n<low||n>high)throw JsonError(p+"."+key+": outside valid range");
                if(std::string(key)=="uvRotation")mt.uvRotation=float(n);
                else if(std::string(key)=="normalScale")mt.normalScale=float(n);
                else mt.occlusionStrength=float(n);
            }
        if(v.has("surfacePattern")){
            if(!v["surfacePattern"].isString()||
               !validBuildingSurfacePattern(v["surfacePattern"].str()))
                throw JsonError(p+".surfacePattern: unknown generated PBR surface");
            mt.surfacePattern=v["surfacePattern"].str();
        }
        if(v.has("surfaceResolution")){
            const auto& value=v["surfaceResolution"];
            const double n=value.toDouble(-1);
            if(!value.isNumber()||(n!=128&&n!=256&&n!=512))
                throw JsonError(p+".surfaceResolution: expected 128, 256 or 512");
            mt.surfaceResolution=int(n);
        }
        if(v.has("surfaceSeed")){
            const auto& value=v["surfaceSeed"];
            if(!value.isNumber()||value.toDouble(-1)<0.||
               value.toDouble(-1)>2147483647.||
               std::floor(value.toDouble(-1))!=value.toDouble(-1))
                throw JsonError(p+".surfaceSeed: expected 0..2147483647 integer");
            mt.surfaceSeed=uint32_t(value.toDouble());
        }
        if(v.has("textures")){
            const auto& tex=v["textures"];
            const std::string tp=p+".textures";
            allow(tex,tp,{"baseColor","metallicRoughness","normal","occlusion","emissive"});
            auto guid=[&](const char* key,std::string& dest){
                if(!tex.has(key))return;
                if(!tex[key].isString())
                    throw JsonError(tp+"."+key+": expected GUID string");
                dest=tex[key].str();
                if(dest.size()!=32||!std::all_of(dest.begin(),dest.end(),[](char ch){
                    return (ch>='0'&&ch<='9')||(ch>='a'&&ch<='f');
                }))throw JsonError(tp+"."+key+": expected 32 lowercase hex GUID");
            };
            guid("baseColor",mt.textures.baseColor);
            guid("metallicRoughness",mt.textures.metallicRoughness);
            guid("normal",mt.textures.normal);
            guid("occlusion",mt.textures.occlusion);
            guid("emissive",mt.textures.emissive);
        }
        ids[k]=int(s.materials.size());s.materials.push_back(mt);
    }
    auto mat=[&](const Json& o,const char* key,const std::string& p){if(!o.has(key))return -1;auto n=o[key].str();auto it=ids.find(n);
        if(it==ids.end()){throw JsonError(p+"."+key+": unknown material '"+n+"'");}return it->second;};
    auto get=[&](const Json& o,const char* key,float& out,const std::string& p){if(o.has(key))out=num(o[key],p+"."+key);};
    auto range=[&](const Json& o,const char* key,StyleRange& out,const std::string& p){if(!o.has(key))return;const auto& a=o[key];
        if(a.isNumber()){out.lo=out.hi=num(a,p+"."+key);return;}
        if(!a.isArray()||a.size()!=2){throw JsonError(p+"."+key+": expected number or [min, max]");}out.lo=num(a[0],p+"."+key+"[0]");out.hi=num(a[1],p+"."+key+"[1]");
        if(out.hi<out.lo)throw JsonError(p+"."+key+": max below min");};
    auto count=[&](const Json& o,uint32_t& lo,uint32_t& hi,const std::string& p){StyleRange r{float(lo),float(hi)};range(o,"count",r,p);
        if(r.lo<0||r.hi>64){throw JsonError(p+".count: expected 0..64");}lo=uint32_t(r.lo);hi=uint32_t(r.hi);};
    auto lightOf=[&](const Json& o,const char* key,StyleLight& out,const std::string& p){if(!o.has(key))return;auto q=p+"."+key;const auto& l=o[key];
        allow(l,q,{"material","height","chance"});out.material=mat(l,"material",q);out.chance=1;get(l,"height",out.height,q);get(l,"chance",out.chance,q);
        if(out.material<0)throw JsonError(q+".material: expected material");};
    if(j.has("palettes")){const auto& ps=j["palettes"];if(!ps.isArray())throw JsonError(path+".palettes: expected array");
        for(size_t i=0;i<ps.size();++i){auto p=path+".palettes["+std::to_string(i)+"]";if(!ps[i].isObject())throw JsonError(p+": expected object");std::map<int,StyleRgb> pal;
            for(const auto& [k,v]:ps[i].members()){auto it=ids.find(k);if(it==ids.end())throw JsonError(p+": unknown material '"+k+"'");pal[it->second]=rgb(v,p+"."+k);}
            s.palettes.push_back(pal);}}
    s.shell=mat(j,"shell",path);s.interior=mat(j,"interior",path);s.roof=mat(j,"roof",path);
    if(s.shell<0||s.interior<0||s.roof<0)throw JsonError(path+": shell, interior and roof materials are required");
    if(j.has("interiorGrammar")){
        const auto p=path+".interiorGrammar";const auto& o=j["interiorGrammar"];
        allow(o,p,{"form","support","fixture","decor","finish","frame","accent","emitter","lightTint","lightGain"});
        auto choice=[&](const char* key,std::initializer_list<const char*> names){
            if(!o.has(key))return 0;
            const auto name=o[key].str();int i=0;for(auto n:names){if(name==n)return i;++i;}
            throw JsonError(p+"."+key+": unknown interior grammar choice");
        };
        auto& g=s.interiorGrammar;
        g.form=InteriorForm(choice("form",{"plain","layered","monumental","ribbed","faceted","organic","pressure"}));
        g.support=InteriorSupport(choice("support",{"legs","trestle","buttress","pipe","rail","pedestal","organic","salvage","column","plinth","sled"}));
        g.fixture=InteriorFixture(choice("fixture",{"panel","lantern","ring","strip","cage","orb","layered"}));
        g.decor=InteriorDecor(choice("decor",{"plain","vessel","crystal","gauge","terminal","plant","relic","stack"}));
        g.finish=mat(o,"finish",p);g.frame=mat(o,"frame",p);g.accent=mat(o,"accent",p);g.emitter=mat(o,"emitter",p);
        if(o.has("lightTint"))g.lightTint=rgb(o["lightTint"],p+".lightTint");
        get(o,"lightGain",g.lightGain,p);
        for(float c:g.lightTint)if(!std::isfinite(c)||c<0||c>1)throw JsonError(p+".lightTint: expected 0..1");
        if(!std::isfinite(g.lightGain)||g.lightGain<.25f||g.lightGain>2.f)throw JsonError(p+".lightGain: expected .25..2");
    }
    if(j.has("panels")){auto p=path+".panels";const auto& o=j["panels"];allow(o,p,{"material","accent","accentChance","size","gap","depth"});
        s.panels.material=mat(o,"material",p);s.panels.accent=mat(o,"accent",p);get(o,"accentChance",s.panels.accentChance,p);get(o,"gap",s.panels.gap,p);range(o,"depth",s.panels.depth,p);
        if(o.has("size")){const auto& a=o["size"];if(!a.isArray()||a.size()!=2)throw JsonError(p+".size: expected [width, height]");s.panels.width=num(a[0],p+".size[0]");s.panels.height=num(a[1],p+".size[1]");}}
    if(j.has("base")){auto p=path+".base";const auto& o=j["base"];allow(o,p,{"material","height","depth"});s.base.material=mat(o,"material",p);get(o,"height",s.base.height,p);get(o,"depth",s.base.depth,p);}
    else s.base.height=0;
    if(j.has("band")){auto p=path+".band";const auto& o=j["band"];allow(o,p,{"material","height","depth","light"});s.band.material=mat(o,"material",p);get(o,"height",s.band.height,p);get(o,"depth",s.band.depth,p);lightOf(o,"light",s.band.light,p);}
    else{s.band.height=0;s.band.depth=0;}
    if(j.has("corners")){auto p=path+".corners";const auto& o=j["corners"];allow(o,p,{"material","width","depth","chamfer"});s.corners.material=mat(o,"material",p);get(o,"width",s.corners.width,p);get(o,"depth",s.corners.depth,p);get(o,"chamfer",s.corners.chamfer,p);}
    auto boolOf=[](const Json& o,const char* key,bool& out,const std::string& p){
        if(!o.has(key))return;
        if(o[key].type()!=Json::Type::Bool)throw JsonError(p+"."+key+": expected boolean");
        out=o[key].boolean();
    };
    auto parseFoundationKind=[](const Json& v,const std::string& p)->FoundationKind{
        if(!v.isString())throw JsonError(p+": expected pad, plinth, slab, piles or none");
        const auto s=v.str();
        if(s=="pad")return FoundationKind::Pad;
        if(s=="plinth")return FoundationKind::Plinth;
        if(s=="slab")return FoundationKind::Slab;
        if(s=="piles")return FoundationKind::Piles;
        if(s=="none")return FoundationKind::None;
        throw JsonError(p+": expected pad, plinth, slab, piles or none");
    };
    auto parsePortalKind=[](const Json& v,const std::string& p)->PortalKind{
        if(!v.isString())throw JsonError(p+": expected shutter, timber-arch, storefront, industrial or scrap");
        const auto s=v.str();
        if(s=="shutter")return PortalKind::Shutter;
        if(s=="timber-arch")return PortalKind::TimberArch;
        if(s=="storefront")return PortalKind::Storefront;
        if(s=="industrial")return PortalKind::Industrial;
        if(s=="scrap")return PortalKind::Scrap;
        throw JsonError(p+": expected shutter, timber-arch, storefront, industrial or scrap");
    };
    auto parseStructuralSystem=[](const Json& v,const std::string& p)->StructuralSystem{
        if(!v.isString())throw JsonError(p+": expected none, masonry, timber, rc-frame, steel-frame or scrap-frame");
        const auto s=v.str();
        if(s=="none")return StructuralSystem::None;
        if(s=="masonry")return StructuralSystem::Masonry;
        if(s=="timber")return StructuralSystem::Timber;
        if(s=="rc-frame")return StructuralSystem::RcFrame;
        if(s=="steel-frame")return StructuralSystem::SteelFrame;
        if(s=="scrap-frame")return StructuralSystem::ScrapFrame;
        throw JsonError(p+": expected none, masonry, timber, rc-frame, steel-frame or scrap-frame");
    };
    auto parseWindowArch=[](const Json& v,const std::string& p)->WindowArch{
        if(!v.isString())throw JsonError(p+": expected none, round or pointed");
        const auto s=v.str();
        if(s=="none")return WindowArch::None;
        if(s=="round")return WindowArch::Round;
        if(s=="pointed")return WindowArch::Pointed;
        throw JsonError(p+": expected none, round or pointed");
    };
    if(j.has("window")){auto p=path+".window";const auto& o=j["window"];
        allow(o,p,{"frame","glass","lit","litChance","width","depth","strip","hood","recess","sillDepth","lintelHeight","mullions","shutters","shutterMaterial","arch"});
        get(o,"hood",s.window.hood,p);
        s.window.frame=mat(o,"frame",p);s.window.glass=mat(o,"glass",p);s.window.lit=mat(o,"lit",p);get(o,"litChance",s.window.litChance,p);get(o,"width",s.window.width,p);get(o,"depth",s.window.depth,p);lightOf(o,"strip",s.window.strip,p);
        get(o,"recess",s.window.recess,p);get(o,"sillDepth",s.window.sillDepth,p);get(o,"lintelHeight",s.window.lintelHeight,p);
        boolOf(o,"shutters",s.window.shutters,p);s.window.shutterMaterial=mat(o,"shutterMaterial",p);
        if(o.has("arch"))s.window.arch=parseWindowArch(o["arch"],p+".arch");
        if(o.has("mullions")){const auto& a=o["mullions"];if(!a.isArray()||a.size()!=2)throw JsonError(p+".mullions: expected [cols, rows]");
            for(int c=0;c<2;++c){if(!a[size_t(c)].isNumber())throw JsonError(p+".mullions: expected integer 1..4");
                const Real v=a[size_t(c)].fx();if(v<1_fx||v>4_fx||q16(v)%kQ16One)throw JsonError(p+".mullions: expected integer 1..4");
                (c==0?s.window.mullionCols:s.window.mullionRows)=int(v.toInt());}}
        if(!std::isfinite(s.window.recess)||s.window.recess<0.f||s.window.recess>0.35f||
           !std::isfinite(s.window.sillDepth)||s.window.sillDepth<0.f||s.window.sillDepth>0.35f||
           !std::isfinite(s.window.lintelHeight)||s.window.lintelHeight<0.f||s.window.lintelHeight>0.45f)
            throw JsonError(p+": window relief parameters outside supported bounds");}
    if(j.has("door")){auto p=path+".door";const auto& o=j["door"];allow(o,p,{"frame","width","depth","light","canopy","canopyDepth","canopyHeight"});
        s.door.frame=mat(o,"frame",p);get(o,"width",s.door.width,p);get(o,"depth",s.door.depth,p);lightOf(o,"light",s.door.light,p);s.door.canopy=mat(o,"canopy",p);
        get(o,"canopyDepth",s.door.canopyDepth,p);get(o,"canopyHeight",s.door.canopyHeight,p);}
    if(j.has("parapet")){auto p=path+".parapet";const auto& o=j["parapet"];allow(o,p,{"material","height","width","light"});s.parapet.material=mat(o,"material",p);get(o,"height",s.parapet.height,p);get(o,"width",s.parapet.width,p);lightOf(o,"light",s.parapet.light,p);}
    else s.parapet.height=0;
    if(j.has("roofBlocks")){auto p=path+".roofBlocks";const auto& o=j["roofBlocks"];allow(o,p,{"material","count","width","depth","height","light"});
        s.roofBlocks.material=mat(o,"material",p);count(o,s.roofBlocks.min,s.roofBlocks.max,p);range(o,"width",s.roofBlocks.width,p);range(o,"depth",s.roofBlocks.depth,p);range(o,"height",s.roofBlocks.height,p);lightOf(o,"light",s.roofBlocks.light,p);}
    auto propsOf=[&](const Json& a,const std::string& at,std::vector<BuildingStyle::Prop>& outList){if(!a.isArray())throw JsonError(at+": expected array");
        for(size_t i=0;i<a.size();++i){auto p=at+"["+std::to_string(i)+"]";const auto& o=a[i];allow(o,p,{"kind","material","count","size","tip"});BuildingStyle::Prop pr;
            auto k=o["kind"].str("box");if(k=="box")pr.kind=BuildingStyle::Prop::Box;else if(k=="mast")pr.kind=BuildingStyle::Prop::Mast;else if(k=="tank")pr.kind=BuildingStyle::Prop::Tank;
            else if(k=="stack")pr.kind=BuildingStyle::Prop::Stack;else if(k=="dish")pr.kind=BuildingStyle::Prop::Dish;else throw JsonError(p+".kind: expected box, mast, tank, stack or dish");
            pr.material=mat(o,"material",p);if(pr.material<0)throw JsonError(p+".material: expected material");count(o,pr.min,pr.max,p);
            if(o.has("size")){const auto& sz=o["size"];if(!sz.isArray()||sz.size()!=3)throw JsonError(p+".size: expected [x, y, z] (numbers or [min, max])");
                StyleRange* r[3]={&pr.x,&pr.y,&pr.z};
                for(size_t c=0;c<3;++c){auto q=p+".size["+std::to_string(c)+"]";const auto& e=sz[c];
                    if(e.isNumber()){r[c]->lo=r[c]->hi=num(e,q);}else if(e.isArray()&&e.size()==2){r[c]->lo=num(e[0],q+"[0]");r[c]->hi=num(e[1],q+"[1]");if(r[c]->hi<r[c]->lo)throw JsonError(q+": max below min");}
                    else throw JsonError(q+": expected number or [min, max]");}}
            lightOf(o,"tip",pr.tip,p);outList.push_back(pr);}};
    if(j.has("props"))propsOf(j["props"],path+".props",s.props);
    if(j.has("structure")){auto p=path+".structure";const auto& o=j["structure"];
        allow(o,p,{"hull","plate","team","dark","pad","glow","beacon","exhaust","window"});auto& m=s.structure;
        m.hull=mat(o,"hull",p);m.plate=mat(o,"plate",p);m.team=mat(o,"team",p);m.dark=mat(o,"dark",p);m.pad=mat(o,"pad",p);m.glow=mat(o,"glow",p);
        m.beacon=mat(o,"beacon",p);m.exhaust=mat(o,"exhaust",p);m.window=mat(o,"window",p);
        if(m.hull<0||m.dark<0)throw JsonError(p+": hull and dark materials are required");}
    if(j.has("structures")){const auto& all=j["structures"];if(!all.isObject())throw JsonError(path+".structures: expected object");
        if(s.structure.hull<0)throw JsonError(path+".structures: needs the structure materials block");
        for(const auto& [id,o]:all.members()){auto p=path+".structures."+id;
            allow(o,p,{"body","size","height","massing","taper","chamfer","roofRise","bands","teamChance","modules","tower","door","legs","thrusters","pad","props","forms","facadeBay","facadeStorey","glazingFraction","profileRoofScale","wallMaterial","roofMaterial","jetty","cantileverStep","timberFrame","quoinsFullHeight","buttresses","battlements","chimney","dormers","shutters","windowArch","parapet","structuralSystem","foundationKind","portalKind","diagridFacade","rooftopBillboard","facadeSign"});
            StructureKind k;k.id=id;
            get(o,"facadeBay",k.facadeBay,p);get(o,"facadeStorey",k.facadeStorey,p);
            get(o,"glazingFraction",k.glazingFraction,p);get(o,"profileRoofScale",k.profileRoofScale,p);
            k.wallMaterial=mat(o,"wallMaterial",p);k.roofMaterial=mat(o,"roofMaterial",p);
            if(o.has("jetty")){k.jetty=num(o["jetty"],p+".jetty");if(!std::isfinite(k.jetty)||k.jetty<0.f||k.jetty>0.6f)throw JsonError(p+".jetty: expected 0..0.6");}
            if(o.has("cantileverStep")){k.cantileverStep=num(o["cantileverStep"],p+".cantileverStep");if(!std::isfinite(k.cantileverStep)||k.cantileverStep<0.f||k.cantileverStep>1.5f)throw JsonError(p+".cantileverStep: expected 0..1.5");}
            auto optBool=[&](const char* key,int8_t& dest){if(!o.has(key))return;if(o[key].type()!=Json::Type::Bool)throw JsonError(p+"."+key+": expected boolean");dest=o[key].boolean()?1:0;};
            optBool("timberFrame",k.timberFrame);optBool("quoinsFullHeight",k.quoinsFullHeight);
            optBool("buttresses",k.buttresses);optBool("battlements",k.battlements);
            optBool("chimney",k.chimney);optBool("dormers",k.dormers);
            optBool("shutters",k.shutters);optBool("parapet",k.parapet);
            optBool("diagridFacade",k.diagridFacade);optBool("rooftopBillboard",k.rooftopBillboard);
            if(o.has("facadeSign")){if(!o["facadeSign"].isString())throw JsonError(p+".facadeSign: expected string");k.facadeSign=o["facadeSign"].str();}
            if(o.has("windowArch"))k.windowArch=int8_t(parseWindowArch(o["windowArch"],p+".windowArch"));
            if(o.has("structuralSystem"))k.structuralSystem=int8_t(parseStructuralSystem(o["structuralSystem"],p+".structuralSystem"));
            if(o.has("foundationKind"))k.foundationKind=int8_t(parseFoundationKind(o["foundationKind"],p+".foundationKind"));
            if(o.has("portalKind"))k.portalKind=int8_t(parsePortalKind(o["portalKind"],p+".portalKind"));
            // Json numbers are Q16 values; decimal endpoints such as 0.15 and
            // 0.85 can land one quantum outside their nominal float bounds.
            constexpr float q16Eps=1.f/65536.f;
            auto inRange=[&](float value,float lo,float hi){return value>=lo-q16Eps&&value<=hi+q16Eps;};
            if(!inRange(k.facadeBay,1.2f,12.f)||!inRange(k.facadeStorey,2.5f,8.f)||
               !inRange(k.glazingFraction,.15f,.85f)||!inRange(k.profileRoofScale,.4f,1.6f))
                throw JsonError(p+": architectural facade/roof parameters outside supported bounds");
            if(o.has("body")){
                if(!o["body"].isString())throw JsonError(p+".body: expected architectural profile");
                const auto value=o["body"].str();
                if(value=="armour")k.body=StructureBody::Armour;
                else if(value=="gable")k.body=StructureBody::Gable;
                else if(value=="spire")k.body=StructureBody::Spire;
                else if(value=="barrel")k.body=StructureBody::Barrel;
                else if(value=="stacked")k.body=StructureBody::Stacked;
                else if(value=="facet")k.body=StructureBody::Facet;
                else if(value=="bulb")k.body=StructureBody::Bulb;
                else if(value=="shed")k.body=StructureBody::Shed;
                else if(value=="flat")k.body=StructureBody::Flat;
                else if(value=="ziggurat")k.body=StructureBody::Ziggurat;
                else if(value=="pyramid")k.body=StructureBody::Pyramid;
                else if(value=="pagoda")k.body=StructureBody::Pagoda;
                else if(value=="greenhouse")k.body=StructureBody::Greenhouse;
                else if(value=="terrace")k.body=StructureBody::Terrace;
                else if(value=="dome")k.body=StructureBody::Dome;
                else throw JsonError(p+".body: unknown architectural profile");
            }
            if(o.has("massing")){
                if(!o["massing"].isString())throw JsonError(p+".massing: expected string");
                const auto m=o["massing"].str();
                if(m=="bastion")k.massing=StructureMassing::Bastion;
                else if(m=="spire")k.massing=StructureMassing::Spire;
                else if(m=="twin-bay")k.massing=StructureMassing::TwinBay;
                else if(m=="terraced")k.massing=StructureMassing::Terraced;
                else throw JsonError(p+".massing: expected bastion, spire, twin-bay or terraced");
            }
            if(o.has("size")){const auto& a=o["size"];if(!a.isArray()||a.size()!=2)throw JsonError(p+".size: expected [width, depth]");k.width=num(a[0],p+".size[0]");k.depth=num(a[1],p+".size[1]");}
            range(o,"height",k.height,p);get(o,"taper",k.taper,p);get(o,"chamfer",k.chamfer,p);get(o,"roofRise",k.roofRise,p);get(o,"teamChance",k.teamChance,p);
            if(o.has("bands")){StyleRange r{float(k.bands),float(k.bands)};range(o,"bands",r,p);k.bands=uint32_t(std::clamp(r.lo,1.f,8.f));}
            if(o.has("modules")){auto q=p+".modules";const auto& m=o["modules"];allow(m,q,{"count","width","depth","height"});count(m,k.modulesMin,k.modulesMax,q);
                range(m,"width",k.moduleWidth,q);range(m,"depth",k.moduleDepth,q);range(m,"height",k.moduleHeight,q);}
            if(o.has("tower")){auto q=p+".tower";const auto& m=o["tower"];allow(m,q,{"chance","width","depth","height"});k.towerChance=1;get(m,"chance",k.towerChance,q);
                range(m,"width",k.towerWidth,q);range(m,"depth",k.towerDepth,q);range(m,"height",k.towerHeight,q);}
            if(o.has("door")){auto q=p+".door";const auto& m=o["door"];allow(m,q,{"width","height","count"});get(m,"width",k.doorWidth,q);get(m,"height",k.doorHeight,q);
                StyleRange r{1,1};range(m,"count",r,q);k.doors=uint32_t(std::clamp(r.lo,0.f,3.f));}
            if(o.has("legs"))k.legs=o["legs"].boolean(false);
            if(o.has("thrusters")){StyleRange r{0,0};auto q=p+".thrusters";if(!o["thrusters"].isNumber())throw JsonError(q+": expected number");r.lo=num(o["thrusters"],q);k.thrusters=uint32_t(std::clamp(r.lo,0.f,6.f));}
            get(o,"pad",k.pad,p);
            if(o.has("props"))propsOf(o["props"],p+".props",k.props);
            if(o.has("forms")){
                const auto& a=o["forms"];const auto at=p+".forms";
                if(!a.isArray()||a.size()>24)throw JsonError(at+": expected array of up to 24 forms");
                for(size_t fi=0;fi<a.size();++fi){
                    const std::string q=at+"["+std::to_string(fi)+"]";
                    const auto& v=a[fi];allow(v,q,{"kind","at","size","level","taper","chance","material","repeat","step"});
                    StructureForm form;
                    if(!v["kind"].isString())throw JsonError(q+".kind: expected pod, silo, pylon, gantry, arch, dome or swept-hull");
                    const auto type=v["kind"].str();
                    if(type=="pod")form.kind=StructureForm::Kind::Pod;
                    else if(type=="silo")form.kind=StructureForm::Kind::Silo;
                    else if(type=="pylon")form.kind=StructureForm::Kind::Pylon;
                    else if(type=="gantry")form.kind=StructureForm::Kind::Gantry;
                    else if(type=="arch")form.kind=StructureForm::Kind::Arch;
                    else if(type=="dome")form.kind=StructureForm::Kind::Dome;
                    else if(type=="swept-hull")form.kind=StructureForm::Kind::SweptHull;
                    else throw JsonError(q+".kind: expected pod, silo, pylon, gantry, arch, dome or swept-hull");
                    form.material=mat(v,"material",q);
                    if(form.material<0)throw JsonError(q+".material: expected material");
                    auto pair=[&](const char* key,float* values,size_t length){
                        const auto& list=v[key];
                        if(!list.isArray()||list.size()!=length)throw JsonError(q+"."+key+": expected array of "+std::to_string(length)+" numbers");
                        for(size_t c=0;c<length;++c)values[c]=num(list[c],q+"."+key+"["+std::to_string(c)+"]");
                    };
                    float centre[2]{},dimensions[3]{},step[2]{};
                    pair("at",centre,2);pair("size",dimensions,3);
                    if(v.has("step"))pair("step",step,2);
                    form.x=centre[0];form.z=centre[1];
                    form.width=dimensions[0];form.height=dimensions[1];form.depth=dimensions[2];
                    form.stepX=step[0];form.stepZ=step[1];
                    get(v,"level",form.level,q);get(v,"taper",form.taper,q);get(v,"chance",form.chance,q);
                    if(v.has("repeat")){
                        if(!v["repeat"].isNumber())throw JsonError(q+".repeat: expected integer 1..8");
                        const Real val=v["repeat"].fx();
                        if(val<1_fx||val>8_fx||q16(val)%kQ16One)
                            throw JsonError(q+".repeat: expected integer 1..8");
                        form.repeat=uint32_t(val.toInt());
                    }
                    const auto within=[](float v,float a,float b){return std::isfinite(v)&&v>=a&&v<=b;};
                    if(!within(form.x,-0.5f,1.5f)||!within(form.z,-0.5f,1.5f)||
                       !within(form.width,0.04f,1.5f)||!within(form.depth,0.04f,1.5f)||
                       !within(form.height,0.04f,1.5f)||!within(form.level,0.f,1.2f)||
                       !within(form.taper,0.f,0.4f)||!within(form.chance,0.f,1.f)||
                       !within(form.stepX,-1.f,1.f)||!within(form.stepZ,-1.f,1.f))
                       throw JsonError(q+": form parameters outside supported bounds");
                    if((form.width*form.depth)>1.5f)
                       throw JsonError(q+": form footprint too large");
                    // A repeated form must not escape the local placement budget.
                    // Prevent a modest 'step' from accumulating an unbounded offset.
                    const float lastX=form.x+form.stepX*float(form.repeat-1);
                    const float lastZ=form.z+form.stepZ*float(form.repeat-1);
                    if(!within(lastX,-0.75f,1.75f)||!within(lastZ,-0.75f,1.75f))
                        throw JsonError(q+".step: repeated form escapes placement bounds");
                    k.forms.push_back(form);
                }
            }
            s.structures.push_back(k);}}
    if(j.has("skirt")){auto p=path+".skirt";const auto& o=j["skirt"];allow(o,p,{"material","height","out","plate","gap"});s.skirt.material=mat(o,"material",p);
        get(o,"height",s.skirt.height,p);get(o,"out",s.skirt.out,p);get(o,"plate",s.skirt.plate,p);get(o,"gap",s.skirt.gap,p);}
    if(j.has("buttresses")){auto p=path+".buttresses";const auto& o=j["buttresses"];allow(o,p,{"material","width","out","height","chance"});s.buttresses.material=mat(o,"material",p);
        get(o,"width",s.buttresses.width,p);get(o,"out",s.buttresses.out,p);get(o,"height",s.buttresses.height,p);get(o,"chance",s.buttresses.chance,p);}
    if(j.has("pipes")){auto p=path+".pipes";const auto& o=j["pipes"];allow(o,p,{"material","bracket","radius","chance"});s.pipes.material=mat(o,"material",p);s.pipes.bracket=mat(o,"bracket",p);
        get(o,"radius",s.pipes.radius,p);get(o,"chance",s.pipes.chance,p);}
    if(j.has("hazard")){auto p=path+".hazard";const auto& o=j["hazard"];allow(o,p,{"material","back","stripe","height"});s.hazard.material=mat(o,"material",p);s.hazard.back=mat(o,"back",p);
        get(o,"stripe",s.hazard.stripe,p);get(o,"height",s.hazard.height,p);if(s.hazard.material<0||s.hazard.back<0)throw JsonError(p+": material and back are required");}
    if(j.has("crown")){auto p=path+".crown";const auto& o=j["crown"];allow(o,p,{"material","height","out","light"});s.crown.material=mat(o,"material",p);
        get(o,"height",s.crown.height,p);get(o,"out",s.crown.out,p);lightOf(o,"light",s.crown.light,p);}
    if(j.has("ribs")){auto p=path+".ribs";const auto& o=j["ribs"];allow(o,p,{"material","width","depth","chance","light"});s.ribs.material=mat(o,"material",p);s.ribs.chance=1;
        get(o,"width",s.ribs.width,p);get(o,"depth",s.ribs.depth,p);get(o,"chance",s.ribs.chance,p);lightOf(o,"light",s.ribs.light,p);}
    if(j.has("sign")){auto p=path+".sign";const auto& o=j["sign"];allow(o,p,{"material","frame","chance","width","depth","height"});s.sign.material=mat(o,"material",p);s.sign.frame=mat(o,"frame",p);
        s.sign.chance=1;get(o,"chance",s.sign.chance,p);get(o,"width",s.sign.width,p);get(o,"depth",s.sign.depth,p);range(o,"height",s.sign.height,p);
        if(s.sign.material<0)throw JsonError(p+".material: expected material");}
    if(j.has("proportions")){auto p=path+".proportions";const auto& o=j["proportions"];allow(o,p,{"window","door","floorHeight","floors"});auto& q=s.proportions;
        auto fx=[&](const Json& v,const std::string& at){if(!v.isNumber())throw JsonError(at+": expected number");return v.fx();};
        auto list=[&](const char* key,std::initializer_list<Real*> outs){const auto& a=o[key];if(!a.isArray()||a.size()!=outs.size())throw JsonError(p+"."+key+": expected "+std::to_string(outs.size())+" numbers");
            size_t i=0;for(auto* x:outs){*x=fx(a[i],p+"."+key+"["+std::to_string(i)+"]");++i;}};
        if(o.has("window")){q.window=true;list("window",{&q.windowWidth,&q.windowHeight,&q.windowSill,&q.windowSpacing});}
        if(o.has("door")){q.door=true;list("door",{&q.doorWidth,&q.doorHeight});}
        if(o.has("floors")){Real lo,hi;list("floors",{&lo,&hi});if(lo<1_fx||hi>10_fx||hi<lo||q16(lo)%kQ16One||q16(hi)%kQ16One)throw JsonError(p+".floors: expected [min, max] in 1..10");
            q.minFloors=uint32_t(lo.toInt());q.maxFloors=uint32_t(hi.toInt());}
        if(o.has("floorHeight")){q.floorHeight=true;q.floor=fx(o["floorHeight"],p+".floorHeight");}}
    auto inRangeF=[](float v,float lo,float hi){constexpr float q16Eps=1.f/65536.f;return std::isfinite(v)&&v>=lo-q16Eps&&v<=hi+q16Eps;};
    if(j.has("foundation")){auto p=path+".foundation";const auto& o=j["foundation"];
        allow(o,p,{"kind","material","capMaterial","beamMaterial","height","out","pileRadius","footingDepth","beacons"});auto& fn=s.foundation;
        if(o.has("kind")){fn.kind=parseFoundationKind(o["kind"],p+".kind");if(fn.kind!=FoundationKind::Pad)fn.beacons=false;}
        fn.material=mat(o,"material",p);fn.capMaterial=mat(o,"capMaterial",p);fn.beamMaterial=mat(o,"beamMaterial",p);
        get(o,"height",fn.height,p);get(o,"out",fn.out,p);get(o,"pileRadius",fn.pileRadius,p);get(o,"footingDepth",fn.footingDepth,p);boolOf(o,"beacons",fn.beacons,p);
        if(!inRangeF(fn.height,0.f,3.0f)||!inRangeF(fn.out,0.f,1.5f)||!inRangeF(fn.pileRadius,0.08f,0.9f)||!inRangeF(fn.footingDepth,0.f,8.0f))
            throw JsonError(p+": foundation parameters outside supported bounds");}
    if(j.has("portal")){auto p=path+".portal";const auto& o=j["portal"];
        allow(o,p,{"kind","frame","leaf","canopy","steps","accent","porchDepth","hasPorch","hasSteps"});auto& pt=s.portal;
        if(o.has("kind"))pt.kind=parsePortalKind(o["kind"],p+".kind");
        pt.frame=mat(o,"frame",p);pt.leaf=mat(o,"leaf",p);pt.canopy=mat(o,"canopy",p);
        pt.steps=mat(o,"steps",p);pt.accent=mat(o,"accent",p);
        get(o,"porchDepth",pt.porchDepth,p);boolOf(o,"hasPorch",pt.hasPorch,p);boolOf(o,"hasSteps",pt.hasSteps,p);
        if(!inRangeF(pt.porchDepth,0.f,2.5f))throw JsonError(p+".porchDepth: expected 0..2.5");}
    if(j.has("engineering")){auto p=path+".engineering";const auto& o=j["engineering"];
        allow(o,p,{"system","columnGrid","beamSpanRatio","trussSpanRatio","columnBaseSize","cantileverStep","scrapIrregularity","spiderGlazing","corrugatedCladding","crossBracing","exposedTrusses","diagridFacade","rooftopBillboard","frameMaterial","secondaryMaterial","claddingMaterial"});
        auto& en=s.engineering;
        if(o.has("system"))en.system=parseStructuralSystem(o["system"],p+".system");
        if(o.has("columnGrid")){const auto& a=o["columnGrid"];if(!a.isArray()||a.size()!=2)throw JsonError(p+".columnGrid: expected [min, max]");
            en.columnGridMin=num(a[0],p+".columnGrid[0]");en.columnGridMax=num(a[1],p+".columnGrid[1]");
            if(!inRangeF(en.columnGridMin,2.0f,12.0f)||!inRangeF(en.columnGridMax,2.0f,16.0f)||en.columnGridMax<en.columnGridMin)
                throw JsonError(p+".columnGrid: expected 2..16 with max >= min");}
        get(o,"beamSpanRatio",en.beamSpanRatio,p);get(o,"trussSpanRatio",en.trussSpanRatio,p);
        get(o,"columnBaseSize",en.columnBaseSize,p);get(o,"cantileverStep",en.cantileverStep,p);
        get(o,"scrapIrregularity",en.scrapIrregularity,p);
        boolOf(o,"spiderGlazing",en.spiderGlazing,p);boolOf(o,"corrugatedCladding",en.corrugatedCladding,p);
        boolOf(o,"crossBracing",en.crossBracing,p);boolOf(o,"exposedTrusses",en.exposedTrusses,p);
        boolOf(o,"diagridFacade",en.diagridFacade,p);boolOf(o,"rooftopBillboard",en.rooftopBillboard,p);
        en.frameMaterial=mat(o,"frameMaterial",p);en.secondaryMaterial=mat(o,"secondaryMaterial",p);en.claddingMaterial=mat(o,"claddingMaterial",p);
        if(!inRangeF(en.beamSpanRatio,5.f,22.f)||!inRangeF(en.trussSpanRatio,5.f,18.f)||
           !inRangeF(en.columnBaseSize,0.16f,1.2f)||!inRangeF(en.cantileverStep,0.f,1.5f)||
           !inRangeF(en.scrapIrregularity,0.f,1.f))
            throw JsonError(p+": engineering parameters outside supported bounds");}
    if(j.has("facade")){auto p=path+".facade";const auto& o=j["facade"];
        allow(o,p,{"groundMaterial","upperMaterial","corbelMaterial","jetty","timberFrame","timberMaterial","timberWidth","timberDepth","timberBraces","timberOnGround","quoins","quoinMaterial","quoinWidth","quoinHeight","quoinDepth","quoinsUpper","pilasters","pilasterMaterial","pilasterWidth","pilasterDepth","corniceMaterial","corniceHeight","corniceOut","buttresses","buttressMaterial","buttressWidth","buttressOut"});
        auto& fc=s.facade;
        fc.groundMaterial=mat(o,"groundMaterial",p);fc.upperMaterial=mat(o,"upperMaterial",p);fc.corbelMaterial=mat(o,"corbelMaterial",p);
        get(o,"jetty",fc.jetty,p);
        boolOf(o,"timberFrame",fc.timberFrame,p);fc.timberMaterial=mat(o,"timberMaterial",p);
        get(o,"timberWidth",fc.timberWidth,p);get(o,"timberDepth",fc.timberDepth,p);
        boolOf(o,"timberBraces",fc.timberBraces,p);boolOf(o,"timberOnGround",fc.timberOnGround,p);
        boolOf(o,"quoins",fc.quoins,p);fc.quoinMaterial=mat(o,"quoinMaterial",p);
        get(o,"quoinWidth",fc.quoinWidth,p);get(o,"quoinHeight",fc.quoinHeight,p);get(o,"quoinDepth",fc.quoinDepth,p);
        boolOf(o,"quoinsUpper",fc.quoinsUpper,p);
        boolOf(o,"pilasters",fc.pilasters,p);fc.pilasterMaterial=mat(o,"pilasterMaterial",p);
        get(o,"pilasterWidth",fc.pilasterWidth,p);get(o,"pilasterDepth",fc.pilasterDepth,p);
        fc.corniceMaterial=mat(o,"corniceMaterial",p);get(o,"corniceHeight",fc.corniceHeight,p);get(o,"corniceOut",fc.corniceOut,p);
        boolOf(o,"buttresses",fc.buttresses,p);fc.buttressMaterial=mat(o,"buttressMaterial",p);
        get(o,"buttressWidth",fc.buttressWidth,p);get(o,"buttressOut",fc.buttressOut,p);
        if(!inRangeF(fc.jetty,0.f,0.6f)||!inRangeF(fc.timberWidth,0.06f,0.5f)||!inRangeF(fc.timberDepth,0.01f,0.25f)||
           !inRangeF(fc.quoinWidth,0.15f,1.4f)||!inRangeF(fc.quoinHeight,0.12f,0.9f)||!inRangeF(fc.quoinDepth,0.01f,0.25f)||
           !inRangeF(fc.pilasterWidth,0.08f,0.8f)||!inRangeF(fc.pilasterDepth,0.02f,0.45f)||
           !inRangeF(fc.corniceHeight,0.05f,0.6f)||!inRangeF(fc.corniceOut,0.02f,0.6f)||
           !inRangeF(fc.buttressWidth,0.2f,1.4f)||!inRangeF(fc.buttressOut,0.2f,1.8f))
            throw JsonError(p+": facade parameters outside supported bounds");}
    if(j.has("roofStyle")){auto p=path+".roofStyle";const auto& o=j["roofStyle"];
        allow(o,p,{"eaveOverhang","gableOverhang","thickness","trimMaterial","gableMaterial","bargeboard","ridgeBeam","rafterTails","gableTimber","chimney","chimneyMaterial","dormers","parapet","parapetHeight","parapetMaterial","copingMaterial","battlements"});
        auto& rs=s.roofStyle;
        get(o,"eaveOverhang",rs.eaveOverhang,p);get(o,"gableOverhang",rs.gableOverhang,p);get(o,"thickness",rs.thickness,p);
        rs.trimMaterial=mat(o,"trimMaterial",p);rs.gableMaterial=mat(o,"gableMaterial",p);
        rs.chimneyMaterial=mat(o,"chimneyMaterial",p);rs.parapetMaterial=mat(o,"parapetMaterial",p);rs.copingMaterial=mat(o,"copingMaterial",p);
        boolOf(o,"bargeboard",rs.bargeboard,p);boolOf(o,"ridgeBeam",rs.ridgeBeam,p);
        boolOf(o,"rafterTails",rs.rafterTails,p);boolOf(o,"gableTimber",rs.gableTimber,p);
        boolOf(o,"chimney",rs.chimney,p);boolOf(o,"dormers",rs.dormers,p);
        boolOf(o,"parapet",rs.parapet,p);get(o,"parapetHeight",rs.parapetHeight,p);
        boolOf(o,"battlements",rs.battlements,p);
        if(!inRangeF(rs.eaveOverhang,0.f,1.4f)||!inRangeF(rs.gableOverhang,0.f,1.2f)||
           !inRangeF(rs.thickness,0.06f,0.6f)||!inRangeF(rs.parapetHeight,0.15f,2.0f))
            throw JsonError(p+": roofStyle parameters outside supported bounds");}
    return s;
}
}

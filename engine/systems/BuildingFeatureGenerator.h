#pragma once
// Building FUNCTIONALITY is a recipe of independent properties, never a genre,
// setting or role switch. Style supplies architectural presentation inside the same structural solids.
// This path builds a genuinely apertured wall/roof shell with separate doors,
// collision and sliding roof panels; it does not dress a closed existing hull.
// CPU-only; callable by both native Studio and shipping game code.
#include "BuildingStructureGraph.h"
#include "BuildingStructure.h"
#include "BuildingInteriorGrammar.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aiverse::lib::systems {

struct BuildingFeatureAnchor {
    BuildingFeatureKind kind=BuildingFeatureKind::PersonnelDoor;
    BuildingFeatureSide side=BuildingFeatureSide::Front;
    uint32_t index=0;
    uint32_t featureIndex=0;
    std::string socketId;
    Vec3 outside{}; // ground access point / roof hatch centre
    float width=0,height=0,depth=0,open=0;
};
struct FunctionalBuildingResult {
    StyledStructure building;
    BuildingStructureGraph graph;
    std::vector<BuildingFeatureAnchor> anchors;
    std::string error;
    explicit operator bool() const noexcept {
        return error.empty()&&!building.mesh.vertices.empty();
    }
};

// Optional portable JSON recipe. It is NOT a style file. Different styles can
// reuse exactly the same functional recipe without inheriting genre rules.
inline FunctionalBuildingRecipe readFunctionalBuildingRecipe(
    const Json& json,const std::string& path="building.features"){
    if(!json.isObject())throw JsonError(path+": expected object");
    FunctionalBuildingRecipe recipe;
    const auto number=[&](const Json& j,const std::string& p)->float{
        if(!j.isNumber())throw JsonError(p+": expected number");
        const double n=j.toDouble();
        if(!std::isfinite(n)||std::abs(n)>1000000.)
            throw JsonError(p+": invalid finite number");
        return float(n);
    };
    if(json.has("width"))recipe.width=number(json["width"],path+".width");
    if(json.has("height"))recipe.height=number(json["height"],path+".height");
    if(json.has("depth"))recipe.depth=number(json["depth"],path+".depth");
    if(json.has("roofRise"))recipe.roofRise=number(json["roofRise"],path+".roofRise");
    if(json.has("roofProfile")){
        if(!json["roofProfile"].isString())throw JsonError(path+".roofProfile: expected string");
        bool found=false;
        for(int i=0;i<=int(FunctionalRoofProfile::Pagoda);++i){const auto p=FunctionalRoofProfile(i);if(json["roofProfile"].str()==functionalRoofProfileName(p)){recipe.roofProfile=p;found=true;break;}}
        if(!found)throw JsonError(path+".roofProfile: unknown profile");
    }
    if(json.has("seed")){
        const auto& value=json["seed"];
        if(!value.isNumber())throw JsonError(path+".seed: expected integer");
        const double f=value.toDouble(-1);
        if(!std::isfinite(f)||f<0.||std::floor(f)!=f||f>2147483647.)
            throw JsonError(path+".seed: expected integer from 0 to 2147483647");
        recipe.seed=uint64_t(f);
    }
    if(json.has("floors")){
        const double n=json["floors"].toDouble(-1);
        if(!json["floors"].isNumber()||n<1||n>8||std::floor(n)!=n)
            throw JsonError(path+".floors: expected integer 1..8");
        recipe.floors=uint32_t(n);
    }
    for(const char* key:{"roomsX","roomsZ"})if(json.has(key)){
        const double n=json[key].toDouble(-1);
        if(!json[key].isNumber()||n<1||n>6||std::floor(n)!=n)
            throw JsonError(path+"."+key+": expected integer 1..6");
        if(std::string(key)=="roomsX")recipe.roomsX=uint32_t(n);
        else recipe.roomsZ=uint32_t(n);
    }
    for(const char* key:{"interiorLighting","interiorDecor"})if(json.has(key)){
        if(json[key].type()!=Json::Type::Bool)throw JsonError(path+"."+key+": expected boolean");
        if(std::string(key)=="interiorLighting")recipe.interiorLighting=json.getBool(key);else recipe.interiorDecor=json.getBool(key);
    }
    if(json.has("damageZones")){
        const auto& list=json["damageZones"];
        if(!list.isArray()||list.size()>16)throw JsonError(path+".damageZones: expected up to sixteen zones");
        for(const auto& item:list.items()){
            if(!item.isObject())throw JsonError(path+".damageZones: expected object");
            BuildingDamageZone zone;
            const auto kind=item.getStr("kind");
            if(kind=="wall")zone.kind=BuildingDamageKind::Wall;
            else if(kind=="window")zone.kind=BuildingDamageKind::Window;
            else if(kind=="roof")zone.kind=BuildingDamageKind::Roof;
            else throw JsonError(path+".damageZones: unknown target");
            for(const char* key:{"minimum","maximum"}){
                const auto& a=item[key];
                if(!a.isArray()||a.size()!=3)throw JsonError(path+".damageZones: expected XYZ bounds");
                auto& dst=std::string(key)=="minimum"?zone.minimum:zone.maximum;
                for(size_t i=0;i<3;++i)dst[i]=number(a[i],path+".damageZones."+key);
            }
            recipe.damageZones.push_back(zone);
        }
    }
    if(json.has("interiorProfile")){
        bool found=false;
        for(int i=0;i<=int(BuildingInteriorProfile::Mixed);++i)if(json.getStr("interiorProfile")==buildingInteriorProfileName(BuildingInteriorProfile(i))){
            recipe.interiorProfile=BuildingInteriorProfile(i);found=true;break;}
        if(!found)throw JsonError(path+".interiorProfile: unknown profile");
    }
    if(json.has("furnitureDensity")){
        const auto& v=json["furnitureDensity"];const double n=v.toDouble(-1);
        if(!v.isNumber()||n<0||n>4||std::floor(n)!=n)throw JsonError(path+".furnitureDensity: expected integer 0..4");
        recipe.furnitureDensity=uint32_t(n);
    }
    if(json.has("roomUses")){
        const auto& list=json["roomUses"];
        if(!list.isArray()||list.size()>128)throw JsonError(path+".roomUses: expected bounded array");
        for(const auto& item:list.items()){
            if(!item.isObject())throw JsonError(path+".roomUses: expected object");
            BuildingRoomUseOverride edit;
            auto index=[&](const char* key){const auto& v=item[key];const double n=v.toDouble(-1);
                if(!v.isNumber()||n<0||n>7||std::floor(n)!=n)throw JsonError(path+".roomUses: invalid cell index");
                return uint32_t(n);};
            edit.floor=index("floor");edit.x=index("x");edit.z=index("z");
            edit.overrideUse=item.has("use")&&item.getStr("use")!="auto";
            if(item.has("use")&&!item["use"].isString())throw JsonError(path+".roomUses: use must be a string");
            if(edit.overrideUse){
                bool found=false;
                for(int i=0;i<=int(BuildingRoomUse::Empty);++i)if(item.getStr("use")==buildingRoomUseName(BuildingRoomUse(i))){
                    edit.use=BuildingRoomUse(i);found=true;break;}
                if(!found)throw JsonError(path+".roomUses: unknown room use");
            }
            if(item.has("furnitureDensity")){
                const auto& v=item["furnitureDensity"];const double n=v.toDouble(-1);
                if(!v.isNumber()||n<0||n>4||std::floor(n)!=n)throw JsonError(path+".roomUses: invalid furniture density");
                edit.furnitureDensity=int8_t(n);
            }
            for(const char* key:{"lighting","decor"})if(item.has(key)){
                if(item[key].type()!=Json::Type::Bool)throw JsonError(path+".roomUses: expected boolean");
                (std::string(key)=="lighting"?edit.lighting:edit.decor)=item.getBool(key)?1:0;
            }
            recipe.roomUses.push_back(edit);
        }
    }
    if(json.has("cornerChamfers")){
        const auto& cuts=json["cornerChamfers"];
        if(!cuts.isArray()||cuts.size()!=4)throw JsonError(path+".cornerChamfers: expected four cut distances");
        for(size_t i=0;i<4;++i)recipe.cornerChamfers[i]=number(cuts[i],path+".cornerChamfers");
    }
    if(json.has("walkableSetbacks")){
        if(json["walkableSetbacks"].type()!=Json::Type::Bool)throw JsonError(path+".walkableSetbacks: expected boolean");
        recipe.walkableSetbacks=json.getBool("walkableSetbacks");
    }
    if(json.has("floorFootprints")){
        const auto& masks=json["floorFootprints"];
        if(!masks.isArray()||masks.size()>8)throw JsonError(path+".floorFootprints: expected up to eight masks");
        for(const auto& mask:masks.items()){
            if(!mask.isArray()||mask.size()>6)throw JsonError(path+".floorFootprints: invalid mask");
            std::vector<std::string> rows;
            for(const auto& row:mask.items()){
                if(!row.isString()||row.str().size()>6)throw JsonError(path+".floorFootprints: invalid row");
                rows.push_back(row.str());
            }
            recipe.floorFootprints.push_back(std::move(rows));
        }
    }
    if(json.has("footprint")){
        const auto& rows=json["footprint"];
        if(!rows.isArray()||rows.size()>6)throw JsonError(path+".footprint: expected up to six binary rows");
        for(const auto& row:rows.items()){
            if(!row.isString()||row.str().size()>6)throw JsonError(path+".footprint: invalid row");
            recipe.footprint.push_back(row.str());
        }
    }
    if(json.has("pgsExterior")){
        if(json["pgsExterior"].type()!=Json::Type::Bool)throw JsonError(path+".pgsExterior: expected boolean");
        recipe.pgsExterior=json.getBool("pgsExterior");
    }
    if(json.has("footingDepth")){
        recipe.footingDepth=number(json["footingDepth"],path+".footingDepth");
        if(recipe.footingDepth<0.f||recipe.footingDepth>8.f)throw JsonError(path+".footingDepth: expected 0..8");
    }
    if(json.has("detailMode")){
        const auto dm=json.getStr("detailMode");
        if(dm=="standard")recipe.detailMode=0;
        else if(dm=="strata")recipe.detailMode=1;
        else throw JsonError(path+".detailMode: expected standard or strata");
    }
    if(json.has("targetTriangles")){
        const double tt=json["targetTriangles"].toDouble(-1);
        if(!json["targetTriangles"].isNumber()||!std::isfinite(tt)||tt<0||tt>2000000.||std::floor(tt)!=tt)
            throw JsonError(path+".targetTriangles: expected integer 0..2000000");
        recipe.targetTriangles=uint32_t(tt);
    }
    if(json.has("facadeSign")){
        if(!json["facadeSign"].isString())throw JsonError(path+".facadeSign: expected string");
        recipe.facadeSign=json.getStr("facadeSign");
    }
    if(json.has("roofParapet")){
        if(json["roofParapet"].type()!=Json::Type::Bool)throw JsonError(path+".roofParapet: expected boolean");
        recipe.roofParapet=json.getBool("roofParapet");
    }
    if(json.has("features")){
        const auto& list=json["features"];
        if(!list.isArray())throw JsonError(path+".features: expected array");
        for(size_t i=0;i<list.size();++i){
            const auto& j=list[i];
            const std::string label=path+".features["+std::to_string(i)+"]";
            if(!j.isObject()||!j["kind"].isString())
                throw JsonError(label+".kind: expected feature kind");
            BuildingFeature f;
            const auto kind=j["kind"].str();
            if(kind=="large-gate")f.kind=BuildingFeatureKind::LargeGate;
            else if(kind=="small-gate")f.kind=BuildingFeatureKind::SmallGate;
            else if(kind=="personnel-door")f.kind=BuildingFeatureKind::PersonnelDoor;
            else if(kind=="sliding-roof")f.kind=BuildingFeatureKind::SlidingRoof;
            else if(kind=="window")f.kind=BuildingFeatureKind::Window;
            else if(kind=="stairs")f.kind=BuildingFeatureKind::Stairs;
            else if(kind=="elevator")f.kind=BuildingFeatureKind::Elevator;
            else if(kind=="fire-escape")f.kind=BuildingFeatureKind::FireEscape;
            else if(kind=="ladder")f.kind=BuildingFeatureKind::Ladder;
            else throw JsonError(label+".kind: unknown building property '"+kind+"'");
            if(f.kind==BuildingFeatureKind::LargeGate){f.width=5.f;f.height=4.5f;}
            else if(f.kind==BuildingFeatureKind::SmallGate){f.width=2.6f;f.height=2.8f;}
            else if(f.kind==BuildingFeatureKind::SlidingRoof){f.width=4.f;f.depth=4.f;}
            else if(f.kind==BuildingFeatureKind::Window){f.width=1.6f;f.height=1.1f;f.sill=0.9f;}
            else if(f.kind==BuildingFeatureKind::Stairs){f.width=2.6f;f.depth=6.6f;f.height=0.f;}
            else if(f.kind==BuildingFeatureKind::Elevator){f.width=2.f;f.depth=2.f;f.height=0.f;}
            else if(f.kind==BuildingFeatureKind::FireEscape){f.width=4.2f;f.depth=1.35f;f.height=0.f;}
            else if(f.kind==BuildingFeatureKind::Ladder){f.width=0.52f;f.depth=0.35f;f.height=0.f;}
            if(j.has("stairKind")){
                const auto sk=j.getStr("stairKind");
                if(sk=="switchback")f.stairKind=BuildingStairKind::Switchback;
                else if(sk=="public-u")f.stairKind=BuildingStairKind::PublicU;
                else if(sk=="straight")f.stairKind=BuildingStairKind::Straight;
                else if(sk=="spiral")f.stairKind=BuildingStairKind::Spiral;
                else throw JsonError(label+".stairKind: expected switchback, public-u, straight or spiral");
            }
            if(j.has("stairMaterial")){
                const auto sm=j.getStr("stairMaterial");
                if(sm=="rc"||sm=="concrete")f.stairMaterial=BuildingStairMaterial::Concrete;
                else if(sm=="steel")f.stairMaterial=BuildingStairMaterial::Steel;
                else if(sm=="timber"||sm=="wood")f.stairMaterial=BuildingStairMaterial::Timber;
                else if(sm=="stone")f.stairMaterial=BuildingStairMaterial::Stone;
                else throw JsonError(label+".stairMaterial: expected rc, steel, timber or stone");
            }
            if(j.has("shaftKind")){
                const auto sh=j.getStr("shaftKind");
                if(sh=="open")f.shaftKind=BuildingElevatorShaftKind::Open;
                else if(sh=="concrete")f.shaftKind=BuildingElevatorShaftKind::Concrete;
                else if(sh=="steel-frame")f.shaftKind=BuildingElevatorShaftKind::SteelFrame;
                else if(sh=="glass")f.shaftKind=BuildingElevatorShaftKind::Glass;
                else throw JsonError(label+".shaftKind: expected open, concrete, steel-frame or glass");
            }
            if(j.has("safetyCage")){
                if(j["safetyCage"].type()!=Json::Type::Bool)throw JsonError(label+".safetyCage: expected boolean");
                f.safetyCage=j.getBool("safetyCage");
            }
            if(j.has("roofAccess")){
                if(j["roofAccess"].type()!=Json::Type::Bool)throw JsonError(label+".roofAccess: expected boolean");
                f.roofAccess=j.getBool("roofAccess");
            }
            if(j.has("landingDepth"))f.landingDepth=number(j["landingDepth"],label+".landingDepth");
            if(j.has("side")){
                if(!j["side"].isString())throw JsonError(label+".side: expected string");
                const auto side=j["side"].str();
                if(side=="front")f.side=BuildingFeatureSide::Front;
                else if(side=="back")f.side=BuildingFeatureSide::Back;
                else if(side=="left")f.side=BuildingFeatureSide::Left;
                else if(side=="right")f.side=BuildingFeatureSide::Right;
                else throw JsonError(label+".side: expected front, back, left or right");
            }
            if(j.has("balconyDepth"))f.balconyDepth=number(j["balconyDepth"],label+".balconyDepth");
            if(j.has("balconySupport")){
                const auto support=j.getStr("balconySupport");
                if(support=="cantilever")f.balconySupport=BuildingBalconySupport::Cantilever;
                else if(support=="columns")f.balconySupport=BuildingBalconySupport::Columns;
                else throw JsonError(label+".balconySupport: expected cantilever or columns");
            }
            if(j.has("wallLine")){
                const auto& value=j["wallLine"];const double n=value.toDouble(-2);
                if(!value.isNumber()||n<-1||n>6||std::floor(n)!=n)throw JsonError(label+".wallLine: expected integer -1..6");
                f.wallLine=int(n);
            }
            if(j.has("count")){
                const float count=number(j["count"],label+".count");
                if(count<1||count>8||std::floor(count)!=count)
                    throw JsonError(label+".count: expected integer 1..8");
                f.count=uint32_t(count);
            }
            if(j.has("width"))f.width=number(j["width"],label+".width");
            if(j.has("height"))f.height=number(j["height"],label+".height");
            if(j.has("depth"))f.depth=number(j["depth"],label+".depth");
            if(j.has("open"))f.open=number(j["open"],label+".open");
            if(j.has("position"))f.position=number(j["position"],label+".position");
            if(j.has("positionZ"))f.positionZ=number(j["positionZ"],label+".positionZ");
            if(j.has("spacing"))f.spacing=number(j["spacing"],label+".spacing");
            if(j.has("sill"))f.sill=number(j["sill"],label+".sill");
            if(j.has("floor")){
                const double n=j["floor"].toDouble(-1);
                if(!j["floor"].isNumber()||n<0||n>7||std::floor(n)!=n)
                    throw JsonError(label+".floor: expected integer 0..7");
                f.floor=uint32_t(n);
            }
            recipe.features.push_back(f);
        }
    }
    const auto error=validateFunctionalRecipe(recipe);
    if(!error.empty())throw JsonError(path+": "+error);
    return recipe;
}

// Style-specific relief is contained in the original graph-owned wall.
// No decoration projects into apertures or navigable rooms. The conservative
// collision boundary differs from the deepest visible surface by at most 9 cm.
inline bool dressFunctionalWall(buildingStyleDetail::Mesher& mesh,
    const BuildingStyle& style,const BuildingGraphSolid& s,float W,float D,uint64_t seed,int hull,int trim){
    const auto* residence=style.structureKind("residence");
    if(!residence||residence->body==StructureBody::Armour||s.part!=BuildingGraphPart::Wall)return false;
    const auto profile=residence->body;
    constexpr float e=.001f;
    int side=-1;
    if(s.z0<e&&s.z1<.37f)side=0;
    else if(s.z1>D-e&&s.z0>D-.37f)side=1;
    else if(s.x0<e&&s.x1<.37f)side=2;
    else if(s.x1>W-e&&s.x0>W-.37f)side=3;
    if(side<0)return false;
    const float a=side<2?s.x0:s.z0,b=side<2?s.x1:s.z1;
    const float span=b-a,h=s.y1-s.y0,thickness=side<2?s.z1-s.z0:s.x1-s.x0;
    if(span<.45f||h<.35f||thickness<.19f)return false;
    const float recess=std::min(.09f,thickness*.25f);
    const int accent=style.panels.accent>=0?style.panels.accent:trim;
    const int face=(hull!=style.structure.hull)?hull:(style.panels.material>=0?style.panels.material:hull);
    const int frame=style.window.frame>=0?style.window.frame:trim;
    auto piece=[&](int material,float l,float r,float bottom,float top,float depth){
        l=std::clamp(l,a,b);r=std::clamp(r,a,b);
        bottom=std::clamp(bottom,s.y0,s.y1);top=std::clamp(top,s.y0,s.y1);
        if(r-l<.002f||top-bottom<.002f)return;
        const float near=std::clamp(depth,0.f,recess-.005f),far=recess+.012f;
        switch(side){
          case 0:mesh.box(material,l,bottom,s.z0+near,r,top,s.z0+far);break;
          case 1:mesh.box(material,l,bottom,s.z1-far,r,top,s.z1-near);break;
          case 2:mesh.box(material,s.x0+near,bottom,l,s.x0+far,top,r);break;
          default:mesh.box(material,s.x1-far,bottom,l,s.x1-near,top,r);break;
        }
    };
    auto core=s;
    if(side==0)core.z0+=recess;else if(side==1)core.z1-=recess;
    else if(side==2)core.x0+=recess;else core.x1-=recess;
    mesh.box(hull,core.x0,core.y0,core.z0,core.x1,core.y1,core.z1);
    const float edge=std::min(.12f,span*.18f);
    piece(frame,a,a+edge,s.y0,s.y1,0);piece(frame,b-edge,b,s.y0,s.y1,0);
    piece(frame,a,b,s.y0,s.y0+edge,0);piece(frame,a,b,s.y1-edge,s.y1,0);
    const int cols=std::clamp(int(span/((profile==StructureBody::Stacked||profile==StructureBody::Facet)?1.35f:2.5f)),1,24);
    const int rows=std::clamp(int(h/2.8f),1,12);
    Random detail(seed^uint64_t(std::llround(a*1000))^uint64_t(side+1)*0x9e3779b9ULL,0x666163616465ULL);
    for(int row=0;row<rows;++row)for(int col=0;col<cols;++col){
        const float x0=a+span*col/cols,x1=a+span*(col+1)/cols;
        const float y0=s.y0+h*row/rows,y1=s.y0+h*(row+1)/rows;
        const float w=x1-x0,ht=y1-y0,m=std::min({.10f,w*.13f,ht*.13f});
        if(w<.22f||ht<.22f)continue;
        piece(face,x0+m,x1-m,y0+m,y1-m,recess*.55f);
        piece(frame,x0,x0+m,y0,y1,0);
        switch(profile){
          case StructureBody::Gable:case StructureBody::Pagoda:
            piece(frame,x0,x1,y1-m,y1,0);
            if(profile==StructureBody::Pagoda)piece(accent,x0+m,x1-m,y0+ht*.7f,y0+ht*.8f,0);
            break;
          case StructureBody::Spire:case StructureBody::Pyramid:case StructureBody::Ziggurat:
            for(int q=1;q<=3;++q)piece(trim,x0,x1,y0+ht*q/4,y0+ht*q/4+m*.6f,0);
            if(profile==StructureBody::Spire)for(int q=0;q<4;++q){
                const float half=w*(.4f-.075f*q);
                piece(accent,(x0+x1)*.5f-half,(x0+x1)*.5f+half,y0+ht*(.32f+.0325f*q),y0+ht*(.3525f+.0325f*q),0);
            }
            break;
          case StructureBody::Barrel:case StructureBody::Dome:case StructureBody::Bulb:
            piece(trim,x0,x1,y0+ht*.46f,y0+ht*.46f+m,0);
            if(profile!=StructureBody::Barrel){
                const float rad=std::min(w,ht)*.28f;
                for(int q=0;q<8;++q){
                    const float angle=6.2831853f*q/8;
                    const float px=(x0+x1)*.5f+rad*std::cos(angle),py=(y0+y1)*.5f+rad*std::sin(angle);
                    piece(accent,px-m*.5f,px+m*.5f,py-m*.5f,py+m*.5f,0);
                }
            }
            break;
          case StructureBody::Stacked:case StructureBody::Facet:case StructureBody::Flat:
            piece(trim,x0,x1,y1-m,y1,0);
            if(profile==StructureBody::Stacked&&detail.below(3)==0)piece(accent,x0+m,x1-m,y0+ht*.2f,y0+ht*.35f,0);
            if(profile==StructureBody::Facet)piece(accent,x0+w*.3f,x0+w*.42f,y0+m,y1-m,0);
            break;
          case StructureBody::Greenhouse:case StructureBody::Terrace:
            piece(trim,x0,x1,y0+ht*.22f,y0+ht*.22f+m,0);
            piece(accent,x0+w*.22f,x1-w*.22f,y0+ht*.23f,y0+ht*.38f,0);break;
          case StructureBody::Shed:
            if(detail.below(2)==0)piece(accent,x0+m,x1-m,y0+ht*.45f,y0+ht*.45f+m,0);break;
          default:break;
        }
    }
    return true;
}

inline bool dressFunctionalRoofCell(buildingStyleDetail::Mesher& mesh,const FunctionalBuildingRecipe& recipe,
    const BuildingGraphSolid& s,int material){
    using P3=buildingStyleDetail::P3;
    const auto profile=recipe.roofProfile;
    if(s.part!=BuildingGraphPart::Roof||profile==FunctionalRoofProfile::Flat||
       profile==FunctionalRoofProfile::Terrace||profile==FunctionalRoofProfile::Pagoda||
       s.y0<functionalCoreHeight(recipe)-.0001f)return false;
    auto top=[&](float x,float z)->P3{
        const float f=functionalRoofFraction(profile,x*2.f/recipe.width-1.f,z*2.f/recipe.depth-1.f);
        return {x,std::clamp(s.y0+f*recipe.roofRise,s.y0,s.y1),z};
    };
    const std::array<P3,4> a={P3{s.x0,s.y0,s.z0},P3{s.x1,s.y0,s.z0},P3{s.x1,s.y0,s.z1},P3{s.x0,s.y0,s.z1}};
    std::array<P3,4> b={top(s.x0,s.z0),top(s.x1,s.z0),top(s.x1,s.z1),top(s.x0,s.z1)};
    if(s.roofTop[0]>=0.f)for(size_t i=0;i<b.size();++i)b[i][1]=std::clamp(s.roofTop[i],s.y0,s.y1);
    // Split the top into planar triangles (curved profiles are not a planar quad).
    mesh.poly(material,{b[0],b[1],b[2]},{0,1,0});
    mesh.poly(material,{b[0],b[2],b[3]},{0,1,0});
    const std::array<P3,4> outward={P3{0,0,-1},P3{1,0,0},P3{0,0,1},P3{-1,0,0}};
    for(int i=0;i<4;++i){const int j=(i+1)%4;
        mesh.poly(material,{a[i],a[j],b[j],b[i]},outward[i]);}
    return true;
}

namespace buildingFeatureDressing {
using buildingStyleDetail::ArchWall;
using buildingStyleDetail::Mesher;
using buildingStyleDetail::P3;
using buildingStyleDetail::addBeam3D;
using buildingStyleDetail::addIBeamColumn;
using buildingStyleDetail::addStrataCorrugatedRoof;
using buildingStyleDetail::addStrataRoofTiles;
using buildingStyleDetail::pgsColumnGrid;

inline int resolveSolidMaterial(const BuildingStyle& style,const FunctionalBuildingRecipe& recipe,
                                const BuildingGraphSolid& solid,int hull,int trim,int dark,int ground){
    const auto& sm=style.structure;
    const auto featureMat=[&](int fallback)->int{
        if(solid.featureIndex<recipe.features.size()){
            const auto& feat=recipe.features[solid.featureIndex];
            if(feat.kind==BuildingFeatureKind::Stairs){
                switch(feat.stairMaterial){
                    case BuildingStairMaterial::Concrete:return sm.pad>=0?sm.pad:hull;
                    case BuildingStairMaterial::Steel:return style.engineering.secondaryMaterial>=0?style.engineering.secondaryMaterial:dark;
                    case BuildingStairMaterial::Timber:return style.facade.timberMaterial>=0?style.facade.timberMaterial:trim;
                    case BuildingStairMaterial::Stone:return style.facade.groundMaterial>=0?style.facade.groundMaterial:hull;
                }
            }
            if(feat.kind==BuildingFeatureKind::FireEscape||feat.kind==BuildingFeatureKind::Ladder)
                return style.engineering.secondaryMaterial>=0?style.engineering.secondaryMaterial:dark;
            if(feat.kind==BuildingFeatureKind::Elevator&&solid.part==BuildingGraphPart::ShaftWall){
                if(feat.shaftKind==BuildingElevatorShaftKind::Glass&&style.window.glass>=0)return style.window.glass;
                if(feat.shaftKind==BuildingElevatorShaftKind::SteelFrame)return dark;
                return hull;
            }
        }
        return fallback;
    };
    switch(solid.part){
      case BuildingGraphPart::Floor:return ground;
      case BuildingGraphPart::Wall:return hull;
      case BuildingGraphPart::Trim:return trim;
      case BuildingGraphPart::DoorLeaf:return dark;
      case BuildingGraphPart::Roof:return trim;
      case BuildingGraphPart::RoofPanel:return dark;
      case BuildingGraphPart::WindowPane:return style.window.glass>=0?style.window.glass:trim;
      case BuildingGraphPart::Partition:return style.interior>=0?style.interior:hull;
      case BuildingGraphPart::StairTread:return featureMat(sm.plate>=0?sm.plate:hull);
      case BuildingGraphPart::StairLanding:return featureMat(sm.pad>=0?sm.pad:trim);
      case BuildingGraphPart::StairStringer:return featureMat(dark);
      case BuildingGraphPart::StairRailing:return featureMat(dark);
      case BuildingGraphPart::LadderRail:return featureMat(dark);
      case BuildingGraphPart::LadderRung:return featureMat(trim);
      case BuildingGraphPart::ShaftWall:return featureMat(hull);
      case BuildingGraphPart::ElevatorPlatform:return sm.plate>=0?sm.plate:trim;
      case BuildingGraphPart::ElevatorGuide:return sm.dark>=0?sm.dark:hull;
    }
    return hull;
}

// Render StairRailing solids as openwork tubular handrails + mid-rail + vertical balusters
// while keeping the exact graph safety collider.
inline bool emitOpenworkStairRailing(Mesher& mesh,int material,const BuildingGraphSolid& solid){
    const float dx=solid.x1-solid.x0,dy=solid.y1-solid.y0,dz=solid.z1-solid.z0;
    if(dy<0.55f||!((dx>0.35f&&dz<=0.14f)||(dz>0.35f&&dx<=0.14f)))return false;
    const bool alongX=(dx>=dz);
    const float len=alongX?dx:dz;
    const float rT=0.045f;
    mesh.box(material,solid.x0,solid.y1-rT,solid.z0,solid.x1,solid.y1,solid.z1);
    mesh.box(material,solid.x0,(solid.y0+solid.y1)*0.5f-rT*0.4f,solid.z0,solid.x1,(solid.y0+solid.y1)*0.5f+rT*0.4f,solid.z1);
    mesh.box(material,solid.x0,solid.y0,solid.z0,solid.x1,solid.y0+0.07f,solid.z1);
    const int nPosts=std::clamp(int(std::round(len/0.26f)),2,40);
    for(int pi=0;pi<=nPosts;++pi){
        const float t=float(pi)/float(nPosts);
        if(alongX){
            const float px=solid.x0+t*(dx-rT);
            mesh.box(material,px,solid.y0,solid.z0,px+rT,solid.y1,solid.z1);
        }else{
            const float pz=solid.z0+t*(dz-rT);
            mesh.box(material,solid.x0,solid.y0,pz,solid.x1,solid.y1,pz+rT);
        }
    }
    return true;
}

inline void addSlopedHandrail(Mesher& mesh,int rMat,P3 a,P3 b){
    constexpr float railH=0.96f;
    addBeam3D(mesh,rMat,{a[0],a[1]+railH,a[2]},{b[0],b[1]+railH,b[2]},{0,1,0},0.055f,0.055f,0.01f);
    addBeam3D(mesh,rMat,{a[0],a[1]+railH*0.52f,a[2]},{b[0],b[1]+railH*0.52f,b[2]},{0,1,0},0.032f,0.032f,0.01f);
    const float dist=std::hypot(b[0]-a[0],b[2]-a[2]);
    const int nPosts=std::clamp(int(std::round(dist/0.35f)),2,18);
    for(int pi=0;pi<=nPosts;++pi){
        const float t=float(pi)/float(nPosts);
        const float px=a[0]+(b[0]-a[0])*t,py=a[1]+(b[1]-a[1])*t,pz=a[2]+(b[2]-a[2])*t;
        const float hw=(pi==0||pi==nPosts)?0.038f:0.020f;
        mesh.box(rMat,px-hw,py,pz-hw,px+hw,py+railH,pz+hw);
    }
}

inline void addSlopedWaistSlab(Mesher& mesh,int slabMat,float x0,float x1,float zA,float yA,float zB,float yB,float thick=0.22f){
    if(slabMat<0||x1-x0<0.05f||std::abs(zB-zA)<0.10f)return;
    const std::vector<P3> a{{x0,yA-thick,zA},{x0,yA+0.02f,zA},{x0,yB+0.02f,zB},{x0,yB-thick,zB}};
    const std::vector<P3> b{{x1,yA-thick,zA},{x1,yA+0.02f,zA},{x1,yB+0.02f,zB},{x1,yB-thick,zB}};
    mesh.prism(slabMat,a,b);
}

inline void dressInteriorStairs(Mesher& mesh,const BuildingStyle& style,const BuildingStructureGraph& graph,
                                uint32_t visualDetail,int steelMat,int hullMat){
    for(const auto& smInfo:graph.stairs){
        const int rMat=(smInfo.material==BuildingStairMaterial::Timber&&style.facade.timberMaterial>=0)
            ?style.facade.timberMaterial:steelMat;
        const int slabMat=(smInfo.material==BuildingStairMaterial::Concrete&&style.structure.pad>=0)?style.structure.pad:
                          (smInfo.material==BuildingStairMaterial::Timber&&style.facade.timberMaterial>=0)?style.facade.timberMaterial:
                          (smInfo.material==BuildingStairMaterial::Stone&&style.facade.groundMaterial>=0)?style.facade.groundMaterial:
                          (smInfo.material==BuildingStairMaterial::Steel?steelMat:hullMat);
        if(smInfo.kind==BuildingStairKind::Spiral&&smInfo.radius>=0.5f){
            const float colR=std::clamp(smInfo.radius*0.18f,0.14f,0.32f);
            const int sMat=(smInfo.material==BuildingStairMaterial::Timber&&style.facade.timberMaterial>=0)?style.facade.timberMaterial:
                           (smInfo.material==BuildingStairMaterial::Stone&&style.facade.groundMaterial>=0)?style.facade.groundMaterial:steelMat;
            mesh.cylinder(sMat,{smInfo.centerX,smInfo.bottomY,smInfo.centerZ},1,colR,smInfo.topY-smInfo.bottomY+0.95f,visualDetail==0?14:8);
            const float walkR=std::max(0.55f,smInfo.radius*0.67f);
            const float dTheta=std::clamp(smInfo.tread/walkR,0.16f,0.38f);
            const float rRail=smInfo.radius-0.05f;
            for(int j=0;j+1<smInfo.totalSteps;++j){
                const float a0=float(j)*dTheta,a1=float(j+1)*dTheta;
                const P3 p0{smInfo.centerX+std::cos(a0)*rRail,smInfo.bottomY+smInfo.riser*float(j+1)+0.95f,smInfo.centerZ+std::sin(a0)*rRail};
                const P3 p1{smInfo.centerX+std::cos(a1)*rRail,smInfo.bottomY+smInfo.riser*float(j+2)+0.95f,smInfo.centerZ+std::sin(a1)*rRail};
                addBeam3D(mesh,steelMat,p0,p1,{0,1,0},0.055f,0.055f,0.01f);
            }
        }else if(smInfo.wellX1>smInfo.wellX0+0.5f&&smInfo.wellZ1>smInfo.wellZ0+0.5f&&visualDetail<2){
            const float wellW=smInfo.wellX1-smInfo.wellX0,wellD=smInfo.wellZ1-smInfo.wellZ0;
            const float midY=(smInfo.bottomY+smInfo.topY)*0.5f;
            const float zLanding=smInfo.wellZ1-smInfo.landingDepth;
            const float zFlightEnd=std::clamp(smInfo.wellZ0+float(std::max(1,smInfo.totalSteps/2))*smInfo.tread,smInfo.wellZ0+0.8f,zLanding);
            if(smInfo.kind==BuildingStairKind::Switchback){
                const float lane=(wellW-0.18f)*0.5f;
                // Smooth sloped concrete/steel structural waist slabs underneath both flights (zero floating sawtooth!)
                addSlopedWaistSlab(mesh,slabMat,smInfo.wellX0,smInfo.wellX0+lane,smInfo.wellZ0,smInfo.bottomY,zFlightEnd,midY,0.22f);
                addSlopedWaistSlab(mesh,slabMat,smInfo.wellX1-lane,smInfo.wellX1,zFlightEnd,midY,smInfo.wellZ0,smInfo.topY,0.22f);
                // Structural mid-landing support columns & cross-beam down to the floor below.
                mesh.box(slabMat,smInfo.wellX0+0.02f,smInfo.bottomY,zLanding,smInfo.wellX0+0.18f,midY-0.12f,zLanding+0.16f);
                mesh.box(slabMat,smInfo.wellX1-0.18f,smInfo.bottomY,zLanding,smInfo.wellX1-0.02f,midY-0.12f,zLanding+0.16f);
                mesh.box(slabMat,smInfo.wellX0+0.02f,midY-0.28f,zLanding,smInfo.wellX1-0.02f,midY-0.12f,zLanding+0.16f);
                // Continuous sloped inner & outer handrails aligned cleanly with exact step run!
                addSlopedHandrail(mesh,rMat,{smInfo.wellX0+lane-0.03f,smInfo.bottomY,smInfo.wellZ0},{smInfo.wellX0+lane-0.03f,midY,zFlightEnd});
                addSlopedHandrail(mesh,rMat,{smInfo.wellX1-lane+0.03f,midY,zFlightEnd},{smInfo.wellX1-lane+0.03f,smInfo.topY,smInfo.wellZ0});
                addSlopedHandrail(mesh,rMat,{smInfo.wellX0+0.04f,smInfo.bottomY,smInfo.wellZ0},{smInfo.wellX0+0.04f,midY,zFlightEnd});
                addSlopedHandrail(mesh,rMat,{smInfo.wellX1-0.04f,midY,zFlightEnd},{smInfo.wellX1-0.04f,smInfo.topY,smInfo.wellZ0});
                // Horizontal inner well bridge bar connecting inner newel posts across the stair eye at mid-landing.
                addBeam3D(mesh,rMat,{smInfo.wellX0+lane-0.03f,midY+0.96f,zFlightEnd},{smInfo.wellX1-lane+0.03f,midY+0.96f,zFlightEnd},{0,1,0},0.055f,0.055f,0.01f);
            }else if(smInfo.kind==BuildingStairKind::PublicU){
                const float centerW=std::clamp(wellW*0.38f,1.5f,2.8f);
                const float sideW=std::max(1.05f,(wellW-centerW-0.36f)*0.5f);
                // Sloped structural waist slabs under the grand central flight and both symmetric return wings!
                addSlopedWaistSlab(mesh,slabMat,smInfo.centerX-centerW*0.5f,smInfo.centerX+centerW*0.5f,smInfo.wellZ0,smInfo.bottomY,zLanding,midY,0.24f);
                addSlopedWaistSlab(mesh,slabMat,smInfo.wellX0,smInfo.wellX0+sideW,zLanding,midY,smInfo.wellZ0,smInfo.topY,0.22f);
                addSlopedWaistSlab(mesh,slabMat,smInfo.wellX1-sideW,smInfo.wellX1,zLanding,midY,smInfo.wellZ0,smInfo.topY,0.22f);
                // Mezzanine landing support columns & girder.
                mesh.box(slabMat,smInfo.wellX0+0.04f,smInfo.bottomY,zLanding,smInfo.wellX0+0.24f,midY-0.16f,zLanding+0.20f);
                mesh.box(slabMat,smInfo.wellX1-0.24f,smInfo.bottomY,zLanding,smInfo.wellX1-0.04f,midY-0.16f,zLanding+0.20f);
                mesh.box(slabMat,smInfo.wellX0+0.04f,midY-0.32f,zLanding,smInfo.wellX1-0.04f,midY-0.16f,zLanding+0.20f);
                addSlopedHandrail(mesh,rMat,{smInfo.centerX-centerW*0.5f+0.04f,smInfo.bottomY,smInfo.wellZ0},{smInfo.centerX-centerW*0.5f+0.04f,midY,zLanding});
                addSlopedHandrail(mesh,rMat,{smInfo.centerX+centerW*0.5f-0.04f,smInfo.bottomY,smInfo.wellZ0},{smInfo.centerX+centerW*0.5f-0.04f,midY,zLanding});
                addSlopedHandrail(mesh,rMat,{smInfo.wellX0+sideW-0.04f,midY,zLanding},{smInfo.wellX0+sideW-0.04f,smInfo.topY,smInfo.wellZ0});
                addSlopedHandrail(mesh,rMat,{smInfo.wellX1-sideW+0.04f,midY,zLanding},{smInfo.wellX1-sideW+0.04f,smInfo.topY,smInfo.wellZ0});
            }else if(smInfo.kind==BuildingStairKind::Straight&&wellD>1.0f){
                addSlopedWaistSlab(mesh,slabMat,smInfo.wellX0,smInfo.wellX1,smInfo.wellZ0,smInfo.bottomY,smInfo.wellZ1,smInfo.topY,0.22f);
                addSlopedHandrail(mesh,rMat,{smInfo.wellX0+0.04f,smInfo.bottomY,smInfo.wellZ0},{smInfo.wellX0+0.04f,smInfo.topY,smInfo.wellZ1});
                addSlopedHandrail(mesh,rMat,{smInfo.wellX1-0.04f,smInfo.bottomY,smInfo.wellZ0},{smInfo.wellX1-0.04f,smInfo.topY,smInfo.wellZ1});
            }
        }
    }
}

// Render ARCHON window/door Trim proud of the exterior wall (+0.028m, zero coplanar Z-fighting!)
// and dress flat-roof parapet Trim solids with masonry body + overhanging metallic/stone coping cap.
inline bool emitPgsTrimAndParapet(Mesher& mesh,const BuildingStyle& style,const FunctionalBuildingRecipe& recipe,
                                  const BuildingGraphSolid& s,int hull,int trim,int dark,uint32_t visualDetail){
    if(!recipe.pgsExterior||s.part!=BuildingGraphPart::Trim||visualDetail>=2)return false;
    const float W=recipe.width,D=recipe.depth;
    if(s.featureIndex>=recipe.features.size()){
        // Flat-roof & terrace safety parapet with crisp overhanging architectural coping cap!
        const int pMat=style.roofStyle.parapetMaterial>=0?style.roofStyle.parapetMaterial:hull;
        const int cMat=style.roofStyle.copingMaterial>=0?style.roofStyle.copingMaterial:trim;
        const float capH=0.08f,ov=0.045f;
        mesh.box(pMat,s.x0,s.y0,s.z0,s.x1,std::max(s.y0+0.05f,s.y1-capH),s.z1);
        mesh.box(cMat,s.x0-ov,std::max(s.y0+0.05f,s.y1-capH),s.z0-ov,s.x1+ov,s.y1+0.02f,s.z1+ov);
        return true;
    }
    if(s.featureIndex<recipe.features.size()){
        // Proud window/door casing trim (+0.028m outward) eliminating coplanar wall Z-fighting!
        const int cMat=style.window.frame>=0?style.window.frame:dark;
        constexpr float e=0.005f,pro=0.028f;
        float x0=s.x0,x1=s.x1,z0=s.z0,z1=s.z1;
        if(z0<e&&z1<0.40f){z0-=pro;z1+=0.012f;}
        else if(z1>D-e&&z0>D-0.40f){z1+=pro;z0-=0.012f;}
        else if(x0<e&&x1<0.40f){x0-=pro;x1+=0.012f;}
        else if(x1>W-e&&x0>W-0.40f){x1+=pro;x0-=0.012f;}
        mesh.box(cMat,x0,s.y0,z0,x1,s.y1,z1);
        return true;
    }
    return false;
}

inline void mountFunctionalFacadeSign(Mesher& mesh,const FunctionalBuildingRecipe& recipe,
                                      int signBoardMat,int steelMat,uint32_t visualDetail){
    if(signBoardMat<0||visualDetail>=2)return;
    const float W=recipe.width,D=recipe.depth;
    const float coreH=functionalCoreHeight(recipe);
    // Find actual occupied frontmost roof span on the top floor so shaped/U-courtyard/L-shape buildings
    // anchor their rooftop sign directly onto real top-floor masonry rather than floating over empty courtyards!
    const uint32_t topFl=recipe.floors>0?(recipe.floors-1):0;
    const float cW=W/float(std::max(1u,recipe.roomsX)),cD=D/float(std::max(1u,recipe.roomsZ));
    float signZ=0.f,spanX0=0.f,spanX1=W;
    if(!recipe.floorFootprints.empty()){
        uint32_t bestZ=recipe.roomsZ;
        for(uint32_t rz=0;rz<recipe.roomsZ&&bestZ==recipe.roomsZ;++rz)
            for(uint32_t rx=0;rx<recipe.roomsX;++rx)
                if(functionalCell(recipe,int(rx),int(rz),topFl)){bestZ=rz;break;}
        if(bestZ<recipe.roomsZ){
            signZ=float(bestZ)*cD;
            float bx0=W,bx1=0.f;
            for(uint32_t rx=0;rx<recipe.roomsX;++rx)
                if(functionalCell(recipe,int(rx),int(bestZ),topFl)){
                    bx0=std::min(bx0,float(rx)*cW);bx1=std::max(bx1,float(rx+1)*cW);
                }
            if(bx1>bx0+1.f){spanX0=bx0;spanX1=bx1;}
        }
    }
    const float availW=std::max(2.5f,spanX1-spanX0);
    const float signW=std::clamp(availW*0.42f,3.0f,std::min(9.5f,availW-0.6f));
    const float cx=(spanX0+spanX1)*0.5f;
    // Mount civic facade signs cleanly flush onto the solid parapet wall or upper facade frieze
    // (no rooftop tripod stanchions — tripod/truss billboards belong only to rooftopBillboard malls).
    const bool onParapet=(recipe.roofProfile==FunctionalRoofProfile::Flat&&recipe.roofParapet);
    const float signH=onParapet?std::clamp(signW*0.18f,0.62f,0.86f):std::clamp(signW*0.22f,0.75f,1.45f);
    const float signY=onParapet?(coreH+0.12f):std::max(2.75f,coreH-signH-0.20f);
    buildingSignage::addFacadePanel(mesh,signBoardMat,steelMat,cx,signY,signZ,signW,signH);
}

inline void dressExteriorAccess(Mesher& mesh,const BuildingStructureGraph& graph,float W,float D,int steelMat){
    for(const auto& ea:graph.exteriorAccess){
        const int side=int(ea.side);
        const P3 outN=side==0?P3{0,0,-1}:side==1?P3{0,0,1}:side==2?P3{-1,0,0}:P3{1,0,0};
        const float wallCoord=side==0?0.f:side==1?D:side==2?0.f:W;
        if(ea.kind==BuildingFeatureKind::FireEscape){
            const P3 sideOff=side<2?P3{0,0,ea.width*0.44f}:P3{ea.width*0.44f,0,0};
            addBeam3D(mesh,steelMat,{ea.entryX-sideOff[0],ea.entryY,ea.entryZ-sideOff[2]},{ea.exitX-sideOff[0],ea.exitY,ea.exitZ-sideOff[2]},outN,0.12f,0.06f,0.01f);
            addBeam3D(mesh,steelMat,{ea.entryX+sideOff[0],ea.entryY,ea.entryZ+sideOff[2]},{ea.exitX+sideOff[0],ea.exitY,ea.exitZ+sideOff[2]},outN,0.12f,0.06f,0.01f);
            addBeam3D(mesh,steelMat,{ea.entryX+sideOff[0],ea.entryY+0.96f,ea.entryZ+sideOff[2]},{ea.exitX+sideOff[0],ea.exitY+0.96f,ea.exitZ+sideOff[2]},outN,0.045f,0.045f,0.01f);
            const P3 bTop{ea.exitX,ea.exitY-0.12f,ea.exitZ};
            const P3 bWall=side<2?P3{ea.exitX,ea.exitY-1.05f,wallCoord}:P3{wallCoord,ea.exitY-1.05f,ea.exitZ};
            addBeam3D(mesh,steelMat,bWall,bTop,{0,1,0},0.08f,0.08f,0.01f);
        }else if(ea.kind==BuildingFeatureKind::Ladder){
            for(float by=0.9f;by<ea.exitY;by+=1.8f){
                for(float sgn:{-1.f,1.f}){
                    const float off=sgn*(ea.width*0.5f-0.025f);
                    const P3 a=side<2?P3{ea.entryX+off,by,wallCoord}:P3{wallCoord,by,ea.entryZ+off};
                    const P3 b=side<2?P3{ea.entryX+off,by,wallCoord+outN[2]*0.24f}:P3{wallCoord+outN[0]*0.24f,by,ea.entryZ+off};
                    addBeam3D(mesh,steelMat,a,b,{0,1,0},0.04f,0.04f,0.01f);
                }
            }
        }
    }
}

template <class AddBoxFn>
inline void dressSubgradeFooting(Mesher& mesh,const BuildingStyle& style,const FunctionalBuildingRecipe& recipe,
                                 const BuildingStructureGraph& graph,int hull,uint32_t visualDetail,AddBoxFn&& addBox){
    const float effFooting=std::clamp(recipe.footingDepth>0.f?recipe.footingDepth:style.foundation.footingDepth,0.f,8.f);
    if(effFooting<=0.01f)return;
    const auto& sm=style.structure;
    const float W=recipe.width,D=recipe.depth;
    const int fMat=style.foundation.material>=0?style.foundation.material:(sm.pad>=0?sm.pad:hull);
    const int capMat=style.foundation.capMaterial>=0?style.foundation.capMaterial:fMat;
    const bool chamfered=std::any_of(recipe.cornerChamfers.begin(),recipe.cornerChamfers.end(),[](float c){return c>0.f;});
    if(chamfered&&graph.footprintPolygon.size()>=3){
        // Extrude the actual chamfered/octagonal footprint polygon downward so footings never protrude past chamfered corners.
        const float fo=std::max(0.14f,style.foundation.out);
        const float cx=W*0.5f,cz=D*0.5f;
        std::vector<P3> bot,top,capBot,capTop;
        for(const auto& pt:graph.footprintPolygon){
            const float dx=pt[0]-cx,dz=pt[1]-cz,len=std::max(0.01f,std::hypot(dx,dz));
            const float ex=pt[0]+dx/len*fo,ez=pt[1]+dz/len*fo;
            const float ex2=pt[0]+dx/len*(fo+0.06f),ez2=pt[1]+dz/len*(fo+0.06f);
            bot.push_back({ex,-effFooting,ez});top.push_back({ex,0.04f,ez});
            capBot.push_back({ex2,-0.08f,ez2});capTop.push_back({ex2,0.06f,ez2});
        }
        mesh.prism(fMat,bot,top);
        mesh.prism(capMat,capBot,capTop);
        addBox(fMat,0.f,-effFooting,0.f,W,0.f,D,true,false);
        return;
    }
    if(style.foundation.kind==FoundationKind::Piles){
        const int nx=pgsColumnGrid(W,style.engineering.columnGridMin,style.engineering.columnGridMax).first;
        const int nz=pgsColumnGrid(D,style.engineering.columnGridMin,style.engineering.columnGridMax).first;
        const float pr=std::clamp(style.foundation.pileRadius,0.14f,0.55f);
        for(int ix=0;ix<=nx;++ix)for(int iz=0;iz<=nz;++iz){
            if(ix>0&&ix<nx&&iz>0&&iz<nz&&visualDetail>=2)continue;
            const float px=pr+(W-2*pr)*float(ix)/float(nx),pz=pr+(D-2*pr)*float(iz)/float(nz);
            mesh.cylinder(fMat,{px,-effFooting,pz},1,pr,effFooting+0.06f,visualDetail==0?12:6);
        }
        addBox(fMat,0.f,-effFooting,0.f,W,0.f,D,true,false);
    }else{
        const float fo=std::max(0.18f,style.foundation.out);
        addBox(fMat,-fo,-effFooting,-fo,W+fo,0.04f,D+fo,true,true);
        mesh.box(capMat,-fo-0.06f,-0.08f,-fo-0.06f,W+fo+0.06f,0.06f,D+fo+0.06f);
    }
}

inline void dressPgsExterior(Mesher& mesh,const BuildingStyle& style,const FunctionalBuildingRecipe& recipe,
                             const BuildingStructureGraph& graph,int hull,int trim,int frameMat,int steelMat,
                             uint32_t visualDetail){
    if(!recipe.pgsExterior||visualDetail>=2)return;
    const float W=recipe.width,D=recipe.depth;
    const float coreH=functionalCoreHeight(recipe);
    const float storey=(coreH-0.52f)/float(recipe.floors);
    const auto sys=style.engineering.system;
    const bool chamfered=std::any_of(recipe.cornerChamfers.begin(),recipe.cornerChamfers.end(),[](float c){return c>0.f;});
    const bool isStrata=(recipe.detailMode==1&&visualDetail==0);
    const float strataScale=isStrata
        ?(recipe.targetTriangles>0?std::clamp(std::sqrt(float(std::clamp(recipe.targetTriangles,10000u,2000000u))/90000.f),0.48f,3.0f):1.0f)
        :1.0f;
    auto hitsOpening=[&](int side,float u0,float u1)->bool{
        for(const auto& s:graph.sockets){
            if(s.kind==BuildingFeatureKind::Stairs||s.kind==BuildingFeatureKind::Elevator||
               s.kind==BuildingFeatureKind::SlidingRoof)continue;
            const int awSide=s.side==BuildingFeatureSide::Front?0:s.side==BuildingFeatureSide::Right?1:s.side==BuildingFeatureSide::Back?2:3;
            if(awSide!=side)continue;
            const float c=(side==0||side==2)?s.x:s.z;
            if(u1>c-s.width*0.5f-0.12f&&u0<c+s.width*0.5f+0.12f)return true;
        }
        return false;
    };
    const float cW=W/float(std::max(1u,recipe.roomsX)),cD=D/float(std::max(1u,recipe.roomsZ));
    auto cellOccOuter=[&](int side,uint32_t fl,float u)->bool{
        if(fl>=recipe.floors)return false;
        const float cl=std::clamp(u,0.05f,((side==0||side==2)?W:D)-0.05f);
        if(side==0){const int rx=std::clamp(int(cl/cW),0,int(recipe.roomsX)-1);return functionalCell(recipe,rx,0,fl);}
        if(side==2){const int rx=std::clamp(int(cl/cW),0,int(recipe.roomsX)-1);return functionalCell(recipe,rx,int(recipe.roomsZ)-1,fl);}
        if(side==1){const int rz=std::clamp(int(cl/cD),0,int(recipe.roomsZ)-1);return functionalCell(recipe,int(recipe.roomsX)-1,rz,fl);}
        const int rz=std::clamp(int(cl/cD),0,int(recipe.roomsZ)-1);return functionalCell(recipe,0,rz,fl);
    };
    const bool isFrameSystem=(sys==StructuralSystem::SteelFrame||sys==StructuralSystem::RcFrame||sys==StructuralSystem::ScrapFrame);
    if(!chamfered&&isFrameSystem){
        for(int side=0;side<4;++side){
            const ArchWall fw{side,W,D,0.f};
            const float sp=fw.span();
            const auto [bays,bayL]=pgsColumnGrid(sp,style.engineering.columnGridMin,style.engineering.columnGridMax);
            const float colW=std::clamp(style.engineering.columnBaseSize,0.30f,0.68f);
            const float colD=colW*0.50f;
            for(int c=0;c<=bays;++c){
                const float pu=(c==0)?colW*0.4f:((c==bays)?sp-colW*0.4f:sp*float(c)/float(bays));
                if(c>0&&c<bays&&hitsOpening(side,pu-colW*0.5f,pu+colW*0.5f))continue;
                for(uint32_t fl=0;fl<recipe.floors;++fl){
                    if(!cellOccOuter(side,fl,pu))continue;
                    const float yBot=(fl==0)?0.f:(0.24f+storey*float(fl)+0.24f);
                    const float yTop=(fl+1==recipe.floors)?coreH:(0.24f+storey*float(fl+1)+0.24f);
                    if(sys==StructuralSystem::SteelFrame){
                        addIBeamColumn(mesh,fw,frameMat,steelMat,pu,yBot,yTop,colW,colD,isStrata);
                    }else{
                        fw.box(mesh,frameMat,pu-colW*0.5f,yBot,-0.02f,pu+colW*0.5f,yTop,colD);
                    }
                }
            }
            const float beamH=std::clamp(bayL/std::max(5.f,style.engineering.beamSpanRatio),0.26f,0.85f);
            const uint32_t nCells=(side==0||side==2)?recipe.roomsX:recipe.roomsZ;
            const float cellSpan=sp/float(std::max(1u,nCells));
            for(uint32_t fl=1;fl<=recipe.floors;++fl){
                const float fy=(fl==recipe.floors)?coreH:(0.24f+storey*float(fl)+0.24f);
                const float bh=(fl==1)?beamH:0.26f;
                for(uint32_t ci=0;ci<nCells;++ci){
                    const float uMid=(float(ci)+0.5f)*cellSpan;
                    if(!cellOccOuter(side,fl-1,uMid))continue;
                    const float u0=float(ci)*cellSpan-(ci==0?colD*0.4f:0.f);
                    const float u1=float(ci+1)*cellSpan+(ci+1==nCells?colD*0.4f:0.f);
                    fw.box(mesh,frameMat,u0,std::max(0.1f,fy-bh),-0.02f,u1,fy,colD*1.12f);
                    fw.box(mesh,steelMat,u0,fy-0.05f,colD*1.10f,u1,fy+0.02f,colD*1.18f);
                }
            }
        }
    }else if(!chamfered&&(sys==StructuralSystem::Masonry||sys==StructuralSystem::None)){
        // Load-bearing brick/stone masonry: NEVER emit exposed frame columns/beams.
        // Instead articulate base water-table plinth, subtle roofline stone cornice, and corner quoins.
        const int stoneMat=style.foundation.material>=0?style.foundation.material:(style.facade.quoinMaterial>=0?style.facade.quoinMaterial:hull);
        const int corniceMat=style.foundation.capMaterial>=0?style.foundation.capMaterial:stoneMat;
        for(int side=0;side<4;++side){
            const ArchWall fw{side,W,D,0.f};
            const float sp=fw.span();
            const uint32_t nCells=(side==0||side==2)?recipe.roomsX:recipe.roomsZ;
            const float cellSpan=sp/float(std::max(1u,nCells));
            for(uint32_t ci=0;ci<nCells;++ci){
                const float uMid=(float(ci)+0.5f)*cellSpan;
                const float u0=float(ci)*cellSpan,u1=float(ci+1)*cellSpan;
                if(cellOccOuter(side,0,uMid)&&!hitsOpening(side,u0+0.1f,u1-0.1f))
                    fw.box(mesh,stoneMat,u0,0.f,-0.01f,u1,0.44f,0.06f);
                if(cellOccOuter(side,recipe.floors-1,uMid))
                    fw.box(mesh,corniceMat,u0-0.04f,std::max(0.5f,coreH-0.22f),-0.01f,u1+0.04f,coreH,0.10f);
            }
            if(style.facade.quoins){
                const float qh=0.40f;
                int row=0;
                for(float y=0.44f;y+qh<coreH-0.24f;y+=qh+0.03f,++row){
                    const float qw=(row%2==0)?0.52f:0.34f;
                    const uint32_t fl=std::min(recipe.floors-1,uint32_t(y/std::max(1.f,storey)));
                    if(cellOccOuter(side,fl,0.2f))fw.box(mesh,stoneMat,0.f,y,-0.01f,qw,y+qh,0.055f);
                    if(cellOccOuter(side,fl,sp-0.2f))fw.box(mesh,stoneMat,sp-qw,y,-0.01f,sp,y+qh,0.055f);
                }
            }
        }
    }
    // Enclosed elevator rooftop machine room penthouses.
    for(const auto& feat:recipe.features){
        if(feat.kind!=BuildingFeatureKind::Elevator||feat.shaftKind==BuildingElevatorShaftKind::Open)continue;
        for(const auto& sock:graph.sockets){
            if(sock.kind==BuildingFeatureKind::Elevator&&sock.repeatIndex==0){
                const float mx0=sock.x-feat.width*0.5f-0.18f,mx1=sock.x+feat.width*0.5f+0.18f;
                const float mz0=sock.z-feat.depth*0.5f-0.18f,mz1=sock.z+feat.depth*0.5f+0.18f;
                mesh.box(hull,mx0,coreH,mz0,mx1,coreH+2.1f,mz1);
                mesh.box(frameMat,mx0-0.18f,coreH+2.1f,mz0-0.18f,mx1+0.18f,coreH+2.32f,mz1+0.18f);
                break;
            }
        }
    }
    // STRATA 3D roof tiles or corrugated sheets on pitched functional roofs!
    if(isStrata&&recipe.roofProfile==FunctionalRoofProfile::Gable&&recipe.roofRise>0.4f){
        const int rMat=style.roof>=0?style.roof:trim;
        const bool isShingle=(rMat>=0&&size_t(rMat)<style.materials.size()&&style.materials[size_t(rMat)].surfacePattern=="shingles");
        if(isShingle){
            addStrataRoofTiles(mesh,rMat,0.f,coreH,W*0.5f,coreH+recipe.roofRise,0.f,D,recipe.seed,strataScale);
            addStrataRoofTiles(mesh,rMat,W,coreH,W*0.5f,coreH+recipe.roofRise,0.f,D,recipe.seed^0x33u,strataScale);
        }else{
            addStrataCorrugatedRoof(mesh,rMat,0.f,coreH,W*0.5f,coreH+recipe.roofRise,0.f,D,strataScale);
            addStrataCorrugatedRoof(mesh,rMat,W,coreH,W*0.5f,coreH+recipe.roofRise,0.f,D,strataScale);
        }
    }
}
} // namespace buildingFeatureDressing

inline FunctionalBuildingResult generateFunctionalBuilding(
    const BuildingStyle& style,const FunctionalBuildingRecipe& recipe,
    Vec3 origin={},uint32_t yaw=0,
    bool includeInitialLiftPlatform=true,
    bool includeDynamicPanels=true,uint32_t visualDetail=0){
    using namespace buildingStyleDetail;
    FunctionalBuildingResult result;
    const auto reject=[&](const std::string& why){
        result.error=why;
        result.building.fitError=why;
        return result;
    };
    if(yaw>3)return reject("Invalid building yaw (expected 0..3)");
    if(visualDetail>3)return reject("Invalid building visual detail level");
    auto graph=buildFunctionalStructureGraph(recipe);
    if(!graph)return reject(graph.error);

    const float W=recipe.width,H=recipe.height,D=recipe.depth;
    const auto& sm=style.structure;
    const int baseHull=sm.hull>=0?sm.hull:style.shell;
    const int hull=(recipe.pgsExterior&&style.facade.groundMaterial>=0&&
        style.engineering.system!=StructuralSystem::RcFrame&&style.engineering.system!=StructuralSystem::SteelFrame)?
        style.facade.groundMaterial:baseHull;
    const int trim=sm.plate>=0?sm.plate:hull;
    const int dark=sm.dark>=0?sm.dark:hull;
    const int ground=sm.pad>=0?sm.pad:style.interior;
    if(hull<0||ground<0||dark<0)return reject("Style requires hull and floor materials");
    Random rng(recipe.seed,0x6275696c64ULL);
    result.building.mesh.materials=style.materials;
    if(!style.palettes.empty()){
        const auto& p=style.palettes[rng.below(uint32_t(style.palettes.size()))];
        for(const auto& [m,c]:p){
            if(m<0||size_t(m)>=result.building.mesh.materials.size())continue;
            auto& mat=result.building.mesh.materials[size_t(m)];
            if(mat.emissive[0]+mat.emissive[1]+mat.emissive[2]>0)mat.emissive=c;
            else mat.color=c;
        }
    }
    Mesher mesh(result.building.mesh.materials.size());
    const int signBoardMat=!recipe.facadeSign.empty()
        ?buildingSignage::appendMaterial(result.building.mesh.materials,mesh,recipe.facadeSign,uint32_t(recipe.seed^0x5194u))
        :-1;
    auto recordRoom=[&](const std::string& id,size_t first){if(mesh.v.size()>first)result.building.roomVisualRanges.push_back({id,uint32_t(first),uint32_t(mesh.v.size()-first)});};
    auto addBox=[&](int material,float x0,float y0,float z0,
                    float x1,float y1,float z1,bool collider=true,bool visible=true){
        if(visible)mesh.box(material,x0,y0,z0,x1,y1,z1);
        if(collider&&x1>x0&&y1>y0&&z1>z0){
            auto f=[](float n){return Fixed::fromRatio(int64_t(std::llround(double(n)*1000.)),1000);};
            result.building.boxes.push_back({
                {f(x0),f(y0),f(z0)},{f(x1),f(y1),f(z1)}
            });
        }
    };
    // This single StructureGraph is the source for BOTH visible boxes and
    // physics solids. No closed hull or extra collider can span a door/roof
    // opening that has been removed from the graph.
    auto fcoord=[](float n){return Fixed::fromRatio(
        int64_t(std::llround(double(n)*1000.)),1000);};
    for(const auto& solid:graph.solids){
        // Dynamic gameplay spawn: do not bake the movable elevator platform
        // into the static mesh or static AABB collision. Studio/GLB preview
        // defaults to including the initial platform. The runtime owner
        // creates a separate movable model and collider using the pose
        // exported by BuildingLiftController.
        if(!includeInitialLiftPlatform&&
           solid.part==BuildingGraphPart::ElevatorPlatform)continue;
        // Runtime uses a dedicated authoritative SpatialWorld owner for
        // movable gates and roof panels. Studio preview still bakes them.
        if(!includeDynamicPanels&&
           (solid.part==BuildingGraphPart::DoorLeaf||
            solid.part==BuildingGraphPart::RoofPanel))continue;
        const int material=buildingFeatureDressing::resolveSolidMaterial(style,recipe,solid,hull,trim,dark,ground);
        if(solid.furnitureIndex<graph.furniture.size()){
            const auto& item=graph.furniture[solid.furnitureIndex];
            // Style-selected finish and structure, with deterministic local
            // geometry. Collision deliberately reserves the entire footprint.
            const int finish=style.interior>=0?style.interior:hull;
            const int detail=style.panels.accent>=0?style.panels.accent:trim;
            const float x=solid.x0,y=solid.y0,z=solid.z0,X=solid.x1,Y=solid.y1,Z=solid.z1;
            const size_t first=mesh.v.size();
            if(visualDetail==0){
                buildingInteriorDetail::Form form{mesh,x,y,z,X-x,Y-y,Z-z};
                buildingInteriorDetail::furniture(form,style,item.kind,finish,detail,dark);
            }else if(visualDetail<3)mesh.box(finish,x,y,z,X,Y,Z);
            recordRoom(item.roomId,first);
            addBox(material,x,y,z,X,Y,Z,true,false);
            continue;
        }
        const bool renderedCustomRailing=
            (solid.part==BuildingGraphPart::StairRailing&&visualDetail<2)&&
            buildingFeatureDressing::emitOpenworkStairRailing(mesh,material,solid);
        const bool renderedPgsTrim=
            buildingFeatureDressing::emitPgsTrimAndParapet(mesh,style,recipe,solid,hull,trim,dark,visualDetail);
        const bool dressed=renderedCustomRailing||renderedPgsTrim||solid.collisionOnly||
            (!recipe.pgsExterior&&visualDetail<2&&!solid.damageCut&&dressFunctionalWall(mesh,style,solid,W,D,recipe.seed,hull,trim))||
            dressFunctionalRoofCell(mesh,recipe,solid,style.roof>=0?style.roof:material);
        addBox(material,solid.x0,solid.y0,solid.z0,
               solid.x1,solid.y1,solid.z1,true,!dressed);
    }
    // Rich 3D structural dressing stages: stairs, signage, exterior climbs, footings, and ARCHON shell.
    if(visualDetail<3){
        const int steelMat=style.engineering.secondaryMaterial>=0?style.engineering.secondaryMaterial:dark;
        const int frameMat=style.engineering.frameMaterial>=0?style.engineering.frameMaterial:trim;
        buildingFeatureDressing::dressInteriorStairs(mesh,style,graph,visualDetail,steelMat,hull);
        buildingFeatureDressing::mountFunctionalFacadeSign(mesh,recipe,signBoardMat,steelMat,visualDetail);
        buildingFeatureDressing::dressExteriorAccess(mesh,graph,W,D,steelMat);
        if(recipe.pgsExterior||recipe.footingDepth>0.01f){
            buildingFeatureDressing::dressSubgradeFooting(mesh,style,recipe,graph,hull,visualDetail,addBox);
            buildingFeatureDressing::dressPgsExterior(mesh,style,recipe,graph,hull,trim,frameMat,steelMat,visualDetail);
        }
    }
    for(const auto& prism:graph.visualPrisms){
        std::vector<P3> lower,upper;
        for(const auto& p:prism.polygon){lower.push_back({p[0],prism.y0,p[1]});upper.push_back({p[0],prism.y1,p[1]});}
        const int material=prism.part==BuildingGraphPart::Floor?ground:prism.part==BuildingGraphPart::Roof?(style.roof>=0?style.roof:trim):hull;
        mesh.prism(material,lower,upper);
    }
    for(const auto& light:graph.interiorLights){
        const size_t first=mesh.v.size();
        const int glow=sm.glow>=0?sm.glow:trim;
        if(visualDetail==0){
            buildingInteriorDetail::Form form{mesh,light.x-.22f,light.ceiling-.16f,light.z-.22f,.44f,.16f,.44f};
            buildingInteriorDetail::fixture(form,style,trim,glow);
        }else if(visualDetail<3)mesh.box(glow,light.x-.22f,light.ceiling-.12f,light.z-.22f,light.x+.22f,light.ceiling,light.z+.22f);
        recordRoom(light.roomId,first);
        const auto pos=buildingDetail::turn(Vec3{fcoord(light.x),fcoord(light.y),fcoord(light.z)},yaw,fcoord(W),fcoord(D))+origin;
        result.building.lights.push_back({light.id,{float(pos.x.toDouble()),float(pos.y.toDouble()),float(pos.z.toDouble())},{light.color[0]*style.interiorGrammar.lightTint[0],light.color[1]*style.interiorGrammar.lightTint[1],light.color[2]*style.interiorGrammar.lightTint[2]},light.intensity*style.interiorGrammar.lightGain,light.range});
    }
    if(visualDetail==0)for(const auto& item:graph.interiorDecor){
        const size_t first=mesh.v.size();
        buildingInteriorDetail::Form form{mesh,item.x0,item.y0,item.z0,item.x1-item.x0,item.y1-item.y0,item.z1-item.z0};
        buildingInteriorDetail::decor(form,style,trim,style.panels.accent>=0?style.panels.accent:trim);
        recordRoom(item.roomId,first);
    }
    for(const auto& socket:graph.sockets){
        BuildingFeatureAnchor anchor;
        anchor.kind=socket.kind;anchor.side=socket.side;
        anchor.index=socket.repeatIndex;anchor.featureIndex=socket.featureIndex;
        anchor.socketId=socket.id;anchor.width=socket.width;
        anchor.height=socket.height;anchor.depth=socket.depth;
        anchor.open=socket.open;
        anchor.outside={fcoord(socket.x),fcoord(socket.y),fcoord(socket.z)};
        result.anchors.push_back(anchor);
        if(socket.floor==0&&anchor.kind!=BuildingFeatureKind::SlidingRoof&&anchor.kind!=BuildingFeatureKind::Window&&
           anchor.kind!=BuildingFeatureKind::Stairs&&anchor.kind!=BuildingFeatureKind::Elevator&&
           anchor.kind!=BuildingFeatureKind::FireEscape&&anchor.kind!=BuildingFeatureKind::Ladder)
            result.building.gates.push_back(anchor.outside);
    }
    result.graph=std::move(graph);
    // Geometry can rotate without changing the recipe or material identity.
    const auto ox=float(origin.x.toDouble()),oy=float(origin.y.toDouble()),
               oz=float(origin.z.toDouble());
    bool first=true;
    for(auto& v:mesh.v){
        const float x=v.pos[0],z=v.pos[2],nx=v.nrm[0],nz=v.nrm[2];
        switch(yaw){
          case 1:v.pos[0]=D-z;v.pos[2]=x;v.nrm[0]=-nz;v.nrm[2]=nx;break;
          case 2:v.pos[0]=W-x;v.pos[2]=D-z;v.nrm[0]=-nx;v.nrm[2]=-nz;break;
          case 3:v.pos[0]=z;v.pos[2]=W-x;v.nrm[0]=nz;v.nrm[2]=-nx;break;
          default:break;
        }
        v.pos[0]+=ox;v.pos[1]+=oy;v.pos[2]+=oz;
        for(int k=0;k<3;++k){
            if(first||v.pos[k]<result.building.mesh.boundsMin[k])
                result.building.mesh.boundsMin[k]=v.pos[k];
            if(first||v.pos[k]>result.building.mesh.boundsMax[k])
                result.building.mesh.boundsMax[k]=v.pos[k];
        }
        first=false;
    }
    for(auto& b:result.building.boxes){
        auto a=buildingDetail::turn(b.min,yaw,fcoord(W),fcoord(D))+origin;
        auto c=buildingDetail::turn(b.max,yaw,fcoord(W),fcoord(D))+origin;
        b={{fxMin(a.x,c.x),fxMin(a.y,c.y),fxMin(a.z,c.z)},
           {fxMax(a.x,c.x),fxMax(a.y,c.y),fxMax(a.z,c.z)}};
    }
    for(auto& gate:result.building.gates)
        gate=buildingDetail::turn(gate,yaw,fcoord(W),fcoord(D))+origin;
    for(auto& a:result.anchors)
        a.outside=buildingDetail::turn(a.outside,yaw,fcoord(W),fcoord(D))+origin;
    result.building.mesh.vertices=std::move(mesh.v);
    for(size_t i=0;i<mesh.perMaterial.size();++i)
        if(!mesh.perMaterial[i].empty())
            result.building.mesh.parts.push_back({int(i),std::move(mesh.perMaterial[i])});
    result.building.constructionSize={W,H,D};
    return result;
}

// Optional semantic alternatives. Exact shell, roof, apertures and
// gameplay graph stay identical; only decorative/interior presentation
// changes. A level is emitted only if strictly cheaper than its predecessor.
inline void generateFunctionalBuildingVisualLods(const BuildingStyle& style,const FunctionalBuildingRecipe& recipe,
    FunctionalBuildingResult& base,Vec3 origin={},uint32_t yaw=0,bool includeInitialLiftPlatform=true,bool includeDynamicPanels=true){
    if(!base)return;
    base.building.visualLods.clear();
    size_t previous=base.building.mesh.triangles(),vertices=base.building.mesh.vertices.size(),triangles=previous;
    constexpr std::array<float,3> thresholds{220.f,100.f,45.f};
    for(uint32_t level=1;level<=3;++level){
        auto candidate=generateFunctionalBuilding(style,recipe,origin,yaw,includeInitialLiftPlatform,includeDynamicPanels,level);
        if(!candidate||candidate.building.boxes!=base.building.boxes||
           candidate.building.mesh.materials!=base.building.mesh.materials||
           candidate.anchors.size()!=base.anchors.size())continue;
        auto& mesh=candidate.building.mesh;
        if(mesh.triangles()>=previous||vertices+mesh.vertices.size()>400000u||triangles+mesh.triangles()>450000u)continue;
        previous=mesh.triangles();vertices+=mesh.vertices.size();triangles+=previous;
        base.building.visualLods.push_back({level,thresholds[level-1],std::move(mesh)});
    }
}

} // namespace aiverse::lib::systems

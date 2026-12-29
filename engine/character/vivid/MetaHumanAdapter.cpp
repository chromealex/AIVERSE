#include "MetaHumanAdapter.h"
#include "engine/render/Animation.h"
#include "Face.h"
#include "HumanAppearance.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <set>
#include <map>
#include <vector>
#include <cmath>
#include <cstdint>

// What names and pictures tell and what is done to meshes: engine/fledge/metahuman.fdg, dressed_body.fdg, skin_repair.fdg, card_ways.fdg.
namespace nemi::vivid {
using namespace fledge::detail;
namespace {
std::string bone(const std::string& name) {
    const SmallMemory memory;
    return text(nemi_fdg_meta_bone(given(name)));
}
bool cardName(const std::string& name) {
    const SmallMemory memory;
    return nemi_fdg_meta_card(given(name));
}
int faceMesh(const std::string& name) { // 2 the face, 1 brows and lashes
    const SmallMemory memory;
    return nemi_fdg_meta_face_mesh(given(name));
}
const std::vector<std::uint8_t>* pixelsOf(const render::Model& m,int image) {
    if(image<0||std::size_t(image)>=m.images.size())return nullptr;
    const auto& im=m.images[std::size_t(image)];
    const auto* px=!im.rgba.empty()?&im.rgba:im.sharedRgba.get();
    return px&&px->size()<=kMost?px:nullptr;
}
Items vertices(const render::Model& m){return items(std::span(m.vertices));}
Items corners(const render::Model& m){return items(std::span(m.indices));}
}

MetaHumanReport adaptMetaHuman(const render::Model& m) {
    const ThreadMemory memory;
    MetaHumanReport r;
    std::set<std::string> bones;
    for(const auto& n:m.nodes){const auto b=bone(n.name);bones.insert(b);
        if(b.rfind("FACIAL_",0)==0)++r.facialJoints;
        if(nemi_fdg_meta_corrective(given(b)))++r.correctiveJoints;}
    r.skins=int(m.skins.size());
    const bool ue5=bones.contains("spine_05")&&bones.contains("neck_02")&&bones.contains("head")&&bones.contains("pelvis");
    if(ue5){r.score+=2;r.headBone="head";}
    if(r.facialJoints>50)++r.score;
    // Meshes: FaceMesh (head), groom cards, body / clothing.
    std::set<std::string> face;
    int maxLod=0;
    for(const auto& mesh:m.meshes) {
        maxLod=std::max(maxLod,nemi_fdg_meta_level(given(mesh.name)));
        const int kind=faceMesh(mesh.name);
        if(kind)face.insert(mesh.name);
        if(kind==2)++r.score;
    }
    r.lodLevels=maxLod+1;
    r.faceMeshes.assign(face.begin(),face.end());
    const auto known=[&](const char* key){return std::any_of(r.lookValues.begin(),r.lookValues.end(),[&](const auto& v){return v.first==key;});};
    for(const auto& mat:m.materials) {
        auto role=text(nemi_fdg_meta_role(given(mat.name)));
        if(role=="hidden") {
            r.hiddenMaterials.push_back(mat.name);
            continue;
        }
        const auto* px=pixelsOf(m,mat.baseTex);
        if(role=="eye_l"||role=="eye_r") {
            // Baked eye map (iris + sclera painted, iris centred in texture space): VIVID's eye BRDF
            // (corneal refraction, wet coat) over the painted texture.
            r.lookValues.emplace_back("eyes.bakedIris",1.f);
            r.lookValues.emplace_back("eyes.roughness",.1f);   // smooth wet cornea: sharp light glints
            float radius=.16f;
            if(px) {
                const auto& im=m.images[std::size_t(mat.baseTex)];
                if(im.width>16&&im.height>16&&px->size()>=std::size_t(im.width)*std::size_t(im.height)*4)
                    radius=nemi_fdg_meta_iris(items(std::span(*px)),im.width,im.height);
            }
            // The graph and the refraction mask work in the transformed UV, the map's own space.
            r.lookValues.emplace_back("eyes.irisUvScale",1.f);
            r.lookValues.emplace_back("eyes.irisSize",std::clamp(radius,.08f,.19f));
            r.lookValues.emplace_back("eyes.pupilSize",std::clamp(radius*.3f,.008f,.075f));
            r.lookValues.emplace_back(role=="eye_r"?"eyes.rightU":"eyes.leftU",.5f);
            r.lookValues.emplace_back("eyes.centerV",.5f);
            role="eyes";
        }
        // Baked card colour without any coverage (MetaHuman Creator 5 exports: opaque RGB atlas):
        // VIVID cuts procedural strands into the cards instead of drawing solid sheets.
        if((role=="hair"||role=="brows"||role=="beard")&&px&&!px->empty()&&!known("hair.strandCoverage")&&nemi_fdg_meta_solid(items(std::span(*px))))
            r.lookValues.emplace_back("hair.strandCoverage",1.f);
        if(!role.empty())r.materialRoles.emplace_back(mat.name,role);
        if(nemi_fdg_meta_head(given(mat.name)))++r.score;
    }
    // ARKit coverage over the face meshes' morph names.
    std::set<std::string> morphs;
    for(const auto& mesh:m.meshes)if(face.contains(mesh.name))for(const auto& t:mesh.morphTargetNames)morphs.insert(t);
    for(std::size_t i=0;i<kChannelCount;++i){const std::string c(channelName(Channel(i)));(morphs.contains(c)?r.channelsFound:r.channelsMissing).push_back(c);}
    r.detected=r.score>=3;
    if(!r.detected)r.notes.push_back("Не похоже на экспорт MetaHuman: нет скелета UE5 (spine_05, neck_02, head) и/или FaceMesh / head_shader.");
    if(r.detected) {
        if(r.correctiveJoints>0)r.notes.push_back("Корректирующие кости ("+std::to_string(r.correctiveJoints)+"): суставы *_half и твисты предплечья ведёт VIVID; остальные (bulge, in/out, fwd/bck) стоят в bind pose — RigLogic не исполняется.");
        if(r.facialJoints>0)r.notes.push_back("Лицевые кости FACIAL_* ("+std::to_string(r.facialJoints)+"): челюсть и глаза ведутся по ARKit-каналам, если морфы их ещё не двигают; остальные — через морфы.");
        if(!r.channelsMissing.empty())r.notes.push_back("Нет ARKit-каналов: "+[&]{std::string s;for(const auto& c:r.channelsMissing)s+=(s.empty()?"":", ")+c;return s;}()+" — они не двигаются.");
        if(r.channelsFound.empty())r.notes.push_back("В FaceMesh нет ARKit-морфов: экспортируйте с ARKit blend shapes (или используйте tools/vivid-dna-import).");
        r.notes.push_back("Грум (strand) не импортируется: используются карточки из экспорта; .dna читается только офлайн-инструментом tools/vivid-dna-import; GLB с Draco распаковывается офлайн: tools/vivid-dna-import/decompress_draco.cjs.");
    }
    return r;
}

Json MetaHumanReport::toJson() const {
    auto j=Json::object();auto arr=[](const std::vector<std::string>& v){auto a=Json::array();for(const auto& s:v)a.push(Json::string(s));return a;};
    j.set("detected",Json::fromBool(detected));j.set("score",Json::number(int64_t(score)));j.set("headBone",Json::string(headBone));
    j.set("faceMeshes",arr(faceMeshes));j.set("hiddenMaterials",arr(hiddenMaterials));
    auto roles=Json::object();for(const auto& [k,v]:materialRoles)roles.set(k,Json::string(v));j.set("materialRoles",roles);
    j.set("channelsFound",Json::number(int64_t(channelsFound.size())));j.set("channelsMissing",arr(channelsMissing));
    j.set("facialJoints",Json::number(int64_t(facialJoints)));j.set("correctiveJoints",Json::number(int64_t(correctiveJoints)));
    j.set("skins",Json::number(int64_t(skins)));j.set("lodLevels",Json::number(int64_t(lodLevels)));j.set("notes",arr(notes));
    return j;
}
int applyMetaHumanMaterialSpec(render::Model& m,const Json& spec,HumanAppearance& look,bool baked) {
    if(!spec.isObject()||!spec["materials"].isArray())return 0;
    int matched=0;
    for(auto& mat:m.materials) {
        std::string original=mat.name;
        if(original.size()>15&&original.ends_with("__coverage_core"))original.resize(original.size()-15);
        const Json* entry=nullptr;
        for(const auto& e:spec["materials"].items())if(e["material_name"].isString()&&e.getStr("material_name")==original){entry=&e;break;}
        if(!entry)continue;
        ++matched;
        const std::string kind=(*entry)["kind"].isString()?entry->getStr("kind"):"";
        const auto& params=(*entry)["params"];
        std::string role;
        if(kind=="skin")role="skin";
        else if(kind=="hair")role=strandRole(mat.name);
        else if(kind=="cloth")role="cloth";
        else if((*entry)["face_slot"].isString()&&entry->getStr("face_slot")=="eyelashes")role="lashes";
        else if(params.isObject()&&params.has("eye_pole_uv"))role="eyes";
        if(!role.empty())look.materials[mat.name]=role;
        if(role=="eyes") {
            look.values["eyes.roughness"]=.12f;   // smooth wet cornea: sharp light glints
            // Baked package (bake_materials.cjs): the painted iris/sclera lives in mesh UV (texture
            // transform removed, aiverseEye optics on the material): draw it, do not repaint it.
            if(baked&&mat.shading==render::ShadingModel::Eye){look.values["eyes.bakedIris"]=1;look.values["eyes.irisUvScale"]=1;}
            // Eye optics follow the export's iris pole and colour (VIVID eye graph centre / tint).
            const auto& pole=params["eye_pole_uv"];
            if(pole.isArray()&&pole.size()>=2&&pole[0].isNumber()&&pole[1].isNumber()) {
                const bool right=mat.name.find("Right")!=std::string::npos||mat.name.find("right")!=std::string::npos;
                // The eye graph works in the material's transformed UV (KHR_texture_transform: the
                // iris texture spans 0..1 there); the spec's pole is in mesh UV.
                const float u=float(pole[0].toDouble())*mat.uvScale.x+mat.uvOffset.x;
                const float v=float(pole[1].toDouble())*mat.uvScale.y+mat.uvOffset.y;
                look.values[right?"eyes.rightU":"eyes.leftU"]=std::clamp(u,0.0f,1.0f);
                look.values["eyes.centerV"]=std::clamp(v,0.0f,1.0f);
            }
            const auto radius=[&](const char* key,float lo,float hi,const char* field) {
                const auto& r=params[key];
                if(r.isNumber()&&std::isfinite(r.toDouble()))look.values[field]=std::clamp(float(r.toDouble()),lo,hi);
            };
            radius("iris_radius_out",0.08f,0.19f,"eyes.irisSize");
            // The spec's radii are in source-mesh UV; the graph runs in the transformed UV.
            if(mat.uvScale.x>0.25f&&mat.uvScale.x<20.0f)look.values["eyes.irisUvScale"]=std::clamp(1.0f/mat.uvScale.x,0.05f,4.0f);
            radius("pupil_radius_out",0.008f,0.075f,"eyes.pupilSize");
            const auto& iris=params["iris_color"];
            if(iris.isArray()&&iris.size()>=3&&iris[0].isNumber()&&iris[1].isNumber()&&iris[2].isNumber()) {
                look.values["eyes.irisR"]=std::clamp(float(iris[0].toDouble()),0.0f,1.0f);
                look.values["eyes.irisG"]=std::clamp(float(iris[1].toDouble()),0.0f,1.0f);
                look.values["eyes.irisB"]=std::clamp(float(iris[2].toDouble()),0.0f,1.0f);
            }
        }
        if(kind=="cloth"&&params.isObject()&&!baked) {
            const auto& c=params["diffuse_color_1"];
            bool ok=c.isArray()&&c.size()==4;
            for(std::size_t i=0;ok&&i<4;++i)ok=c[i].isNumber()&&std::isfinite(c[i].toDouble());
            const auto& c2=params["diffuse_color_2"];
            bool two=c2.isArray()&&c2.size()>=3;
            for(std::size_t i=0;two&&i<3;++i)two=c2[i].isNumber()&&std::isfinite(c2[i].toDouble());
            const std::string channelName=params["mask_channel"].isString()?params.getStr("mask_channel"):"r";
            const int channel=channelName=="r"?0:channelName=="g"?1:channelName=="b"?2:channelName=="a"?3:-1;
            if(ok&&two&&channel>=0&&mat.baseTex>=0&&std::size_t(mat.baseTex)<m.images.size()) {
                // The colour slot holds the UE packed region mask: bake the authored colours into a new
                // sRGB image (the shared material path of tools/vivid-dna-import/bake_materials.cjs).
                const auto& mask=m.images[std::size_t(mat.baseTex)];
                const std::vector<std::uint8_t>* pixels=!mask.rgba.empty()?&mask.rgba:mask.sharedRgba.get();
                if(pixels&&pixels->size()<=kMost&&mask.width>0&&mask.height>0&&pixels->size()>=std::size_t(mask.width)*std::size_t(mask.height)*4) {
                    render::Image out;
                    out.name=mask.name+"#vivid-cloth";out.width=mask.width;out.height=mask.height;
                    out.repeat=mask.repeat;out.rgba.resize(pixels->size());
                    const float a[3]={float(c[0].toDouble()),float(c[1].toDouble()),float(c[2].toDouble())};
                    const float b[3]={float(c2[0].toDouble()),float(c2[1].toDouble()),float(c2[2].toDouble())};
                    // mix(colour 1, colour 2, mask[mask_channel]) on the raw mask byte, exactly as the
                    // validated offline baker (tools/vivid-dna-import/bake_materials.cjs) does.
                    const ThreadMemory memory;
                    nemi_fdg_meta_dye(items(std::span(*pixels)),channel,view(a),view(b),items(std::span(out.rgba)));
                    m.images.push_back(std::move(out));
                    mat.baseTex=int(m.images.size())-1;mat.mrTex=-1;mat.baseColor={1,1,1,1};
                    mat.roughness=std::clamp(float(params["roughness"].toDouble(0.8)),0.02f,1.0f);
                    mat.metallic=std::clamp(float(params["metallic"].toDouble(0)),0.0f,1.0f);
                    continue;
                }
            }
            if(ok&&params["roughness"].isNumber()&&std::isfinite(params["roughness"].toDouble())) {
                // No mask pixels (materials-only model): authored colour 1 as a uniform fallback.
                mat.baseTex=-1;mat.mrTex=-1;
                mat.baseColor={float(c[0].toDouble()),float(c[1].toDouble()),float(c[2].toDouble()),1};
                mat.roughness=std::clamp(float(params["roughness"].toDouble()),0.02f,1.0f);
                mat.metallic=std::clamp(float(params["metallic"].toDouble(0)),0.0f,1.0f);
            }
        }
    }
    return matched;
}
int bindMetaHumanGrooms(render::Model& m) {
    // Head joint of the face skin: the skin used by a FaceMesh node, else any "head" joint.
    int head=-1;
    for(const auto& n:m.nodes) {
        if(n.mesh<0||n.skin<0||std::size_t(n.skin)>=m.skins.size()||std::size_t(n.mesh)>=m.meshes.size())continue;
        if(faceMesh(m.meshes[std::size_t(n.mesh)].name)!=2)continue;
        for(int j:m.skins[std::size_t(n.skin)].joints)
            if(j>=0&&std::size_t(j)<m.nodes.size()&&bone(m.nodes[std::size_t(j)].name)=="head"){head=j;break;}
        if(head>=0)break;
    }
    if(head<0)for(std::size_t i=0;i<m.nodes.size();++i)if(bone(m.nodes[i].name)=="head"){head=int(i);break;}
    if(head<0||m.bindWorld.size()!=m.nodes.size())return 0;
    const auto underHead=[&](int n){
        for(std::size_t guard=0;n>=0&&guard<m.nodes.size();++guard){if(bone(m.nodes[std::size_t(n)].name)=="head")return true;n=m.nodes[std::size_t(n)].parent;}
        return false;};
    const render::mat4 inverseHead=m.bindWorld[std::size_t(head)].inverse();
    int attached=0;
    for(std::size_t i=0;i<m.nodes.size();++i) {
        auto& n=m.nodes[i];
        if(n.mesh<0||n.skin>=0||int(i)==head||underHead(int(i)))continue;
        const bool card=cardName(n.name)||(std::size_t(n.mesh)<m.meshes.size()&&cardName(m.meshes[std::size_t(n.mesh)].name));
        if(!card)continue;
        const render::mat4 local=inverseHead*m.bindWorld[i];
        render::float3 sc{render::length(render::float3{local.at(0,0),local.at(1,0),local.at(2,0)}),
                          render::length(render::float3{local.at(0,1),local.at(1,1),local.at(2,1)}),
                          render::length(render::float3{local.at(0,2),local.at(1,2),local.at(2,2)})};
        if(!(sc.x>1e-6f&&sc.y>1e-6f&&sc.z>1e-6f))continue;
        render::mat4 rot=local;
        for(int r=0;r<3;++r){rot.at(r,0)/=sc.x;rot.at(r,1)/=sc.y;rot.at(r,2)/=sc.z;}
        rot.at(0,3)=rot.at(1,3)=rot.at(2,3)=0;
        n.parent=head;n.t={local.at(0,3),local.at(1,3),local.at(2,3)};n.r=render::rotationOf(rot);n.s=sc;
        ++attached;
    }
    if(attached)m.finalize();
    return attached;
}
namespace {
// Where the joints of a part put it without a pose.
void addMatrices(const render::Model& m,const render::Node& node,const render::Primitive& p,std::vector<render::mat4>& out) {
    std::vector<render::mat4> palette;
    render::paletteMatrices(m,m.skins[std::size_t(node.skin)],p,m.bindWorld,palette);
    out.insert(out.end(),palette.begin(),palette.end());
}
bool whole(const render::Model& m,const render::Primitive& p) {
    return std::size_t(p.firstIndex)+p.indexCount<=m.indices.size()&&std::size_t(p.firstVertex)+p.vertexCount<=m.vertices.size()&&
           m.indices.size()<=kMost&&m.vertices.size()<=kMost;
}
}
int cullMetaHumanBodyUnderClothing(render::Model& m,float radius,float visibleFraction) {
    if(!(radius>0)||m.bindWorld.size()!=m.nodes.size())return 0;
    const ThreadMemory memory;
    const auto skinMaterial=[&](int material,bool face) {
        return material>=0&&std::size_t(material)<m.materials.size()&&nemi_fdg_meta_skin(given(m.materials[std::size_t(material)].name),face);
    };
    std::vector<DressPart> parts;
    std::vector<render::mat4> spots;
    std::vector<render::Primitive*> drawn;
    bool skin=false,cloth=false;
    for(std::size_t i=0;i<m.nodes.size();++i) {
        const auto& n=m.nodes[i];
        if(n.mesh<0||n.skin<0||std::size_t(n.mesh)>=m.meshes.size()||std::size_t(n.skin)>=m.skins.size())continue;
        auto& mesh=m.meshes[std::size_t(n.mesh)];
        if(mesh.primitives.empty()||cardName(n.name)||cardName(mesh.name))continue;
        // The face mesh reaches down the neck under collars and hoods: its skin is body too.
        const bool face=faceMesh(mesh.name)==2;
        const bool body=face||std::all_of(mesh.primitives.begin(),mesh.primitives.end(),[&](const auto& p){return skinMaterial(p.material,false);});
        (body?skin:cloth)=true;
        for(auto& p:mesh.primitives) {
            if((body&&!skinMaterial(p.material,face))||!whole(m,p))continue;
            DressPart part{};
            part.first=int(p.firstIndex);
            part.count=int(p.indexCount);
            part.first_vertex=int(p.firstVertex);
            part.vertices=int(p.vertexCount);
            part.spot=int(spots.size());
            part.joints=int(p.jointPalette.size());
            addMatrices(m,n,p,spots);
            part.home=int(spots.size());
            spots.push_back(m.bindWorld[i]);
            part.skin=body;
            part.like=-1;
            for(std::size_t k=0;k<drawn.size();++k)if(body&&drawn[k]==&p)part.like=int(k); // a mesh of several nodes
            parts.push_back(part);
            drawn.push_back(&p);
        }
    }
    if(!skin||!cloth)return 0;
    std::vector<std::int32_t> counts(parts.size());
    const int hidden=nemi_fdg_dress_hide(vertices(m),corners(m),items(std::span(parts)),items(std::span(spots)),radius,visibleFraction,items(std::span(counts)));
    for(std::size_t k=0;k<parts.size();++k)if(parts[k].skin)drawn[k]->indexCount=std::uint32_t(counts[k]);
    if(hidden)m.finalize();
    return hidden;
}
int repairMetaHumanSkinWeights(render::Model& m,int iterations) {
    // Per mesh (all primitives of one skinned mesh together: the 80-joint palette split cuts a garment
    // into several primitives, and a repair that stopped at their borders would open the seams it
    // must close).
    int repaired=0;
    std::set<int> doneMesh;
    const ThreadMemory memory;
    for(const auto& node:m.nodes) {
        if(node.mesh<0||node.skin<0||std::size_t(node.mesh)>=m.meshes.size()||!doneMesh.insert(node.mesh).second)continue;
        std::vector<SkinPiece> pieces;
        std::vector<std::int32_t> firsts,counts,palettes;
        std::set<std::pair<std::uint32_t,std::uint32_t>> seen;
        int most=0;
        for(const auto& p:m.meshes[std::size_t(node.mesh)].primitives) {
            if(p.jointPalette.empty()||!whole(m,p)||!seen.insert({p.firstVertex,p.firstIndex}).second)continue;
            SkinPiece piece{};
            piece.first=int(p.firstIndex);
            piece.count=int(p.indexCount);
            piece.palette=int(palettes.size());
            piece.joints=int(p.jointPalette.size());
            pieces.push_back(piece);
            firsts.push_back(int(p.firstVertex));
            counts.push_back(int(p.vertexCount));
            for(const auto j:p.jointPalette) {
                palettes.push_back(j);
                most=std::max(most,int(j)+1);
            }
        }
        if(nemi_fdg_skin_repair(vertices(m),corners(m),items(std::span(pieces)),items(std::span(firsts)),items(std::span(counts)),
                                items(std::span(palettes)),most,iterations))
            repaired+=int(pieces.size());
    }
    return repaired;
}
int maskMetaHumanCards(render::Model& m,float cutoff) {
    int changed=0;
    for(auto& mat:m.materials)
        if(mat.alpha==render::AlphaMode::Blend&&cardName(mat.name)) {
            mat.alpha=render::AlphaMode::Mask;mat.alphaCutoff=cutoff;mat.transparent=false;++changed;
        }
    return changed;
}
int hideMetaHumanMaterials(render::Model& m,const MetaHumanReport& r) {
    int hidden=0;
    for(auto& mat:m.materials)
        if(std::find(r.hiddenMaterials.begin(),r.hiddenMaterials.end(),mat.name)!=r.hiddenMaterials.end()) {
            mat.alpha=render::AlphaMode::Blend;mat.transparent=true;mat.baseColor.w=0;
            mat.castShadow=false;mat.emissive={0,0,0};++hidden;
        }
    return hidden;
}

Json MetaHumanReport::look() const {
    HumanAppearance a;for(const auto& [k,v]:materialRoles)a.materials[k]=v;
    Json j=a.toJson();
    for(const auto& [k,v]:lookValues)j.member("values").set(k,Json::number(double(v),6));
    return j;
}
int orientMetaHumanCardTangents(render::Model& m) {
    // Card primitives: meshes of card nodes (by node or mesh name).
    std::set<std::pair<std::uint32_t,std::uint32_t>> done;
    int cards=0;
    render::float3 headCentre{};
    {   // Head centre: the bound centre of the face meshes (bind pose), else the model's top.
        render::float3 lo{1e30f,1e30f,1e30f},hi{-1e30f,-1e30f,-1e30f};bool any=false;
        for(std::size_t i=0;i<m.nodes.size();++i){const auto& n=m.nodes[i];if(n.mesh<0||std::size_t(n.mesh)>=m.meshes.size())continue;
            const auto& mesh=m.meshes[std::size_t(n.mesh)];if(faceMesh(mesh.name)!=2)continue;
            for(const auto& p:mesh.primitives)for(std::uint32_t v=p.firstVertex;v<p.firstVertex+p.vertexCount&&v<m.vertices.size();++v){
                const auto q=m.vertices[v].pos;lo={std::min(lo.x,q.x),std::min(lo.y,q.y),std::min(lo.z,q.z)};hi={std::max(hi.x,q.x),std::max(hi.y,q.y),std::max(hi.z,q.z)};any=true;}}
        if(any)headCentre=(lo+hi)*.5f;else headCentre={0,m.boundsMax.y*.93f,0};
    }
    for(std::size_t i=0;i<m.nodes.size();++i) {
        const auto& n=m.nodes[i];
        if(n.mesh<0||std::size_t(n.mesh)>=m.meshes.size())continue;
        const auto& mesh=m.meshes[std::size_t(n.mesh)];
        if(!cardName(n.name)&&!cardName(mesh.name))continue;
        // Card vertices are in the node's mesh space; the head centre is in model (bind world) space.
        const render::mat4 toMesh=i<m.bindWorld.size()?m.bindWorld[i].inverse():render::mat4{};
        const render::float3 centre=toMesh.transformPoint(headCentre);
        for(const auto& p:mesh.primitives) {
            if(!done.insert({p.firstIndex,p.indexCount}).second)continue;
            if(p.vertexCount==0||!whole(m,p))continue;
            const ThreadMemory memory;
            cards+=nemi_fdg_card_comb(vertices(m),corners(m),int(p.firstIndex),int(p.indexCount),int(p.firstVertex),int(p.vertexCount),value(centre));
        }
    }
    return cards;
}
Json MetaHumanReport::face() const {
    auto j=Json::object();j.set("version",Json::number(int64_t(1)));
    auto meshes=Json::array();for(const auto& s:faceMeshes)meshes.push(Json::string(s));
    j.set("meshes",meshes);j.set("values",Json::object());j.set("landmarks",Json::array());return j;
}

namespace {
render::quat conj(render::quat q){return {-q.x,-q.y,-q.z,q.w};}
// Twist of q about unit axis a (swing-twist decomposition).
render::quat twistOf(render::quat q,render::float3 a){const float d=q.x*a.x+q.y*a.y+q.z*a.z;return render::qnormalize(render::quat{a.x*d,a.y*d,a.z*d,q.w});}
render::quat power(render::quat q,float t){return render::slerp(render::quat{},q,t);}
}

MetaHumanRig buildMetaHumanRig(const render::Model& m) {
    MetaHumanRig r;
    std::map<std::string,int> byName;
    for(size_t i=0;i<m.nodes.size();++i)byName.emplace(bone(m.nodes[i].name),int(i));
    if(!byName.contains("spine_05")||!byName.contains("head"))return r; // not a MetaHuman skeleton
    // "<base>_half_<side>" and "<base>_correctiveRoot_<side>" (upperarm, lowerarm, thigh, calf) take half of the base joint's turn:
    // RigLogic turns the latter by part of the base joint's swing; left rigid under the base, garments weighted to their children
    // (shoulder fronts, hips) tear when a limb swings far from the bind pose. "lowerarm_twist_0N_<side>" take N/3 of the hand's roll.
    const ThreadMemory memory;
    // Every duplicated skeleton (body, face, clothing skins) gets its own
    // drivers: the base joint is looked up next to the corrective joint.
    auto near=[&](int node,const std::string& want)->int{
        const int p=m.nodes[size_t(node)].parent;if(p<0)return -1;
        if(bone(m.nodes[size_t(p)].name)==want)return p;
        for(int c:m.nodes[size_t(p)].children)if(c!=node&&bone(m.nodes[size_t(c)].name)==want)return c;
        return -1;};
    for(size_t i=0;i<m.nodes.size();++i) {
        const auto base=text(nemi_fdg_meta_follow(given(m.nodes[i].name)));
        if(base.empty())continue;
        const int thirds=nemi_fdg_meta_rolls(given(m.nodes[i].name));
        MetaHumanRig::Driver d;
        d.node=int(i);
        d.base=near(d.node,base);
        if(d.base<0)continue;
        d.twist=thirds>=0;
        d.factor=d.twist?std::clamp(float(thirds)/3.f,0.f,1.f):m.nodes[i].parent==d.base?-.5f:.5f;
        d.bindNode=m.nodes[i].r;d.bindBase=m.nodes[size_t(d.base)].r;r.drivers.push_back(d);
    }
    // ARKit morph slots on face meshes, and whether they already move the
    // teeth / eyeballs (then the joints must not move them a second time).
    const auto named=[](std::string name,const char* part){for(auto& c:name)c=char(std::tolower(static_cast<unsigned char>(c)));return name.find(part)!=std::string::npos;};
    auto movesMaterial=[&](const char* morph,const char* materialPart){
        for(const auto& n:m.nodes){if(n.mesh<0)continue;const auto& mesh=m.meshes[size_t(n.mesh)];
            const auto it=std::find(mesh.morphTargetNames.begin(),mesh.morphTargetNames.end(),morph);if(it==mesh.morphTargetNames.end())continue;
            const size_t t=size_t(it-mesh.morphTargetNames.begin());
            for(const auto& p:mesh.primitives){if(p.material<0||size_t(p.material)>=m.materials.size())continue;
                if(!named(m.materials[size_t(p.material)].name,materialPart))continue;
                if(p.morphDeltas.size()<(t+1)*p.vertexCount*6u)return true; // deltas released: assume baked (do not double-drive)
                for(size_t v=0;v<p.vertexCount;++v){const float* d=&p.morphDeltas[(t*p.vertexCount+v)*6];if(std::fabs(d[0])+std::fabs(d[1])+std::fabs(d[2])>1e-4f)return true;}}}
        return false;};
    auto slots=[&](const char* morph){std::vector<std::pair<int,int>> out;
        for(size_t i=0;i<m.nodes.size();++i){const auto& n=m.nodes[i];if(n.mesh<0)continue;const auto& names=m.meshes[size_t(n.mesh)].morphTargetNames;
            const auto it=std::find(names.begin(),names.end(),morph);if(it!=names.end()&&it-names.begin()<render::kMaxMorphTargets)out.emplace_back(int(i),int(it-names.begin()));}
        return out;};
    if(auto j=byName.find("FACIAL_C_Jaw");j!=byName.end()&&!movesMaterial("jawOpen","teeth")){r.jaw=j->second;r.jawOpen=slots("jawOpen");}
    const bool eyesBaked=movesMaterial("eyeLookOutLeft","eyeleft")||movesMaterial("eyeLookUpLeft","eyeleft");
    if(!eyesBaked) {
        if(auto e=byName.find("FACIAL_L_Eye");e!=byName.end())r.eyeL=e->second;
        if(auto e=byName.find("FACIAL_R_Eye");e!=byName.end())r.eyeR=e->second;
        r.lookUpL=slots("eyeLookUpLeft");r.lookDownL=slots("eyeLookDownLeft");r.lookInL=slots("eyeLookInLeft");r.lookOutL=slots("eyeLookOutLeft");
        r.lookUpR=slots("eyeLookUpRight");r.lookDownR=slots("eyeLookDownRight");r.lookInR=slots("eyeLookInRight");r.lookOutR=slots("eyeLookOutRight");
    }
    return r;
}

void applyMetaHumanRig(const MetaHumanRig& r,const render::Model& m,render::Pose& pose) {
    if(r.empty()||pose.size()!=m.nodes.size())return;
    for(const auto& d:r.drivers) {
        const auto delta=conj(d.bindBase)*pose[size_t(d.base)].r;
        const auto part=d.twist?power(twistOf(delta,{1,0,0}),d.factor):power(d.factor<0?conj(delta):delta,std::fabs(d.factor));
        pose[size_t(d.node)].r=render::qnormalize(d.bindNode*part);
    }
    if(r.jaw<0&&r.eyeL<0&&r.eyeR<0)return;
    auto weight=[&](const std::vector<std::pair<int,int>>& s){float w=0;for(const auto& [n,k]:s)w=std::max(w,pose[size_t(n)].w[k]);return w;};
    std::vector<render::mat4> world;render::worldMatrices(m,pose,world);
    // Rotate a joint by a WORLD-space rotation around its own pivot.
    auto turn=[&](int node,render::quat worldTurn){
        const int parent=m.nodes[size_t(node)].parent;
        const auto parentRot=parent>=0?render::rotationOf(world[size_t(parent)]):render::quat{};
        const auto own=render::rotationOf(world[size_t(node)]);
        pose[size_t(node)].r=render::qnormalize(conj(parentRot)*worldTurn*own);};
    if(r.jaw>=0)turn(r.jaw,render::quat::axisAngle({1,0,0},.32f*weight(r.jawOpen)));
    auto eye=[&](int node,float yaw,float pitch){if(node<0)return;
        turn(node,render::quat::axisAngle({0,1,0},yaw)*render::quat::axisAngle({1,0,0},pitch));};
    eye(r.eyeL,.4f*(weight(r.lookOutL)-weight(r.lookInL)),-.35f*(weight(r.lookUpL)-weight(r.lookDownL)));
    eye(r.eyeR,.4f*(weight(r.lookInR)-weight(r.lookOutR)),-.35f*(weight(r.lookUpR)-weight(r.lookDownR)));
}

Json MetaHumanRig::toJson() const {
    auto j=Json::object();size_t halves=0,twists=0;for(const auto& d:drivers)(d.twist?twists:halves)++;
    j.set("halfJoints",Json::number(int64_t(halves)));j.set("twistJoints",Json::number(int64_t(twists)));
    j.set("jawJoint",Json::fromBool(jaw>=0));j.set("eyeJoints",Json::fromBool(eyeL>=0||eyeR>=0));
    return j;
}
}

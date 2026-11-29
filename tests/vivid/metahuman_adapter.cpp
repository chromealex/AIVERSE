// MetaHuman adapter: synthetic fixture always; real exports when
// AIVERSE_METAHUMAN_SAMPLES lists glTF/GLB paths (';'-separated) — the
// verification run on KINGSTON uses the local Ada / Bruce exports (not vendored).
#include "engine/character/vivid/MetaHumanAdapter.h"
#include "engine/data/Json.h"
#include "engine/character/vivid/Face.h"
#include "engine/character/vivid/HumanAppearance.h"
#include "engine/character/vivid/HumanFaceShape.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sstream>
using namespace aiverse;
static int failures=0;
static void check(bool ok,const char* what){if(!ok){std::fprintf(stderr,"FAIL: %s\n",what);++failures;}}
int main(){
    render::Model m;
    for(const char* n:{"root_1","pelvis_2","spine_01_3","spine_05_4","neck_01_5","neck_02_6","head_7","upperarm_correctiveRoot_l_8"}){render::Node node{};node.name=n;m.nodes.push_back(node);}
    for(int i=0;i<60;++i){render::Node n;n.name="FACIAL_L_Joint"+std::to_string(i)+"_"+std::to_string(100+i);m.nodes.push_back(n);}
    render::MeshDef face;face.name="Ada_FaceMesh_LOD0";
    for(std::size_t i=0;i<vivid::kChannelCount-1;++i)face.morphTargetNames.push_back(std::string(vivid::channelName(vivid::Channel(i))));
    render::MeshDef brows;brows.name="Eyebrows_M_Thin_CardsMesh_Group0_LOD0";render::MeshDef body;body.name="f_med_nrw_body_LOD3";
    m.meshes={face,brows,body};
    for(const char* n:{"ada_facemesh_head_shader_shader","ada_facemesh_eyeLeft_shader_shader","ada_facemesh_eyeshell_shader_shader","ada_facemesh_eyelashes_shader_shader",
        "f_med_nrw_body_MI_BodySynthesized","hair_s_coil_cardsmesh_group0_lod0_Cards_M","f_med_nrw_top_shirt_nrm_cinematic_lambert1","ada_facemesh_teeth_shader_shader"}){render::Material x;x.name=n;m.materials.push_back(x);}
    const auto r=vivid::adaptMetaHuman(m);
    check(r.detected&&r.headBone=="head","synthetic MetaHuman not detected");
    check(r.faceMeshes.size()==2,"face + brows expected in the face selection");
    check(r.channelsFound.size()==vivid::kChannelCount-1&&r.channelsMissing.size()==1,"ARKit coverage miscounted");
    check(r.lodLevels==4,"LOD levels from _LOD3");
    check(r.facialJoints==60&&r.correctiveJoints>=1,"skeleton facts");
    check(r.hiddenMaterials.size()==1,"eye shell must be hidden");
    const auto look=vivid::HumanAppearance::fromJson(r.look());
    check(look.materials.at("ada_facemesh_head_shader_shader")=="skin"&&look.materials.at("ada_facemesh_eyeLeft_shader_shader")=="eyes"&&
          look.materials.at("ada_facemesh_eyelashes_shader_shader")=="lashes"&&look.materials.at("hair_s_coil_cardsmesh_group0_lod0_Cards_M")=="hair"&&
          look.materials.at("f_med_nrw_top_shirt_nrm_cinematic_lambert1")=="cloth"&&!look.materials.contains("ada_facemesh_teeth_shader_shader"),"material roles");
    check(vivid::HumanFaceShape::fromJson(r.face()).meshes.size()==2,"face selection JSON");
    {   // Runtime drivers: a "_half" joint beside its base follows half the bend.
        render::Model s;
        for(const char* n:{"root","pelvis","spine_05","head","elbow_parent","lowerarm_l","lowerarm_half_l"}){render::Node x;x.name=n;s.nodes.push_back(x);}
        s.nodes[4].children={5,6};s.nodes[5].parent=4;s.nodes[6].parent=4;
        const auto rig=vivid::buildMetaHumanRig(s);
        check(rig.drivers.size()==1&&rig.drivers[0].base==5&&rig.drivers[0].factor>0,"half driver not built");
        render::Pose pose;render::bindPose(s,pose);
        pose[5].r=render::quat::axisAngle({0,0,1},1.0f);
        vivid::applyMetaHumanRig(rig,s,pose);
        const float angle=2.f*std::acos(std::clamp(std::fabs(pose[6].r.w),0.f,1.f));
        check(std::fabs(angle-.5f)<1e-3f,"half joint must take half the base rotation");
    }
    {   // Companion material spec: roles and the uniform-cloth fallback; hidden eye shell.
        render::Model c=m;c.materials[6].baseTex=3;
        vivid::HumanAppearance look;
        const auto spec=Json::parse(R"({"materials":[
            {"material_name":"f_med_nrw_top_shirt_nrm_cinematic_lambert1","kind":"cloth","params":{"diffuse_color_1":[0.2,0.3,0.4,1],"roughness":0.7}},
            {"material_name":"ada_facemesh_eyelashes_shader_shader","kind":"face","face_slot":"eyelashes","params":{}},
            {"material_name":"ada_facemesh_eyeLeft_shader_shader","kind":"face","params":{"eye_pole_uv":[0.5,0.5]}},
            {"material_name":"nope","kind":"skin"}]})");
        check(vivid::applyMetaHumanMaterialSpec(c,spec,look)==3,"spec materials not matched");
        check(look.materials.at("f_med_nrw_top_shirt_nrm_cinematic_lambert1")=="cloth"&&
              look.materials.at("ada_facemesh_eyelashes_shader_shader")=="lashes"&&
              look.materials.at("ada_facemesh_eyeLeft_shader_shader")=="eyes","spec roles");
        check(c.materials[6].baseTex==-1&&std::fabs(c.materials[6].baseColor.y-0.3f)<1e-6f&&std::fabs(c.materials[6].roughness-0.7f)<1e-6f,
              "cloth region mask not replaced by the authored colour");
        check(vivid::hideMetaHumanMaterials(c,r)==1&&c.materials[2].baseColor.w==0&&!c.materials[2].castShadow,"eye shell not hidden");
        check(vivid::applyMetaHumanMaterialSpec(c,Json::parse("[]"),look)==0,"malformed spec accepted");
    }
    {   // Unskinned groom cards attach to the head joint keeping their bind; blended cards become masked.
        render::Model g;
        auto add=[&](const char* name,int parent,render::float3 t){render::Node n;n.name=name;n.parent=parent;n.t=t;g.nodes.push_back(n);};
        add("root",-1,{0,0,0});add("head",0,{0,1.6f,0});add("Hair_S_Casual_CardsMesh_Group0_LOD0",-1,{0.1f,1.7f,0});
        add("Body",-1,{0,0,0});
        render::MeshDef hm;hm.name="Hair_S_Casual_CardsMesh_Group0_LOD0";g.meshes.push_back(hm);g.nodes[2].mesh=0;
        render::MeshDef bm;bm.name="Body";g.meshes.push_back(bm);g.nodes[3].mesh=1;
        render::Material hair;hair.name="Hair_S_Casual_CardsMesh_Group0_LOD0_CardMat";hair.alpha=render::AlphaMode::Blend;g.materials.push_back(hair);
        g.finalize();
        check(vivid::bindMetaHumanGrooms(g)==1&&g.nodes[2].parent==1&&g.nodes[3].parent==-1,"hair card not attached to the head");
        check(std::fabs(g.bindWorld[2].at(0,3)-0.1f)<1e-5f&&std::fabs(g.bindWorld[2].at(1,3)-1.7f)<1e-5f,"card bind moved");
        check(vivid::bindMetaHumanGrooms(g)==0,"attached twice");
        check(vivid::maskMetaHumanCards(g)==1&&g.materials[0].alpha==render::AlphaMode::Mask,"card not alpha-tested");
    }
    {   // Body skin under a garment is culled; exposed skin and the garment stay.
        render::Model c;
        render::Node root;root.name="root";c.nodes.push_back(root);
        auto quad=[&](const char* name,const char* material,float z,float x0) {
            render::MeshDef mesh;mesh.name=name;render::Primitive p;
            p.firstVertex=uint32_t(c.vertices.size());p.firstIndex=uint32_t(c.indices.size());
            for(int k=0;k<4;++k){render::ModelVertex v;v.pos={x0+float(k&1)*0.02f,float(k>>1)*0.02f,z};v.nrm={0,0,1};c.vertices.push_back(v);}
            for(uint32_t i:{0u,1u,2u,1u,3u,2u})c.indices.push_back(p.firstVertex+i);
            p.vertexCount=4;p.indexCount=6;p.material=int(c.materials.size());
            render::Material mat;mat.name=material;c.materials.push_back(mat);
            mesh.primitives.push_back(p);c.meshes.push_back(mesh);
            render::Node n;n.name=name;n.parent=0;n.mesh=int(c.meshes.size())-1;n.skin=0;c.nodes.push_back(n);
        };
        c.skins.resize(1);c.skins[0].joints={0};
        quad("f_body","f_med_nrw_body_MI_BodySynthesized",0.0f,0.0f);      // under the shirt
        quad("f_body_hand","f_med_nrw_body_MI_BodySynthesized",0.0f,0.5f); // exposed (no garment near)
        quad("shirt","f_med_nrw_top_shirt_nrm_cinematic_lambert1",0.01f,0.0f);
        c.finalize();
        check(vivid::cullMetaHumanBodyUnderClothing(c)==2,"covered body triangles not culled");
        check(c.meshes[0].primitives[0].indexCount==3&&c.meshes[1].primitives[0].indexCount==6&&c.meshes[2].primitives[0].indexCount==6,
              "culling touched exposed skin or the garment");
    }
    {   // Baked eye maps (MetaHuman Creator 5 exports): eye role, painted iris, radius measured from the map;
        // MID_* outfit pieces are cloth; groom cards get their long axis as the strand tangent.
        render::Model e=m;
        render::Image eye;eye.name="eye";eye.width=eye.height=64;eye.rgba.assign(64*64*4,0);
        for(int y=0;y<64;++y)for(int x=0;x<64;++x){const float d=std::hypot((x+.5f)/64-.5f,(y+.5f)/64-.5f);
            const uint8_t l=d<.04f?5:d<.15f?60:230;auto* q=&eye.rgba[size_t(y*64+x)*4];q[0]=q[1]=q[2]=l;q[3]=255;}
        e.images.push_back(eye);
        render::Material el;el.name="MI_EyeL_Baked_SKM_X_FaceMesh";el.baseTex=int(e.images.size())-1;e.materials.push_back(el);
        render::Material jacket;jacket.name="MID_M_techwear_bodyShapeG_MH_Jacket_66";e.materials.push_back(jacket);
        const auto er=vivid::adaptMetaHuman(e);
        const auto elook=vivid::HumanAppearance::fromJson(er.look());
        check(elook.materials.at("MI_EyeL_Baked_SKM_X_FaceMesh")=="eyes"&&elook.materials.at("MID_M_techwear_bodyShapeG_MH_Jacket_66")=="cloth","baked eye / outfit roles");
        check(elook.get("eyes.bakedIris")==1.f&&std::fabs(elook.get("eyes.irisSize")-.15f)<.02f,"painted iris and its radius from the map");
        render::Model card;render::Node rn;rn.name="root";card.nodes.push_back(rn);
        render::MeshDef cm;cm.name="Hair_S_Short_CardsMesh_Group0_LOD0";render::Primitive cp;cp.firstVertex=0;cp.firstIndex=0;
        for(int k=0;k<8;++k){render::ModelVertex v;v.pos={float(k&1)*0.004f,1.7f+float(k>>1)*0.02f,0.05f};v.nrm={0,0,1};card.vertices.push_back(v);}
        for(uint32_t q=0;q<3;++q)for(uint32_t i:{0u,1u,2u,1u,3u,2u})card.indices.push_back(q*2+i);
        cp.vertexCount=8;cp.indexCount=18;cm.primitives.push_back(cp);card.meshes.push_back(cm);
        render::Node cn;cn.name="Hair_S_Short_CardsMesh_Group0_LOD0";cn.mesh=0;card.nodes.push_back(cn);
        card.finalize();
        check(vivid::orientMetaHumanCardTangents(card)==1&&std::fabs(card.vertices[0].tangent.y)>.99f,"card tangent along the strand");
    }
    render::Model plain;render::Node hips{};hips.name="Hips";plain.nodes.push_back(hips);render::MeshDef x;x.name="Body";plain.meshes.push_back(x);
    check(!vivid::adaptMetaHuman(plain).detected,"non-MetaHuman detected");
    if(const char* list=std::getenv("AIVERSE_METAHUMAN_SAMPLES")) {
        std::stringstream ss(list);std::string path;
        while(std::getline(ss,path,';')) {
            if(path.empty())continue;
            const auto dir=path.substr(0,path.find_last_of('/')+1);
            auto model=render::loadModel(path.substr(dir.size()),[&](const std::string& key,std::string& out){std::ifstream in(dir+key,std::ios::binary);if(!in)return false;out.assign(std::istreambuf_iterator<char>(in),{});return true;});
            check(bool(model),"real sample failed to load");if(!model)continue;
            const auto rr=vivid::adaptMetaHuman(*model);
            std::printf("%s: %s\n",path.c_str(),rr.toJson().dump().c_str());
            check(rr.detected&&!rr.faceMeshes.empty()&&rr.channelsFound.size()>=40,"real MetaHuman export not adapted");
            (void)vivid::HumanAppearance::fromJson(rr.look());(void)vivid::HumanFaceShape::fromJson(rr.face());
        }
    }
    if(failures)return 1;
    std::puts("metahuman_adapter ok");
}

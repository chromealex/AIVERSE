#include "HumanPreview.h"
#include "VividPresentationSettings.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>
#include <map>
#include <cmath>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace aiverse::vivid {
namespace {
using namespace render;
struct Builder {
    std::vector<std::unique_ptr<MeshBuilder>> geometries;
    std::vector<ModelPart> parts;

    void sphere(const std::string& name,float3 position,float3 scale,
                const Material& material,int rings=16,int slices=24) {
        auto mesh=std::make_unique<MeshBuilder>();
        mesh->sphere({0,0,0},1.0f,rings,slices);
        parts.push_back({name,mesh.get(),material,
            mat4::translate(position)*mat4::scale(scale)});
        geometries.push_back(std::move(mesh));
    }
    void iris(const std::string& name,float3 centre,float radius,
              const Material& material) {
        auto mesh=std::make_unique<MeshBuilder>();
        mesh->addVertex({0,0,0},{0,0,1},0xffffffffu);
        constexpr int sides=64;
        for(int i=0;i<sides;++i) {
            const float a=float(i)*6.283185307179586f/float(sides);
            mesh->addVertex({radius*std::cos(a),radius*std::sin(a),0},
                            {0,0,1},0xffffffffu);
        }
        for(int i=0;i<sides;++i)
            mesh->addTriangle(0,std::uint32_t(i+1),
                              std::uint32_t((i+1)%sides+1));
        parts.push_back({name,mesh.get(),material,mat4::translate(centre)});
        geometries.push_back(std::move(mesh));
    }
};
// Mesh-local offset for a world-space displacement of a part whose world
// linear map is diag(scale) (procedural parts are unrotated T*S).
float3 localDelta(float3 world,float3 scale) {
    return {world.x/scale.x,world.y/scale.y,world.z/scale.z};
}
float smooth01(float x) {x=std::clamp(x,0.0f,1.0f);return x*x*(3.0f-2.0f*x);}

struct FigureJoint {const char* name;const char* parent;float3 world;};
struct FigurePart {const char* name;const char* joint;};

HumanPreviewAsset generate(const HumanDNA& dna,GroomQuality quality,
                           HumanMaterialQuality materialQuality,
                           const HumanFigureOutfit* figure) {
    dna.validate();
    if(figure&&!figure->valid())
        throw std::invalid_argument("VIVID figure: invalid outfit colours/roughness");
    HumanPreviewAsset result;
    const auto mat=humanMaterials(dna,materialQuality);
    const auto& a=dna.anatomy;
    const float hs=a.headScale;
    const float eyeSpacing=0.27f+0.16f*a.eyeSpacing;
    const float eyeRadius=0.145f*a.eyeScale*hs;
    const float eyeY=(0.12f+0.08f*a.browHeight)*hs;
    const float eyeZ=0.75f*hs;
    const float jawY=(-0.55f-0.08f*(a.jawLength-1.0f))*hs;
    Builder b;
    std::map<std::string,float3> partScale;   // world scale of every part
    const auto sphere=[&](const std::string& name,float3 position,float3 scale,
                          const Material& material,int rings=16,int slices=24) {
        b.sphere(name,position,scale,material,rings,slices);
        partScale[name]=scale;
    };

    const float bodyHeight=a.heightMeters/1.74f;
    std::vector<FigureJoint> joints;
    std::vector<FigurePart> bodyParts;
    if(!figure) {
        // Reference bust under the head: anatomical controls now influence
        // neck and shoulders without coupling them to jaw/head animation.
        sphere("neck",{0,-1.04f*hs,0.0f},
            {0.21f*hs,0.35f*hs,0.20f*hs},mat.skin,16,24);
        sphere("shoulder.L",{-0.68f*a.shoulderWidth*hs,-1.42f*hs,0},
            {0.35f*hs,0.27f*hs,0.35f*hs},mat.skin,16,24);
        sphere("shoulder.R",{0.68f*a.shoulderWidth*hs,-1.42f*hs,0},
            {0.35f*hs,0.27f*hs,0.35f*hs},mat.skin,16,24);
        sphere("torso",{0,-1.84f*hs,0},
            {0.76f*a.shoulderWidth*hs,
             0.75f*bodyHeight*hs,0.42f*(0.70f+0.60f*a.bodyBuild)*hs},
            mat.skin,20,32);
    } else {
        // Stature S (head units) from the floor; anthropometric fractions of
        // stature (Drillis & Contini) place the joints, the head keeps its size.
        const float S=7.4f*1.8f*hs*bodyHeight;
        const float floorY=0.9f*hs-S;
        const float sw=0.8f+0.4f*a.shoulderWidth, g=0.78f+0.44f*a.bodyBuild;
        const auto at=[&](float x,float f,float z){return float3{x*S,floorY+f*S,z*S};};
        auto cloth=[](const char* name,float3 color,float roughness) {
            Material m;m.name=name;m.baseColor={color.x,color.y,color.z,1};
            m.roughness=roughness;m.metallic=0;return m;
        };
        const Material top=cloth("vivid.figure.top",figure->top,figure->topRoughness);
        const Material bottom=cloth("vivid.figure.bottom",figure->bottom,figure->bottomRoughness);
        const Material shoes=cloth("vivid.figure.shoes",figure->shoes,figure->shoesRoughness);
        joints={{"pelvis","root",at(0,.560f,0)},{"spine_01","pelvis",at(0,.610f,0)},
                {"spine_02","spine_01",at(0,.680f,0)},{"spine_03","spine_02",at(0,.745f,0)},
                {"neck_01","spine_03",at(0,.835f,-.006f)}};
        for(int side=0;side<2;++side) {
            const float x=side==0?1.0f:-1.0f;   // _l = +X (the figure faces +Z)
            const bool l=side==0;
            joints.push_back({l?"clavicle_l":"clavicle_r","spine_03",at(x*.030f*sw,.805f,-.004f)});
            joints.push_back({l?"upperarm_l":"upperarm_r",l?"clavicle_l":"clavicle_r",at(x*.128f*sw,.812f,-.004f)});
            joints.push_back({l?"lowerarm_l":"lowerarm_r",l?"upperarm_l":"upperarm_r",at(x*.140f*sw,.628f,-.012f)});
            joints.push_back({l?"hand_l":"hand_r",l?"lowerarm_l":"lowerarm_r",at(x*.146f*sw,.485f,.004f)});
            joints.push_back({l?"thigh_l":"thigh_r","pelvis",at(x*.052f,.530f,0)});
            joints.push_back({l?"calf_l":"calf_r",l?"thigh_l":"thigh_r",at(x*.054f,.285f,.004f)});
            joints.push_back({l?"foot_l":"foot_r",l?"calf_l":"calf_r",at(x*.056f,.040f,-.004f)});
        }
        const auto jointAt=[&](const char* name){
            for(const auto& j:joints)if(std::string(name)==j.name)return j.world;
            throw std::logic_error("VIVID figure joint missing");
        };
        const auto between=[&](const char* x,const char* y){return (jointAt(x)+jointAt(y))*0.5f;};
        const auto half=[&](const char* x,const char* y){return length(jointAt(x)-jointAt(y))*0.5f;};
        const auto part=[&](const char* name,const char* joint,float3 centre,float3 radii,
                            const Material& m,int rings=16,int slices=24) {
            sphere(name,centre,radii,m,rings,slices);bodyParts.push_back({name,joint});
        };
        part("neck","neck_01",at(0,.845f,-.004f),float3{.030f,.042f,.032f}*S,mat.skin);
        part("body.chest","spine_03",at(0,.765f,.002f),float3{.098f*sw,.072f,.060f*g}*S,top,20,32);
        part("body.yoke","spine_03",at(0,.800f,-.008f),float3{.112f*sw,.030f,.048f*g}*S,top);
        part("body.belly","spine_01",at(0,.655f,.004f),float3{.084f*g,.070f,.056f*g}*S,top,20,32);
        part("body.hips","pelvis",at(0,.545f,-.002f),float3{.093f*g,.058f,.064f*g}*S,bottom,20,32);
        for(int side=0;side<2;++side) {
            const bool l=side==0;
            const char* sh=l?"upperarm_l":"upperarm_r";const char* el=l?"lowerarm_l":"lowerarm_r";
            const char* wr=l?"hand_l":"hand_r";const char* hip=l?"thigh_l":"thigh_r";
            const char* kn=l?"calf_l":"calf_r";const char* an=l?"foot_l":"foot_r";
            const std::string s=l?".L":".R";
            const float x=l?1.0f:-1.0f;
            part(l?"body.deltoid.L":"body.deltoid.R",sh,jointAt(sh)+float3{-x*.004f*S,-.010f*S,0},float3{.040f,.040f,.041f}*S,top);
            part(l?"body.upperarm.L":"body.upperarm.R",sh,between(sh,el),{.030f*g*S,half(sh,el)*1.06f,.032f*g*S},top);
            part(l?"body.forearm.L":"body.forearm.R",el,between(el,wr),{.025f*S,half(el,wr)*1.06f,.027f*S},top);
            part(l?"body.hand.L":"body.hand.R",wr,jointAt(wr)+float3{0,-.045f*S,.004f*S},float3{.016f,.048f,.029f}*S,mat.skin);
            part(l?"body.thigh.L":"body.thigh.R",hip,between(hip,kn)+float3{0,.010f*S,0},{.057f*g*S,half(hip,kn)*1.10f,.059f*g*S},bottom,16,24);
            part(l?"body.shin.L":"body.shin.R",kn,between(kn,an),{.040f*S,half(kn,an)*1.05f,.043f*S},bottom);
            part(l?"body.shoe.L":"body.shoe.R",an,float3{jointAt(an).x,floorY+.022f*S,jointAt(an).z+.036f*S},float3{.033f,.024f,.077f}*S,shoes);
        }
    }
    sphere("head",{0,0,0},
        {0.72f*a.headWidth*hs,0.9f*hs,0.75f*hs},mat.skin,32,48);
    sphere("jaw",{0,jawY,0.25f*hs},
        {0.50f*a.jawWidth*hs,0.27f*hs,0.49f*hs},mat.skin);
    sphere("cheek.L",{-0.43f*a.headWidth*hs,-0.10f*hs,0.50f*hs},
        {0.22f+0.13f*a.cheekFullness,0.27f,0.23f},mat.skin);
    sphere("cheek.R",{0.43f*a.headWidth*hs,-0.10f*hs,0.50f*hs},
        {0.22f+0.13f*a.cheekFullness,0.27f,0.23f},mat.skin);
    sphere("nose",{0,0.005f*hs,0.78f*hs},
        {(0.1f+0.10f*a.noseWidth)*hs,(0.16f+0.10f*a.noseLength)*hs,
         (0.14f+0.16f*a.noseLength)*hs},mat.skin);
    sphere("ear.L",{-0.71f*a.headWidth*hs,-0.05f*hs,-0.05f*hs},
        {0.15f*a.earScale*hs,0.30f*a.earScale*hs,0.10f*hs},mat.skin);
    sphere("ear.R",{0.71f*a.headWidth*hs,-0.05f*hs,-0.05f*hs},
        {0.15f*a.earScale*hs,0.30f*a.earScale*hs,0.10f*hs},mat.skin);
    sphere("upperLip",{0,-0.37f*hs,0.77f*hs},
        {(0.27f+0.11f*a.mouthWidth)*hs,
         (0.035f+0.02f*a.lipFullness)*hs,0.045f*hs},mat.skin);
    sphere("lowerLip",{0,-0.43f*hs,0.76f*hs},
        {(0.27f+0.11f*a.mouthWidth)*hs,
         (0.04f+0.035f*a.lipFullness)*hs,0.045f*hs},mat.skin);
    sphere("teeth",{0,-0.41f*hs,0.745f*hs},
        {0.26f*hs,0.055f*hs,0.04f*hs},mat.teeth);

    const float irisRadius=eyeRadius*0.61f;
    float3 lidCentre[2],browCentre[2];
    for(int side=0;side<2;++side) {
        const bool left=side==0;
        const char* suffix=left?".L":".R";
        const float x=(left?-1.0f:1.0f)*eyeSpacing*hs;
        const float3 centre{x,eyeY,eyeZ};
        sphere(std::string("eye")+suffix,centre,
                 {eyeRadius,eyeRadius,eyeRadius},mat.sclera,24,32);
        b.iris(std::string("iris")+suffix,
               // Keep the pupil in front of the opaque sclera, inside
               // the transparent corneal shell; 0.97 buried its centre.
               {x,eyeY,eyeZ+eyeRadius*1.005f},
               irisRadius,mat.iris);
        partScale[std::string("iris")+suffix]={1,1,1};
        sphere(std::string("cornea")+suffix,
                 {x,eyeY,eyeZ+eyeRadius*0.03f},
                 {eyeRadius*1.018f,eyeRadius*1.018f,eyeRadius*1.018f},
                 mat.cornea,24,32);
        lidCentre[side]={x,eyeY+eyeRadius*0.86f,eyeZ+eyeRadius*0.13f};
        sphere(std::string("lid")+suffix,lidCentre[side],
                 {eyeRadius*1.08f,eyeRadius*0.19f,eyeRadius*0.18f},
                 mat.skin,12,20);
        browCentre[side]={x,eyeY+eyeRadius*1.47f,eyeZ+eyeRadius*0.11f};
        sphere(std::string("brow")+suffix,browCentre[side],
                 {eyeRadius*1.17f,eyeRadius*0.19f,eyeRadius*0.20f},
                 mat.hair,12,20);
    }
    result.head=modelFromParts("vivid-human-"+dna.id,b.parts);
    if(!result.head||result.head->vertices.empty())
        throw std::runtime_error("VIVID procedural human head generation failed");
    auto& model=*result.head;

    // Attach every surface to the head role; bone names and transform
    // hierarchy now match the immutable DNA rig aliases.
    const int headIndex=model.findNode("head");
    if(headIndex<0)throw std::runtime_error("VIVID head rig missing");
    // Builder parts initially share the root and already contain their
    // authored anatomy scale/position. Preserve those world transforms when
    // parenting facial parts to the scaled head node (pure T*S here).
    const auto headScale=model.nodes[std::size_t(headIndex)].s;
    const auto headTranslation=model.nodes[std::size_t(headIndex)].t;
    const auto isBodyPart=[&](const std::string& name) {
        if(!figure)return name=="neck"||name=="shoulder.L"||name=="shoulder.R"||name=="torso";
        for(const auto& p:bodyParts)if(name==p.name)return true;
        return false;
    };
    for(std::size_t i=1;i<model.nodes.size();++i) {
        if(int(i)==headIndex)continue;
        const auto& name=model.nodes[i].name;
        const bool bodyRoot=isBodyPart(name);
        model.nodes[i].parent=bodyRoot ? 0 : headIndex;
        if(!bodyRoot) {
            auto& node=model.nodes[i];
            const auto offset=node.t-headTranslation;
            node.t={offset.x/headScale.x,offset.y/headScale.y,offset.z/headScale.z};
            node.s={node.s.x/headScale.x,node.s.y/headScale.y,node.s.z/headScale.z};
        }
    }
    // Iris and cornea follow their eyeball, so gaze (HumanRigBinding eye
    // joints) turns the whole layered eye. Both are pure T*S relative to the
    // head; re-express them in the eye's frame without changing the bind.
    for(const char* suffix:{".L",".R"}) {
        const int eye=model.findNode(std::string("eye")+suffix);
        if(eye<0)throw std::runtime_error("VIVID eye joint missing");
        const auto et=model.nodes[std::size_t(eye)].t,es=model.nodes[std::size_t(eye)].s;
        for(const char* layer:{"iris","cornea"}) {
            const int n=model.findNode(std::string(layer)+suffix);
            if(n<0)throw std::runtime_error("VIVID eye layer missing");
            auto& node=model.nodes[std::size_t(n)];
            const auto offset=node.t-et;
            node.parent=eye;
            node.t={offset.x/es.x,offset.y/es.y,offset.z/es.z};
            node.s={node.s.x/es.x,node.s.y/es.y,node.s.z/es.z};
        }
    }
    if(figure) {
        // Unrotated joint nodes; parts and the head hang under their joint.
        std::map<std::string,std::pair<int,float3>> index{{"root",{0,float3{0,0,0}}}};
        for(const auto& j:joints) {
            const auto parent=index.at(j.parent);
            Node node;node.name=j.name;node.parent=parent.first;
            node.t=j.world-parent.second;
            index[j.name]={int(model.nodes.size()),j.world};
            model.nodes.push_back(std::move(node));
        }
        for(const auto& p:bodyParts) {
            const int n=model.findNode(p.name);
            const auto joint=index.at(p.joint);
            auto& node=model.nodes[std::size_t(n)];
            node.parent=joint.first;node.t=node.t-joint.second;
        }
        const auto neck=index.at("neck_01");
        auto& head=model.nodes[std::size_t(headIndex)];
        head.parent=neck.first;head.t=head.t-neck.second;
    }
    // shader graph for iris uses radial 0..1 UV, not the generic planar UV
    // generated by modelFromParts for ordinary procedural primitives.
    for(const auto& mesh:model.meshes) {
        if(mesh.name!="iris.L"&&mesh.name!="iris.R")continue;
        const auto& p=mesh.primitives[0];
        for(std::uint32_t i=0;i<p.vertexCount;++i) {
            auto& v=model.vertices[std::size_t(p.firstVertex+i)];
            v.uv={0.5f+v.pos.x/(2.0f*irisRadius),
                  0.5f+v.pos.y/(2.0f*irisRadius)};
        }
    }
    model.finalize();
    result.rig=HumanRigBinding::compile(model,dna.rig);
    // Important: the shared model upload policy may generate LOD meshes,
    // tangents and material/shadow batch vertices. Generate correctives
    // only AFTER those immutable model-relative vertex IDs are finalized.
    render::prepareModelUpload(model);

    // Source-independent sparse corrective morph targets, intentionally
    // separate from the renderer's legacy eight-target shader limit.
    // Deltas are authored as world displacements of the reference parts and
    // stored mesh-local (vertices are unit spheres scaled by their node).
    const float R=eyeRadius;
    const auto lip=[&](const char* mesh){return mesh==std::string("upperLip")||mesh==std::string("lowerLip");};
    std::vector<MorphTargetInput> targets;
    for(auto label:{"jawOpen","eyeBlinkLeft","eyeBlinkRight",
                    "mouthSmileLeft","mouthSmileRight",
                    "mouthFrownLeft","mouthFrownRight","browInnerUp",
                    "browDownLeft","browDownRight","eyeWideLeft","eyeWideRight"}) {
        MorphTargetInput m;
        m.name=label;
        const std::string target=label;
        for(const auto& mesh:model.meshes) {
            if(mesh.primitives.empty())continue;
            const auto found=partScale.find(mesh.name);
            if(found==partScale.end())continue;
            const float3 scale=found->second;
            const auto& p=mesh.primitives[0];
            for(std::uint32_t k=0;k<p.vertexCount;++k) {
                const auto index=p.firstVertex+k;
                const auto& v=model.vertices[std::size_t(index)];
                float3 world{0,0,0};
                const float left=smooth01(-v.pos.x),right=smooth01(v.pos.x);
                if(target=="jawOpen") {
                    if(mesh.name=="jaw")world={0,-0.10f*hs,0.02f*hs};
                    else if(mesh.name=="lowerLip")world={0,-0.15f*hs,0.025f*hs};
                    else if(mesh.name=="teeth")world={0,-0.05f*hs*smooth01(-v.pos.y+0.2f),0};
                } else if(target=="eyeBlinkLeft"||target=="eyeBlinkRight") {
                    const int side=target=="eyeBlinkLeft"?0:1;
                    if(mesh.name==(side==0?"lid.L":"lid.R")) {
                        // The thin upper lid becomes a skin shell over the eyeball.
                        const float3 cover{lidCentre[side].x,eyeY+0.05f*R,eyeZ+0.06f*R};
                        const float3 coverRadii{1.06f*R,1.02f*R,1.0f*R};
                        world=cover-lidCentre[side]+
                              float3{v.pos.x*(coverRadii.x-scale.x),v.pos.y*(coverRadii.y-scale.y),
                                     v.pos.z*(coverRadii.z-scale.z)};
                    }
                } else if(target=="eyeWideLeft"&&mesh.name=="lid.L")world={0,0.22f*R,-0.02f*R};
                else if(target=="eyeWideRight"&&mesh.name=="lid.R")world={0,0.22f*R,-0.02f*R};
                else if(target=="mouthSmileLeft"&&lip(mesh.name.c_str()))world=float3{-0.03f*hs,0.04f*hs,-0.01f*hs}*left;
                else if(target=="mouthSmileRight"&&lip(mesh.name.c_str()))world=float3{0.03f*hs,0.04f*hs,-0.01f*hs}*right;
                else if(target=="mouthFrownLeft"&&lip(mesh.name.c_str()))world=float3{-0.01f*hs,-0.045f*hs,0}*left;
                else if(target=="mouthFrownRight"&&lip(mesh.name.c_str()))world=float3{0.01f*hs,-0.045f*hs,0}*right;
                else if(target=="browInnerUp"&&(mesh.name=="brow.L"||mesh.name=="brow.R")) {
                    // Inner ends (towards the nose) rise; the outer ends stay.
                    const float inner=mesh.name=="brow.L"?smooth01(v.pos.x*0.5f+0.5f):smooth01(-v.pos.x*0.5f+0.5f);
                    world={0,0.45f*R*inner,0.03f*R*inner};
                } else if(target=="browDownLeft"&&mesh.name=="brow.L")world={0.04f*R,-0.30f*R,0.06f*R};
                else if(target=="browDownRight"&&mesh.name=="brow.R")world={-0.04f*R,-0.30f*R,0.06f*R};
                if(world.x==0&&world.y==0&&world.z==0)continue;
                const float3 local=localDelta(world,scale);
                MorphDelta d;d.vertex=index;d.position={local.x,local.y,local.z};
                m.deltas.push_back(d);
            }
        }
        targets.push_back(std::move(m));
    }
    result.facialShapes=SparseMorphLibrary::compile(
        model.vertices.size(),std::move(targets));
    const std::vector<ShapeRoute> routes{
        {Channel::JawOpen,"jawOpen",1.0f},
        {Channel::EyeBlinkLeft,"eyeBlinkLeft",1.0f},
        {Channel::EyeBlinkRight,"eyeBlinkRight",1.0f},
        {Channel::MouthSmileLeft,"mouthSmileLeft",1.0f},
        {Channel::MouthSmileRight,"mouthSmileRight",1.0f},
        {Channel::MouthFrownLeft,"mouthFrownLeft",1.0f},
        {Channel::MouthFrownRight,"mouthFrownRight",1.0f},
        {Channel::BrowInnerUp,"browInnerUp",1.0f},
        {Channel::BrowDownLeft,"browDownLeft",1.0f},
        {Channel::BrowDownRight,"browDownRight",1.0f},
        {Channel::EyeWideLeft,"eyeWideLeft",1.0f},
        {Channel::EyeWideRight,"eyeWideRight",1.0f}};
    result.facialBinding=FaceShapeBinding::compile(result.facialShapes,routes);
    result.groom.generate(dna,quality);
    result.hair=result.groom.makeCardModel(dna,materialQuality);
    if(!result.hair)throw std::runtime_error("VIVID hair model generation failed");
    return result;
}
} // namespace

bool HumanFigureOutfit::valid() const noexcept {
    for(const auto& c:{top,bottom,shoes})
        for(float v:{c.x,c.y,c.z})if(!std::isfinite(v)||v<0||v>1)return false;
    for(float r:{topRoughness,bottomRoughness,shoesRoughness})
        if(!std::isfinite(r)||r<0.02f||r>1)return false;
    return true;
}
HumanPreviewAsset generateHumanPreview(const HumanDNA& dna,GroomQuality quality,
                                       HumanMaterialQuality materialQuality) {
    return generate(dna,quality,materialQuality,nullptr);
}
HumanPreviewAsset generateHumanFigure(const HumanDNA& dna,GroomQuality quality,
                                      HumanMaterialQuality materialQuality,
                                      const HumanFigureOutfit& outfit) {
    return generate(dna,quality,materialQuality,&outfit);
}
HumanPreviewAsset generateHumanPreview(const HumanDNA& dna,
                                       GroomQuality quality) {
    return generateHumanPreview(dna,quality,HumanMaterialQuality::High);
}
HumanPreviewAsset generateHumanPreview(const HumanDNA& dna,
                                       const VividPresentationSettings& settings) {
    if(!settings.valid())
        throw std::invalid_argument("VIVID invalid project presentation settings");
    return generateHumanPreview(dna,settings.groomQuality,settings.materialQuality);
}
} // namespace aiverse::vivid

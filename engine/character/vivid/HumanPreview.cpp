// The shapes of the person are in engine/fledge/people_doll.fdg.
#include "HumanPreview.h"
#include "VividPresentationSettings.h"
#include "engine/fledge/Call.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace nemi::vivid {
namespace {
using namespace render;
using namespace fledge::detail;
static_assert(sizeof(HumanAnatomy)==sizeof(DollBuild)&&offsetof(HumanAnatomy,bodyBuild)==offsetof(DollBuild,build)&&offsetof(HumanAnatomy,eyeSpacing)==offsetof(DollBuild,eye_spacing));

// A flat round with a middle, for an iris.
std::unique_ptr<MeshBuilder> disc(float radius,int sides) {
    auto mesh=std::make_unique<MeshBuilder>();
    mesh->addVertex({0,0,0},{0,0,1},0xffffffffu);
    for(int i=0;i<sides;++i) {
        const float a=float(i)*6.283185307179586f/float(sides);
        mesh->addVertex({radius*std::cos(a),radius*std::sin(a),0},{0,0,1},0xffffffffu);
    }
    for(int i=0;i<sides;++i)mesh->addTriangle(0,std::uint32_t(i+1),std::uint32_t((i+1)%sides+1));
    return mesh;
}
Material cloth(const char* name,float3 color,float roughness) {
    Material m;m.name=name;m.baseColor={color.x,color.y,color.z,1};m.roughness=roughness;m.metallic=0;return m;
}
float3 place(vec3 v) {return {v.x,v.y,v.z};}

HumanPreviewAsset generate(const HumanDNA& dna,GroomQuality quality,
                           HumanMaterialQuality materialQuality,
                           const HumanFigureOutfit* figure) {
    dna.validate();
    if(figure&&!figure->valid())
        throw std::invalid_argument("VIVID figure: invalid outfit colours/roughness");
    HumanPreviewAsset result;
    const auto mat=humanMaterials(dna,materialQuality);
    DollBuild build;
    std::memcpy(&build,&dna.anatomy,sizeof build);
    std::vector<std::string> names,jointNames,shapeNames;
    std::vector<DollPart> shapes;
    std::vector<DollJoint> joints;
    {
        const ThreadMemory memory;
        names=texts(nemi_fdg_doll_names(figure!=nullptr));
        shapeNames=texts(nemi_fdg_doll_shape_names());
        const auto all=nemi_fdg_doll_parts(build,figure!=nullptr);
        shapes.assign(all.ptr,all.ptr+all.len);
        if(figure) {
            jointNames=texts(nemi_fdg_doll_joint_names());
            const auto places=nemi_fdg_doll_joints(build);
            joints.assign(places.ptr,places.ptr+places.len);
        }
    }
    const float irisRadius=nemi_fdg_doll_iris(build);
    std::vector<Material> looks(size_t(DollSkin_Shoes)+1);
    looks[DollSkin_Skin]=mat.skin;looks[DollSkin_Teeth]=mat.teeth;looks[DollSkin_Sclera]=mat.sclera;
    looks[DollSkin_Iris]=mat.iris;looks[DollSkin_Cornea]=mat.cornea;looks[DollSkin_Hair]=mat.hair;
    if(figure) {
        looks[DollSkin_Top]=cloth("vivid.figure.top",figure->top,figure->topRoughness);
        looks[DollSkin_Bottom]=cloth("vivid.figure.bottom",figure->bottom,figure->bottomRoughness);
        looks[DollSkin_Shoes]=cloth("vivid.figure.shoes",figure->shoes,figure->shoesRoughness);
    }
    std::vector<std::unique_ptr<MeshBuilder>> meshes;
    std::vector<ModelPart> parts;
    for(std::size_t i=0;i<shapes.size();++i) {
        const auto& part=shapes[i];
        if(part.rings==0)meshes.push_back(disc(irisRadius,part.slices));
        else {
            meshes.push_back(std::make_unique<MeshBuilder>());
            meshes.back()->sphere({0,0,0},1.0f,part.rings,part.slices);
        }
        parts.push_back({names[i],meshes.back().get(),looks[size_t(part.skin)],mat4::translate(place(part.place))*mat4::scale(place(part.size))});
    }
    result.head=modelFromParts("vivid-human-"+dna.id,parts);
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
    const auto partOf=[&](const std::string& name) {return std::size_t(std::find(names.begin(),names.end(),name)-names.begin());};
    const auto isBodyPart=[&](const std::string& name) {return figure?partOf(name)<shapes.size()&&shapes[partOf(name)].joint>=0:partOf(name)<4;};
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
        const int root=int(model.nodes.size());
        for(std::size_t i=0;i<joints.size();++i) {
            const auto& joint=joints[i];
            Node node;node.name=jointNames[i];node.parent=joint.parent<0?0:root+joint.parent;
            node.t=place(joint.place)-(joint.parent<0?float3{0,0,0}:place(joints[size_t(joint.parent)].place));
            model.nodes.push_back(std::move(node));
        }
        const auto hang=[&](int node,int joint) {
            auto& n=model.nodes[std::size_t(node)];
            n.parent=root+joint;n.t=n.t-place(joints[size_t(joint)].place);
        };
        for(std::size_t i=0;i<shapes.size();++i)if(shapes[i].joint>=0)hang(model.findNode(names[i]),shapes[i].joint);
        hang(headIndex,4);   // neck_01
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

    // Shapes of the face apart from the few the renderer has room for.
    std::vector<MorphTargetInput> targets;
    for(std::size_t shape=0;shape<shapeNames.size();++shape) {
        MorphTargetInput m;
        m.name=shapeNames[shape];
        for(const auto& mesh:model.meshes) {
            if(mesh.primitives.empty()||partOf(mesh.name)>=shapes.size())continue;
            const auto& p=mesh.primitives[0];
            const ThreadMemory memory;
            const auto moves=nemi_fdg_doll_moves(build,int(shape),given(mesh.name),shapes[partOf(mesh.name)],items(std::span(model.vertices)),int(p.firstVertex),int(p.vertexCount));
            for(std::int64_t k=0;k<moves.len;++k) {
                MorphDelta d;d.vertex=std::uint32_t(moves.ptr[k].vertex);d.position={moves.ptr[k].by.x,moves.ptr[k].by.y,moves.ptr[k].by.z};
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
} // namespace nemi::vivid

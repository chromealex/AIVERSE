#pragma once
#include "Model.h"
#include "Animation.h"
#include "ModelCpuPosePrimitive.h"
#include <stdexcept>
#include "StaticPointShadows.h"
namespace aiverse::render {
// Presentation-only opaque caster snapshot. Retain CPU vertex/index/morph data
// (uploadModel keepCpu=true) for live poses. Skin palettes share Animation APIs.
// Output is independent immutable geometry; no renderer/GPU handles or ECS writes.
inline StaticShadowGeometry giModelGeometry(const Model& model,const mat4& transform={},const Pose* pose=nullptr) {
    StaticShadowGeometry out;
    if(pose && pose->size()!=model.nodes.size())throw std::invalid_argument("GI pose size mismatch");
    std::vector<mat4> posedWorld;
    if(pose)worldMatrices(model,*pose,posedWorld);
    const auto& world=pose?posedWorld:model.bindWorld;
    if(world.size()!=model.nodes.size())throw std::invalid_argument("GI model hierarchy not finalized");
    const uint32_t surfaceBase=uint32_t(out.albedos.size());
    auto decode=[](float x){return x<=.04045f?x/12.92f:std::pow((x+.055f)/1.055f,2.4f);};
    auto average=[&](const Material& material,int Material::* slot,bool color){
        float3 mean{1,1,1};
        const auto* resolved=resolveMaterialImage(model,material,slot);
        if(!resolved)return mean;
        const auto& image=*resolved;
        if(image.width<=0||image.height<=0||
           size_t(image.width)>image.rgba.size()/4/size_t(image.height))return mean;
        mean={};int count=0;
        for(int y=0;y<image.height;y+=std::max(1,image.height/32))for(int x=0;x<image.width;x+=std::max(1,image.width/32)){
            size_t i=(size_t(y)*size_t(image.width)+size_t(x))*4;float r=image.rgba[i]/255.0f,g=image.rgba[i+1]/255.0f,b=image.rgba[i+2]/255.0f;
            mean=mean+float3{color?decode(r):r,color?decode(g):g,color?decode(b):b};++count;
        }
        return mean*(1.0f/count);
    };
    for(const auto& material:model.materials){auto color=average(material,&Material::baseTex,true);float diffuse=1-std::clamp(material.metallic*average(material,&Material::mrTex,false).z,0.0f,1.0f);
        out.albedos.push_back({std::clamp(color.x*material.baseColor.x*diffuse,0.0f,1.0f),std::clamp(color.y*material.baseColor.y*diffuse,0.0f,1.0f),std::clamp(color.z*material.baseColor.z*diffuse,0.0f,1.0f)});
    }
    for(size_t i=0;i<model.nodes.size();++i) {
        const auto& node=model.nodes[i];if(node.mesh<0)continue;
        const auto& mesh=model.meshes.at(size_t(node.mesh));
        for(const auto& primitive:mesh.primitives) {
            const auto& material=model.materials.at(size_t(primitive.material));
            if(!material.castShadow||material.alpha!=AlphaMode::Opaque||material.transparent)continue;
            ModelCpuPosePrimitive deformation;
            if(!deformation.prepare(model,i,primitive,world,
                        pose?std::span<const NodePose>(*pose):std::span<const NodePose>{},
                        transform,false))
                throw std::invalid_argument("GI invalid or missing retained CPU deformation source");
            auto point=[&](uint32_t index){
                float3 positioned;
                if(!deformation.position(model.vertices.at(index),index,positioned))
                    throw std::invalid_argument("GI invalid deformed vertex");
                return positioned;
            };
            for(uint32_t j=0;j+2<primitive.indexCount;j+=3) {
                const size_t first=size_t(primitive.firstIndex)+j;
                out.triangles.push_back({point(model.indices.at(first)),point(model.indices.at(first+1)),
                    point(model.indices.at(first+2)),surfaceBase+uint32_t(primitive.material)});
            }
        }
    }
    return out;
}
}

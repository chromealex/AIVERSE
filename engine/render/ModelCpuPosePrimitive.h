// Checked, CPU-only position evaluation for the retained ModelVertex source.
// The raster shader applies sparse morph deltas, then normalized 3x4 joint
// rows (model space), then the actual instance transform. This adapter uses
// the same joint matrix helper as paletteMatrices; it never resamples clips,
// infers a pose from ECS, or claims to read a GPU-only deformation stream.
#pragma once
#include "Animation.h"
#include <array>
#include <cmath>
#include <limits>
#include <span>

namespace aiverse::render {
inline bool modelCpuFiniteAffine(const mat4& matrix) noexcept {
    for(float x:matrix.m)if(!std::isfinite(x))return false;
    return matrix.at(3,0)==0.f&&matrix.at(3,1)==0.f&&
           matrix.at(3,2)==0.f&&matrix.at(3,3)==1.f;
}
class ModelCpuPosePrimitive {
public:
    // Borrowed only for synchronous iteration of one actual primitive.
    // requireUploadedMorph=true is the renderer-facing source contract;
    // offline CPU GI can explicitly evaluate retained pre-upload morphs.
    bool prepare(const Model& model,size_t nodeIndex,const Primitive& p,
                 std::span<const mat4> nodeWorld,std::span<const NodePose> pose,
                 const mat4& instance,bool requireUploadedMorph=true){
        ready_=false;delta_={};activeCount_=0;paletteCount_=0;
        if(nodeIndex>=model.nodes.size()||nodeWorld.size()!=model.nodes.size()||
           (!pose.empty()&&pose.size()!=model.nodes.size())||
           !modelCpuFiniteAffine(instance)||!modelCpuFiniteAffine(nodeWorld[nodeIndex])||
           p.morphTargets<0||p.morphTargets>kMaxMorphTargets)return false;
        const auto& node=model.nodes[nodeIndex];
        firstVertex_=p.firstVertex;vertexCount_=p.vertexCount;
        const bool skinned=node.skin>=0&&!p.jointPalette.empty();
        if(!p.jointPalette.empty()&&!skinned)return false;
        if(skinned){
            if(size_t(node.skin)>=model.skins.size()||p.jointPalette.size()>kMaxPaletteJoints)
                return false;
            const auto& skin=model.skins[size_t(node.skin)];
            if(skin.joints.size()!=skin.inverseBind.size())return false;
            for(const auto joint:p.jointPalette){
                if(joint>=skin.joints.size())return false;
                const int id=skin.joints[joint];
                if(id<0||size_t(id)>=nodeWorld.size()||
                   !modelCpuFiniteAffine(nodeWorld[size_t(id)])||
                   !modelCpuFiniteAffine(skin.inverseBind[joint]))return false;
                const auto matrix=modelSkinJointMatrix(skin,joint,nodeWorld);
                if(!modelCpuFiniteAffine(matrix))return false;
                palette_[paletteCount_++]=matrix;
            }
        }
        transform_=skinned?instance:instance*nodeWorld[nodeIndex];
        if(!modelCpuFiniteAffine(transform_))return false;
        const float* weights=pose.empty()?node.weights:pose[nodeIndex].w;
        for(int channel=0;channel<p.morphTargets;++channel){
            const float weight=weights[channel];
            if(!std::isfinite(weight))return false;
            if(weight!=0.f)active_[activeCount_++]={size_t(channel),weight};
        }
        if(activeCount_){
            if(requireUploadedMorph&&(!model.morphTex.valid()||model.morphTexWidth<=0))
                return false;
            const Primitive* source=&p;
            if(p.morphAliasMesh>=0||p.morphAliasPrimitive>=0){
                if(p.morphAliasMesh<0||p.morphAliasPrimitive<0||
                   size_t(p.morphAliasMesh)>=model.meshes.size()||
                   size_t(p.morphAliasPrimitive)>=model.meshes[size_t(p.morphAliasMesh)].primitives.size())
                    return false;
                source=&model.meshes[size_t(p.morphAliasMesh)].primitives[size_t(p.morphAliasPrimitive)];
                if(source==&p||source->morphAliasMesh>=0||source->morphAliasPrimitive>=0||
                   source->morphTargets!=p.morphTargets||source->firstVertex!=p.firstVertex||
                   source->vertexCount!=p.vertexCount||
                   (requireUploadedMorph&&source->morphTexel!=p.morphTexel))return false;
            }
            if(!vertexCount_||size_t(vertexCount_)>std::numeric_limits<size_t>::max()/
                    (size_t(p.morphTargets)*6u))return false;
            const size_t expected=size_t(p.morphTargets)*vertexCount_*6u;
            if(source->morphDeltas.size()!=expected)return false;
            delta_=source->morphDeltas;
        }
        ready_=true;return true;
    }
    bool position(const ModelVertex& vertex,uint32_t index,float3& out)const noexcept{
        if(!ready_)return false;
        auto local=vertex.pos;
        if(activeCount_){
            if(index<firstVertex_||index-firstVertex_>=vertexCount_)return false;
            for(size_t i=0;i<activeCount_;++i){
                const auto& a=active_[i];
                const size_t offset=(a.channel*vertexCount_+index-firstVertex_)*6u;
                local=local+float3{delta_[offset],delta_[offset+1],delta_[offset+2]}*a.weight;
            }
        }
        if(!finite(local))return false;
        if(paletteCount_){
            // Match ModelShaders: accumulate three weighted vec4 rows, then
            // dot each with (position,1). Byte weights are UNORM in raster.
            float weights[4]{},sum=0.f;
            for(size_t k=0;k<4;++k){weights[k]=float(vertex.weights[k])/255.f;sum+=weights[k];}
            float rows[3][4]{};
            for(size_t k=0;k<4;++k){
                if(weights[k]==0.f)continue;
                const size_t slot=vertex.joints[k];
                if(slot>=paletteCount_)return false;
                const float w=weights[k]/std::max(sum,1e-5f);
                for(int r=0;r<3;++r)for(int c=0;c<4;++c)
                    rows[r][c]+=palette_[slot].at(r,c)*w;
            }
            const auto dotRow=[&](size_t r){
                return rows[r][0]*local.x+rows[r][1]*local.y+rows[r][2]*local.z+rows[r][3];
            };
            local={dotRow(0),dotRow(1),dotRow(2)};
        }
        out=transform_.transformPoint(local);
        return finite(out);
    }
private:
    static bool finite(float3 p)noexcept{
        return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
    }
    struct Active {size_t channel=0;float weight=0;};
    std::array<Active,kMaxMorphTargets> active_{};
    std::array<mat4,kMaxPaletteJoints> palette_{};
    std::span<const float> delta_;
    mat4 transform_{};
    size_t activeCount_=0,paletteCount_=0;
    uint32_t firstVertex_=0,vertexCount_=0;
    bool ready_=false;
};
} // namespace aiverse::render

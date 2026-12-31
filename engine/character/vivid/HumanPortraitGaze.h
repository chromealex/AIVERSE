#pragma once
#include "engine/render/Animation.h"
#include <map>
#include <algorithm>
#include <array>
#include <cmath>

namespace nemi::vivid {
// Invert the signed age offsets with the same curve as resolveHumanAge.
float portraitCatalogMatureWeight();

// Preview age is already baked into the vertex buffer. Apply only
// the relative lid deltas, preserving the original pose channels.
class HumanPortraitBlink {
    render::Pose pose;
    size_t node=0;
    std::array<size_t,4> slots{};
    std::array<float,4> factors{};
public:
    bool bind(const render::Model& head,const std::map<std::string,float>& ages) {
        pose.clear();
        for(node=0;node<head.nodes.size();++node){
            const int index=head.nodes[node].mesh;
            if(index<0 || size_t(index)>=head.meshes.size())continue;
            const auto& mesh=head.meshes[index];
            if(mesh.name!="VividHead")continue;
            const auto& names=mesh.morphTargetNames;
            const bool catalog=std::find(names.begin(),names.end(),"VIVID_TRANSFER_58")!=names.end();
            // The unrecorded anchor is 24 on catalog heads and 58 on
            // the measured head. Consume its residual last.
            const int anchors[]={8,catalog?58:24,90,catalog?24:58};
            float remaining=1;
            for(size_t i=0;i<slots.size();++i){
                const auto age=std::to_string(anchors[i]);
                auto it=std::find(names.begin(),names.end(),"VIVID_BLINK_"+age);
                if(it==names.end() || it-names.begin()>=render::kMaxMorphTargets)return false;
                slots[i]=size_t(it-names.begin());
                auto weight=ages.find((catalog?"VIVID_TRANSFER_":"VIVID_AGE_")+age);
                factors[i]=i==3?remaining:weight==ages.end()?0.f:weight->second;
                if(catalog && anchors[i]==58)factors[i]+=portraitCatalogMatureWeight();
                if(!std::isfinite(factors[i]) || factors[i]<-.00001f)return false;
                factors[i]=std::max(0.f,factors[i]);
                remaining-=factors[i];
            }
            render::bindPose(head,pose);
            return true;
        }
        return false;
    }
    bool available() const { return !pose.empty(); }
    // Only the four measured channels belong to this overlay. Keep the
    // animator's transforms, identity, other expressions and rig corrections.
    bool apply(render::Pose& target,float amount) const {
        if(!available() || target.size()!=pose.size() || !std::isfinite(amount))return false;
        for(size_t i=0;i<slots.size();++i)
            target[node].w[slots[i]]=std::clamp(amount,0.f,1.f)*factors[i];
        return true;
    }
    const render::Pose* sample(float amount) {
        return amount>0 && apply(pose,amount)?&pose:nullptr;
    }
};

// Authoring preview for unrigged VividHead assets, in head-local metres,
// +Z forward. Call once on a fresh shaped copy. Animated eyes use HumanRig.
// GPU-TWIN: exempt — static preview edit of the CPU authoring mesh.
inline bool aimHumanPortraitEyes(render::Model& head, render::float3 target,
                                 float yawOffsetDegrees=0.f) {
    using render::float3;
    if(!std::isfinite(target.x)||!std::isfinite(target.y)||!std::isfinite(target.z)||
       !std::isfinite(yawOffsetDegrees))return false;
    struct Socket {
        float3 lo{},hi{},pivot{};
        float cy{},sy{},cp{},sp{};
        bool found=false;
        float3 turn(float3 v) const {
            const float z=cp*v.z-sp*v.y;
            return {cy*v.x+sy*z,cp*v.y+sp*v.z,cy*z-sy*v.x};
        }
    };
    std::array<Socket,2> sockets{};
    const render::Primitive* parts[2]{};
    bool measured=false;
    for(const auto& mesh:head.meshes)if(mesh.name=="VividHead"){
        for(const auto& p:mesh.primitives){
            if(p.material<0 || size_t(p.material)>=head.materials.size())continue;
            const auto& name=head.materials[p.material].name;
            if(name!="Eyes" && name!="LeftEye" && name!="RightEye")continue;
            if(size_t(p.firstVertex)+p.vertexCount>head.vertices.size())return false;
            if(name!="RightEye"){
                if(parts[0])return false;
                parts[0]=&p;
            }
            if(name!="LeftEye"){
                if(parts[1])return false;
                parts[1]=&p;
            }
        }
    }
    if(!parts[0]||!parts[1])return false;
    measured=parts[0]!=parts[1];
    // The catalog uses one truncated pair, Nobody uses two closed globes.
    // Infer pivot depth from the lateral equator, never the corneal apex.
    for(int side=0;side<2;++side){
        const auto& p=*parts[side];
        auto& s=sockets[side];
        for(uint32_t i=0;i<p.vertexCount;++i){
            const auto v=head.vertices[p.firstVertex+i].pos;
            if((v.x<0)!=bool(side)){
                if(measured)return false;
                continue;
            }
            if(!s.found){s.lo=s.hi=v;s.found=true;}
            if(v.x<s.lo.x)s.lo=v;
            if(v.x>s.hi.x)s.hi=v;
        }
        if(!s.found || s.hi.x-s.lo.x<.01f)return false;
        s.pivot=(s.lo+s.hi)*.5f;
        const auto d=target-s.pivot;
        if(d.z<=0)return false;
        constexpr float rad=.01745329252f;
        // Nobody goz/bakis.ts gives the angle between the visual and
        // optical axes. Do not apply that calibration to other identities.
        const float kappa=measured?(side?-5.5f:5.5f):0.f;
        const float yaw=std::clamp(std::atan2(d.x,d.z)+(yawOffsetDegrees+kappa)*rad,-35*rad,35*rad);
        const float pitch=std::clamp(std::atan2(d.y,std::hypot(d.x,d.z))-
                                     (measured?1.5f*rad:0.f),-35*rad,35*rad);
        s.cy=std::cos(yaw);s.sy=std::sin(yaw);
        s.cp=std::cos(pitch);s.sp=std::sin(pitch);
    }
    for(int part=0;part<(measured?2:1);++part){
        const auto& p=*parts[part];
        for(uint32_t i=0;i<p.vertexCount;++i){
            auto& v=head.vertices[p.firstVertex+i];
            const auto& s=sockets[v.pos.x<0];
            v.pos=s.pivot+s.turn(v.pos-s.pivot);
            v.nrm=s.turn(v.nrm);
            const auto t=s.turn({v.tangent.x,v.tangent.y,v.tangent.z});
            v.tangent={t.x,t.y,t.z,v.tangent.w};
        }
    }
    return true;
}
} // namespace nemi::vivid

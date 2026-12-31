#pragma once
#include "engine/render/Animation.h"
#include "HumanFaceShape.h"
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
    size_t lashes=0;
    std::array<size_t,4> slots{},wetOpen{},wetClosed{};
    std::array<float,4> factors{};
    bool transferred=false;
public:
    bool bind(const render::Model& head,const std::map<std::string,float>& ages) {
        pose.clear();
        lashes=head.nodes.size();
        for(node=0;node<head.nodes.size();++node){
            const int index=head.nodes[node].mesh;
            if(index<0 || size_t(index)>=head.meshes.size())continue;
            const auto& mesh=head.meshes[index];
            if(mesh.name!="VividHead" || isPortraitGroom(head,node))continue;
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
            for(size_t j=0;j<head.nodes.size();++j){
                const auto& child=head.nodes[j];
                if(child.parent!=int(node) || child.name!="Lashes")continue;
                if(lashes!=head.nodes.size() || !isPortraitGroom(head,j))return false;
                const auto& channels=head.meshes[child.mesh].morphTargetNames;
                if(channels.size()!=names.size()+8 || channels.size()>render::kMaxMorphTargets ||
                   !std::equal(names.begin(),names.end(),channels.begin()))return false;
                for(size_t i=0;i<slots.size();++i){
                    const auto age=std::to_string(anchors[i]);
                    const auto begin=channels.begin()+names.size();
                    auto open=std::find(begin,channels.end(),"VIVID_WET_OPEN_"+age);
                    auto shut=std::find(begin,channels.end(),"VIVID_WET_CLOSED_"+age);
                    if(open==channels.end() || shut==channels.end())return false;
                    wetOpen[i]=size_t(open-channels.begin());
                    wetClosed[i]=size_t(shut-channels.begin());
                }
                lashes=j;
            }
            transferred=catalog;
            render::bindPose(head,pose);
            return true;
        }
        return false;
    }
    bool available() const { return !pose.empty(); }
    std::array<float,4> ageWeights() const {
        return {factors[0],factors[transferred?3:1],factors[transferred?1:3],factors[2]};
    }
    // Nobody goz/portre.ts PORTRE_BAKIS minus the eye midpoint from
    // yasGozler, in metres. Ages 24 and 58 have the same midpoint.
    // Measured and transferred lids share the 8 and 90 slots.
    render::float3 fixation(render::float3 viewer,bool trackViewer) const {
        if(trackViewer || !available())return viewer;
        constexpr render::float3 adult{.1111945f,-.000159f,1.496416f};
        constexpr render::float3 child{.11193275f,.0015061f,1.5002199f};
        constexpr render::float3 elder{.1108645f,-.000844f,1.493851f};
        return adult+(child-adult)*factors[0]+(elder-adult)*factors[2];
    }
    // Mirror authored blink weights on the fibre child. Wet targets are
    // relative to their matching dry pose, including at full closure.
    bool hasWetLashes() const { return lashes<pose.size(); }
    bool applyLashes(render::Pose& target,float moisture) const {
        if(!hasWetLashes() || target.size()!=pose.size() || !std::isfinite(moisture))return false;
        const float wet=std::clamp(moisture,0.f,1.f);
        auto& weights=target[lashes].w;
        for(size_t i=0;i<slots.size();++i){
            const auto closed=target[node].w[slots[i]];
            const auto w=std::clamp(closed,0.f,factors[i]);
            weights[slots[i]]=closed;
            weights[wetOpen[i]]=wet*(factors[i]-w);
            weights[wetClosed[i]]=wet*w;
        }
        return true;
    }
    // Compose once on a freshly sampled blink. A positive offset closes
    // the remaining aperture. A small negative one raises the upper rim.
    // The dry lash follows that signed excursion while the wet correction
    // stays within its measured open/closed interval.
    bool express(render::Pose& target,float offset,float moisture) const {
        if(!available() || target.size()!=pose.size() || !std::isfinite(offset) ||
           !std::isfinite(moisture) || offset==0)return false;
        auto& weights=target[node].w;
        offset=std::clamp(offset,-.16f,.48f);
        for(size_t i=0;i<slots.size();++i){
            auto& w=weights[slots[i]];
            w+=offset*std::max(0.f,factors[i]-w);
        }
        if(hasWetLashes())applyLashes(target,moisture);
        return true;
    }
    float closure(const render::Pose& target) const {
        if(!available() || target.size()!=pose.size())return 0;
        float sum=0;
        for(auto slot:slots)sum+=target[node].w[slot];
        return sum;
    }
    bool apply(render::Pose& target,float amount,float moisture=0) const {
        if(!std::isfinite(moisture) || !available() || target.size()!=pose.size() || !std::isfinite(amount))return false;
        for(size_t i=0;i<slots.size();++i)
            target[node].w[slots[i]]=std::clamp(amount,0.f,1.f)*factors[i];
        if(hasWetLashes())applyLashes(target,moisture);
        return true;
    }
    const render::Pose* sample(float amount,float moisture=0) {
        return (amount>0 || (hasWetLashes() && moisture>0)) && apply(pose,amount,moisture)?&pose:nullptr;
    }
    // Refit once after a shape or gaze edit. The measured globes have
    // no authored vertex colours. Carry signed margin distances in the
    // existing RGBA8 stream, independent of UV and material compilation.
    // GPU-TWIN: exempt — static authoring fit. Closure stays on GPU.
    bool fitEyeMargins(render::Model& model) const {
        if(!available())return false;
        const bool catalog=model.findMaterial("VIVID_TRANSFER_Skin")>=0;
        bool fitted=true;
        for(int side=0;side<2;++side) {
            // Upper travel divided by total travel in Nobody's four
            // VIVID_BLINK channels. Same extrema as transfer_lids.py.
            const float left[]={.737410f,.853826f,.852405f,.783758f};
            const float right[]={.731178f,.816447f,.812259f,.759722f};
            const auto* travel=side?right:left;
            float upper=0;
            const int anchors[]={0,catalog?2:1,3,catalog?1:2};
            for(int i=0;i<4;++i)upper+=factors[i]*travel[anchors[i]];
            fitted=fitEye(model,side!=0,catalog,upper) && fitted;
        }
        return fitted;
    }
private:
    static bool fitEye(render::Model& model,bool right,bool catalog,float travel) {
        const auto margin=model.findMaterial(catalog?"LidMargin":"VIVID_AGE_Skin");
        const auto globe=model.findMaterial(right?"RightEye":"LeftEye");
        if(margin<0 || globe<0)return false;
        const render::Primitive *lid=nullptr,*eye=nullptr;
        for(const auto& mesh:model.meshes)if(mesh.name=="VividHead")
            for(const auto& part:mesh.primitives) {
                if(part.material==margin)lid=&part;
                if(part.material==globe)eye=&part;
            }
        if(!lid || !eye || size_t(lid->firstVertex)+lid->vertexCount>model.vertices.size() ||
           size_t(eye->firstVertex)+eye->vertexCount>model.vertices.size())return false;
        const float sign=right?-1.f:1.f;
        float low=100,high=0,base=0;
        const auto& span=catalog?*lid:*eye;
        for(unsigned i=0;i<span.vertexCount;++i) {
            const auto p=model.vertices[span.firstVertex+i].pos;
            const float x=1000*sign*p.x;
            if(x>0) {low=std::min(low,x);high=std::max(high,x);}
        }
        if(!(high-low>16 && high-low<40))return false;
        const float center=.5f*(low+high),step=(catalog?.27f:.22f)*(high-low);
        if(catalog) {
            float bottom=100,top=-100;
            for(unsigned i=0;i<lid->vertexCount;++i) {
                const auto p=model.vertices[lid->firstVertex+i].pos;
                if(sign*p.x<=0)continue;
                bottom=std::min(bottom,1000*p.y);
                top=std::max(top,1000*p.y);
            }
            base=.5f*(bottom+top);
        }
        float upper[3]={100,100,100},lower[3]={-100,-100,-100};
        for(unsigned i=0;i<lid->vertexCount;++i) {
            const auto p=model.vertices[lid->firstVertex+i].pos;
            const float x=sign*1000*p.x-center,y=1000*p.y;
            if(p.z<=0 || std::abs(y-base)>10 || std::abs(x)>1.5f*step)continue;
            const int j=x<-.5f*step?0:x>.5f*step?2:1;
            if(std::abs(x-(j-1)*step)>(catalog?2.f:.6f))continue;
            if(y>base)upper[j]=std::min(upper[j],y);
            else lower[j]=std::max(lower[j],y);
        }
        for(int j=0;j<3;++j)if(!(upper[j]-lower[j]>1 && upper[j]-lower[j]<16))return false;
        auto height=[](const float* y,float t) {
            return y[1]+.5f*t*(y[2]-y[0]+t*(y[2]+y[0]-2*y[1]));
        };
        auto pack=[](float x){return uint32_t(std::lround(std::clamp(x,0.f,255.f)));};
        for(unsigned i=0;i<eye->vertexCount;++i) {
            auto& v=model.vertices[eye->firstVertex+i];
            const float t=(sign*1000*v.pos.x-center)/step,y=1000*v.pos.y;
            const auto above=pack(128+8*(height(upper,t)-y));
            const auto below=pack(128+8*(y-height(lower,t)));
            v.color=0xff000000u|above|(below<<8)|(pack(255*travel)<<16);
        }
        return true;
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
// Static Studio previews use the calibrated target on fresh geometry.
inline bool fitHumanPortraitEyes(render::Model& head,const HumanPortraitBlink& lids) {
    if(!lids.available())return false;
    const bool rigid=std::none_of(head.nodes.begin(),head.nodes.end(),[](const auto& n){return n.skin>=0;});
    if(rigid && (head.findMaterial("VIVID_AGE_Skin")>=0 || head.findMaterial("VIVID_TRANSFER_Skin")>=0)
       && head.findMaterial("LeftEye")>=0 && head.findMaterial("RightEye")>=0
       && !aimHumanPortraitEyes(head,lids.fixation({},false)))return false;
    return lids.fitEyeMargins(head);
}
} // namespace nemi::vivid

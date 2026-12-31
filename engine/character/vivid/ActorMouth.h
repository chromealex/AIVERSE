#pragma once
#include "HumanAppearance.h"
#include "HumanMaterials.h"
#include "Face.h"
#include "FaceWeather.h"
#include "engine/render/Animation.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <span>

namespace nemi::vivid {

// Generated VividActors share this inner lip UV seam. Capture its local
// separations before upload releases the CPU morph data. Skinning moves both
// lips with the head, while the jaw and expression channels deform the seam.
class ActorMouth {
    struct Gap {
        float rest=0;
        std::array<float,render::kMaxMorphTargets> delta{};
    };
    std::array<Gap,3> gaps_{};
    int skin_=-1,node_=-1, count_=0, teeth_=-1, tongue_=-1;
    bool portrait_=false;
    uint64_t revision_=0;
    std::vector<render::Material> materials_;
    FaceRunoff runoff_;

    bool sample(const render::Model& model,const render::Primitive& p) {
        if(p.morphTargets<=0 || p.morphTargets>render::kMaxMorphTargets ||
           size_t(p.firstVertex)+p.vertexCount>model.vertices.size() ||
           p.morphDeltas.size()!=size_t(p.morphTargets)*p.vertexCount*6)return false;
        constexpr render::float2 seam[]={{.90502f,.51683f},{.91372f,.51685f},
                                        {.90530f,.52300f},{.91322f,.52347f},
                                        {.905237f,.510648f},{.913127f,.510219f}};
        std::array<unsigned,6> vertices{};
        for(size_t k=0;k<vertices.size();++k) {
            float best=0.00012f*0.00012f;
            bool found=false;
            for(unsigned i=0;i<p.vertexCount;++i) {
                const auto uv=model.vertices[p.firstVertex+i].uv;
                const float u=uv.x-seam[k].x,v=uv.y-seam[k].y;
                const float d=u*u+v*v;
                if(d<best){vertices[k]=i;best=d;found=true;}
            }
            if(!found)return false;
        }
        count_=p.morphTargets;
        for(size_t i=0;i<gaps_.size();++i) {
            const unsigned top=vertices[i*2],bottom=vertices[i*2+1];
            auto& gap=gaps_[i];
            gap.rest=model.vertices[p.firstVertex+top].pos.y-model.vertices[p.firstVertex+bottom].pos.y;
            for(int j=0;j<count_;++j) {
                const auto* y=p.morphDeltas.data()+size_t(j)*p.vertexCount*6+1;
                gap.delta[j]=y[6*top]-y[6*bottom];
            }
        }
        return true;
    }
public:
    void bind(const render::Model& model,int portraitNode=-1) {
        *this=ActorMouth{};
        int skin=model.findMaterial("Skin");
        if(skin<0)skin=model.findMaterial("VIVID_AGE_Skin");
        if(skin<0)skin=model.findMaterial("VIVID_TRANSFER_Skin");
        if(skin>=0 && std::any_of(model.meshes.begin(),model.meshes.end(),
            [](const auto& mesh){return mesh.name=="VividHead";}))skin_=skin;
        if(skin<0 || model.findMaterial("Teeth")<0 || model.findMaterial("Tongue")<0)return;
        // Rigid portraits use the same normalized hinge channel on
        // skin and oral parts. Its incisor travel is about 18 mm.
        // The channel is projected only on the private render copy.
        if(portraitNode>=0 && size_t(portraitNode)<model.nodes.size() &&
           model.findMaterial("VIVID_OralCavity")>=0){
            portrait_=true;
            node_=portraitNode;
            count_=3;
            for(auto& gap:gaps_)gap.delta[2]=.018f;
            return;
        }
        for(size_t n=0;n<model.nodes.size();++n) {
            const int index=model.nodes[n].mesh;
            if(index<0 || size_t(index)>=model.meshes.size())continue;
            const auto& mesh=model.meshes[index];
            if(mesh.name!="VividHead")continue;
            for(const auto& p:mesh.primitives)
                if(p.material==skin && sample(model,p)){node_=int(n);return;}
        }
    }

    // Metres in the authored actor space. Use the middle and both flanks,
    // clipping intersections independently before averaging.
    float opening(std::span<const render::NodePose> pose) const {
        // Renderer3D may omit the zero pose when all controls rest.
        if(portrait_ && pose.empty())return 0;
        if(node_<0 || size_t(node_)>=pose.size())return -1;
        float sum=0;
        for(const auto& gap:gaps_) {
            float distance=gap.rest;
            for(int j=0;j<count_;++j)distance+=gap.delta[j]*pose[node_].w[j];
            if(!std::isfinite(distance))return -1;
            sum+=std::max(0.f,distance);
        }
        return sum/3;
    }

    // One instance per preview. The renderer borrows this vector until flush.
    const std::vector<render::Material>* overrideFor(const render::Model& model,
            std::span<const render::NodePose> pose,const HumanAppearance& look,const FaceFrame* expression=nullptr,
            double seconds=0,const FaceWeather* sampled=nullptr,const render::float2* blanch=nullptr,
            std::vector<FaceDeparture>* releases=nullptr) {
        const float gap=opening(pose);
        const bool folds=expression && skin_>=0 && size_t(skin_)<model.materials.size() &&
            std::any_of(expression->values.begin(),expression->values.end(),[](float x){return x>0;});
        bool surface=false;
        render::float3 coordinates{};
#if NEMI_VIVID_AGE
        if(skin_>=0 && size_t(skin_)<model.materials.size() &&
           model.materials[skin_].shading==render::ShadingModel::Skin) {
            const float wet=model.materials[skin_].humanProfile.y;
            const float frost=sampled?sampled->frost:look.get("portrait.frost");
            const auto row=model.materials[skin_].fixedLight;
            const render::float3 authored{row.x,row.y,row.z};
            coordinates=(blanch?faceContactRow(authored,*blanch,wet):authored);
            if(!sampled)advanceFaceRunoff(runoff_,wet,frost,look.get("portrait.wind"),seconds,look.get("portrait.age"),releases);
            if(wet>.06f) {
                const auto beads=faceBeadCoordinates(sampled?sampled->runoff:runoff_,wet,frost,
                    model.materials[skin_].name=="VIVID_TRANSFER_Skin");
                surface=beads.x>0 || beads.y>0 || beads.z>0;
                coordinates=coordinates+beads;
            }
            surface|=blanch!=nullptr;
        }
#else
        (void)seconds;(void)sampled;(void)blanch;(void)releases;
#endif
        if(gap<0 && !folds && !surface)return nullptr;
        if(revision_!=model.materialRevision || materials_.size()!=model.materials.size()) {
            materials_=model.materials;
            revision_=model.materialRevision;
            teeth_=model.findMaterial("Teeth");
            tongue_=model.findMaterial("Tongue");
        }
        const float t=std::clamp(gap/(portrait_?.009f:.016f),0.f,1.f);
        const float exposure=t*t*(3-2*t);
        bool active=false;
        // Combine both overrides in one per-actor material vector until flush.
        if(skin_>=0 && size_t(skin_)<materials_.size()) {
            auto& skin=materials_[skin_];
            skin.eyeOptics=model.materials[skin_].eyeOptics;
            if(folds)active=applyExpressionSkin(skin,*expression);
            skin.fixedLight=model.materials[skin_].fixedLight;
            if(surface){
                skin.fixedLight={coordinates.x,coordinates.y,coordinates.z,skin.fixedLight.w};
                active=true;
            }
        }
        if(gap<0)return active?&materials_:nullptr;
        for(const int slot:{teeth_,tongue_}) {
            if(slot<0)continue;
            auto& dst=materials_[slot];
            dst.baseColor=model.materials[slot].baseColor;
            const auto role=look.materials.find(dst.name);
            if(role==look.materials.end() || role->second!=(slot==teeth_?"teeth":"oral"))continue;
            const float light=portrait_
                ? (slot==teeth_?.025f+.975f*exposure:.045f+.705f*exposure)
                : (slot==teeth_?.36f+.64f*exposure:.24f+.51f*exposure);
            dst.baseColor.x*=light;
            dst.baseColor.y*=light;
            dst.baseColor.z*=light;
            active=true;
        }
        return active?&materials_:nullptr;
    }
};
}

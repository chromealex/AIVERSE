#pragma once
#include "HumanGroom.h"
#include "HumanPortraitGaze.h"

namespace nemi::vivid {
// Rigid portrait preview only. Authored clips and skinned bundles stay
// with ActorHair. The original CPU mesh retains all identity/age deltas.
class HumanPortraitHair {
    HumanGroomRuntime guides_;
    int node_=-1;
    double remainder_=0;
    float bend_=0;
    render::Pose overlay_;

    static bool ribbon(const render::Model& m,const render::Primitive& p) {
        if(p.material<0 || size_t(p.material)>=m.materials.size())return false;
        const auto& name=m.materials[p.material].name;
        return name=="VIVID_AGE_Chestnut" || name=="VIVID_AGE_Ash";
    }

    // One-time authoring projection. The renderer evaluates the four
    // resident morph fields in both the colour and shadow passes.
    // SIMD: exempt — variable-length paired ribbons, sequential centreline.
    static void project(const render::Model& m,render::Primitive& p,
                        const std::array<int,4>& slots,const std::array<float,4>& weights) {
        using namespace render;
        const size_t count=p.vertexCount;
        std::vector<float> fields(4*6*count);
        const auto* v=m.vertices.data()+p.firstVertex;
        for(size_t root=0;root<count;) {
            size_t end=root+2;
            while(end<count && v[end].uv.x>0)end+=2;
            const size_t stations=(end-root)/2;
            // The exporter reserves 3/5 segments for scalp, 4/6 for
            // brows, 1/2/7 for facial hair and 8 for eyelashes.
            if((stations==4 || stations==6) && v[root].uv.x==0 && v[end-2].uv.x==1) {
                for(size_t age=0;age<4;++age) {
                    float3 previous{},offset{};
                    for(size_t i=root;i<end;i+=2) {
                        auto point=(v[i].pos+v[i+1].pos)*.5f;
                        for(size_t j=0;j<4;++j)if(slots[j]>=0) {
                            const auto* d=p.morphDeltas.data()+6*(size_t(slots[j])*count+i);
                            point+=float3{d[0]+d[6],d[1]+d[7],d[2]+d[8]}*
                                   (.5f*((j==age?1.f:0.f)-weights[j]));
                        }
                        if(i!=root) {
                            const auto segment=point-previous;
                            const float len=length(segment);
                            if(len>1e-7f) {
                                const auto axis=segment*(1.f/len);
                                // First-order, length-preserving bend. Rigid
                                // pairs retain their width, roots stay pinned.
                                const float t=.5f*(v[i-2].uv.x+v[i].uv.x);
                                offset+=(float3{1,0,0}-axis*axis.x)*(len*t*.48f);
                            }
                            for(size_t k=i;k<i+2;++k) {
                                auto* d=fields.data()+6*(age*count+k);
                                d[0]=offset.x;d[1]=offset.y;d[2]=offset.z;
                            }
                        }
                        previous=point;
                    }
                }
            }
            root=end;
        }
        p.morphDeltas.swap(fields);
        p.morphTargets=4;
    }
public:
    // Catalog ribbons share the face node. Split the tagged primitives
    // before copying the pristine mesh, preserving node and vertex indices.
    static void separate(render::Model& m) {
        if(!m.clips.empty() || !m.skins.empty() || m.findNode("Groom")>=0 ||
           m.findMaterial("VIVID_TRANSFER_Skin")<0)return;
        for(size_t i=0;i<m.nodes.size();++i) {
            const int index=m.nodes[i].mesh;
            if(index<0 || size_t(index)>=m.meshes.size())continue;
            auto& mesh=m.meshes[index];
            if(mesh.name!="VividHead" || !mesh.lods.empty() || mesh.primitives.empty() ||
               mesh.primitives.front().material!=m.findMaterial("VIVID_TRANSFER_Skin"))continue;
            if(std::any_of(mesh.primitives.begin(),mesh.primitives.end(),
                           [](const auto& p){return p.morphAliasMesh>=0;}))return;
            render::MeshDef child;
            child.name=mesh.name;
            child.morphTargetNames=mesh.morphTargetNames;
            child.weights=mesh.weights;
            auto& parts=mesh.primitives;
            for(auto it=parts.begin();it!=parts.end();) {
                if(!ribbon(m,*it)){++it;continue;}
                child.primitives.push_back(std::move(*it));
                it=parts.erase(it);
            }
            if(child.primitives.empty())return;
            render::Node node;
            node.name="Groom";node.mesh=int(m.meshes.size());node.parent=int(i);
            m.meshes.push_back(std::move(child));
            m.nodes.push_back(std::move(node));
            m.finalize();
            return;
        }
    }

    // Call once after shaping, before GPU upload, never on the source.
    bool bind(render::Model& m,const HumanPortraitBlink& lids) {
        *this=HumanPortraitHair{};
        const int node=m.findNode("Groom");
        if(!lids.available() || node<0 || !m.clips.empty() || !m.skins.empty() ||
           !isPortraitGroom(m,node) || m.morphTex.valid())return false;
        auto& mesh=m.meshes[m.nodes[node].mesh];
        auto& names=mesh.morphTargetNames;
        const bool catalog=m.findMaterial("VIVID_TRANSFER_Skin")>=0;
        std::array<int,4> slots{};
        constexpr int ages[]={8,24,58,90};
        for(size_t i=0;i<4;++i) {
            const auto key=(catalog?"VIVID_TRANSFER_":"VIVID_AGE_")+std::to_string(ages[i]);
            const auto it=std::find(names.begin(),names.end(),key);
            slots[i]=it==names.end()?-1:int(it-names.begin());
            if((slots[i]<0)!=(ages[i]==(catalog?24:58)))return false;
        }
        for(const auto& p:mesh.primitives)
            if(!ribbon(m,p) || p.vertexCount%2 || size_t(p.firstVertex)+p.vertexCount>m.vertices.size() ||
               size_t(p.morphTargets)!=names.size() || p.morphDeltas.size()!=names.size()*6*p.vertexCount)
                return false;
        auto weights=lids.ageWeights();
        for(auto& p:mesh.primitives)project(m,p,slots,weights);
        names={"Wind8","Wind24","Wind58","Wind90"};
        mesh.weights.assign(4,0.f);
        std::fill_n(m.nodes[node].weights,render::kMaxMorphTargets,0.f);
        node_=node;
        render::bindPose(m,overlay_);
        return true;
    }

    bool available() const {return node_>=0;}
    float bend() const {return bend_;}
    // One representative short lock supplies a signed response to the
    // four age fields. Presentation only, fixed 120 Hz, no gameplay writes.
    bool step(float wind,float wet,float frost,double dt) {
        if(!available())return true;
        if(!std::isfinite(wind) || !std::isfinite(wet) || !std::isfinite(frost) ||
           !std::isfinite(dt) || dt<0)return false;
        if(wind==0) {
            if(!guides_.guides().empty())guides_=HumanGroomRuntime{};
            remainder_=0;bend_=0;
            return true;
        }
        constexpr render::float3 rest[]={{},{0,-.005f,0},{0,-.010f,0},{0,-.015f,0}};
        const float mobility=(1-.55f*std::clamp(wet,0.f,1.f))*(1-std::clamp(frost,0.f,1.f));
        remainder_+=std::min(dt,.1)*120;
        while(remainder_>=1) {
            remainder_-=1;
            if(!guides_.stepAttached(1.f/120,rest,4,{}, {std::clamp(wind,-35.f,35.f),0,0}))return false;
        }
        if(!guides_.guides().empty())
            bend_=std::clamp(guides_.guides()[0].position.back().x/.015f,-1.f,1.f)*mobility;
        return true;
    }
    void apply(render::Pose& pose,const HumanPortraitBlink& lids) const {
        if(!available() || size_t(node_)>=pose.size())return;
        auto w=lids.ageWeights();
        for(size_t i=0;i<4;++i)pose[node_].w[i]=w[i]*bend_;
    }
    const render::Pose* overlay(const render::Pose* pose,const HumanPortraitBlink& lids) {
        if(!available() || bend_==0)return pose;
        if(pose)overlay_=*pose;
        else for(auto& node:overlay_)std::fill_n(node.w,render::kMaxMorphTargets,0.f);
        apply(overlay_,lids);
        return &overlay_;
    }
};
} // namespace nemi::vivid

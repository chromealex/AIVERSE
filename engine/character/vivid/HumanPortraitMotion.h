#pragma once
#include "Face.h"
#include "HumanPortraitGaze.h"

namespace nemi::vivid {
// Rigid portrait preview. Only the GPU copy trades three CPU-resolved
// identity/age channels for signed movement. Authored rigs retain ownership.
class HumanPortraitMotion {
    using V=render::float3;
    using Fields=std::array<V,3>;
    int node_=-1;
    render::Pose overlay_;

    static float ramp(float a,float b,float x) {
        const float t=std::clamp((x-a)/(b-a),0.f,1.f);
        return t*t*(3-2*t);
    }

    // Nobody fizik/kas.ts AU12, 6, 1 and 2 landmark excursions (mm).
    // Project the muscle pulls onto the surface around the fitted lip seam
    // and orbital rim. These are endpoint shapes, not a tissue simulation.
    struct Fit {
        float mouth=-70,corner=25;
        static V hingeTravel(V p) {
            // ceneMat in eye-relative coordinates. The AU26 hinge opens
            // 11 degrees and translates 14 mm per 34 degrees at 37 degrees.
            constexpr float sn=.190809f,cs=.981627f,travel=14.f*11/34;
            const V hinge{0,-18,-65};
            const auto q=p-hinge;
            return V{0,(cs-1)*q.y-sn*q.z-travel*.601815f,
                          sn*q.y+(cs-1)*q.z+travel*.798636f};
        }
        Fields sample(V p,float lip=-1) const {
            const float x=std::abs(p.x),s=p.x<0?-1.f:1.f,y=p.y,z=p.z;
            if(x>78 || y>77 || y< -153 || z< -42)return {};
            const float front=ramp(-42,-4,z)*(1-ramp(53,78,x));
            const auto bell=[](float a,float b){
                const float t=std::max(0.f,1.f-a*a-b*b);
                return t*t*t;
            };
            const float side=ramp(0,16,x);
            const float pull=front*side*bell((x-corner)/32,(y-mouth-2)/32);
            const float cheek=front*side*bell((x-39)/38,(y+31)/32)*ramp(5,17,-y);
            // The orbicularis carries the commissure pull through the
            // middle of both lips. Share their vertical travel at the seam.
            const float lipBody=front*bell(x/(corner*1.35f),(y-mouth)/23);
            const V smile=V{s*10,11,-6}*pull+V{-s*2,5,2}*cheek+
                          V{p.x*.22f,4.2f,-1.2f}*lipBody;
            const float outer=ramp(15,46,x);
            const float forehead=front*ramp(6,23,y)*(1-ramp(30,77,y))*(1-ramp(43,64,x));
            const V brow=V{s*(.5f+outer)*side,8+outer,0}*forehead;

            float lower=ramp(-12,15,mouth-y);
            if(lip>=0)lower+=(lip-lower)*(1-ramp(12,corner,x))*(1-ramp(9,24,std::abs(y-mouth)));
            lower*=front*(1-ramp(109,153,-y));
            return {smile,brow,hingeTravel(p)*lower};
        }
    };

    static void store(render::Primitive& p,size_t i,size_t k,V d,V dn={}) {
        auto* out=p.morphDeltas.data()+6*(k*p.vertexCount+i);
        out[0]=d.x*.001f;out[1]=d.y*.001f;out[2]=d.z*.001f;
        out[3]=dn.x;out[4]=dn.y;out[5]=dn.z;
    }

    // Split runs without reindexing. Scalp keeps its four age-dependent
    // wind channels. Brows and beard use the first three head weights.
    // SIMD: exempt — variable-length paired ribbons and ordered indices.
    static bool split(render::Model& m,render::MeshDef& head,int groom,const Fit& fit) {
        auto& parts=m.meshes[m.nodes[groom].mesh].primitives;
        std::vector<render::Primitive> scalp,face;
        for(const auto& src:parts) {
            if(src.morphTargets!=4 || src.vertexCount%2 || src.morphDeltas.size()!=24ull*src.vertexCount ||
               src.morphAliasMesh>=0 || !src.jointPalette.empty() ||
               size_t(src.firstIndex)+src.indexCount>m.indices.size() ||
               size_t(src.firstVertex)+src.vertexCount>m.vertices.size())return false;
            const auto* v=m.vertices.data()+src.firstVertex;
            size_t index=0;
            for(size_t begin=0;begin<src.vertexCount;){
                size_t end=begin,first=index;
                bool hair=false;
                do {
                    size_t next=end+2;
                    while(next<src.vertexCount && v[next].uv.x>0)next+=2;
                    if(next>src.vertexCount || v[end].uv.x!=0 || v[next-2].uv.x!=1)return false;
                    const size_t n=(next-end)/2;
                    const bool wind=n==4 || n==6;
                    if(end!=begin && wind!=hair)break;
                    hair=wind;
                    index+=6*(n-1);
                    end=next;
                }while(end<src.vertexCount);
                if(index>src.indexCount || scalp.size()+face.size()>=64)return false;
                render::Primitive part;
                part.material=src.material;
                part.firstVertex=src.firstVertex+begin;part.vertexCount=end-begin;
                part.firstIndex=src.firstIndex+first;part.indexCount=index-first;
                part.boundsMin=src.boundsMin;part.boundsMax=src.boundsMax;
                for(size_t j=first;j<index;++j)
                    if(m.indices[src.firstIndex+j]-part.firstVertex>=part.vertexCount)return false;
                part.morphTargets=hair?4:3;
                part.morphDeltas.resize(6ull*part.vertexCount*part.morphTargets);
                if(hair) {
                    for(size_t k=0;k<4;++k)
                        std::copy_n(src.morphDeltas.data()+6*(k*src.vertexCount+begin),
                                    6*part.vertexCount,part.morphDeltas.data()+6*k*part.vertexCount);
                    scalp.push_back(std::move(part));
                }else{
                    Fields delta{};
                    for(size_t i=begin;i<end;i+=2){
                        if(v[i].uv.x==0)delta=fit.sample((v[i].pos+v[i+1].pos)*500.f);
                        for(size_t k=0;k<3;++k)for(size_t j=0;j<2;++j)
                            store(part,i-begin+j,k,delta[k]);
                    }
                    face.push_back(std::move(part));
                }
                begin=end;
            }
            if(index!=src.indexCount)return false;
        }
        if(scalp.empty())return false;
        parts=std::move(scalp);
        for(auto& p:face)head.primitives.push_back(std::move(p));
        return true;
    }
public:
    bool available()const{return node_>=0;}
    int node()const{return node_;}
    bool bind(render::Model& m,const HumanPortraitBlink& lids) {
        using namespace render;
        *this={};
        if(!lids.available() || !m.clips.empty() || !m.skins.empty() || m.morphTex.valid())return false;
        const int groom=m.findNode("Groom");
        if(groom<0 || !isPortraitGroom(m,groom))return false;
        const int node=m.nodes[groom].parent;
        if(m.meshes[m.nodes[groom].mesh].morphTargetNames!=
           std::vector<std::string>{"Wind8","Wind24","Wind58","Wind90"})return false;
        auto& head=m.meshes[m.nodes[node].mesh];
        auto& names=head.morphTargetNames;
        auto& parts=head.primitives;
        const bool catalog=m.findMaterial("VIVID_TRANSFER_Skin")>=0;
        if(!head.lods.empty() || parts.empty() || names.size()<7 ||
           parts.front().material!=m.findMaterial(catalog?"VIVID_TRANSFER_Skin":"VIVID_AGE_Skin"))return false;
        for(size_t k=0;k<3;++k)
            if(!names[k].starts_with(catalog?"VIVID_ID_":"VIVID_AGE_") || m.nodes[node].weights[k]!=0)return false;
        for(const auto& p:parts)
            if(p.morphAliasMesh>=0 || p.morphTargets<3 || size_t(p.firstVertex)+p.vertexCount>m.vertices.size() ||
               p.morphDeltas.size()!=size_t(p.morphTargets)*6*p.vertexCount)return false;

        const auto& skin=parts.front();
        float best=1;
        Fit fit;
        for(size_t i=0;i<skin.vertexCount;++i){
            const auto& v=m.vertices[skin.firstVertex+i];
            const float u=catalog?v.uv.x:1.0199f-.27f*v.uv.y;
            const float side=catalog?v.uv.y-.51684f:.195f-.39f*v.uv.x;
            const float d=std::abs(u-(catalog?.909f:.8876f))+std::abs(side);
            if(d<best){best=d;fit.mouth=v.pos.y*1000;}
        }
        if(best>.008f || !(fit.mouth< -40 && fit.mouth> -100))return false;
        fit.corner=std::clamp(-fit.mouth*.37f,19.f,31.f);
        const size_t count=parts.size();
        if(!split(m,head,groom,fit))return false;
        for(size_t j=0;j<count;++j) {
            auto& p=parts[j];
            std::fill_n(p.morphDeltas.begin(),18ull*p.vertexCount,0.f);
            if(j){
                // The oral exporter retains Nobody's per-vertex jaw
                // influence in TEXCOORD_0.x, including the tongue root.
                if(p.material<0 || size_t(p.material)>=m.materials.size() ||
                   m.findMaterial("VIVID_OralCavity")<0)continue;
                const auto& name=m.materials[p.material].name;
                if(name!="Teeth" && name!="Tongue" && name!="VIVID_Gums" &&
                   name!="VIVID_OralCavity")continue;
                // SIMD: exempt — one-time bake into the render copy.
                for(size_t i=0;i<p.vertexCount;++i){
                    const auto& v=m.vertices[p.firstVertex+i];
                    const float weight=std::clamp(v.uv.x,0.f,1.f);
                    const auto d=Fit::hingeTravel(v.pos*1000);
                    const auto dn=Fit::hingeTravel(v.nrm)-Fit::hingeTravel({});
                    store(p,i,2,d*weight,dn*weight);
                }
                continue;
            }
            // SIMD: exempt — sparse early outs around fitted muscle supports.
            // One-time authoring projection. First-order inverse transpose
            // of the displacement gradient turns the surface normal.
            for(size_t i=0;i<p.vertexCount;++i){
                const auto& v=m.vertices[p.firstVertex+i];
                const auto pos=v.pos*1000.f;
                const float u=catalog?v.uv.x:1.0199f-.27f*v.uv.y;
                const float lip=catalog?ramp(.907f,.911f,u):ramp(.889f,.892f,u);
                const auto d=fit.sample(pos,lip);
                if(dot(d[0],d[0])+dot(d[1],d[1])+dot(d[2],d[2])==0)continue;
                const auto dx=fit.sample(pos+V{.25f,0,0},lip);
                const auto dy=fit.sample(pos+V{0,.25f,0},lip);
                const auto dz=fit.sample(pos+V{0,0,.25f},lip);
                for(size_t k=0;k<3;++k){
                    const auto n=v.nrm;
                    const V g{dot(dx[k]-d[k],n),dot(dy[k]-d[k],n),dot(dz[k]-d[k],n)};
                    store(p,i,k,d[k],(n*dot(g,n)-g)*4);
                }
            }
        }
        names[0]="PortraitSmile";names[1]="PortraitBrow";names[2]="PortraitJaw";
        node_=node;
        bindPose(m,overlay_);
        return true;
    }

    bool apply(render::Pose& pose,const FaceFrame& f,const HumanPortraitBlink& lids,
               float moisture=0,bool animateLids=true) const {
        if(!available() || !lids.available() || size_t(node_)>=pose.size())return false;
        for(float x:f.values)if(!std::isfinite(x))return false;
        using C=Channel;
        const auto pair=[&](C a,C b){return .5f*(f.value(a)+f.value(b));};
        const float scale=1-.17f*lids.ageWeights()[0];
        auto* w=pose[node_].w;
        w[0]=scale*(.64f*pair(C::MouthSmileLeft,C::MouthSmileRight)
                   -.32f*pair(C::MouthFrownLeft,C::MouthFrownRight)
                   -.15f*pair(C::MouthPressLeft,C::MouthPressRight));
        w[1]=scale*(.25f*(f.value(C::BrowInnerUp)+pair(C::BrowOuterUpLeft,C::BrowOuterUpRight))
                   -.46f*pair(C::BrowDownLeft,C::BrowDownRight));
        w[2]=scale*.68f*f.value(C::JawOpen)*(1-f.value(C::MouthClose));
        // Nobody fizik/denetim.ts kisma and kapakIstek. Both lids
        // travel 2.4 mm at full squint (goz/kapak_oynat.ts). Project
        // that span onto a nominal 10 mm aperture. Limit AU5 lift
        // to 1.6 mm since only the closing shape is measured.
        const float squint=std::clamp(.5f*pair(C::CheekSquintLeft,C::CheekSquintRight)
                                    +.8f*pair(C::EyeSquintLeft,C::EyeSquintRight)
                                    +.15f*pair(C::MouthSmileLeft,C::MouthSmileRight),0.f,1.f);
        const float lift=std::clamp(pair(C::EyeWideLeft,C::EyeWideRight),0.f,1.f);
        const bool changed=animateLids && lids.express(pose,.48f*squint-.16f*lift,moisture);
        return changed || w[0]!=0 || w[1]!=0 || w[2]!=0;
    }
    const render::Pose* overlay(const render::Pose* source,const FaceFrame& f,const HumanPortraitBlink& lids,float moisture=0) {
        if(!available())return source;
        if(source)overlay_=*source;
        else for(auto& n:overlay_)std::fill_n(n.w,render::kMaxMorphTargets,0.f);
        return apply(overlay_,f,lids,moisture)?&overlay_:source;
    }
};
} // namespace nemi::vivid

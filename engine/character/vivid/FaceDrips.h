#pragma once
#include "FaceWeather.h"
#include "engine/render/Model.h"
#include <optional>
#include <span>

namespace nemi::vivid {
// GPU-TWIN / SIMD: exempt. Bind a short UV strip once during authoring
// and sample one triangle per cosmetic release. No particle integration.
class FaceDrips {
    struct Point {
        uint32_t index;
        render::float2 uv;
        render::float3 position,normal;
    };
    using Triangle=std::array<Point,3>;
    std::vector<Triangle> strip_;
    float u_=0;
public:
    // Only the two metre-scale, eye-centred portrait layouts are registered.
    // Bind before upload and update with the current CPU pose after edits.
    bool bind(const render::Model& model) {
        strip_.clear();
        const int measured=model.findMaterial("VIVID_AGE_Skin");
        const int skin=measured>=0?measured:model.findMaterial("VIVID_TRANSFER_Skin");
        if(skin<0)return false;
        u_=jawTrackU(measured<0);
        for(const auto& mesh:model.meshes)if(mesh.name=="VividHead")
            for(const auto& p:mesh.primitives)if(p.material==skin) {
                const size_t end=size_t(p.firstIndex)+p.indexCount;
                if(end>model.indices.size() || p.indexCount%3){strip_.clear();return false;}
                for(size_t k=p.firstIndex;k<end;k+=3){
                    Triangle row;
                    float lo=1,hi=0,left=1,right=0;
                    for(int i=0;i<3;++i){
                        const auto index=model.indices[k+i];
                        if(index>=model.vertices.size()){strip_.clear();return false;}
                        const auto& v=model.vertices[index];
                        auto uv=v.uv;
                        if(measured>=0)uv={.893f+(.47f-uv.y)*.27f,.51684f+(.5f-uv.x)*.39f};
                        row[i]={index,uv,v.pos,v.nrm};
                        lo=std::min(lo,uv.x);hi=std::max(hi,uv.x);
                        left=std::min(left,uv.y);right=std::max(right,uv.y);
                    }
                    if(lo<=u_ && hi>=u_ && left<.565f && right>.454f)strip_.push_back(row);
                }
            }
        return !strip_.empty();
    }
    void pose(std::span<const render::ModelVertex> vertices){
        for(auto& row:strip_)for(auto& point:row){
            if(point.index>=vertices.size())throw std::invalid_argument("Portrait drip mesh changed");
            point.position=vertices[point.index].pos;
            point.normal=vertices[point.index].nrm;
        }
    }
    std::optional<render::float3> origin(const FaceDeparture& drop)const {
        if(drop.lane<0 || drop.lane>=3 || !(std::abs(drop.drift)<=1 &&
           drop.radiusMm>0 && drop.radiusMm<=2))return {};
        const float v=jawTrackV(drop);
        for(const auto& row:strip_){
            const auto& [a,b,c]=row;
            const render::float2 x{b.uv.x-a.uv.x,b.uv.y-a.uv.y};
            const render::float2 y{c.uv.x-a.uv.x,c.uv.y-a.uv.y};
            const float det=x.x*y.y-x.y*y.x;
            if(std::abs(det)<1e-13f)continue;
            const float i=((u_-a.uv.x)*y.y-(v-a.uv.y)*y.x)/det;
            const float j=((v-a.uv.y)*x.x-(u_-a.uv.x)*x.y)/det;
            const float h=1-i-j;
            if(i<-.00001f || j<-.00001f || h<-.00001f)continue;
            const auto normal=a.normal*h+b.normal*i+c.normal*j;
            if(!(render::length(normal)>.01f))continue;
            return a.position*h+b.position*i+c.position*j+
                   render::normalize(normal)*(.001f*drop.radiusMm);
        }
        return {};
    }
};
}

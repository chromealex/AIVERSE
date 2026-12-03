#pragma once
#include "engine/render/Model.h"
#include <algorithm>
#include <array>
#include <stdexcept>

namespace aiverse::bench {
using namespace render;

// Opt-in paired static ribbon streams. Keep the uploaded buffers and lower
// shadow LOD intact. Only the visual mesh's draw ranges change with focus.
struct FocusRibbons {
    struct Range { uint32_t first, count; };
    struct Blade {
        Range low{}, high{};
        std::array<float3,6> spine{};
        int points=0;
    };
    struct Pick { float cost=1e9f; const Blade* blade=nullptr; const FocusRibbons* owner=nullptr; };
    using Picks=std::array<Pick,3>;
    std::vector<Blade> blades;
    std::array<const Blade*,3> current{};
    int count=0;
    int mesh=-1, coarse=-1;
    float focus=.5f, band=.37f;
    bool initialized=false;

    void load(const Model& m,const mat4& world,float centre,float width) {
        focus=centre;band=width;
        if(m.nodes.size()!=1 || m.nodes.front().mesh<0)
            throw std::runtime_error("Expected one static ribbon node");
        mesh=m.nodes.front().mesh;
        const auto& fine=m.meshes.at(mesh);
        coarse=fine.lods.at(0).mesh;
        const auto& simple=m.meshes.at(coarse);
        if(fine.primitives.size()!=1 || simple.primitives.size()!=1 ||
           fine.deformable || simple.deformable || !fine.materialBatches.empty() ||
           fine.primitives.front().material!=simple.primitives.front().material)
            throw std::runtime_error("Incompatible ribbon LOD pair");
        // Import remaps vertices in order of use. Read the original triangle
        // order, in which each blade starts at its unique (0,0) foot.
        auto ranges=[&](const Primitive& p){
            std::vector<Range> out;
            for(uint32_t i=0;i<p.indexCount;i+=3){
                const auto v=m.indices.at(p.firstIndex+i);
                const auto uv=m.vertices.at(v).uv;
                if(uv.x==0 && uv.y==0 && (out.empty() || v!=m.indices[p.firstIndex+out.back().first]))
                    out.push_back({i,0});
                if(out.empty())throw std::runtime_error("Missing ribbon foot");
                out.back().count+=3;
            }
            return out;
        };
        const auto& low=simple.primitives.front();
        const auto& high=fine.primitives.front();
        auto a=ranges(low), b=ranges(high);
        if(a.empty() || a.size()!=b.size())throw std::runtime_error("Ribbon count mismatch");
        std::vector<size_t> order;
        blades.resize(a.size());
        const auto transform=world*m.bindWorld.at(0);
        for(size_t i=0;i<a.size();++i){
            auto& blade=blades[i];blade.low=a[i];order.push_back(i);
            const auto n=a[i].count/3+2;
            if(n<5 || n>11 || n%2==0)throw std::runtime_error("Invalid ribbon strip");
            const auto base=m.indices[low.firstIndex+a[i].first];
            for(uint32_t k=0;k<n;k+=2){
                auto p=m.vertices.at(base+k).pos;
                if(k+1<n)p=(p+m.vertices.at(base+k+1).pos)*.5f;
                blade.spine[blade.points++]=transform.transformPoint(p);
            }
        }
        // refine_blade_fibres batches by strip length, preserving ties.
        std::stable_sort(order.begin(),order.end(),[&](size_t i,size_t j){return a[i].count<a[j].count;});
        for(size_t i=0;i<b.size();++i){
            auto& blade=blades[order[i]];blade.high=b[i];
            const auto tip=m.indices[high.firstIndex+b[i].first+b[i].count-1];
            if(length(transform.transformPoint(m.vertices.at(tip).pos)-blade.spine[blade.points-1])>1e-5f)
                throw std::runtime_error("Mismatched ribbon tips");
        }
    }

    void rank(const Camera3D& cam,Picks& best) const {
        if(blades.empty())return;
        const auto view=cam.view();
        const float slope=std::tan(cam.fovY*.5f);
        const auto eye=cam.eye();
        const float offset=(1-2*focus)*slope;
        if(cam.zNear>=.4f)return;
        for(const auto& blade:blades){
            auto delta=blade.spine[0]-eye;
            if(dot(delta,delta)>.64f)continue;
            auto a=view.transformPoint(blade.spine[0]);
            float cost=1e9f;
            for(int j=1;j<blade.points;++j){
                auto b=view.transformPoint(blade.spine[j]);
                // Closest approach of the whole segment to the focus ray.
                if(std::max(-a.z,-b.z)<cam.zNear || std::min(-a.z,-b.z)>.4f){a=b;continue;}
                float ay=a.y+offset*a.z, dx=b.x-a.x, dy=b.y+offset*b.z-ay;
                float t=std::clamp(-(a.x*dx+ay*dy)/(dx*dx+dy*dy+1e-15f),0.f,1.f);
                float z=-(a.z+t*(b.z-a.z)), x=a.x+t*dx, y=ay+t*dy;
                a=b;
                if(z<cam.zNear || z>.4f || std::abs(y)>band*z*slope || std::abs(x)>z*slope)continue;
                cost=std::min(cost,(x*x+y*y)/(z*z*slope*slope)+z*1.5f);
            }
            if(cost==1e9f)continue;
            if(std::find(current.begin(),current.end(),&blade)!=current.end())cost*=.78f;
            if(cost>=best.back().cost)continue;
            Pick pick{cost,&blade,this};
            for(auto& slot:best)if(pick.cost<slot.cost)std::swap(slot,pick);
        }
    }

    void apply(Model& m,const Picks& best) {
        if(blades.empty())return;
        std::array<const Blade*,3> selected{};
        count=0;
        for(const auto& p:best)if(p.owner==this)selected[count++]=p.blade;
        std::sort(selected.begin(),selected.begin()+count);
        if(initialized && current==selected)return;
        auto& parts=m.meshes[mesh].primitives;
        if(!initialized)original=parts.front();
        const auto& low=m.meshes[coarse].primitives.front();
        parts.clear();
        auto emit=[&](const Primitive& source,Range range){
            if(!range.count)return;
            parts.push_back(source);
            parts.back().firstIndex+=range.first;
            parts.back().indexCount=range.count;
        };
        uint32_t cursor=0;
        for(int i=0;i<count;++i){
            const auto* blade=selected[i];
            emit(low,{cursor,blade->low.first-cursor});
            emit(original,blade->high);
            cursor=blade->low.first+blade->low.count;
        }
        emit(low,{cursor,low.indexCount-cursor});
        current=selected;initialized=true;
        m.markGeometryChanged();
    }
    Primitive original;
};
}

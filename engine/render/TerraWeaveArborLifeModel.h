// TerraWeave Arbor life model: a tree that grows, ages and dies continuously.
//
// makeArborLifeKeys builds ONE render::Model topology (the usual three
// Arbor LOD tiers) from an ArborLifePlan and a vertex key for every given life
// state. All keys come from views of the same plan, so their vertex and index
// layouts are identical (buildArborGrowthMesh); between two keys every vertex
// (position, normal, tangent, uv and colour tint) is interpolated linearly, so
// a slider or playback at any speed moves the tree continuously, with no
// switching between differently branched meshes. ArborLifeResident uploads the
// model once with a dedicated Dynamic vertex buffer and rewrites it only when
// the shown age changes (Device::updateBuffer; versioned on Vulkan/Metal).
//
// Presentation only, render-owner thread for GPU calls; key generation is
// pure CPU and deterministic for (plan, settings, states).
#pragma once
#include "engine/render/TerraWeaveModelAdapter.h"
#include "engine/world/TerraWeaveArborLife.h"
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <vector>

namespace aiverse::terraweave {

// Packed key vertex (32 bytes instead of the 60-byte ModelVertex): exact
// position, uv and tint; normal and tangent as signed 8-bit directions.
struct ArborLifeKeyVertex {
    float px=0,py=0,pz=0;
    int8_t n[4]={0,127,0,0};
    int8_t t[4]={127,0,0,127}; // xyz tangent, w handedness sign
    float u=0,v=0;
    uint32_t color=0xffffffffu;
};
static_assert(sizeof(ArborLifeKeyVertex)==32);

struct ArborLifeKeys {
    std::unique_ptr<render::Model> model;            // topology, materials, union bounds
    std::vector<float> ages;                          // ascending, host units (ticks)
    std::vector<ArborLifeState> states;
    std::vector<std::vector<ArborLifeKeyVertex>> keys; // one full vertex array per age
    size_t vertexCount()const{return keys.empty()?0:keys.front().size();}
    size_t keyBytes()const{return keys.size()*vertexCount()*sizeof(ArborLifeKeyVertex);}
};

namespace arbor_life_model_detail {
inline void sanitize(std::vector<render::ModelVertex>& vertices) {
    for(auto& v:vertices) {
        const auto finite=[](render::float3 a){return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);};
        if(!finite(v.nrm)||(v.nrm.x==0&&v.nrm.y==0&&v.nrm.z==0))v.nrm={0,1,0};
        if(!std::isfinite(v.tangent.x)||!std::isfinite(v.tangent.y)||!std::isfinite(v.tangent.z)||!std::isfinite(v.tangent.w))
            v.tangent={1,0,0,1};
        if(!finite(v.pos))throw std::logic_error("TerraWeave Arbor life: nonfinite vertex");
    }
}
inline render::float3 normalized(render::float3 v,render::float3 fallback) {
    const float l=std::sqrt(v.x*v.x+v.y*v.y+v.z*v.z);
    return l>1e-8f?render::float3{v.x/l,v.y/l,v.z/l}:fallback;
}
inline int8_t snorm(float x){return int8_t(std::lround(std::clamp(x,-1.f,1.f)*127.f));}
inline std::vector<ArborLifeKeyVertex> pack(const std::vector<render::ModelVertex>& in) {
    std::vector<ArborLifeKeyVertex> out(in.size());
    for(size_t i=0;i<in.size();++i) {
        const auto& v=in[i];auto& o=out[i];
        o.px=v.pos.x;o.py=v.pos.y;o.pz=v.pos.z;
        o.n[0]=snorm(v.nrm.x);o.n[1]=snorm(v.nrm.y);o.n[2]=snorm(v.nrm.z);
        o.t[0]=snorm(v.tangent.x);o.t[1]=snorm(v.tangent.y);o.t[2]=snorm(v.tangent.z);o.t[3]=v.tangent.w<0?-127:127;
        o.u=v.uv.x;o.v=v.uv.y;o.color=v.color;
    }
    return out;
}
inline uint32_t lerpRgba(uint32_t a,uint32_t b,float f) {
    uint32_t out=0;
    for(int c=0;c<4;++c) {
        const float x=float((a>>(8*c))&255u),y=float((b>>(8*c))&255u);
        out|=uint32_t(std::clamp(x+(y-x)*f+.5f,0.f,255.f))<<(8*c);
    }
    return out;
}
} // namespace arbor_life_model_detail

inline void blendArborLifeKeys(const ArborLifeKeys& keys,float age,std::vector<render::ModelVertex>& out);

// One key: the three LOD tiers of a growth view, metres, scaled by the state's size.
inline std::unique_ptr<render::Model> makeArborLifeKeyModel(const ArborLifePlan& plan,
        const ArborMeshSettings& meshSettings,const ArborLifeState& state) {
    const auto view=arborGrowthView(plan,state);
    auto model=std::make_unique<render::Model>();
    model->path="terraweave/arbor-life/"+std::to_string(plan.reference.speciesId)+"/"+std::to_string(plan.reference.seed);
    model->batching.independentShadowLod=true;
    model->batching.autoLod=false;
    model->batching.allowGeometryPool=false; // dynamic vertices own their GPU VB
    arbor_model_detail::addArborMaterials(*model,meshSettings);
    const float scale=.01f*float(state.sizePermille)*.001f;
    for(TreeLOD tier:{TreeLOD::High,TreeLOD::Medium,TreeLOD::Low}) {
        const auto geometry=buildArborGrowthMesh(view,arbor_model_detail::arborTierSettings(meshSettings,tier));
        arbor_model_detail::appendArborTier(*model,geometry,tier,true,nullptr,scale);
    }
    arbor_model_detail::finishArborModel(*model,meshSettings);
    arbor_life_model_detail::sanitize(model->vertices);
    return model;
}

inline ArborLifeKeys makeArborLifeKeys(const ArborLifePlan& plan,const ArborMeshSettings& meshSettings,
        std::vector<float> ages,std::vector<ArborLifeState> states) {
    if(ages.size()<2||ages.size()!=states.size())throw std::invalid_argument("TerraWeave Arbor life keys");
    for(size_t i=1;i<ages.size();++i)if(!(ages[i]>ages[i-1]))throw std::invalid_argument("TerraWeave Arbor life key ages");
    ArborLifeKeys out;
    out.ages=std::move(ages);out.states=std::move(states);
    out.keys.reserve(out.ages.size());
    size_t largest=0;float largestSize=-1;
    for(size_t k=0;k<out.ages.size();++k) {
        auto model=makeArborLifeKeyModel(plan,meshSettings,out.states[k]);
        if(!out.model)out.model=std::move(model);
        else if(model->vertices.size()!=out.model->vertices.size()||model->indices!=out.model->indices)
            throw std::logic_error("TerraWeave Arbor life: key topology differs");
        out.keys.push_back(arbor_life_model_detail::pack(model?model->vertices:out.model->vertices));
        const float size=float(out.states[k].sizePermille)*(out.states[k].deadwoodPermille?0.f:1.f);
        if(size>largestSize){largestSize=size;largest=k;}
    }
    // Conservative culling/LOD bounds: the union over every key.
    auto& m=*out.model;
    std::vector<render::ModelVertex> largestKey;
    blendArborLifeKeys(out,out.ages[largest],largestKey);
    m.vertices=std::move(largestKey);
    m.finalize();
    for(auto& mesh:m.meshes) {
        for(auto& p:mesh.primitives) {
            for(const auto& key:out.keys)
                for(uint32_t i=0;i<p.indexCount;++i) {
                    const auto& k=key[m.indices[p.firstIndex+i]];const render::float3 v{k.px,k.py,k.pz};
                    p.boundsMin=render::min3(p.boundsMin,v);p.boundsMax=render::max3(p.boundsMax,v);
                }
            mesh.boundsMin=render::min3(mesh.boundsMin,p.boundsMin);mesh.boundsMax=render::max3(mesh.boundsMax,p.boundsMax);
            m.boundsMin=render::min3(m.boundsMin,p.boundsMin);m.boundsMax=render::max3(m.boundsMax,p.boundsMax);
        }
    }
    return out;
}

// Piecewise-linear key interpolation at `age` (clamped to the key range).
inline void blendArborLifeKeys(const ArborLifeKeys& keys,float age,std::vector<render::ModelVertex>& out) {
    using namespace arbor_life_model_detail;
    if(keys.keys.empty())throw std::invalid_argument("TerraWeave Arbor life: no keys");
    const auto& ages=keys.ages;
    const size_t hi=size_t(std::upper_bound(ages.begin(),ages.end(),age)-ages.begin());
    const size_t a0=hi==0?0:hi>=ages.size()?ages.size()-1:hi-1,a1=hi==0?0:hi>=ages.size()?a0:hi;
    const float f=a0==a1?0.f:std::clamp((age-ages[a0])/(ages[a1]-ages[a0]),0.f,1.f);
    const auto& a=keys.keys[a0];const auto& b=keys.keys[a1];
    out.resize(a.size());
    constexpr float s=1.f/127.f;
    for(size_t i=0;i<a.size();++i) {
        const auto& p=a[i];const auto& q=b[i];auto& v=out[i];
        v=render::ModelVertex{};
        v.pos={p.px+(q.px-p.px)*f,p.py+(q.py-p.py)*f,p.pz+(q.pz-p.pz)*f};
        const auto mixs=[&](int8_t x,int8_t y){return (float(x)+(float(y)-float(x))*f)*s;};
        v.nrm=normalized({mixs(p.n[0],q.n[0]),mixs(p.n[1],q.n[1]),mixs(p.n[2],q.n[2])},{0,1,0});
        const auto t=normalized({mixs(p.t[0],q.t[0]),mixs(p.t[1],q.t[1]),mixs(p.t[2],q.t[2])},{1,0,0});
        v.tangent={t.x,t.y,t.z,(f<.5f?p.t[3]:q.t[3])<0?-1.f:1.f};
        v.uv={p.u+(q.u-p.u)*f,p.v+(q.v-p.v)*f};
        v.color=f==0?p.color:lerpRgba(p.color,q.color,f);
    }
}

// The GPU side: one upload, then in-place vertex rewrites on age changes.
struct ArborLifeResident {
    render::Model* model=nullptr;
    std::vector<render::ModelVertex> scratch;
    float shownAge=-1e30f;
    size_t uploads=0;

    // Uploads keys.model (materials may be replaced by the host beforehand).
    void upload(gfx::Device& device,ArborLifeKeys& keys,float age) {
        model=keys.model.get();
        if(!model)throw std::invalid_argument("TerraWeave Arbor life: no model");
        model->batching.allowGeometryPool=false;
        model->batching.mergeRigid=false;
        blendArborLifeKeys(keys,age,scratch);
        model->vertices=scratch;
        if(!render::uploadModel(device,*model,true))
            throw std::runtime_error("TerraWeave Arbor life: upload failed: "+device.lastError());
        for(const auto& mesh:model->meshes)
            if(!mesh.materialBatches.empty())throw std::logic_error("TerraWeave Arbor life: material batches remap vertices");
        if(model->geometryPoolPage||model->gpuBaseVertex||model->vertices.size()!=keys.vertexCount())
            throw std::logic_error("TerraWeave Arbor life: vertex layout changed by upload");
        // A Dynamic, versioned VB: a rewrite never races a frame still in flight.
        gfx::BufferDesc vb;vb.type=gfx::BufferType::Vertex;vb.usage=gfx::Usage::Dynamic;
        vb.size=scratch.size()*sizeof(render::ModelVertex);vb.data=scratch.data();vb.label=model->path.c_str();
        vb.discardOnUpdate=true;
        const auto handle=device.createBuffer(vb);
        if(!handle.valid())throw std::runtime_error("TerraWeave Arbor life: dynamic vertex buffer");
        if(model->vb.valid())device.destroyBuffer(model->vb);
        model->vb=handle;
        model->vertices.clear();model->vertices.shrink_to_fit();
        shownAge=age;uploads=1;
    }
    // Returns true when the vertices were rewritten.
    bool update(gfx::Device& device,const ArborLifeKeys& keys,float age) {
        if(!model||age==shownAge)return false;
        blendArborLifeKeys(keys,age,scratch);
        device.updateBuffer(model->vb,scratch.data(),scratch.size()*sizeof(render::ModelVertex),0);
        model->markGeometryChanged();
        shownAge=age;++uploads;
        return true;
    }
};

} // namespace aiverse::terraweave

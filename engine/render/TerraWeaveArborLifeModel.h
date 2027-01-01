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

namespace nemi::terraweave {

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

// One key: the three LOD tiers of a growth view, metres, scaled by the state's size.
std::unique_ptr<render::Model> makeArborLifeKeyModel(const ArborLifePlan& plan,
        const ArborMeshSettings& meshSettings,const ArborLifeState& state);

ArborLifeKeys makeArborLifeKeys(const ArborLifePlan& plan,const ArborMeshSettings& meshSettings,
        std::vector<float> ages,std::vector<ArborLifeState> states);

// Piecewise-linear key interpolation at `age` (clamped to the key range); engine/fledge/tree_model.fdg.
void blendArborLifeKeys(const ArborLifeKeys& keys,float age,std::vector<render::ModelVertex>& out);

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

} // namespace nemi::terraweave

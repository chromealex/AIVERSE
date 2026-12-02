#pragma once
// Shared deterministic metric PBR scene from the passing Stage 18B1
// fixture. Test-only authoring; no new renderer or production geometry.
#include "engine/render/Model.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <utility>

namespace aiverse::render::macro_fixture {

inline void addQuad(Model& model,MeshDef& mesh,float left,float right,float bottom,float top,
             float z,int material){
    const uint32_t first=uint32_t(model.vertices.size());
    const std::array<float3,4> positions{{{left,bottom,z},{right,bottom,z},
                                          {left,top,z},{right,top,z}}};
    const std::array<float2,4> uvs{{{0,0},{1,0},{0,1},{1,1}}};
    for(size_t i=0;i<positions.size();++i){
        ModelVertex v{};v.pos=positions[i];v.nrm={0,0,1};v.uv=uvs[i];
        v.tangent={1,0,0,1};model.vertices.push_back(v);
    }
    Primitive p;
    p.material=material;p.firstVertex=first;p.vertexCount=4;
    p.firstIndex=uint32_t(model.indices.size());p.indexCount=6;
    p.boundsMin={left,bottom,z};p.boundsMax={right,top,z};
    model.indices.insert(model.indices.end(),{first,first+1,first+2,first+1,first+3,first+2});
    mesh.primitives.push_back(std::move(p));
}

// Bend the second triangle around the actual shared indexed edge while
// preserving both triangles' physical UV metric. Smooth the shared normals.
inline void foldMetricQuad(Model& model,float radians){
    auto& a=model.vertices[0];auto& b=model.vertices[1];auto& c=model.vertices[2];auto& d=model.vertices[3];
    const auto axis=normalize(c.pos-b.pos),delta=d.pos-b.pos;
    const auto parallel=axis*dot(delta,axis),perpendicular=delta-parallel;
    d.pos=b.pos+parallel+perpendicular*std::cos(radians)+cross(axis,perpendicular)*std::sin(radians);
    const auto n0=normalize(cross(b.pos-a.pos,c.pos-a.pos));
    const auto n1=normalize(cross(b.pos-c.pos,d.pos-c.pos));
    a.nrm=n0;d.nrm=n1;b.nrm=c.nrm=normalize(n0+n1);
}

// Complete 4x2 metric grid (16 indexed faces) bent along the U axis.
// Preserve actual physical UV scale on each face, smooth shared normals.
inline void makeMetricBentGrid(Model& model,float tileU,float tileV,float span,uint32_t columns=4,uint32_t rows=2){
    if(!columns||columns>8||!rows||rows>8||model.meshes.empty())throw std::invalid_argument("bounded bent grid");
    auto& mesh=model.meshes[0];mesh.primitives.clear();model.vertices.clear();model.indices.clear();
    std::array<float,8> angles{};
    for(uint32_t x=0;x<columns;++x)angles[x]=(float(x)+.5f-float(columns)*.5f)*(.12f/float(columns));
    std::array<float,9> xs{},zs{};
    for(uint32_t x=0;x<columns;++x){
        xs[x+1]=xs[x]+span/float(columns)*std::cos(angles[x]);
        zs[x+1]=zs[x]+span/float(columns)*std::sin(angles[x]);
    }
    const float midX=xs[columns/2],midZ=zs[columns/2];
    float3 lo{1e6f,1e6f,1e6f},hi{-1e6f,-1e6f,-1e6f};
    for(uint32_t y=0;y<=rows;++y)for(uint32_t x=0;x<=columns;++x){
        const auto left=angles[x?x-1u:0u],right=angles[std::min(x,columns-1u)];
        const float angle=(left+right)*.5f;
        ModelVertex v{};v.pos={xs[x]-midX,span*(float(y)/float(rows)-.5f),zs[x]-midZ};
        v.uv={.5f+span*(float(x)/float(columns)-.5f)/tileU,.5f+span*(float(y)/float(rows)-.5f)/tileV};
        v.nrm={-std::sin(angle),0,std::cos(angle)};v.tangent={std::cos(angle),0,std::sin(angle),1};
        model.vertices.push_back(v);
        lo={std::min(lo.x,v.pos.x),std::min(lo.y,v.pos.y),std::min(lo.z,v.pos.z)};
        hi={std::max(hi.x,v.pos.x),std::max(hi.y,v.pos.y),std::max(hi.z,v.pos.z)};
    }
    for(uint32_t y=0;y<rows;++y)for(uint32_t x=0;x<columns;++x){
        const uint32_t a=y*(columns+1)+x,b=a+1,c=a+columns+1,d=c+1;
        model.indices.insert(model.indices.end(),{a,b,c,c,b,d});
    }
    Primitive p;p.material=0;p.firstVertex=0;p.vertexCount=uint32_t(model.vertices.size());
    p.firstIndex=0;p.indexCount=uint32_t(model.indices.size());p.boundsMin=lo;p.boundsMax=hi;
    mesh.primitives.push_back(std::move(p));mesh.boundsMin=lo;mesh.boundsMax=hi;
}

inline std::unique_ptr<Model> makeScene(){
    auto model=std::make_unique<Model>();
    model->path="macro-renderer-metric-chart";
    model->batching.autoLod=false;
    Image normal;normal.name="macro-flat-normal";normal.width=normal.height=4;
    for(int i=0;i<16;++i)normal.rgba.insert(normal.rgba.end(),{128,128,255,255});
    model->images.push_back(std::move(normal));
    model->materials.resize(2);
    auto& p=model->materials[0];
    p.name="metric granular PBR";p.shading=ShadingModel::Pbr;
    p.baseColor={.55f,.29f,.10f,1};p.roughness=.85f;
    p.normalTex=0;p.castShadow=false;p.receiveShadow=false;p.doubleSided=true;
    p.macro.mode=macro::MaterialMode::Granular;p.macro.maxDetail=3;
    p.macro.tileMetresU=p.macro.tileMetresV=.04f;
    p.macro.maxDisplacementMetres=.00035f;
    p.macro.grain.seed=0x5a17u;p.macro.grain.cellMetres=.001f;
    p.macro.grain.minDiameter=.00065f;p.macro.grain.maxDiameter=.00095f;
    p.macro.grain.maxHeight=.00035f;p.macro.grain.minAspect=.85f;
    p.macro.appearance.strength=.8f;p.macro.appearance.chroma=.45f;
    p.macro.appearance.firstScaleMetres=.002f;p.macro.appearance.minScaleMetres=.0000001f;
    if(!macro::validMaterialProfile(p.macro))throw std::logic_error("metric granular profile");
    auto& blocker=model->materials[1];
    blocker.name="ordinary opaque blocker";blocker.shading=ShadingModel::Unlit;
    blocker.baseColor={.01f,.025f,.8f,1};blocker.doubleSided=true;
    blocker.castShadow=false;blocker.receiveShadow=false;
    MeshDef mesh;mesh.name="metric chart with independent opaque blocker";
    addQuad(*model,mesh,-.02f,.02f,-.02f,.02f,0,0);
    // In the near 96x96 view, this crosses the selected centre tile.
    // It is 2mm in front, beyond the authored 0.35mm relief envelope.
    addQuad(*model,mesh,-.0015f,-.0005f,-.004f,.004f,.002f,1);
    mesh.boundsMin={-.02f,-.02f,0};mesh.boundsMax={.02f,.02f,.002f};
    model->meshes.push_back(std::move(mesh));
    Node node;node.name="metric scene";node.mesh=0;
    model->nodes.push_back(std::move(node));model->finalize();
    return model;
}

} // namespace aiverse::render::macro_fixture

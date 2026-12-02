#pragma once
// Stage 20O1: capture the exact small planar affine UV chart before
// uploadModel releases CPU geometry. Opt-in diagnostic provenance;
// no new GPU resources, Model lifetime pin, or temporal authorization.
#include "Model.h"
#include "MacroSurfaceRayBinding.h"
#include "MacroSurfaceRayHistory.h"
#include "MacroSurfaceRayClusterIndices.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>

namespace aiverse::render::macro {
inline constexpr uint32_t maxSurfaceRayPlanarCharts=32;
inline constexpr uint32_t maxSurfaceRayPlanarPrimitiveVisits=256;
inline constexpr uint32_t maxSurfaceRayTrianglePatchFaces=16,maxSurfaceRayTriangleCatalogFaces=128;
inline constexpr uint32_t maxSurfaceRayTriangleVirtualPatchFaces=128,maxSurfaceRayTriangleVirtualCatalogFaces=512;
inline bool surfaceRayStrataReplayOptIn()noexcept{
    const char* flag=std::getenv("AIVERSE_MACRO_SURFACE_RAY_STRATA_REPLAY");
    return flag&&std::strcmp(flag,"1")==0;
}
inline bool surfaceRayTriangleVirtualOptIn()noexcept{
    const char* flag=std::getenv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_CAPTURE");
    return flag&&std::strcmp(flag,"1")==0;
}
inline bool surfaceRayTriangleReplayOptIn()noexcept{
    const char* flag=std::getenv("AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_REPLAY");
    return flag&&std::strcmp(flag,"1")==0;
}
inline bool surfaceRayPlanarOptIn()noexcept{
    const char* flag=std::getenv("AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION");
    return flag&&std::strcmp(flag,"1")==0;
}
// Separate runtime permission; capture/staging alone cannot enable temporal
// reuse. Require the exact point->paired triangle route at both ends.
inline bool surfaceRayStrataTemporalOptIn()noexcept{
    if(!surfaceRayStrataReplayOptIn()||!surfaceRayPlanarOptIn()||!surfaceRayTriangleReplayOptIn())return false;
    for(const auto* name:{"AIVERSE_MACRO_SURFACE_RAY_STRATA_TEMPORAL",
            "AIVERSE_MACRO_SURFACE_RAY_POINT_HISTORY","AIVERSE_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE",
            "AIVERSE_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE"}){
        const auto* flag=std::getenv(name);
        if(!flag||std::strcmp(flag,"1")!=0)return false;
    }
    return true;
}
inline bool surfaceRayPlanarFinite(float3 v)noexcept{
    return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);
}
inline bool surfaceRayPlanarFinite(float2 v)noexcept{
    return std::isfinite(v.x)&&std::isfinite(v.y);
}
inline float surfaceRayPlanarSide(float2 a,float2 b,float2 p)noexcept{
    return (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x);
}
struct SurfaceRayPlanarChart {
    float3 origin{},u{},v{},n{}; // mesh-space orthonormal metric basis
    float2 originUv{},tileMetres{};
    std::array<float2,6> corners{}; // original UNWRAPPED indexed triangle UVs
    uint32_t mesh=0,primitive=0,firstIndex=0,indexCount=0;
};
// A complete bounded indexed primitive, not a selection of its visible
// triangles. Keep per-face affine metrics and original smooth normals.
// No copy of unrelated vertex streams or ownership of GPU buffers.
struct SurfaceRayTriangleFacet {
    SurfaceRayPlanarChart chart{};
    std::array<float3,3> normals{};
    SurfaceRayIndexTriangle vertexIndices{}; // actual uploaded model-relative indices, original winding
};
struct SurfaceRayTrianglePatch {
    uint32_t mesh=0,primitive=0,firstIndex=0,indexCount=0;
    std::vector<SurfaceRayTriangleFacet> faces;
};
struct SurfaceRayPlanarCatalog {
    uint64_t geometryRevision=0;
    gfx::BufferHandle vertex{},index{};
    uint32_t gpuFirstIndex=0,gpuBaseVertex=0;
    std::vector<SurfaceRayPlanarChart> charts;
    std::vector<SurfaceRayTrianglePatch> trianglePatches;
    // Source inventories may exceed a single replay page. Never directly
    // publish one as a draw certificate; derive exact selected-node patches.
    std::vector<SurfaceRayTrianglePatch> strataSources;
};
inline bool surfaceRayIdentityUv(const Material& m)noexcept{
    // Do not guess the composed GPU texture transform or a displaced
    // vertex source. Only the exact identity UV transform is admitted.
    return m.uvOffset.x==0.f&&m.uvOffset.y==0.f&&m.uvScale.x==1.f&&
        m.uvScale.y==1.f&&m.uvRotation==0.f;
}
inline bool certifySurfaceRayPlanarChart(const Model& model,uint32_t mesh,uint32_t primitive,
        SurfaceRayPlanarChart& out)noexcept{
    out={};
    if(mesh>=model.meshes.size()||primitive>=model.meshes[mesh].primitives.size())return false;
    const auto& p=model.meshes[mesh].primitives[primitive];
    if((p.indexCount!=3&&p.indexCount!=6)||p.morphTargets||p.morphAliasMesh>=0||
       !p.jointPalette.empty()||p.vertexCount<3||p.vertexCount>6||
       uint64_t(p.firstIndex)+p.indexCount>model.indices.size()||
       uint64_t(p.firstVertex)+p.vertexCount>model.vertices.size())return false;
    std::array<uint32_t,6> ids{};
    for(uint32_t i=0;i<p.indexCount;++i){
        ids[i]=model.indices[p.firstIndex+i];
        if(ids[i]<p.firstVertex||uint64_t(ids[i])>=uint64_t(p.firstVertex)+p.vertexCount)return false;
        const auto& vert=model.vertices[ids[i]];
        if(!surfaceRayPlanarFinite(vert.pos)||!surfaceRayPlanarFinite(vert.nrm)||
           !surfaceRayPlanarFinite(vert.uv)||std::abs(vert.uv.x)>4096.f||std::abs(vert.uv.y)>4096.f)return false;
    }
    const auto& a=model.vertices[ids[0]];const auto& b=model.vertices[ids[1]];
    const auto& c=model.vertices[ids[2]];
    const auto e=b.pos-a.pos,f=c.pos-a.pos;
    const float du=b.uv.x-a.uv.x,dv=b.uv.y-a.uv.y,eu=c.uv.x-a.uv.x,ev=c.uv.y-a.uv.y;
    const float det=du*ev-dv*eu;
    if(!std::isfinite(det)||std::abs(det)<1e-8f)return false;
    const float3 uu=(e*ev-f*dv)*(1.f/det),vv=(f*du-e*eu)*(1.f/det);
    const float lu=length(uu),lv=length(vv);
    if(!(lu>=1e-6f&&lv>=1e-6f&&lu<=1000.f&&lv<=1000.f))return false;
    const auto u=uu*(1.f/lu),v=vv*(1.f/lv);
    if(std::abs(dot(u,v))>1e-5f)return false;
    const auto n=normalize(cross(e,f));
    if(std::abs(dot(cross(u,v),n))<.99999f)return false;
    const float fit=std::min(1e-6f,std::min(lu,lv)*1e-5f);
    for(uint32_t i=0;i<p.indexCount;++i){
        const auto& x=model.vertices[ids[i]];
        const auto predicted=a.pos+uu*(x.uv.x-a.uv.x)+vv*(x.uv.y-a.uv.y);
        if(!(length(predicted-x.pos)<=fit&&std::abs(dot(x.nrm,x.nrm)-1.f)<=1e-4f&&
             dot(x.nrm,n)>=.99999f))return false;
        out.corners[i]=x.uv;
    }
    for(uint32_t i=0;i<p.indexCount;i+=3){
        if(ids[i]==ids[i+1]||ids[i]==ids[i+2]||ids[i+1]==ids[i+2])return false;
        const auto t0=model.vertices[ids[i]].pos,t1=model.vertices[ids[i+1]].pos,t2=model.vertices[ids[i+2]].pos;
        const auto area=cross(t1-t0,t2-t0);
        if(!(length(area)>1e-12f&&dot(normalize(area),n)>=.99999f))return false;
    }
    if(p.indexCount==6){
        // Exactly two triangles sharing one edge, with the two remaining
        // vertices on opposite sides in UV. Reject overlaps/disjoint islands.
        std::array<uint32_t,2> edge{};uint32_t common=0,otherA=0,otherB=0;
        for(uint32_t i=0;i<3;++i){
            bool shared=false;for(uint32_t j=3;j<6;++j)shared|=ids[i]==ids[j];
            if(shared){if(common>=2)return false;edge[common++]=ids[i];}
            else otherA=ids[i];
        }
        if(common!=2)return false;
        for(uint32_t j=3;j<6;++j)if(ids[j]!=edge[0]&&ids[j]!=edge[1])otherB=ids[j];
        const auto s=model.vertices[edge[0]].uv,t=model.vertices[edge[1]].uv;
        const float sideA=surfaceRayPlanarSide(s,t,model.vertices[otherA].uv);
        const float sideB=surfaceRayPlanarSide(s,t,model.vertices[otherB].uv);
        if(!(std::abs(sideA)>1e-8f&&std::abs(sideB)>1e-8f&&((sideA>0.f)!=(sideB>0.f))))return false;
    }
    out.origin=a.pos;out.originUv=a.uv;out.u=u;out.v=v;out.n=n;out.tileMetres={lu,lv};
    out.mesh=mesh;out.primitive=primitive;out.firstIndex=p.firstIndex;out.indexCount=p.indexCount;
    return true;
}
inline bool certifySurfaceRayTrianglePatch(const Model& model,uint32_t mesh,uint32_t primitive,
        SurfaceRayTrianglePatch& out,uint32_t faceLimit=maxSurfaceRayTrianglePatchFaces)noexcept{
    out={};
    if(mesh>=model.meshes.size()||primitive>=model.meshes[mesh].primitives.size())return false;
    const auto& p=model.meshes[mesh].primitives[primitive];
    if(!p.indexCount||p.indexCount%3u||!faceLimit||faceLimit>maxSurfaceRayClusterSourceFaces||p.indexCount/3u>faceLimit||
       p.morphTargets||p.morphAliasMesh>=0||!p.jointPalette.empty()||p.vertexCount<3||
       uint64_t(p.firstIndex)+p.indexCount>model.indices.size()||
       uint64_t(p.firstVertex)+p.vertexCount>model.vertices.size())return false;
    try{
        SurfaceRayTrianglePatch patch;
        patch.mesh=mesh;patch.primitive=primitive;patch.firstIndex=p.firstIndex;patch.indexCount=p.indexCount;
        patch.faces.reserve(p.indexCount/3u);
        for(uint32_t t=0;t<p.indexCount;t+=3){
            std::array<uint32_t,3> ids{};
            for(uint32_t i=0;i<3;++i){
                ids[i]=model.indices[p.firstIndex+t+i];
                if(ids[i]<p.firstVertex||uint64_t(ids[i])>=uint64_t(p.firstVertex)+p.vertexCount)return false;
                const auto& v=model.vertices[ids[i]];
                if(!surfaceRayPlanarFinite(v.pos)||!surfaceRayPlanarFinite(v.nrm)||!surfaceRayPlanarFinite(v.uv)||
                   std::abs(v.uv.x)>4096.f||std::abs(v.uv.y)>4096.f||std::abs(dot(v.nrm,v.nrm)-1.f)>1e-4f)return false;
            }
            if(ids[0]==ids[1]||ids[0]==ids[2]||ids[1]==ids[2])return false;
            const auto& a=model.vertices[ids[0]];const auto& b=model.vertices[ids[1]];const auto& c=model.vertices[ids[2]];
            const auto e=b.pos-a.pos,g=c.pos-a.pos;
            const float du=b.uv.x-a.uv.x,dv=b.uv.y-a.uv.y,eu=c.uv.x-a.uv.x,ev=c.uv.y-a.uv.y;
            const float det=du*ev-dv*eu;
            if(!std::isfinite(det)||std::abs(det)<1e-8f)return false;
            const auto uu=(e*ev-g*dv)*(1.f/det),vv=(g*du-e*eu)*(1.f/det);
            const float lu=length(uu),lv=length(vv);
            const auto area=cross(e,g);
            if(!(lu>=1e-6f&&lv>=1e-6f&&lu<=1000.f&&lv<=1000.f&&length(area)>1e-12f))return false;
            const auto u=uu*(1.f/lu),v=vv*(1.f/lv),n=normalize(area);
            if(!(std::abs(dot(u,v))<=1e-5f&&std::abs(dot(cross(u,v),n))>=.99999f))return false;
            SurfaceRayTriangleFacet face;face.vertexIndices=ids;
            auto& chart=face.chart;
            chart.origin=a.pos;chart.originUv=a.uv;chart.u=u;chart.v=v;chart.n=n;chart.tileMetres={lu,lv};
            chart.mesh=mesh;chart.primitive=primitive;chart.firstIndex=p.firstIndex+t;chart.indexCount=3;
            const float fit=std::min(1e-6f,std::min(lu,lv)*1e-5f);
            for(uint32_t i=0;i<3;++i){
                const auto& x=model.vertices[ids[i]];
                const auto predicted=a.pos+uu*(x.uv.x-a.uv.x)+vv*(x.uv.y-a.uv.y);
                // Smooth normals are stored, not substituted with face normals.
                // The native shader's .995 alignment gate is evaluated per sample.
                if(!(length(predicted-x.pos)<=fit&&dot(x.nrm,n)>0.f))return false;
                chart.corners[i]=x.uv;face.normals[i]=x.nrm;
            }
            patch.faces.push_back(face);
        }
        out=std::move(patch);return true;
    }catch(...){return false;}
}
inline bool validSurfaceRayTrianglePatch(const SurfaceRayTrianglePatch& patch)noexcept{
    if(patch.faces.empty()||patch.faces.size()>maxSurfaceRayTriangleVirtualPatchFaces||
       patch.indexCount!=patch.faces.size()*3u)return false;
    for(size_t i=0;i<patch.faces.size();++i){
        const auto& c=patch.faces[i].chart;
        if(c.mesh!=patch.mesh||c.primitive!=patch.primitive||c.indexCount!=3||
           uint64_t(c.firstIndex)!=uint64_t(patch.firstIndex)+3u*i)return false;
    }
    return true;
}
inline std::shared_ptr<const SurfaceRayPlanarCatalog> captureSurfaceRayPlanarCatalog(const Model& m)noexcept{
    if(!surfaceRayPlanarOptIn()||!m.vb.valid()||!m.ib.valid()||m.hasPortableImageAlias()||m.geometry||
       m.vertices.empty()||m.indices.empty())return {};
    try{
        auto result=std::make_shared<SurfaceRayPlanarCatalog>();
        result->geometryRevision=m.geometryRevision;result->vertex=m.vb;result->index=m.ib;
        result->gpuFirstIndex=m.gpuFirstIndex;result->gpuBaseVertex=m.gpuBaseVertex;
        uint32_t visits=0,triangleFaces=0,strataFaces=0;
        const bool strataReplay=surfaceRayStrataReplayOptIn();
        const bool triangleReplay=surfaceRayTriangleReplayOptIn(),virtualReplay=surfaceRayTriangleVirtualOptIn();
        const uint32_t faceLimit=virtualReplay?maxSurfaceRayTriangleVirtualPatchFaces:maxSurfaceRayTrianglePatchFaces;
        const uint32_t catalogLimit=virtualReplay?maxSurfaceRayTriangleVirtualCatalogFaces:maxSurfaceRayTriangleCatalogFaces;
        const auto room=[&](){return result->charts.size()<maxSurfaceRayPlanarCharts||
            (triangleReplay&&triangleFaces<catalogLimit)||
            (strataReplay&&strataFaces<maxSurfaceRayClusterSourceCatalogFaces);};
        for(uint32_t i=0;i<m.meshes.size()&&visits<maxSurfaceRayPlanarPrimitiveVisits&&room();++i){
            // Bound even the traversal of empty meshes.
            ++visits;
            for(uint32_t j=0;j<m.meshes[i].primitives.size()&&visits<maxSurfaceRayPlanarPrimitiveVisits&&room();++j){
                ++visits;
                const auto& p=m.meshes[i].primitives[j];
                if(p.material<0||size_t(p.material)>=m.materials.size())continue;
                const auto& material=m.materials[size_t(p.material)];
                if(!material.macroSurfaceRay||!surfaceRayIdentityUv(material))continue;
                if(strataReplay&&p.indexCount/3u<=maxSurfaceRayClusterSourceCatalogFaces-strataFaces){
                    SurfaceRayTrianglePatch inventory;
                    if(certifySurfaceRayTrianglePatch(m,i,j,inventory,maxSurfaceRayClusterSourceFaces)){
                        strataFaces+=uint32_t(inventory.faces.size());result->strataSources.push_back(std::move(inventory));
                    }
                }
                SurfaceRayPlanarChart chart;
                if(result->charts.size()<maxSurfaceRayPlanarCharts&&certifySurfaceRayPlanarChart(m,i,j,chart)){
                    result->charts.push_back(chart);continue;
                }
                if(triangleReplay&&p.indexCount/3u<=catalogLimit-triangleFaces){
                    SurfaceRayTrianglePatch patch;
                    if(certifySurfaceRayTrianglePatch(m,i,j,patch,faceLimit)){
                        triangleFaces+=uint32_t(patch.faces.size());result->trianglePatches.push_back(std::move(patch));
                    }
                }
            }
        }
        return result->charts.empty()&&result->trianglePatches.empty()&&result->strataSources.empty()?std::shared_ptr<const SurfaceRayPlanarCatalog>{}:result;
    }catch(...){return {};}
}
inline std::shared_ptr<const SurfaceRayPlanarChart> selectedSurfaceRayPlanarChart(const Model& m,const Material& material,
        uint32_t mesh,uint32_t primitive,uint32_t first,uint32_t count,
        gfx::BufferHandle vertex,gfx::BufferHandle index,uint32_t gpuFirst,int32_t gpuBase)noexcept{
    const auto& catalog=m.macroSurfaceRayPlanarCatalog;
    if(!surfaceRayPlanarOptIn()||!catalog||!material.macroSurfaceRay||!surfaceRayIdentityUv(material)||
       m.hasPortableImageAlias()||m.geometry||catalog->geometryRevision!=m.geometryRevision||
       catalog->vertex!=m.vb||catalog->index!=m.ib||vertex!=m.vb||index!=m.ib||
       catalog->gpuFirstIndex!=m.gpuFirstIndex||catalog->gpuBaseVertex!=m.gpuBaseVertex||
       uint64_t(first)+m.gpuFirstIndex!=gpuFirst||gpuBase<0||uint32_t(gpuBase)!=m.gpuBaseVertex)return {};
    const auto& metric=material.macroSurfaceRay->program.metric();
    for(const auto& chart:catalog->charts){
        if(chart.mesh!=mesh||chart.primitive!=primitive||chart.firstIndex!=first||chart.indexCount!=count)continue;
        if(std::abs(chart.tileMetres.x-metric.tileU)>metric.tileU*1e-5f||
           std::abs(chart.tileMetres.y-metric.tileV)>metric.tileV*1e-5f)return {};
        return std::shared_ptr<const SurfaceRayPlanarChart>(catalog,&chart);
    }
    return {};
}

inline std::shared_ptr<const SurfaceRayTrianglePatch> selectedSurfaceRayTrianglePatch(const Model& m,const Material& material,
        uint32_t mesh,uint32_t primitive,uint32_t first,uint32_t count,
        gfx::BufferHandle vertex,gfx::BufferHandle index,uint32_t gpuFirst,int32_t gpuBase)noexcept{
    const auto& catalog=m.macroSurfaceRayPlanarCatalog;
    if(!surfaceRayPlanarOptIn()||!surfaceRayTriangleReplayOptIn()||!catalog||!material.macroSurfaceRay||
       !surfaceRayIdentityUv(material)||m.hasPortableImageAlias()||m.geometry||
       catalog->geometryRevision!=m.geometryRevision||catalog->vertex!=m.vb||catalog->index!=m.ib||
       vertex!=m.vb||index!=m.ib||catalog->gpuFirstIndex!=m.gpuFirstIndex||catalog->gpuBaseVertex!=m.gpuBaseVertex||
       uint64_t(first)+m.gpuFirstIndex!=gpuFirst||gpuBase<0||uint32_t(gpuBase)!=m.gpuBaseVertex)return {};
    const auto& metric=material.macroSurfaceRay->program.metric();
    for(const auto& patch:catalog->trianglePatches){
        if(patch.mesh!=mesh||patch.primitive!=primitive||patch.firstIndex!=first||patch.indexCount!=count)continue;
        if(!validSurfaceRayTrianglePatch(patch))return {};
        for(const auto& face:patch.faces)
            if(std::abs(face.chart.tileMetres.x-metric.tileU)>metric.tileU*1e-5f||
               std::abs(face.chart.tileMetres.y-metric.tileV)>metric.tileV*1e-5f)return {};
        return std::shared_ptr<const SurfaceRayTrianglePatch>(catalog,&patch);
    }
    return {};
}
} // namespace aiverse::render::macro

#pragma once
// Explicit replacement of the host's EXISTING planetary GI terrain slots.
// No independent GI scene, ECS owner, new chunk IDs or overlapping terrain.
// All source geometry comes from the same immutable physical region stream.
#include "TerraWeavePlanetSnowSurface.h"
#include "engine/render/GiGeometryScene.h"
#include "engine/render/MacroSnowDepthCoating.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <type_traits>
#include <vector>

namespace aiverse::terraweave {
struct PlanetSnowGiRegion {
    std::string bodyId;
    PlanetSnowRegionRect rect;
    uint64_t chunkId=0; // existing host-owned terrain slot, not a hash
};
using PlanetSnowGiProject=std::function<render::float3(const std::string&,Vec3)>;
struct PlanetSnowGiBindings {
    std::vector<PlanetSnowGiRegion> regions; // complete six-face covers
    // Prove exclusive ownership of the exact existing terrain slot AND
    // absence of overlapping parent/other terrain geometry.
    std::function<bool(const PlanetSnowGiRegion&,const render::StaticShadowGeometry&)> owns;
    // The host's actual linear diffuse albedo (before snow) for the source
    // triangle. No new material authority or guessed substrate color.
    std::function<std::optional<render::float3>(const PlanetSnowGiRegion&,
        const PlanetSnowRegionVertex&,const PlanetSnowRegionVertex&,const PlanetSnowRegionVertex&)> albedo;
    // Prove stopped readers, target admission and that ALL unrelated GI
    // chunks already use the requested frame. A rebase is explicit.
    std::function<bool(uint64_t frameRevision)> ready;
    size_t maxTriangles=1000000; // explicit aggregate GI work budget
    bool valid()const{
        if(!owns||!albedo||!ready||regions.empty()||regions.size()>planetSnowRenderMaxLeaves||
           !maxTriangles||maxTriangles>planetSnowMeshMaxTriangles)return false;
        std::set<uint64_t> ids;
        for(const auto& r:regions)
            if(r.bodyId.empty()||!ids.insert(r.chunkId).second)return false;
        return true;
    }
};

template<class Target>
class PlanetSnowGiPublication {
    using Geometry=render::StaticShadowGeometry;
    using Snapshot=PlanetSnowSurfaceSnapshot;
    using Leases=std::map<uint64_t,std::shared_ptr<const Geometry>>;
public:
    PlanetSnowGiPublication(render::GiGeometryScene& scene,Target& target,PlanetSnowGiBindings bindings)
        :scene_(scene),target_(target),bindings_(std::move(bindings)){}
    PlanetSnowGiPublication(const PlanetSnowGiPublication&)=delete;
    PlanetSnowGiPublication& operator=(const PlanetSnowGiPublication&)=delete;
    bool current()const{
        return ready_&&scene_.current()&&!scene_.hasPendingChanges()&&matches(*scene_.current());
    }
    uint64_t epoch()const{return current()?epoch_:0;}
    uint64_t frameRevision()const{return current()?frame_:0;}

    // All configured slots remain leased until this adapter is retired by
    // its host. Publish the dry/current snapshot through the same slots on
    // melt/rollback, rather than restoring an obsolete saved terrain mesh.
    // The supplied projection and albedo must be frozen for (epoch,frame).
    // New frame = new explicit revision and full GI invalidation; other
    // chunk reprojecting remains the host's responsibility under exclusion.
    bool publish(std::shared_ptr<const Snapshot> snapshot,uint64_t epoch,uint64_t frame,
                 const PlanetSnowGiProject& project){
        ready_=false;
        try{
            if(!snapshot||!snapshot->geometry||!snapshot->substrate||!snapshot->geometry->tab||
               snapshot->geometry->tab!=snapshot->substrate->tab||
               snapshot->geometry->bodies.size()!=snapshot->substrate->bodies.size()||
               snapshot->geometry->corners.size()!=snapshot->substrate->corners.size()||
               !epoch||!frame||epoch<attemptEpoch_||frame<attemptFrame_||!project||
               !bindings_.valid()||!canStage(frame)||scene_.revision()==UINT64_MAX)return false;
            if(snapshot->fine&&(snapshot->fine->geometry!=snapshot->geometry||!snapshot->fine->valid()))return false;
            if(epoch==attemptEpoch_&&(!attempt_||!sameSource(*attempt_,*snapshot)))return false;
            const auto base=scene_.currentShared();
            if(!base||!matches(*base))return false;
            std::map<int,std::vector<PlanetSnowRegionRect>> covers;
            for(const auto& r:bindings_.regions){
                const int body=snapshot->geometry->findBody(r.bodyId);
                const auto* old=base->findChunk(r.chunkId);
                if(body<0||!old||!bindings_.owns(r,*old))return false;
                covers[body].push_back(r.rect);
            }
            for(const auto& [body,regions]:covers){
                const auto& def=snapshot->geometry->bodies[size_t(body)];
                if(!def.hasSurface()||!validPlanetSnowRegionCover(def.faceSize,regions))return false;
            }
            for(int body:snapshot->snowBodies)if(!covers.contains(body))return false;
            if(snapshot->fine)for(const auto& [body,cells]:snapshot->fine->bodies){
                (void)cells;if(!covers.contains(body))return false;
            }
            if(epoch==epoch_&&frame==frame_&&committed_&&sameSource(*committed_,*snapshot)){
                ready_=canStage(frame)&&scene_.currentShared()==base&&matches(*base);
                return ready_;
            }
            attemptEpoch_=epoch;attemptFrame_=frame;attempt_=snapshot;
            auto prospective=scene_;Leases next;
            PlanetSnowFineMeshSet coarse;coarse.geometry=snapshot->geometry;
            const auto& fine=snapshot->fine?*snapshot->fine:coarse;
            size_t total=0;
            for(const auto& r:bindings_.regions){
                const int body=snapshot->geometry->findBody(r.bodyId);
                const auto mesh=buildPlanetSnowSurfaceRegion(fine,*snapshot->substrate,body,r.rect);
                if(!mesh||mesh->indices.empty())return false;
                const auto count=mesh->indices.size()/3;
                if(count>bindings_.maxTriangles-total)return false;
                total+=count;
                std::vector<render::float3> vertices;vertices.reserve(mesh->vertices.size());
                std::vector<uint8_t> opacity;opacity.reserve(mesh->vertices.size());
                // Match the current renderer: only bodies with exact fine
                // leaves consume the optical proxy. Coarse-only appearance
                // remains the legacy substrate until that path is wired.
                const bool optical=snapshot->fine&&snapshot->fine->cells(body);
                for(const auto& v:mesh->vertices){
                    const auto p=project(r.bodyId,planetSnowVec3(v.sample.position));
                    if(!finite(p))return false;
                    uint8_t alpha=0;
                    if(optical&&!render::macro::snowOpticalByteFromDepth(float(v.sample.depthRaw)/planetSnowMeshOne,{},alpha))return false;
                    vertices.push_back(p);opacity.push_back(alpha);
                }
                std::vector<Geometry::Triangle> triangles;triangles.reserve(count);
                std::vector<render::float3> albedos;albedos.reserve(count);
                for(size_t i=0;i<mesh->indices.size();i+=3){
                    const auto a=mesh->indices[i],b=mesh->indices[i+1],c=mesh->indices[i+2];
                    const auto normal=render::cross(vertices[b]-vertices[a],vertices[c]-vertices[a]);
                    const auto area=render::dot(normal,normal);
                    if(!std::isfinite(area)||area<=0.f)return false;
                    const auto baseColor=bindings_.albedo(r,mesh->vertices[a],mesh->vertices[b],mesh->vertices[c]);
                    if(!baseColor||!validColor(*baseColor))return false;
                    const float w=render::macro::snowTriangleOpticalWeight(opacity[a],opacity[b],opacity[c]);
                    const auto tint=[&](float x,float y){return render::macro::snowOpticalBlend(x,y,w);};
                    triangles.push_back({vertices[a],vertices[b],vertices[c],uint32_t(albedos.size())});
                    albedos.push_back({tint(baseColor->x,render::macro::snowOpticalTintR),
                        tint(baseColor->y,render::macro::snowOpticalTintG),tint(baseColor->z,render::macro::snowOpticalTintB)});
                }
                prospective.replaceChunk(r.chunkId,std::move(triangles),std::move(albedos));
                next.emplace(r.chunkId,nullptr);
            }
            if(frame!=frame_)prospective.requestFullPublication();
            if(!canStage(frame)||scene_.currentShared()!=base||!matches(*base))return false;
            // Do not change the live scene if the existing GI target refuses.
            if(!prospective.publish(target_).published)return false;
            // All lease map storage was allocated before target publication.
            prospective.current()->forEachChunkShared([&](uint64_t id,auto,const auto& geometry){
                const auto it=next.find(id);if(it!=next.end())it->second=geometry;
            });
            static_assert(std::is_nothrow_move_assignable_v<render::GiGeometryScene>);
            scene_=std::move(prospective);leases_.swap(next);
            committed_=std::move(snapshot);epoch_=epoch;frame_=frame;ready_=true;
            return true;
        }catch(const std::exception&){return false;}
    }
private:
    bool canStage(uint64_t frame)const{
        return scene_.current()&&!scene_.hasPendingChanges()&&bindings_.ready(frame);
    }
    bool matches(const render::GiChunkedGeometrySnapshot& source)const{
        for(const auto& [id,expected]:leases_)
            if(!expected||source.findChunk(id)!=expected.get())return false;
        return true;
    }
    static bool sameSource(const Snapshot& a,const Snapshot& b)noexcept{
        return a.substrate==b.substrate&&a.geometry==b.geometry&&a.fine==b.fine;
    }
    static bool finite(render::float3 v){
        return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);
    }
    static bool validColor(render::float3 v){
        return finite(v)&&v.x>=0.f&&v.y>=0.f&&v.z>=0.f&&v.x<=1.f&&v.y<=1.f&&v.z<=1.f;
    }
    render::GiGeometryScene& scene_;
    Target& target_;
    PlanetSnowGiBindings bindings_;
    Leases leases_;
    std::shared_ptr<const Snapshot> attempt_,committed_;
    uint64_t attemptEpoch_=0,attemptFrame_=0,epoch_=0,frame_=0;
    bool ready_=false;
};
} // namespace aiverse::terraweave

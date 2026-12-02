#pragma once
// Explicit body-local native owner publication for a derived snow surface.
// Reuse the host's EXISTING PlanetTerrainCollision per body, not a second
// overlapping scene or terrain collider. Rendering is delegated to the
// existing GameView::bindPlanetSnowSurface barrier.
#include "PlanetTerrainCollision.h"
#include "engine/world/TerraWeavePlanetSnowSurface.h"
#include <functional>
#include <span>
#include <set>
#include <map>

namespace aiverse::lib::worldprocess {
struct PlanetSnowCollisionTarget {
    int body=-1;
    physics::Scene* scene=nullptr;
    PlanetTerrainCollision* terrain=nullptr;
    PlanetTerrainCollisionConfig config{};
};
class PlanetSnowTerrainPublication {
public:
    using Snapshot=terraweave::PlanetSnowSurfaceSnapshot;
    using Exclusive=std::function<bool()>;
    using RenderPublisher=std::function<bool(std::shared_ptr<const Snapshot>)>;
    using GiPublisher=std::function<bool(std::shared_ptr<const Snapshot>,uint64_t)>;

    // Native host supplies the complete collision pin sets for every
    // body affected by snow, including bodies where snow just melted.
    // The monotonic publication epoch must also exceed prior ordinary
    // terrain owner revisions when the geometry changes. Hold readers
    // stopped until ready() is true. Individual native publishers are
    // transactional; across bodies/render this is a retry/quarantine
    // barrier, not a rollback of already installed native handles.
    // Optional GI callback uses the SAME snapshot and epoch. Once opted in,
    // it must remain present (including melt/rollback) for this owner.
    bool publish(std::shared_ptr<const Snapshot> snapshot,uint64_t epoch,
                 std::span<const PlanetSnowCollisionTarget> targets,
                 const Exclusive& exclusive,const RenderPublisher& render,bool acceptsFineMesh=false,
                 const GiPublisher& gi={}){
        ready_=false;
        if(!snapshot||!snapshot->geometry||!snapshot->substrate||
           snapshot->geometry->tab!=snapshot->substrate->tab||
           !epoch||epoch<attemptEpoch_||
           (epoch==attemptEpoch_&&(attemptGeometry_!=snapshot->geometry||attemptFine_!=snapshot->fine))||
           (snapshot->fine&&(!acceptsFineMesh||snapshot->fine->geometry!=snapshot->geometry||
                             !snapshot->fine->valid()))||
           !exclusive||!exclusive()||!render||(giRequired_&&!gi)||
           targets.size()>size_t(game::Surface::kMaxBodies))return false;
        auto required=touched_;
        required.insert(snapshot->snowBodies.begin(),snapshot->snowBodies.end());
        if(snapshot->fine)for(const auto& [body,cells]:snapshot->fine->bodies){(void)cells;required.insert(body);}
        std::set<int> supplied;
        std::set<const void*> scenes,owners;
        std::vector<PlanetSnowCollisionTarget> ordered(targets.begin(),targets.end());
        std::sort(ordered.begin(),ordered.end(),[](const auto& a,const auto& b){return a.body<b.body;});
        auto bindings=bindings_;
        for(const auto& target:ordered){
            if(!target.scene||!target.terrain||!supplied.insert(target.body).second||
               !scenes.insert(target.scene).second||!owners.insert(target.terrain).second||
               !planPlanetTerrainTiles(*snapshot->geometry,target.body,target.config))return false;
            const auto prior=bindings.find(target.body);
            if(prior!=bindings.end()&&prior->second!=std::pair{target.scene,target.terrain})return false;
            for(const auto& [body,owner]:bindings)if(body!=target.body&&
                (owner.first==target.scene||owner.second==target.terrain))return false;
            bindings.insert_or_assign(target.body,std::pair{target.scene,target.terrain});
        }
        for(int b:required)if(!supplied.contains(b))return false;
        // Remember all attempted affected bodies before any native writes;
        // a subsequent melt/rollback must restore even a partial attempt.
        bindings_=std::move(bindings);touched_=std::move(required);attemptEpoch_=epoch;attemptGeometry_=snapshot->geometry;
        attemptFine_=snapshot->fine;giRequired_=giRequired_||bool(gi);
        for(const auto& target:ordered){
            if(!exclusive()||!target.terrain->publish(*target.scene,snapshot->geometry,
                        target.body,epoch,target.config,snapshot->fine))return false;
        }
        if(!exclusive()||!render(snapshot)||!exclusive()||
           (gi&&!gi(snapshot,epoch))||!exclusive())return false;
        touched_=snapshot->snowBodies;
        if(snapshot->fine)for(const auto& [body,cells]:snapshot->fine->bodies){(void)cells;touched_.insert(body);}
        committed_=std::move(snapshot);
        epoch_=epoch;ready_=true;return true;
    }
    bool ready()const noexcept{return ready_;}
    uint64_t epoch()const noexcept{return ready_?epoch_:0;}
    std::shared_ptr<const Snapshot> snapshot()const noexcept{return ready_?committed_:nullptr;}
private:
    bool ready_=false,giRequired_=false;
    uint64_t attemptEpoch_=0,epoch_=0;
    std::set<int> touched_;
    std::map<int,std::pair<physics::Scene*,PlanetTerrainCollision*>> bindings_;
    std::shared_ptr<const game::Surface> attemptGeometry_;
    std::shared_ptr<const terraweave::PlanetSnowFineMeshSet> attemptFine_;
    std::shared_ptr<const Snapshot> committed_;
};
} // namespace aiverse::lib::worldprocess

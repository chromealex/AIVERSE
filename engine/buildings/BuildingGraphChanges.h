#pragma once
// Game-independent committed-state invalidations for procedural buildings.
// Graph owners subscribe explicitly; this module never mutates an unrelated
// graph's topology or impersonates its authoritative writer.
#include "engine/buildings/BuildingRules.h"
#include "engine/buildings/BuildingLiftColliderOwner.h"
#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <limits>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

// Independent consumers can coexist. A graph owner registers only the
// domains it actually supports; these are not interchangeable graph APIs.
enum class BuildingGraphDomain : uint32_t {
    Navigation=1u<<0,   // native nav::Mesh, stair/lift landing route cache
    Spatial=1u<<1,      // room/zone graph, area occupancy, reachability
    Hierarchy=1u<<2,    // grid A*, HPA*, flow-field and path clusters
    Transport=1u<<3,    // road/rail/vehicle/cargo network
    Gameplay=1u<<4,     // scripted logic, quest and ability-gated zone graph
    Presentation=1u<<5, // render/material/VFX dependency graph consumers
    Audio=1u<<6,        // sound occlusion/acoustics graph consumers
    Simulation=1u<<7   // power, utility, damage and environmental networks
};
constexpr uint32_t buildingGraphBit(BuildingGraphDomain d) {
    return static_cast<uint32_t>(d);
}
constexpr uint32_t kBuildingGraphAll=
    (1u<<8)-1u;

enum class BuildingGraphChangeKind : uint8_t {
    Created, Removed, GeometryChanged, ApertureChanged, AccessChanged,
    Moved, StructureChanged
};

struct BuildingGraphChange {
    uint64_t sceneId=0;       // caller-assigned stable authoritative scene
    uint64_t revision=0;      // strictly increasing per scene
    uint32_t featureIndex=UINT32_MAX;
    BuildingGraphChangeKind kind=BuildingGraphChangeKind::GeometryChanged;
    uint32_t domains=kBuildingGraphAll;
    world::Bounds bounds{};   // conservative world-space invalidation extent
    // Actual committed state. Clients must never invent this value or
    // interpret invalidation as authorization to open a physical door.
    bool open=false;
};

// Owner-thread diagnostic snapshot. ACK means accepted invalidation, not
// completed async rebuild. At most the latest accepted event per scene.
struct BuildingGraphCallbackTiming {uint64_t calls=0,totalNs=0,lastNs=0,maxNs=0;};
struct BuildingGraphDiagnostics {
    uint32_t registeredDomains=0,requestedDomains=0,pendingDomains=0;
    uint32_t acknowledgedDomains=0,missingOwners=0,refusedDomains=0;
    uint64_t attempts=0;
    std::array<BuildingGraphCallbackTiming,8> callbackTimings{};
    std::optional<BuildingGraphChange> lastChange;
};
struct BuildingGraphDispatch {
    bool complete=false;
    uint32_t deliveredDomains=0;
    std::string error;
};

// A callback represents one existing owner (NavMesh, MapGrid/HPA, zone,
// renderer, etc.). It must invalidate its cache / schedule a rebuild, not
// publish an unverified graph as valid. A false result prevents ack.
class BuildingGraphChangeRouter {
public:
    using Consumer=std::function<bool(const BuildingGraphChange&)>;
    bool registerConsumer(BuildingGraphDomain domain,Consumer consumer){
        if(!consumer)return false;
        return consumers_.emplace(buildingGraphBit(domain),
                                  std::move(consumer)).second;
    }
    bool replaceConsumer(BuildingGraphDomain domain,Consumer consumer){
        if(!consumer)return false;
        consumers_[buildingGraphBit(domain)]=std::move(consumer);
        return true;
    }
    void unregisterConsumer(BuildingGraphDomain domain){
        consumers_.erase(buildingGraphBit(domain));
    }
    void setTimingEnabled(bool enabled)noexcept{timingEnabled_=enabled;}
    uint32_t registeredDomains()const noexcept{
        uint32_t mask=0;
        for(const auto& [domain,consumer]:consumers_)if(consumer)mask|=domain;
        return mask;
    }
    BuildingGraphDiagnostics diagnostics(uint64_t sceneId)const{
        BuildingGraphDiagnostics out;
        out.registeredDomains=registeredDomains();
        const auto it=scenes_.find(sceneId);
        if(it==scenes_.end())return out;
        const auto& scene=it->second;
        out.lastChange=scene.change;
        out.attempts=scene.attempts;
        out.callbackTimings=scene.timings;
        out.requestedDomains=scene.change.domains;
        out.pendingDomains=scene.waiting;
        out.acknowledgedDomains=out.requestedDomains&~out.pendingDomains;
        out.missingOwners=out.pendingDomains&~out.registeredDomains;
        out.refusedDomains=scene.refused&out.pendingDomains;
        return out;
    }
    // Input must originate from a successful authoritative physics/
    // geometry commit, never an untrusted client request or UI preview.
    // Per-domain acks are retained so retry cannot lose an invalidation
    // when one graph owner was temporarily offline.
    BuildingGraphDispatch publish(const BuildingGraphChange& change){
        BuildingGraphDispatch out;
        if(change.sceneId==0||change.revision==0||
           change.domains==0||(change.domains&~kBuildingGraphAll)){
            out.error="Invalid building graph change identity or domain mask";
            return out;
        }
        const auto known=scenes_.find(change.sceneId);
        const bool any=known!=scenes_.end();
        const auto news=rules::news(any?known->second.change.revision:0,change.revision,any?known->second.waiting:0,change.domains,
                                    any&&same(change,known->second.change));
        switch(news){
        case rules::News::Stale:out.error="Stale building graph change revision";return out;
        // Advancing would silently discard pending graph updates.
        case rules::News::Earlier:out.error="Earlier graph invalidation has not been acknowledged";return out;
        case rules::News::Done:out.error="Graph revision already finalized or mismatched";return out;
        case rules::News::Fewer:out.error="Retry cannot reduce original graph domain mask";return out;
        // A retry is the same committed event, not a new payload with an old
        // revision. Otherwise the diagnostic bounds and prior ACKs are false.
        case rules::News::Other:out.error="Retry does not match original committed graph change";return out;
        default:break;
        }
        auto& scene=scenes_[change.sceneId];
        if(news==rules::News::First)scene={change,change.domains,0,0,{}};
        if(scene.attempts<std::numeric_limits<uint64_t>::max())++scene.attempts;
        scene.refused=0;
        struct Told{BuildingGraphChangeRouter& self;const BuildingGraphChange& change;Scene& scene;uint32_t& delivered;}
            told{*this,change,scene,out.deliveredDomains};
        scene.refused=rules::tellOwners(scene.waiting,registeredDomains(),&told,[](void* user,int32_t domain){
            auto& t=*static_cast<Told*>(user);
            if(!t.self.ask(t.scene,uint32_t(domain),t.change))return false;
            t.scene.waiting&=~uint32_t(domain);
            t.delivered|=uint32_t(domain);
            return true;
        });
        if(scene.refused){
            out.error="A graph owner refused committed building invalidation";
            return out;
        }
        // Unknown or unregistered domains remain pending (fail closed).
        if(scene.waiting){
            out.error="Graph change has domains without a ready owner";
            return out;
        }
        out.complete=true;
        return out;
    }
    uint32_t pendingDomains(uint64_t sceneId,uint64_t revision)const{
        const auto it=scenes_.find(sceneId);
        return it==scenes_.end()||it->second.change.revision!=revision?0:it->second.waiting;
    }
    // Only call on authoritative world teardown after owners are detached.
    void forgetScene(uint64_t sceneId){scenes_.erase(sceneId);}
private:
    // The last news of a scene and the owners that have not taken it yet.
    struct Scene {BuildingGraphChange change;uint32_t waiting=0;uint64_t attempts=0;uint32_t refused=0;std::array<BuildingGraphCallbackTiming,8> timings{};};
    static bool same(const BuildingGraphChange& a,const BuildingGraphChange& b){
        return a.domains==b.domains&&a.kind==b.kind&&a.featureIndex==b.featureIndex&&a.open==b.open&&
            a.bounds.min==b.bounds.min&&a.bounds.max==b.bounds.max;
    }
    bool ask(Scene& scene,uint32_t domain,const BuildingGraphChange& change){
        const auto& consumer=consumers_.at(domain);
        if(!timingEnabled_)return consumer(change);
        const auto start=std::chrono::steady_clock::now();
        const bool accepted=consumer(change);
        const auto elapsed=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
        auto& t=scene.timings[size_t(std::countr_zero(domain))];const auto ns=uint64_t(std::max<int64_t>(0,elapsed));
        if(t.calls<UINT64_MAX)++t.calls;
        t.lastNs=ns;t.maxNs=std::max(t.maxNs,ns);
        t.totalNs+=std::min(UINT64_MAX-t.totalNs,ns);
        return accepted;
    }
    bool timingEnabled_=false;
    std::map<uint64_t,Scene> scenes_;
    std::map<uint32_t,Consumer> consumers_;
};

// Existing nav::Mesh integration. This is one registered consumer, not
// a hardwired dependency of the event router itself.
inline BuildingGraphChangeRouter::Consumer buildingNavInvalidator(nav::Mesh& mesh){
    return [&mesh](const BuildingGraphChange& change){
        if(!mesh.built())return false;
        markBuildingNavCollisionChanged(mesh,change.bounds);
        return true;
    };
}
} // namespace nemi::building

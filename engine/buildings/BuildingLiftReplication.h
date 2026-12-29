#pragma once
// Building lift state payload carried inside the game's existing authorized
// snapshot transport. This file does NOT open sockets or allocate a second
// replication service. It is a bounded little-endian codec with strict
// validation, scene identity and increasing server tick/revision checks.
//
// Server -> client ONLY: do not accept this payload as a client command.
// Requests to interact with lifts must go through the game's established
// actor-ownership/permission path and authoritative circulation owner.
#include <engine/toolkit/BuildingCirculationRuntime.h>
#include "engine/buildings/BuildingCirculationHost.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {
using lib::systems::BuildingLiftSnapshot;
using lib::systems::BuildingLiftPhase;

struct BuildingLiftPassengerWire {
    uint64_t actorId=0;
    uint32_t liftFeature=0;
};
struct BuildingLiftStateFrame {
    uint64_t sceneId=0;
    uint64_t serverTick=0;
    std::vector<BuildingLiftSnapshot> lifts;
    std::vector<BuildingLiftPassengerWire> passengers;
};

// The packet of a frame and its rules: engine/fledge/lift_frames.fdg. `error` gets what is wrong with a frame or a packet.
bool validateBuildingLiftStateFrame(const BuildingLiftStateFrame& frame,std::string* error=nullptr);
bool encodeBuildingLiftStateFrame(const BuildingLiftStateFrame& frame,std::vector<uint8_t>& data,std::string* error=nullptr);
bool decodeBuildingLiftStateFrame(std::span<const uint8_t> data,BuildingLiftStateFrame& frame,std::string* error=nullptr);

inline BuildingLiftStateFrame captureBuildingLiftServerFrame(
    const BuildingCirculationHost& host,uint64_t sceneId,uint64_t serverTick){
    BuildingLiftStateFrame frame;
    frame.sceneId=sceneId;frame.serverTick=serverTick;
    for(const auto& [feature,lift]:host.lifts()){
        (void)feature;
        frame.lifts.push_back(lift.snapshot());
    }
    for(const auto& [actorId,feature]:host.riderBindings())
        frame.passengers.push_back({actorId,feature});
    return frame;
}

class BuildingLiftReplica {
public:
    // Called only with data verified as originating from the trusted
    // server by the already-existing authenticated network transport.
    // Reject a different scene and stale/equal ticks; do not apply client
    // packets on the authority.
    bool acceptServerFrame(BuildingLiftStateFrame frame,uint64_t sceneId,
                           std::string* error=nullptr){
        auto fail=[&](const char* reason){
            if(error)*error=reason;
            return false;
        };
        if(!validateBuildingLiftStateFrame(frame,error))return false;
        if(frame.sceneId!=sceneId)
            return fail("Replication frame targets a different building scene");
        if(hasFrame_&&frame.serverTick<=latest_.serverTick)
            return fail("Stale or reordered lift server tick");
        if(hasFrame_)for(const auto& lift:frame.lifts) {
            auto it=std::find_if(latest_.lifts.begin(),latest_.lifts.end(),
                [&](const BuildingLiftSnapshot& old){
                    return old.featureIndex==lift.featureIndex;
                });
            if(it!=latest_.lifts.end()&&lift.revision<it->revision)
                return fail("Lift revision moved backwards");
        }
        latest_=std::move(frame);
        hasFrame_=true;
        if(error)error->clear();
        return true;
    }
    bool applyToClient(std::map<uint32_t,lib::systems::BuildingLiftController>& controllers,
                       std::string* error=nullptr)const{
        if(!hasFrame_){
            if(error)*error="No trusted lift snapshot";
            return false;
        }
        // Transactional preflight: one invalid lift must not leave earlier
        // lifts at the new revision while later ones remain stale.
        for(const auto& state:latest_.lifts){
            auto it=controllers.find(state.featureIndex);
            if(it==controllers.end()){
                if(error)*error="Client lift feature is unknown";
                return false;
            }
            if(state.revision<=it->second.snapshot().revision)continue;
            if(!it->second.canApplyReplicatedSnapshot(state)){
                if(error)*error="Client rejected invalid lift state";
                return false;
            }
        }
        for(const auto& state:latest_.lifts){
            auto it=controllers.find(state.featureIndex);
            if(state.revision>it->second.snapshot().revision)
                (void)it->second.applyReplicatedSnapshot(state);
        }
        if(error)error->clear();
        return true;
    }
    const BuildingLiftStateFrame* latest()const noexcept{
        return hasFrame_?&latest_:nullptr;
    }
    void clear(){hasFrame_=false;latest_={};}
private:
    bool hasFrame_=false;
    BuildingLiftStateFrame latest_;
};
} // namespace nemi::building

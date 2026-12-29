// NEREID — bounded presentation-only expanding ripple rings.
// Consumes deterministic ECS interaction snapshots, but owns no simulation
// state, GPU buffer, or game-specific VFX implementation. The rings are chosen,
// moved and drawn in Fledge: engine/fledge/ripples.fdg, Ripples.cpp.
#pragma once
#include "engine/render/Renderer3D.h"
#include "engine/world/NereidWindPresentation.h"
#include "engine/world/NereidRippleIndex.h"
#include "engine/world/nereid/NereidInteractionPresentation.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace nemi::world {

struct NereidRipple {
    uint64_t waterId=0;      // packed generation-safe entity from WaterInteractionOutput
    uint64_t sourceId=0;
    double x=0,y=0,z=0;
    float age=0, lifetime=3.f, speed=3.f;
    float initialRadius=1, amplitude=1, width=0.2f;
    float directionX=0,directionZ=0; // normalized movement for directional wakes
    lib::nereid::WaterInteractionKind kind=lib::nereid::WaterInteractionKind::None;
};

struct NereidRippleQueryStats {
    size_t inspected=0,exactCandidates=0,selected=0;
    bool indexed=false,rebuild=false;
};

struct NereidRippleShaderPacket {
    std::array<render::float4,16> rings{};
    std::array<render::float4,16> shapes{};
};

// Draws camera-origin-relative geometry using the existing overlay triangle
// queue. Not a physical displacement or a readback from deterministic water.
class NereidRippleField {
public:
    static constexpr size_t kMaxRipples=256;
    void clear() {ripples_.clear();lastTick_=0;hasTick_=false;indexDirty_=true;}
    // Presentation quality only; default retains the original 16-slot ABI.
    void setShaderPacketBudget(size_t count){packetBudget_=std::clamp(count,size_t(1),size_t(16));}
    size_t shaderPacketBudget()const{return packetBudget_;}
    void setSpatialIndexEnabled(bool enabled){indexEnabled_=enabled;}
    const NereidRippleQueryStats& lastQueryStats()const{return queryStats_;}
    void setLimit(size_t max) {limit_=std::clamp(max,size_t(1),kMaxRipples);
        if(ripples_.size()>limit_){
            ripples_.erase(ripples_.begin(),ripples_.begin()+std::ptrdiff_t(ripples_.size()-limit_));
            indexDirty_=true;
        }
    }
    // Snapshot once per scene submission. Relative positions are computed
    // in double before conversion. Invalid/extreme sources use CPU fallback.
    std::shared_ptr<const render::NereidRippleSelectionSource> selectionSource(double originX,double originZ)const;
    render::NereidRippleSelectionQuery selectionQuery(
        std::shared_ptr<const render::NereidRippleSelectionSource> source,uint64_t waterId,
        double originX,double originZ,double minX,double maxX,double minZ,double maxZ,size_t maxPacket=16)const;
    size_t size()const{return ripples_.size();}
    const std::vector<NereidRipple>& ripples()const{return ripples_;}
    // Select at most sixteen nearest ripple rings for one water body.
    // A body snapshot uses Entity::packed()+1 as its ID; events contain
    // Entity::packed() directly. Render coordinates match WorldScene origin.
    // Not clipped by distance: a polygon or a wide lake can span kilometres.
    // The fragment shader gates each ring against the actual pixel position.
    NereidRippleShaderPacket shaderPacket(
            uint64_t waterId,double originX,double originZ,
            double targetX,double targetZ) const;
    std::array<render::float4,16> shaderRipples(
            uint64_t waterId,double originX,double originZ,
            double targetX,double targetZ) const {
        return shaderPacket(waterId,originX,originZ,targetX,targetZ).rings;
    }
    // Localized ocean/box tile selection. Excludes impulses whose current
    // annular wavefront cannot touch this tile; scores overlapping waves by
    // proximity to the tile centre. Work per tile is bounded by 256 pulses.
    NereidRippleShaderPacket shaderPacketForTile(
            uint64_t waterId,double originX,double originZ,
            double minX,double maxX,double minZ,double maxZ,size_t maxPacket=16) const;
    std::array<render::float4,16> shaderRipplesForTile(
            uint64_t waterId,double originX,double originZ,
            double minX,double maxX,double minZ,double maxZ) const {
        return shaderPacketForTile(waterId,originX,originZ,
                                   minX,maxX,minZ,maxZ).rings;
    }
    // Supplying the same simulated tick twice must not duplicate VFX events.
    // Call in ascending tick order; a rollback starts a new visual timeline.
    template<class EventCallback>
    void ingest(const std::vector<lib::nereid::WaterPresentationEvent>& events,
                uint32_t completedTick,EventCallback&& onEvent) {
        if(hasTick_ && completedTick==lastTick_)return;
        if(hasTick_ && completedTick<lastTick_){ripples_.clear();indexDirty_=true;}
        lastTick_=completedTick;hasTick_=true;
        const size_t old=ripples_.size();
        for(const auto& item:events) {
            const auto& e=item.event;
            if(e.tick!=completedTick || e.kind==lib::nereid::WaterInteractionKind::None)
                continue;
            // Callback is a host SpectraFX/audio hook; its implementation
            // must not modify authoritative ECS while the read phase runs.
            onEvent(item);
            note(item);
        }
        begin(old);
    }
    void ingest(const std::vector<lib::nereid::WaterPresentationEvent>& events,
                uint32_t completedTick) {
        ingest(events,completedTick,[](const auto&){});
    }
    // Independent render-time ageing: never feeds a simulation checksum.
    // Uses flow from the copied ECS water snapshot only.
    template<class ResolveCurrent>
    void advance(float deltaSeconds,ResolveCurrent&& current) {
        if(!std::isfinite(deltaSeconds) || deltaSeconds<=0)return;
        flow_.resize(ripples_.size()*2);
        for(size_t i=0;i<ripples_.size();++i) {
            const auto& r=ripples_[i];
            const Vec3 v=current(r.waterId,r.x,r.y,r.z);
            flow_[2*i]=v.x.toDouble();flow_[2*i+1]=v.z.toDouble();
        }
        grow(flow_,deltaSeconds);
    }
    void advance(float deltaSeconds) {
        advance(deltaSeconds,[](uint64_t,double,double,double){return Vec3{};});
    }
    // Environmental wind drift is visual only and independent from
    // WaterBody.flow (which remains authoritative for gameplay forces).
    template<class SampleWind>
    void applyVisualWind(float deltaSeconds,SampleWind&& sample) {
        if(!std::isfinite(deltaSeconds) || deltaSeconds<=0)return;
        wind_.resize(ripples_.size());
        for(size_t i=0;i<ripples_.size();++i)wind_[i]=sample(ripples_[i].x,ripples_[i].z);
        blow(wind_,deltaSeconds);
    }
    void applyVisualWind(float deltaSeconds,float east,float north,
                         float gust,float coupling) {
        applyVisualWind(deltaSeconds,[=](double,double) {
            return NereidVisualWind{east,north,gust,coupling};
        });
    }
    // Alpha-blended annular quads, generated only for currently live ripples.
    // World origin uses double subtraction before conversion to float,
    // avoiding far-world precision loss. Y is lifted slightly to avoid z-fight.
    void draw(render::Renderer3D& renderer,double originX,double originY,
              double originZ)const;
private:
    void note(const lib::nereid::WaterPresentationEvent& item);
    void begin(size_t old);
    void grow(std::span<const double> flow,float deltaSeconds);
    void blow(std::span<const NereidVisualWind> wind,float deltaSeconds);
    mutable NereidRippleIndex index_;
    mutable NereidRippleQueryStats queryStats_{};
    mutable bool indexDirty_=true;
    bool indexEnabled_=true;
    size_t packetBudget_=16;
    std::vector<NereidRipple> ripples_;
    std::vector<double> flow_; // of the last call, for its memory
    std::vector<NereidVisualWind> wind_;
    size_t limit_=kMaxRipples;
    uint32_t lastTick_=0;
    bool hasTick_=false;
};

} // namespace nemi::world

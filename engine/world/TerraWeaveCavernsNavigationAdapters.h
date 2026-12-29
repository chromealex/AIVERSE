#pragma once
// TerraWeave Caverns Stage41: projection of shared navigation DATA into
// existing engine/nav/NavMesh.h. Other solvers consume CaveNavigationGridView
// or CaveNavigationDataProvider directly; no algorithm is reimplemented.
#include "engine/world/TerraWeaveCavernsNavigationGraph.h"
#include "engine/world/TerraWeaveCavernsMultiNav.h"
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave::caverns {
class CaveSharedNavSource final {
public:
    CaveSharedNavSource(
        std::shared_ptr<const CaveNavigationDataProvider> provider,
        CaveNavConfig config,CaveAgentProfile agent={})
        :provider_(std::move(provider)),config_(config),agent_(agent){
        if(!provider_)throw std::invalid_argument("Caverns shared nav provider");
        validateCaveNav(config_);
        CaveNavigationDataProvider::validateProfile(agent_);
        if(agent_.traversal!=CaveTraversal::Ground &&
           agent_.traversal!=CaveTraversal::Climbing)
            throw std::invalid_argument(
                "Caverns 2.5D nav::Mesh requires supported ground/climb profile");
    }
    void spans(int32_t x,int32_t z,std::vector<nav::Span>& output)const{
        if(x<0||z<0||x>=config_.width||z>=config_.depth)return;
        for(const auto& [y,area]:column(x,z))output.push_back({Real::fromRatio(y,100),area});
    }
    bool link(int32_t x0,int32_t z0,uint32_t a,
              int32_t x1,int32_t z1,uint32_t b)const{
        if(x0<0||z0<0||x1<0||z1<0||
           x0>=config_.width||x1>=config_.width||
           z0>=config_.depth||z1>=config_.depth||
           std::abs(int64_t(x0)-x1)+std::abs(int64_t(z0)-z1)!=1)
            return false;
        const auto from=column(x0,z0),to=column(x1,z1);
        if(a>=from.size()||b>=to.size())return false;
        if(std::abs(from[a].first-to[b].first)>config_.maxStepCm)
            return false;
        return provider_->canTraverse(at(x0,z0,from[a].first),at(x1,z1,to[b].first),agent_,true);
    }
    uint64_t sourceRevision()const noexcept{return provider_->revision();}
private:
    PointCm at(int32_t x,int32_t z,int64_t y)const{
        return {config_.originXcm+int64_t(x)*config_.columnCm+config_.columnCm/2,y,
                config_.originZcm+int64_t(z)*config_.columnCm+config_.columnCm/2};
    }
    std::vector<std::pair<int64_t,uint16_t>> column(int32_t x,int32_t z)const{
        const PointCm p=at(x,z,0);
        auto floors=provider_->floors(p.x,p.z,config_.minYcm,config_.maxYcm,config_.verticalStepCm,config_.maxSpansPerColumn,agent_);
        if(floors.size()>config_.maxSpansPerColumn)throw std::length_error("Caverns shared NavMesh vertical span budget");
        return floors;
    }
    std::shared_ptr<const CaveNavigationDataProvider> provider_;
    CaveNavConfig config_{};
    CaveAgentProfile agent_{};
};
} // namespace nemi::terraweave::caverns

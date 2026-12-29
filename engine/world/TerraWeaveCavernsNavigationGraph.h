#pragma once
// TerraWeave Caverns Stage41: deterministic 3D graph adapter for existing
// A*, HPA*, flow-field and hybrid algorithm owners (or custom callbacks).
// This does NOT embed/copy any search algorithm; the solver controls
// open/closed sets, tie-breaking and goal heuristics.
#include "engine/world/TerraWeaveCavernsNavigationData.h"
#include "engine/nav/GraphSearch.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave::caverns {
struct CaveGraphCell {
    int32_t x=0,y=0,z=0;
    constexpr bool operator==(const CaveGraphCell&)const=default;
};
struct CaveGraphEdge {
    uint32_t to=0;
    uint32_t cost=0;  // integer cost, 0 forbidden
};
struct CaveGraphPortal {
    CaveGraphCell first{},second{};
    uint32_t firstNode=0,secondNode=0;
    uint32_t cost=0;
};
class CaveNavigationGridView {
public:
    explicit CaveNavigationGridView(
        std::shared_ptr<const CaveNavigationDataProvider> source,
        CaveGraphGrid grid,CaveAgentProfile agent={})
        :source_(std::move(source)),grid_(grid),agent_(agent) {
        if(!source_||!grid_.width||!grid_.height||!grid_.depth||
           grid_.cellCm<10||grid_.cellCm>10000||
           !grid_.maxCells||grid_.maxCells>1048576)
            throw std::invalid_argument("Caverns navigation grid");
        CaveNavigationDataProvider::validateProfile(agent_);
        if(grid_.width>grid_.maxCells ||
           grid_.height>grid_.maxCells/grid_.width ||
           grid_.depth>grid_.maxCells/(uint64_t(grid_.width)*grid_.height))
            throw std::length_error("Caverns navigation grid node budget");
        const PointCm end{
            grid_.origin.x+int64_t(grid_.width)*grid_.cellCm,
            grid_.origin.y+int64_t(grid_.height)*grid_.cellCm,
            grid_.origin.z+int64_t(grid_.depth)*grid_.cellCm};
        validatePoint(grid_.origin);
        validatePoint(end);
    }
    uint64_t sourceRevision()const noexcept{return source_->revision();}
    size_t size()const noexcept{
        return size_t(grid_.width)*grid_.height*grid_.depth;
    }
    uint32_t index(CaveGraphCell c)const {
        if(!inGrid(c))throw std::out_of_range("Caverns graph node index");
        return uint32_t((uint64_t(c.z)*grid_.height+uint32_t(c.y))*
                          grid_.width+uint32_t(c.x));
    }
    CaveGraphCell coordinates(uint32_t id)const {
        if(id>=size())throw std::out_of_range("Caverns graph node");
        const auto x=id%grid_.width;
        id/=grid_.width;
        const auto y=id%grid_.height;
        return {int32_t(x),int32_t(y),int32_t(id/grid_.height)};
    }
    PointCm centre(CaveGraphCell c)const {
        if(!inGrid(c))throw std::out_of_range("Caverns grid coordinates");
        const int64_t half=grid_.cellCm/2;
        return {grid_.origin.x+int64_t(c.x)*grid_.cellCm+half,
                grid_.origin.y+int64_t(c.y)*grid_.cellCm+half,
                grid_.origin.z+int64_t(c.z)*grid_.cellCm+half};
    }
    CaveNavigationCell sample(uint32_t node)const {
        return source_->sample(centre(coordinates(node)),agent_);
    }
    bool passable(uint32_t node)const{
        return sample(node).traversable;
    }
    // Deterministic directed neighbors in -X,+X,-Y,+Y,-Z,+Z order.
    // Existing grid solvers can use this as their stepOk/edge callback.
    // Flow fields reverse legal directed links when integrating costs.
    void neighbors(uint32_t node,std::vector<CaveGraphEdge>& output)const{
        std::array<int32_t,12> next{};
        if(node>=size())throw std::out_of_range("Caverns graph node");
        const int32_t count=source_->steps(grid_,node,agent_,next);
        output.clear();
        for(int32_t i=0;i<count;++i)output.push_back({uint32_t(next[size_t(i)*2]),uint32_t(next[size_t(i)*2+1])});
    }
    // Shared engine/nav solver edge adapter. This keeps existing cave
    // callers using CaveGraphEdge while all generic graph solvers operate
    // on nav::GraphEdge without duplicating their A*/flow code.
    void neighbors(uint32_t node,std::vector<nav::GraphEdge>& output)const{
        std::vector<CaveGraphEdge> edges;
        neighbors(node,edges);
        output.clear();
        output.reserve(edges.size());
        for(const auto edge:edges)output.push_back({edge.to,edge.cost});
    }
    // A* / HPA* region entrances and flow-field cluster borders consume the
    // same directed edges, including tunnels crossing +/-Y cell layers.
    std::vector<CaveGraphPortal> portals(uint32_t clusterWidth=16)const {
        if(!clusterWidth||clusterWidth>64)
            throw std::invalid_argument("Caverns cluster dimension");
        const auto gates=source_->gates(grid_,clusterWidth,agent_);
        std::vector<CaveGraphPortal> result;
        result.reserve(gates.size()/3);
        for(size_t i=0;i<gates.size();i+=3){
            const auto from=uint32_t(gates[i]),to=uint32_t(gates[i+1]);
            result.push_back({coordinates(from),coordinates(to),from,to,uint32_t(gates[i+2])});
        }
        return result;
    }
    const CaveGraphGrid& config()const noexcept{return grid_;}
    const CaveAgentProfile& profile()const noexcept{return agent_;}
    std::shared_ptr<const CaveNavigationDataProvider> source()const{
        return source_;
    }
private:
    bool inGrid(CaveGraphCell c)const noexcept{
        return c.x>=0&&c.y>=0&&c.z>=0&&
               uint32_t(c.x)<grid_.width&&
               uint32_t(c.y)<grid_.height&&
               uint32_t(c.z)<grid_.depth;
    }
    std::shared_ptr<const CaveNavigationDataProvider> source_;
    CaveGraphGrid grid_{};
    CaveAgentProfile agent_{};
};
} // namespace nemi::terraweave::caverns

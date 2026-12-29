#pragma once
// Experimental integer-only world policies. ECS authority/save/scheduling belongs to the caller.
// In Fledge: engine/fledge/processes.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>
namespace nemi::lib::worldprocess {
using I=std::int64_t;
struct Edge{std::size_t a=0,b=0;I strength=0;};
std::vector<bool> supported(std::size_t n,const std::vector<bool>& anchor,const std::vector<Edge>& bonds);
struct Flow{std::size_t from=0,to=0;I cap=0;};
// Input connections must be in a stable, caller-defined order.
bool diffuse(std::vector<I>& mass,const std::vector<Flow>& flows);
// Shared multi-species diffusion over a single stable directed edge list.
// Every species reads its own start-of-tick mass. Incoming mass cannot
// finance outgoing transfers until the next tick. False writes nothing.
struct DiffusionActivity {
    std::size_t directedFlows=0,activeFlows=0,transfers=0,activeSpecies=0;
};
// Species s has at place i `mass[s*places+i]`. `lean` has for each flow and species, in thousandths
// of the mean of both ends, what is added to the difference that drives it; or it is empty.
bool spread(std::vector<I>& mass,std::size_t places,const std::vector<Flow>& flows,
        const std::vector<I>& lean={},DiffusionActivity* activity=nullptr);
template<std::size_t N>
inline bool diffuseSpecies(std::array<std::vector<I>,N>& mass,
        const std::vector<Flow>& flows,DiffusionActivity* activity=nullptr){
    static_assert(N>0);
    const auto places=mass[0].size();
    std::vector<I> all;
    for(const auto& field:mass){
        if(field.size()!=places)return false;
        all.insert(all.end(),field.begin(),field.end());
    }
    if(!spread(all,places,flows,{},activity))return false;
    for(std::size_t s=0;s<N;++s)std::copy_n(all.begin()+std::ptrdiff_t(s*places),places,mass[s].begin());
    return true;
}
bool relax(I& pos,I rest,I stiffness);
struct AcousticEdge{std::size_t from=0,to=0;I loss=0;};
std::vector<I> audibility(std::size_t n,std::size_t source,I power,const std::vector<AcousticEdge>& edges);
std::vector<I> assignSlots(const std::vector<std::vector<std::size_t>>& preferences,std::size_t slots);
bool erode(I& depth,I wear);
std::vector<bool> energize(std::size_t n,const std::vector<bool>& sources,
                           const std::vector<std::pair<std::size_t,std::size_t>>& wires);
bool settle(std::vector<I>& cells,std::size_t width,std::size_t height,I capacity);
bool age(I& durability,I lossPerTick,I ticks);
std::vector<bool> shareKnowledge(std::vector<bool> known,
                                 const std::vector<std::pair<std::size_t,std::size_t>>& contacts);
} // namespace nemi::lib::worldprocess

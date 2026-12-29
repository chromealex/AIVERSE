// Native, read-only local wiring candidates. Explicit Wire entities remain
// the authority; proximity never silently adds or deletes a connection.
#pragma once
#include "engine/fledge/InPlace.h"
#include "engine/fledge/PlanetSteps.h"
#include "CircuitEcs.h"
#include "engine/world/WorldProcessSurfaceFrame.h"
#include "engine/sim/CommonComponents.h"

namespace nemi::circuit {
struct LocalWireCandidate {Entity node=kNullEntity;Real distance{};};
inline std::optional<std::vector<LocalWireCandidate>> localWireCandidates(
        const World& world,const game::Surface* surface,Entity source,
        Real radius,size_t maximum=64){
    namespace wp=lib::worldprocess;
    if(!fledge::soundReach(radius)||maximum>kMaxNodes||
       world.countExisting<Node>()>kMaxNodes)return {};
    const auto locate=[&](Entity e)->std::optional<wp::SurfaceFrame>{
        const auto* node=world.tryGetConst<Node>(e);
        const auto* tr=world.tryGetConst<Transform>(e);
        if(!world.alive(e)||!node||!node->enabled||!valid(*node)||!tr)return {};
        if(!fledge::soundPlace<Real>(fledge::inPlace<const Real,3>(tr->pos)))return {};
        return wp::surfaceFrame(surface,tr->pos);
    };
    const auto origin=locate(source);
    if(!origin)return {};
    std::vector<LocalWireCandidate> result;
    if(!maximum)return result;
    std::vector<Entity> nodes;std::vector<int64_t> ids;std::vector<Real> places;
    world.eachExistingConst<Node>([&](Entity e,const Node&){
        if(e==source)return;
        const auto target=locate(e);
        if(!target||!wp::sameSurfaceBody(*origin,*target))return;
        // Actual 3D chord includes altitude, unlike surface ground distance.
        // Position bounds keep the squared Fixed distance within range.
        nodes.push_back(e);ids.push_back(int64_t(e.packed()^(uint64_t(1)<<63))); // in the order of unsigned numbers
        places.insert(places.end(),{target->origin.x,target->origin.y,target->origin.z});
    });
    std::vector<int32_t> which(std::min(maximum,nodes.size()));std::vector<Real> far(which.size());
    const int many=fledge::nearWires<Real>(fledge::inPlace<const Real,3>(origin->origin),places,ids,radius,which,far);
    for(int i=0;i<many;++i)result.push_back({nodes[size_t(which[size_t(i)])],far[size_t(i)]});
    return result;
}
} // namespace nemi::circuit

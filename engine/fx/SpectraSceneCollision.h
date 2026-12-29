// What particles hit in the world of a game (engine/fledge/fx_surroundings.fdg). Read only, in the space of the particles.
#pragma once
#include "engine/render/Math3D.h"
#include <cstdint>
#include <functional>
#include <vector>

namespace nemi::fx {
struct SceneCollisionQuery {
    render::float3 from{},to{};
    float radius=0;
};
struct SceneCollisionHit {
    float fraction=1,penetration=0; // of the way before the hit; how deep it was inside at the beginning
    render::float3 normal{};
    uint64_t provider=0;
};
struct SceneCollisionStats {
    uint32_t queries=0,hits=0,invalid=0,budgetDenied=0;
};
class SceneCollisionRegistry {
public:
    using Sweep=std::function<bool(const SceneCollisionQuery&,SceneCollisionHit&)>;
    static constexpr size_t kMaxProviders=8;
    bool bind(uint64_t id,Sweep sweep);
    bool unbind(uint64_t id) {return std::erase_if(providers_,[id](const Provider& p){return p.id==id;})!=0;}
    // The nearest hit; of equal ones that with the lower number.
    bool sweep(const SceneCollisionQuery& q,SceneCollisionHit& result,SceneCollisionStats& stats) const;
private:
    struct Provider {
        uint64_t id;
        Sweep sweep;
    };
    std::vector<Provider> providers_; // by number
};

// Metres to the nearest surface, never more than there are; false where the field knows nothing.
using SceneSignedDistance=std::function<bool(render::float3,float&)>;
SceneCollisionRegistry::Sweep makeSceneSdfSweep(SceneSignedDistance field,float epsilon=0.001f);
} // namespace nemi::fx

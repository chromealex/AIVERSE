#pragma once
#include "engine/animation/fledge/Figures.h"
#include <algorithm>

namespace nemi::lib::animation {

// Presentation-world component; the numbers are in engine/fledge/traversal.fdg. Local cameras and remote rigs sample the
// same envelopes, with no writes to the motor or replicated transforms.
struct TraversalPresentation {
    enum class Move { Normal, WallRun, Grapple };
    float wall=0, pull=0, phase=0, lift=0;

    void update(Move move, render::float3 velocity, float dt) {
        static_assert(int(Move::WallRun)==1 && int(Move::Grapple)==2); // WALL and ROPE there
        const auto next=fledge::traversalNext({wall,pull,phase,lift},int(move),velocity,dt);
        wall=next.wall;pull=next.pull;phase=next.phase;lift=next.lift;
    }

    template<class Parameters> void writeParameters(Parameters& p) const {
        p.set("wallRun",wall);
        p.set("grapple",pull);
        p.set("wallRunPhase",phase);
        p.set("grappleLift",pull*lift);
    }

    // Model-local +Z forward. Keep the root at the host position. Both
    // baked crowds and skinned graphs receive the same body movement.
    render::mat4 body() const {
        if(wall==0 && pull==0)return {};
        const auto turns=fledge::traversalBody({wall,pull,phase,lift});
        return render::mat4::rotateZ(turns.x)*render::mat4::rotateX(turns.y);
    }

    // Apply once to a newly composed perspective camera each frame.
    void applyCamera(render::Camera& camera) const {
        if(camera.ortho || camera.useFrustumTangents || (wall==0 && pull==0))return;
        const float widening=fledge::traversalBody({wall,pull,phase,lift}).z;
        camera.fovY+=std::min(widening,std::max(0.f,3.f-camera.fovY));
    }
};

} // namespace nemi::lib::animation

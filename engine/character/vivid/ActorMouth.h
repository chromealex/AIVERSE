#pragma once
#include "HumanAppearance.h"
#include "engine/render/Animation.h"
#include <span>
#include <vector>

namespace nemi::vivid {

// Generated VividActors share this inner lip UV seam. Capture its local
// separations before upload releases the CPU morph data. Skinning moves both
// lips with the head, while the jaw and expression channels deform the seam.
// The arithmetic is Fledge: engine/fledge/mouth_shade.fdg.
class ActorMouth {
    std::vector<float> gaps_; // three places, then what each shape adds to them
    int node_=-1, teeth_=-1, tongue_=-1;
    uint64_t revision_=0;
    std::vector<render::Material> materials_;
public:
    void bind(const render::Model& model);
    // Metres in the authored actor space. Use the middle and both flanks,
    // clipping intersections independently before averaging.
    float opening(std::span<const render::NodePose> pose) const;
    // One instance per preview. The renderer borrows this vector until flush.
    const std::vector<render::Material>* overrideFor(const render::Model& model,
            std::span<const render::NodePose> pose,const HumanAppearance& look);
};
}

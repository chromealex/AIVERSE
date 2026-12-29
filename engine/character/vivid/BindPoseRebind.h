// VIVID native skeleton bind translation authoring.
// Stages immutable input into scratch and applies only a validated rebind.
// No gameplay ECS, alternative animation scheduler or GPU calls. In Fledge: engine/fledge/people_rig.fdg.
#pragma once
#include "RigAuthoring.h"
#include "engine/render/Model.h"
#include <cstddef>

namespace nemi::vivid {
class BindPoseRebind {
public:
    struct Result {
        std::size_t editedNodes=0;
        std::size_t reboundSkins=0;
        std::size_t influencedVertices=0;
    };
    // The new bind frame uses the authored local bone translations.
    // Existing mesh positions are deliberately retained: recomputing
    // inverseBind ensures the authored rest pose remains un-deformed,
    // while future MotionWeave animation uses the new skeleton bind frame.
    // This is *skeleton skin rebinding*, not bone-weight painting or
    // facial geometry sculpting. Morph target vertex IDs remain unchanged.
    static Result apply(render::Model& model,const RigAuthoring& edits);
};
} // namespace nemi::vivid

// VIVID facial-joint overlay on top of the immutable MotionWeave pose.
// VIVID does NOT own graph evaluation, IK, retarget or skeleton scheduling.
#pragma once
#include "HumanDNA.h"
#include "Face.h"
#include "engine/render/Model.h"
#include <array>
#include <cmath>
#include <vector>
#include <span>
#include <string>

namespace aiverse::vivid {
struct HumanRigBinding {
    int root=-1,head=-1,jaw=-1,leftEye=-1,rightEye=-1;
    // Node parents captured by compile(): compose() carries each facial
    // joint's overlay to its descendant nodes (e.g. iris/cornea parented to
    // an eyeball, teeth under a jaw). Empty = joints only (legacy).
    std::vector<int> parents;
    bool valid() const noexcept {return root>=0&&head>=0;}
    bool hasFacialJoints() const noexcept {return jaw>=0||leftEye>=0||rightEye>=0;}
    // Required root/head are mandatory; jaw/eyes can legitimately be
    // morph-only on imported scans. Reject mismatched skeleton hierarchy.
    static HumanRigBinding compile(const render::Model& model,const HumanRigDNA& dna);
    // Inputs and outputs are model-space node-world matrices. Never mutates
    // the MotionWeave pose or a shared skeletal animation cache.
    // Rejects invalid/non-finite facial controls without changing output.
    // Descendants of jaw/eye joints follow the joint's overlay.
    bool compose(std::span<const render::mat4> motionNodeMatrices,
                 std::span<render::mat4> output,
                 const FaceFrame& face,
                 float intensity=1.0f) const noexcept;
};
// Node-world matrix with unit-length basis columns: the rigid frame used to
// draw separately built groom cards on a (non-uniformly scaled) head node.
inline render::mat4 humanRigidMatrix(render::mat4 m) noexcept {
    for(int col=0;col<3;++col) {
        float lengthSq=0;
        for(int row=0;row<3;++row)lengthSq+=m.at(row,col)*m.at(row,col);
        const float inv=1.0f/std::sqrt(lengthSq>0.00001f?lengthSq:0.00001f);
        for(int row=0;row<3;++row)m.at(row,col)*=inv;
    }
    return m;
}
} // namespace aiverse::vivid

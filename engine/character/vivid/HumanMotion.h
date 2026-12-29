#pragma once
// How people stand and breathe in a preview, and skeletons that follow another one: engine/fledge/people_motion.fdg. Presentation only.
#include "engine/render/Animation.h"
#include <string>
#include <vector>

namespace nemi::vivid {

// The name of a joint without path and number, in the words of this engine: "wardrobe/LeftForeArm_12" is "lowerarm_l".
std::string humanBoneSemantic(const std::string& name);

// A clip of 6 s for a pose of humanPreviewPoses: breath, small moves of arms and head, for "relaxed" and "portrait" the weight on one leg and
// the other with feet that stay; with faceIdle also blinks, gaze and a slight smile. Throws std::invalid_argument for a wrong pose.
render::AnimClip humanPreviewClip(const render::Model& model, int poseIndex, bool faceIdle);

// Runtime skeleton follow for packages with several skin rigs (MetaHuman body, outfit pieces, face).
// Clips that are authored per rig (the preview idle turns each rig's spine/arms by the same world
// delta about its *own* bind frames) leave rigs with different binds apart: garments skinned to an
// outfit rig then tear against the body (measured on Bruce's jacket: 768 triangles stretched > 1.8x
// by the idle alone). After all layers are sampled, every joint of a non-reference rig with a
// same-name joint in the reference rig (the first rig with two complete legs) is set to follow it in
// world space: world = referenceWorld * referenceBind^-1 * ownBind. Joints without a counterpart
// (facial, cloth helpers) keep their local pose under the followed parents.
struct HumanRigFollow {
    int reference = -1;
    std::vector<int> order;             // nodes of follower rigs, parents first
    std::vector<int> counterpart;       // per node: reference-rig joint, or -1
    std::vector<render::mat4> offset;   // per node: referenceBind^-1 * ownBind
    int followers = 0, joints = 0;
    bool empty() const { return order.empty(); }
    static HumanRigFollow build(const render::Model& model);
    // `world` receives the model-space matrices of the final pose (all rigs).
    void apply(const render::Model& model, render::Pose& pose, std::vector<render::mat4>& world) const;
private:
    std::vector<int> parents_;
};

} // namespace nemi::vivid

// In Fledge: engine/fledge/people_rig.fdg.
#include "HumanRig.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
FaceJoints joints(const HumanRigBinding& b) { return {b.root, b.head, b.jaw, b.leftEye, b.rightEye}; }
} // namespace

HumanRigBinding HumanRigBinding::compile(const render::Model& model, const HumanRigDNA& dna) {
    HumanRigBinding b;
    b.root = model.findNode(dna.rootBone);
    b.head = model.findNode(dna.headBone);
    b.jaw = model.findNode(dna.jawBone);
    b.leftEye = model.findNode(dna.leftEyeBone);
    b.rightEye = model.findNode(dna.rightEyeBone);
    b.parents.reserve(model.nodes.size());
    for (const auto& node : model.nodes) b.parents.push_back(node.parent);
    const ThreadMemory memory;
    if (nemi_fdg_joints_check(items(std::span(b.parents)), joints(b)) != 0) throw std::invalid_argument(nemi_fdg_error());
    return b;
}
bool HumanRigBinding::compose(std::span<const render::mat4> input, std::span<render::mat4> out, const FaceFrame& face, float strength) const noexcept {
    if (input.data() == out.data()) return false; // the pose of MotionWeave stays as it is
    const SmallMemory memory;
    return nemi_fdg_joints_face(joints(*this), items(std::span(parents)), items(input), view(face.values), strength, items(out));
}
} // namespace nemi::vivid

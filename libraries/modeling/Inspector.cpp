// Modeling library: what an author sees of a model besides its picture (docs/model-inspector.md). The work is in
// engine/fledge/model_inspect.fdg.
#include "SceneRows.h"
#include <nemilib/modeling/Inspector.h>
#include <cmath>

namespace nemi::modeling {

Json inspectModel(const Model& model, const Json& settings, const Json& request) {
    return inspectPose(model, settings, samplePose(model, request), number(request["time"], 0, "time"));
}

Json inspectPose(const Model& model, const Json& settings, const Pose& pose, float time) {
    require(pose.size() == model.nodes.size() && std::isfinite(time), "invalid inspection pose");
    return SceneRows(model, pose).seen("inspect", {settings, same(time)});
}

} // namespace nemi::modeling

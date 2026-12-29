#include "engine/physics/MeshImpactLimit.h"

#include "engine/fledge/Call.h"

namespace nemi::physics {
using namespace fledge::detail;

MeshImpactPolicy meshImpactPolicyNamed(const std::string& name) { return MeshImpactPolicy(nemi_fdg_mesh_impact_policy(given(name))); }
int meshImpactLimitOf(double number) { return nemi_fdg_mesh_impact_limit(number); }

} // namespace nemi::physics

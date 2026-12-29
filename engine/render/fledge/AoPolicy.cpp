// Calls ao_policy.fdg and the checks of ao_capture.fdg and ao_sources.fdg that need no model.
#include "engine/render/HybridAoScenePolicy.h"
#include "engine/render/HybridAoReceiverRegion.h"
#include "engine/render/LumaWeaveHybridAoSoftwarePublication.h"
#include "engine/render/LumaWeaveHybridAoAlphaRegistry.h"
#include "engine/fledge/Call.h"
#include <cstddef>

namespace nemi::render::hybrid {
using namespace fledge::detail;

static_assert(sizeof(SceneAoPolicy) == sizeof(AoPolicy) && offsetof(SceneAoPolicy, temporal) == offsetof(AoPolicy, steady) &&
              offsetof(SceneAoPolicy, regionHalfExtent) == offsetof(AoPolicy, half_width) && offsetof(SceneAoPolicy, nativeValidationMegaWork) == offsetof(AoPolicy, proof_work));
static_assert(sizeof(SceneAoPlan) == sizeof(AoPlan) && offsetof(SceneAoPlan, historyWork) == offsetof(AoPlan, history_work));
static_assert(sizeof(HybridAoSoftwareCertificate) == sizeof(AoCertificate) && offsetof(HybridAoSoftwareCertificate, transmissionTolerance) == offsetof(AoCertificate, tolerance));
static_assert(sizeof(HybridAoReceiverRegion) == sizeof(AoRegion) && offsetof(HybridAoReceiverRegion, halo) == offsetof(AoRegion, halo));
static_assert(sizeof(SceneAoEye) == sizeof(AoEye) && sizeof(SceneAoTold) == sizeof(AoTold) && offsetof(SceneAoTold, width) == offsetof(AoTold, width) &&
              offsetof(SceneAoTold, poseSources) == offsetof(AoTold, poses));
static_assert(sizeof(HybridAoResourceAlphaPolicy) == sizeof(AoPageRules) && offsetof(HybridAoResourceAlphaPolicy, alphaError) == offsetof(AoPageRules, alpha_error));
static_assert(sizeof(HybridAoReactiveBox) == sizeof(AoBox));

bool SceneAoPolicy::valid() const { return nemi_fdg_ao_policy_good(value(*this)); }
SceneAoPlan planSceneAo(const SceneAoPolicy& p, uint32_t width, uint32_t height, bool backendReady, bool coverageReady, bool reflectionReplay) {
    return value(nemi_fdg_ao_policy_plan(value(p), width, height, backendReady, coverageReady, reflectionReplay));
}
SceneAoEyeMove sceneAoEyeMove(const SceneAoEye& last, const SceneAoEye& now, float radius) {
    const SmallMemory memory;
    return SceneAoEyeMove(nemi_fdg_ao_eye(value(last), value(now), radius));
}
std::string sceneAoStatus(const SceneAoTold& told) {
    const ThreadMemory memory;
    return text(nemi_fdg_ao_tell(value(told)));
}

bool HybridAoSoftwareCertificate::valid() const { return nemi_fdg_ao_certified(value(*this)); }

bool HybridAoReceiverRegion::valid() const noexcept { return nemi_fdg_ao_region_good(value(*this)); }
bool HybridAoReceiverRegion::contains(float x, float y, float z) const noexcept { return nemi_fdg_ao_region_holds(value(*this), {x, y, z}); }
double hybridAoRegionMinHalo(float radius, float bias, float epsilon, float distanceError, float boundsPadding) noexcept {
    return nemi_fdg_ao_region_halo(radius, bias, epsilon, distanceError, boundsPadding);
}
bool validHybridAoReceiverYBounds(const float (&b)[4]) noexcept { return nemi_fdg_ao_region_sides({b[0], b[1], b[2], b[3]}, true); }
bool validHybridAoReceiverBounds(const float (&b)[4]) noexcept { return nemi_fdg_ao_region_sides({b[0], b[1], b[2], b[3]}, false); }

bool HybridAoResourceAlphaPolicy::valid() const { return nemi_fdg_ao_page_rules(value(*this)); }

bool HybridAoReactiveBox::valid() const noexcept { return nemi_fdg_ao_box_good(value(*this), 2000000.f); }
bool HybridAoReactiveBox::contains(float x, float y, float z) const noexcept { return nemi_fdg_ao_box_holds(value(*this), {x, y, z}); }
void HybridAoReactiveBox::merge(const HybridAoReactiveBox& other) noexcept { *this = value(nemi_fdg_ao_joined(value(*this), value(other))); }
bool HybridAoReactiveHistory::valid() const noexcept {
    const AoChange m{.world = world, .revision = revision, .sequence = sequence, .before = previousSequence, .halo = halo, .count = count, .on_card = gpuBounds, .poses = poseSources};
    return nemi_fdg_ao_moved_good(m, items(std::span(boxes)));
}
void HybridAoReactiveHistory::add(HybridAoReactiveBox b) noexcept { count = uint32_t(nemi_fdg_ao_put_box(items(std::span(boxes)), int32_t(count), value(b))); }
} // namespace nemi::render::hybrid

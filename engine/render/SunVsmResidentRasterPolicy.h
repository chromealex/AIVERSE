#pragma once
#include <cstdint>
#include <array>
#include <cstddef>
#include <string_view>

namespace nemi::render {
// An explicit per-item role, independent of frustum reculling. Ordinary
// items retain all existing visibility, material and shadow-batch tests.
// Deliberate per-submission experiment; ordinary coarse routing remains
// conventional. No production host opts into this directional permission.
enum class SunVsmCoarseReceiverMode : uint8_t { Conventional, DiagnosticDirectional };

enum class SunVsmResidentSelection : uint8_t {
    ExactOnly, PreferCoarseConventional, PreferCoarseDirectional
};
struct SunVsmResidentBenchmarkPolicy {
    SunVsmResidentSelection selection=SunVsmResidentSelection::ExactOnly;
    float errorPixels=1.f;
    bool refused=false;
};
// Pure host policy. The existing fixed-terrain/checked/resident gates and
// an additional explicit experimental gate must all hold. Invalid input
// retains the exact lane, never enables coarse by accident. Discrete
// pixel thresholds keep benchmark A/B configurations reproducible.
SunVsmResidentBenchmarkPolicy sunVsmResidentBenchmarkPolicy(
        bool fixedTerrain,bool checked,bool resident,bool experiment,
        std::string_view mode,std::string_view pixels) noexcept; // engine/fledge/sun_costs.fdg
constexpr const char* sunVsmResidentSelectionName(SunVsmResidentSelection selection) noexcept {
    switch(selection){
    case SunVsmResidentSelection::ExactOnly:return "exact";
    case SunVsmResidentSelection::PreferCoarseConventional:return "coarse-conventional";
    case SunVsmResidentSelection::PreferCoarseDirectional:return "coarse-directional";
    }
    return "invalid";
}

enum class SunVsmResidentRasterRole : uint8_t {
    Ordinary,
    OriginalShadowAndAuxiliary,
    CameraReceiver
};

// Phase 0 owns all conventional shadow views. The original also owns
// explicitly non-main colour views (reflection/probe); its shadow batch
// still cannot become a colour draw. Main-camera material/surface capture
// replays the same receiver as main colour, not the original geometry.
bool sunVsmResidentRasterAllowed(SunVsmResidentRasterRole role,
        int phase,bool mainView,bool auxiliary,bool primaryReceiverCapture) noexcept;
// Diagnostic direct indexed submission buckets, not GPU timing or pixel
// coverage. The flags identify the actual renderer pass, not a second view.
enum class SunVsmResidentRasterPass : uint8_t {
    SunNear, SunFar, Spot, ProbeShadow, WaterReflection, PlanarMirror,
    ProbeColour, Camera, MaterialReceiver, SurfaceReceiver, Count
};
SunVsmResidentRasterPass sunVsmResidentRasterPass(
        int phase,bool mainView,bool auxiliary,bool far,bool probe,
        bool mirror,bool material,bool surface) noexcept;
struct SunVsmResidentRasterStats {
    static constexpr std::size_t kPasses=static_cast<std::size_t>(SunVsmResidentRasterPass::Count);
    std::array<uint64_t,kPasses> originalTriangles{},receiverTriangles{};
    uint64_t checkedDrawFailures=0,unexpectedPasses=0;
    void record(SunVsmResidentRasterRole role,SunVsmResidentRasterPass pass,uint64_t triangles) noexcept {
        if(role==SunVsmResidentRasterRole::Ordinary)return;
        const auto n=static_cast<std::size_t>(pass);
        if(n>=kPasses){++unexpectedPasses;return;}
        (role==SunVsmResidentRasterRole::OriginalShadowAndAuxiliary?
            originalTriangles:receiverTriangles)[n]+=triangles;
    }
};
} // namespace nemi::render

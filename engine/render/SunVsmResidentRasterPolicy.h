#pragma once
#include <cstdint>

namespace aiverse::render {
// An explicit per-item role, independent of frustum reculling. Ordinary
// items retain all existing visibility, material and shadow-batch tests.
enum class SunVsmResidentRasterRole : uint8_t {
    Ordinary,
    OriginalShadowAndAuxiliary,
    CameraReceiver
};

// Phase 0 owns all conventional shadow views. The original also owns
// explicitly non-main colour views (reflection/probe); its shadow batch
// still cannot become a colour draw. Main-camera material/surface capture
// replays the same receiver as main colour, not the original geometry.
constexpr bool sunVsmResidentRasterAllowed(SunVsmResidentRasterRole role,
        int phase,bool mainView,bool auxiliary,bool primaryReceiverCapture) noexcept {
    switch(role){
    case SunVsmResidentRasterRole::Ordinary: return true;
    case SunVsmResidentRasterRole::OriginalShadowAndAuxiliary:
        return phase==0 || (phase==1 && !mainView && auxiliary);
    case SunVsmResidentRasterRole::CameraReceiver:
        return phase==1 && mainView && (!auxiliary || primaryReceiverCapture);
    }
    return false;
}
} // namespace aiverse::render

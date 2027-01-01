// Nemi XR · no native AR backend in this build (stage X8). ARCore: engine/xr/ArCoreBackend.cpp (NEMI_ARCORE),
// ARKit: engine/xr/ArKitBackend.cpp (NEMI_ARKIT).
// GPU-TWIN: exempt — stub, no computation.
#include "engine/xr/ArNativeBackend.h"

namespace nemi::xr {

std::unique_ptr<ArBackend> makeNativeArBackend(std::string* why) {
    if (why) *why = "this build has no native AR backend (Android: NEMI_ARCORE, iOS: NEMI_ARKIT; web: WebXR host)";
    return nullptr;
}

void nativeArSetDisplay(ArBackend&, int, int, int) {}

} // namespace nemi::xr

#include "engine/platform/android/SurfaceRecovery.h"
int main() {
    aiverse::platform::detail::SurfaceRecovery r;
    if (r.pending || r.delayMs()!=-1) return 1;
    for (int i=1;i<=3;++i) {
        if (!r.failed(false) || r.delayMs()!=50*i) return 2;
        r.pending=false; // surface made current, subsequent swap fails
    }
    if (r.failed(false) || r.pending) return 3;
    r.presented();
    if (!r.failed(false) || r.delayMs()!=50) return 4;
    if (r.failed(true) || r.pending) return 5;
    return 0;
}

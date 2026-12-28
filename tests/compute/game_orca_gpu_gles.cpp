// Runtime CPU/GPU switch of the game's ORCA solve on OpenGL ES 3.1: checksums must not depend on the path. Exit 77 = skip.
#include "GameOrcaGpuCheck.h"
#include "apps/twinbench/GlesHeadless.h"
#include "engine/gfx/Gfx.h"
int main() {
    nemi::twinbench::Context context;
    if (!nemi::twinbench::gles31Ready(context)) return 77;
    auto d = nemi::gfx::createGLDevice(nemi::gfx::Backend::GLES3);
    if (!d) return 1;
    return nemi::compute_check::runGameOrcaGpuCheck(*d, "GLES", [] {   // a second device on the same context
        return nemi::gfx::createGLDevice(nemi::gfx::Backend::GLES3);
    });
}

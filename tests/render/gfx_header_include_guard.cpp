// Keep this first include identical to RenderDeviceLifetime.h; the second
// reproduces the relative spelling in the reported AppleClang failure.
#include "engine/gfx/Gfx.h"
#ifndef NEMI_ENGINE_GFX_GFX_H_INCLUDED
#error Gfx.h needs an identity-independent include guard
#endif
#include "engine/fx/../gfx/Gfx.h"
// A real separate file (CMake COPYONLY), not just an alternate spelling.
#include "nemi-gfx-header-alias/Gfx.h"

int main() {
    nemi::gfx::BufferHandle handle{};
    return handle.valid() ? 1 : 0;
}

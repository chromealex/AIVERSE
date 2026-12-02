// Keep this first include identical to RenderDeviceLifetime.h; the second
// reproduces the relative spelling in the reported AppleClang failure.
#include "engine/gfx/Gfx.h"
#ifndef AIVERSE_ENGINE_GFX_GFX_H_INCLUDED
#error Gfx.h needs an identity-independent include guard
#endif
#include "engine/fx/../gfx/Gfx.h"
// A real separate file (CMake COPYONLY), not just an alternate spelling.
#include "aiverse-gfx-header-alias/Gfx.h"

int main() {
    aiverse::gfx::BufferHandle handle{};
    return handle.valid() ? 1 : 0;
}

// TerraWeave lossless packing of inactive CPU wind overlays (no GPU readback).
#pragma once
#include "engine/render/TerraWeaveHorizonWindPatch.h"

namespace nemi::terraweave {
// Puts the vertices away packed. False if they are away already, not valid, or would not get smaller.
bool compressHorizonForestWindOverlay(HorizonForestWindOverlay& overlay);
// Brings them back exactly as they were. False if they were not away.
bool restoreHorizonForestWindOverlay(HorizonForestWindOverlay& overlay);
} // namespace nemi::terraweave

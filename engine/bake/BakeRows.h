// Rows of engine/fledge/bake_files.fdg for the .cpp files of this folder.
#pragma once
#include "LightmapData.h"
#include "engine/fledge/Call.h"

namespace nemi::bake {
inline LightmapRegion region(const BakeSpot& s) { return {uint16_t(s.page), {s.scale, s.scale_y, s.shift, s.shift_y}}; }
} // namespace nemi::bake

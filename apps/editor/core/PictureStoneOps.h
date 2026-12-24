#pragma once
#include "Workspace.h"

namespace aiverse::editor {
// terrain_picture_stones: finds the stones of a terrain layer's texture and gives them bodies in terrain.groundCover.
// `terrain`: the visual terrain block of the project.
Json pictureStones(Workspace& ws, const Json& terrain, const Json& params);
} // namespace aiverse::editor

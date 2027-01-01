#pragma once
#include "Workspace.h"

namespace nemi::editor {
// The stones that "texture" shows, with heights of the picture "height" or of the "normal" map: their number, the "largest" and the "smallest"
// in parts of the picture. They are written to "file" if it is not "". "minSize", "maxSize" and "depth" are parts of the picture too.
Json pictureStones(Workspace& ws, const Json& with);
} // namespace nemi::editor

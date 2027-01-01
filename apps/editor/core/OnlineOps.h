// The online backend of the open game for the operations in Fledge (see OnlineOps.cpp).
#pragma once
#include "Workspace.h"

namespace nemi::editor {
// What the game client makes of `block`, or of the project's own one for null: "error" or "configured" and "compatibilityKey", and "modes".
Json onlineClient(const Workspace& ws, const Json& block);
void registerOnlineOps(Workspace& ws);
}

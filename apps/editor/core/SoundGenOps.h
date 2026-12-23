// Sound generation for agents (MCP) and the Studio Sound Generator panel (SoundGenOps.cpp).
#pragma once
#include "Workspace.h"

namespace aiverse::editor {
void registerSoundGenOps(Workspace& ws);
void registerSoundSpaceOps(Workspace& ws);      // SoundSpaceOps.cpp
// audio.json of the open game. Saving first loads the bank into a silent engine and throws when it is refused.
Json readAudioBank(const Workspace& ws);
void saveAudioBank(Workspace& ws, const Json& bank, const std::string& what);
}

#pragma once
#include <string>
#include "engine/data/Json.h"

namespace aiverse::editor {
class Workspace;
// Versioned, synchronous UTF-8 JSON boundary. No C++ objects or allocators
// cross the module boundary. The receiver copies the reply before return.
using PluginReply = void (*)(void*, int, const char*);
using PluginRequest = void (*)(const char*, const char*, const char*, void*, PluginReply);
Json manageStudioPlugins(const std::string& engineDir, const std::string& action);
bool dependentStudioOp(const std::string&);
Json dependentStudioPanel(const std::string&);
void registerStudioPlugins(Workspace&);
const std::string& studioPluginScript();
const std::string& studioPluginStyle();
}

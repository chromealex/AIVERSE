#pragma once
#include <string>

namespace aiverse::editor {
class Workspace;
// Versioned, synchronous UTF-8 JSON boundary. No C++ objects or allocators
// cross the module boundary. The receiver copies the reply before return.
using PluginReply = void (*)(void*, int, const char*);
using PluginRequest = void (*)(const char*, const char*, const char*, void*, PluginReply);
void registerStudioPlugins(Workspace&);
const std::string& studioPluginScript();
const std::string& studioPluginStyle();
}

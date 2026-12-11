#pragma once
#include <string>
#include "engine/data/Json.h"

namespace aiverse::editor {
class Workspace;
// Versioned, synchronous UTF-8 JSON boundary. No C++ objects or allocators
// cross the module boundary. The receiver copies the reply before return.
using PluginReply = void (*)(void*, int, const char*);
using PluginRequest = void (*)(const char*, const char*, const char*, void*, PluginReply);
// Catalog actions: status, refresh, install, update, remove. `id` names a catalog plugin for the last three.
Json manageStudioPlugins(const std::string& engineDir, const std::string& action, const std::string& id = {});
// Windows that installed plugins add to the Window menu:
// [{panel:"plugin:<id>/<window>", plugin, window, title, titles:{lang:title}, kind:"html"|"extension", ready, reason}].
Json studioPluginWindows();
// One HTML window of an installed aiverse-panel-1 package, verified against its manifest: {html}.
Json studioPluginWindow(const std::string& plugin, const std::string& window);
bool dependentStudioOp(const std::string&);
Json dependentStudioPanel(const std::string&);
void registerStudioPlugins(Workspace&);
const std::string& studioPluginScript();
const std::string& studioPluginStyle();
}

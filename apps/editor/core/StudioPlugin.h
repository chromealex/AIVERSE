#pragma once
#include <string>
#include "engine/data/Json.h"

namespace aiverse::editor {
class Workspace;
// Versioned, synchronous UTF-8 JSON boundary. No C++ objects or allocators
// cross the module boundary. The receiver copies the reply before return.
using PluginReply = void (*)(void*, int, const char*);
using PluginRequest = void (*)(const char*, const char*, const char*, void*, PluginReply);
// Catalog actions: status, refresh, install, update, remove, enable, disable. `id` names a plugin for the last five.
// `progress` reads the running install's download state ({active, id, phase, received, total}) without the manager.
Json manageStudioPlugins(const std::string& engineDir, const std::string& action, const std::string& id = {});
// Windows that installed plugins add to the Window menu:
// [{panel:"plugin:<id>/<window>", plugin, window, title, titles:{lang:title}, kind:"html"|"extension", ready, reason}].
Json studioPluginWindows();
// One HTML window of an installed aiverse-panel-1 package, verified against its manifest: {html}.
Json studioPluginWindow(const std::string& plugin, const std::string& window);
// Installed native packages (plugin.json) load once at start through one generic loader, in dependency order,
// skipping plugins disabled in Plugin Manager. The package ABI selects the entry points; see
// docs/handoff/studio-html5/plugin-extensions.md.
// True when `op` belongs to a loaded plugin whose operations need the open project (expectedProject).
bool dependentStudioOp(const std::string&);
// {script, style} of a loaded plugin that has its own windows.
Json dependentStudioPanel(const std::string&);
// {script, style} of a loaded plugin that extends a built-in tool panel (modeling, simulation_profiler), or null.
Json studioPluginExtension(const std::string& panel);
void registerStudioPlugins(Workspace&);
}

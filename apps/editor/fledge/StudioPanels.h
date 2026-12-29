#pragma once
// Which operations of the editor each panel of Studio may run and which of them only read, and the paths that data files of a project name.
// The code is Fledge (studio_tools.fdg).
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

std::vector<std::string> studioPanelOps(std::string_view panel); // none for a panel that is not known
bool studioPanelMayRun(std::string_view op);                      // any panel
bool studioPanelOnlyReads(std::string_view op);                   // no step to undo and no new reading of the document
bool studioRequestChanges(std::string_view method);                // "studio.newMap": the page reads the document anew
int studioPreviewKey(std::string_view code);                       // "KeyA" 0 ... "KeyZ" 25, "ShiftLeft", "ShiftRight", -1 for others
std::string studioOpLabel(std::string_view op);                   // "terrain_paint_material" is "Terrain paint material" in the history
std::vector<std::string> quotedFiles(std::string_view text);      // files of the project in quotes, for the audit of assets

} // namespace nemi::fledge

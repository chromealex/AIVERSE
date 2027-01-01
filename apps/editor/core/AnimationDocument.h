// Animation graphs for the C++ of the editor; the work is in apps/editor/fledge/graph_drafts.fdg.
#pragma once
#include "apps/editor/fledge/EditorOps.h"

namespace nemi::editor::animation {
inline Json makeGraph() { return fledge::editorStep("graph_drafts", "new_graph", Json::object()); }
// Each node after those that it takes a pose from; throws without a change for a graph that has no such order.
inline void sort(Json& graph) { graph = fledge::editorStep("graph_drafts", "sort", graph); }
} // namespace nemi::editor::animation

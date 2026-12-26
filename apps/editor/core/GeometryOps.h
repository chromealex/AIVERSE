#pragma once
#include <string>

namespace nemi::editor {
class Workspace;
std::string configuredGeometryScene(const Workspace& ws);
void registerGeometryOps(Workspace& ws);
}

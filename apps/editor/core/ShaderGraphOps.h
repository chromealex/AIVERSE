#pragma once
#include "Workspace.h"
#include <optional>
namespace nemi::editor { std::optional<Json> shaderAnswer(const Workspace& ws,const std::string& what,const Json& with); }

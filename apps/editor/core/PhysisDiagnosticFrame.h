#pragma once
#include "engine/data/Json.h"

namespace nemi {
class World;
namespace editor {
Json readPhysisGameFrame(const World* world, const Json& params);
}
}

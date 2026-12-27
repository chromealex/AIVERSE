// Compatibility alias for former unit model-preparation host service.
// The real CPU worker implementation is shared by all project games.
#pragma once
#include "engine/render/ModelPreparationService.h"
namespace nemi::game::view_adapter {
using GameModelPreparationService=::nemi::render::ModelPreparationService;
}

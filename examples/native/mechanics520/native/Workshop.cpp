#include <nemilib/mechanics/project/ProjectMechanics.h>

std::unique_ptr<nemi::game::NativeModule> createWorkshopMechanics() {
    return nemi::lib::mechanics::authoring::createProjectMechanics();
}

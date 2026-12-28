#include "PlanetDemoModule.h"
std::unique_ptr<nemi::game::NativeModule> createWorldProcessesModule() {
    return nemi::examples::planet_processes::create();
}

// Copy this native/ module into any Nemi project and enable
// {"id":"world_processes"} in rules.json/nativeModules.
#include "nemilib/world/WorldProcessesNativeModule.h"
std::unique_ptr<nemi::game::NativeModule> createWorldProcessesModule() {
    return nemi::lib::worldprocess::createWorldProcessesNativeModule();
}

// Match every other guard. An old binary must be refused before the host invokes any factory.
#include "engine/game/NativeAbi.h"
#include <cstdlib>

NEMI_NATIVE_API const nemi::game::NemiNativeModuleAbi* aiverse_native_module_abi_v1() {
    using namespace nemi::game;
    static_assert(NEMI_TEST_OLD_ABI < kNativeModuleAbi);
    static const NemiNativeModuleAbi table{
        NEMI_TEST_OLD_ABI, sizeof(NativeModule), sizeof(NativeState), nativeToolchainId(), "pulse", 1,
        []() -> NativeModule* { std::abort(); }, [](NativeModule*) { std::abort(); }};
    return &table;
}

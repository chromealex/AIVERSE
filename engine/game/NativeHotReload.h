// Desktop Debug hot reload of project native modules (docs/livepatch.md, Stage 35). Loads a shared library built
// from the module's sources (aiverse_native_module_hot in CMake), checks the C ABI (NativeAbi.h) and offers the new
// code version to NativeModules under the library's SHA-256. Activation is a LivePatch Kind Logic edit of target
// code:<id> with payload {"code":"<sha256>"}; rollback is {"code":"static"} or the Session rollback.
//
// Not on iOS/Android/Web; hosts enable it only in Debug builds (no executable code loading there; those use the next build or the
// Stage 36 hot relaunch). Libraries come only from a folder the host chose (its own build output); packets carry
// only the content hash, never a path or code. Loaded libraries stay loaded for the life of the process: Lua
// functions, rollback and older code versions may still refer to them, so none is ever unloaded.
#pragma once
#include <memory>
#include <optional>
#include <string>
#include "Native.h"

namespace aiverse::game {

struct LoadedNativeCode {
    std::string id, sha256;
    uint32_t version = 0;
    std::shared_ptr<NativeModule> instance;   // the deleter keeps the library loaded
};

bool nativeHotReloadAvailable() noexcept;
// Loads `path` (copied first to a unique temporary name, so a rebuilt library at the same path loads again), checks
// the ABI and the module id. Refuses with *why on any mismatch.
std::optional<LoadedNativeCode> loadNativeCode(const std::string& path, const std::string& expectedId, std::string* why);
// Scans `folder` for libraries named <id>.* / lib<id>.* and offers every valid one to `modules`. Returns the hashes
// offered. The folder is host configuration (for example $BUILD/livepatch-modules), never a patch input.
std::vector<std::string> offerNativeCodeFolder(NativeModules& modules, const std::string& folder, const std::string& id,
                                               std::string* why);

} // namespace aiverse::game

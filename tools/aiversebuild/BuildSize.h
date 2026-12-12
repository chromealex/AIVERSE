#pragma once
// Shipped build size settings (docs/build-size.md), read from game.json for one packaging target.
#include "engine/data/Json.h"
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::build {

// game.json "packaging.optimizeSize" (default true), or the same key under "packaging.targets.<target>"
// (wins): packaged Release clients drop unreached code and data sections, strip the symbol table and leave
// out shader text the target's graphics backend never compiles (CMake AIVERSE_RELEASE_SIZE). Debug is never
// size-optimised (LivePatch, MARKUP, the Agent Bridge, debuggers).
inline bool releaseSizeOn(const Json& game, const std::string& target, const std::string& config) {
    if (config != "Release") return false;
    const Json& packaging = game["packaging"];
    const Json& perTarget = packaging["targets"][target];
    const Json& value = perTarget.has("optimizeSize") ? perTarget["optimizeSize"] : packaging["optimizeSize"];
    if (value.isNull()) return true;
    // Json has no type test for booleans: anything else returns the default it is given.
    if (value.boolean(false) != value.boolean(true)) throw std::runtime_error("packaging.optimizeSize: expected true or false");
    return value.boolean(true);
}
inline std::string releaseSizeCmakeVar(const Json& game, const std::string& target, const std::string& config) {
    return std::string(" -DAIVERSE_RELEASE_SIZE=") + (releaseSizeOn(game, target, config) ? "ON" : "OFF");
}

// Android ABIs of the APK. Release ships arm64-v8a only (every 64-bit phone and tablet since 2017; Google
// Play requires 64-bit): the x86_64 copy of libmain.so exists for emulators and doubles the native code in
// the APK. Debug keeps both so the emulator works. "packaging.targets.android.abis" lists them explicitly,
// for example ["arm64-v8a", "x86_64"].
inline std::vector<std::string> androidAbis(const Json& game, const std::string& config) {
    static const char* const kKnown[] = {"arm64-v8a", "armeabi-v7a", "x86_64", "x86"};
    const Json& abis = game["packaging"]["targets"]["android"]["abis"];
    if (abis.isNull()) return config == "Debug" ? std::vector<std::string>{"arm64-v8a", "x86_64"} : std::vector<std::string>{"arm64-v8a"};
    if (!abis.isArray() || abis.size() == 0) throw std::runtime_error("packaging.targets.android.abis: expected a non-empty array of ABI names");
    std::vector<std::string> list;
    for (const auto& item : abis.items()) {
        const std::string a = item.isString() ? item.str() : std::string();
        if (std::find(std::begin(kKnown), std::end(kKnown), a) == std::end(kKnown))
            throw std::runtime_error("packaging.targets.android.abis: unknown ABI '" + a + "' (arm64-v8a, armeabi-v7a, x86_64, x86)");
        if (std::find(list.begin(), list.end(), a) == list.end()) list.push_back(a);
    }
    return list;
}
// The Gradle abiFilters list: 'arm64-v8a', 'x86_64'
inline std::string androidAbiFilters(const Json& game, const std::string& config) {
    std::string out;
    for (const auto& a : androidAbis(game, config)) out += (out.empty() ? "'" : ", '") + a + "'";
    return out;
}

} // namespace aiverse::build

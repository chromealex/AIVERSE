// Catalog packages (AIVERSE-PACKAGES) on this machine: where tools/pkg/nemi_pkg.py keeps them.
//
// Host tools and the editor only (it reads the user's home folder); a game never reads the cache:
// packages are installed into the project (nemi_pkg.py add) and ship inside its content pack.
// Layout: <home>/<id>/<MAJOR.MINOR.PATCH>/aiverse.package.json + payload, home =
// $NEMI_PACKAGES_HOME or ~/.nemi/packages (%USERPROFILE% on Windows).
#pragma once
#include <cstdlib>
#include <filesystem>
#include <string>

#include "engine/core/UserData.h"

namespace nemi::pack {

inline std::filesystem::path packagesHome() {
    if (const char* env = std::getenv("NEMI_PACKAGES_HOME"); env && *env) return env;
#ifdef _WIN32
    const char* home = std::getenv("USERPROFILE");
#else
    const char* home = std::getenv("HOME");
#endif
    if (!home || !*home) return {};
    return userData(home, "packages");
}

// Newest cached version of a package that has its manifest, or an empty path. Does not download:
// `python3 tools/pkg/nemi_pkg.py fetch <id>` does.
std::filesystem::path cachedPackageDir(const std::string& id, const std::filesystem::path& home = packagesHome());

}  // namespace nemi::pack

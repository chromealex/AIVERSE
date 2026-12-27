// The user's Nemi folder: ~/.nemi, on Windows %LOCALAPPDATA%\Nemi for Studio plugins and motion providers.
// Host tools and the editor only. Versions before 6.0 kept the same subfolders in ~/.aiverse; such a subfolder
// (toolchains, keystores, packages, ...) stays in use until the new one exists. Nothing is moved or deleted.
#pragma once
#include <filesystem>
#include <system_error>

namespace nemi {

inline std::filesystem::path currentOrLegacy(std::filesystem::path current, std::filesystem::path legacy) {
    std::error_code ec;
    return !std::filesystem::exists(current, ec) && std::filesystem::exists(legacy, ec) ? legacy : current;
}
inline std::filesystem::path userData(const std::filesystem::path& home, const std::filesystem::path& sub) {
    return currentOrLegacy(home / ".nemi" / sub, home / ".aiverse" / sub);
}
// `base` = %LOCALAPPDATA%
inline std::filesystem::path userLocalData(const std::filesystem::path& base, const std::filesystem::path& sub) {
    return currentOrLegacy(base / "Nemi" / sub, base / "AIVERSE" / sub);
}

} // namespace nemi

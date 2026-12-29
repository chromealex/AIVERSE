// Studio tool panels (World, Look, Logic, Publish groups of the legacy editor): which Workspace ops
// each HTML panel may run through studio.op and which of them only read is in apps/editor/fledge/studio_tools.fdg; here are the two
// panels that have no op of their own (Input actions file, Asset Audit scan). Everything goes through the same ops the MCP agent uses,
// so edits are validated and undoable exactly like in the old editor.
#pragma once
#include "apps/editor/fledge/StudioPanels.h"
#include "engine/data/Json.h"
#include "engine/platform/EnhancedInputFileIO.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include <string>
#include <vector>

namespace nemi::studio {

// ---- Input actions (input/actions.json, InputFlow asset) ----
inline Json studioInputNames() {
    namespace ec = platform::enhanced_config;
    using Device = ec::ei::Device;
    Json out = Json::object();
    const auto names = [&](const char* key, Device device) {
        Json list = Json::array();
        for (const std::string& name : ec::detail::controlNames(device)) if (name != "Unknown") list.push(Json::string(name));
        out.set(key, list);
    };
    names("keys", Device::Keyboard);
    names("padButtons", Device::GamepadButton);
    names("padAxes", Device::GamepadAxis);
    names("xrButtons", Device::XrButton);
    names("xrAxes", Device::XrAxis);
    Json devices = Json::array();
    for (const auto d : {ec::ei::Device::Keyboard, ec::ei::Device::MouseButton, ec::ei::Device::MouseAxis, ec::ei::Device::MouseWheel,
                         ec::ei::Device::GamepadButton, ec::ei::Device::GamepadAxis, ec::ei::Device::Touch,
                         ec::ei::Device::Voice, ec::ei::Device::XrButton, ec::ei::Device::XrAxis})
        devices.push(Json::string(ec::detail::deviceName(d)));
    out.set("devices", devices);
    return out;
}

// ---- Asset Audit: quoted paths in data files that point at no file ----
struct StudioAuditRow { std::string source, reference; };
struct StudioAuditResult { std::vector<StudioAuditRow> rows; size_t scanned = 0; bool truncated = false; };

inline StudioAuditResult studioAssetAudit(const std::filesystem::path& project, const std::filesystem::path& engine) {
    namespace fs = std::filesystem;
    StudioAuditResult out;
    std::error_code ec;
    const fs::path root = fs::weakly_canonical(project, ec);
    if (ec) return out;
    static const std::set<std::string> inspected = {".json", ".lua", ".rml", ".rcss"};
    // Engine-provided content (shared materials, UI theme, fonts) is resolved by the runtime too.
    std::vector<fs::path> engineRoots;
    if (!engine.empty()) { engineRoots.push_back(engine); engineRoots.push_back(engine / "engine" / "assets"); }
    for (fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end; it != end && !ec; it.increment(ec)) {
        const std::string name = it->path().filename().string();
        if (it->is_directory(ec)) {
            if (name == ".git" || name == "node_modules" || name == "build" || name == "Builds" || name == "dist" || name == ".aiverse-cache")
                it.disable_recursion_pending();
            continue;
        }
        if (!it->is_regular_file(ec) || !inspected.count(it->path().extension().string()) || it->file_size(ec) > 1024 * 1024) continue;
        if (++out.scanned > 3000) { out.truncated = true; break; }
        std::ifstream file(it->path(), std::ios::binary);
        if (!file) continue;
        const std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        for (const std::string& path : fledge::quotedFiles(content)) {
            const fs::path ref(path);
            if (ref.is_absolute()) continue;   // with the letter of a drive
            if (fs::exists(root / ref, ec) || fs::exists(it->path().parent_path() / ref, ec)) continue;
            bool engineHas = false;
            for (const auto& e : engineRoots) if (fs::exists(e / ref, ec)) { engineHas = true; break; }
            if (engineHas) continue;
            out.rows.push_back({it->path().lexically_relative(root).generic_string(), path});
            if (out.rows.size() >= 1000) { out.truncated = true; return out; }
        }
    }
    return out;
}

} // namespace nemi::studio

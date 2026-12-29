// What apps/editor/fledge/language_ops.fdg asks for: tables and fonts by engine/i18n/ProjectLocalization.h, the game started here to see
// whether its texts fit. Guide: docs/localization.md.
#include "LocalizationOps.h"
#include "UiOps.h"

#include "engine/i18n/ProjectLocalization.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

// Starts the game and reads what it says about its texts.
Json fit(Workspace& ws, const Json& with) {
    const fs::path report = fs::temp_directory_path() /
        ("nemi-fit-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".json");
    Json run = Json::object();
    try {
        Json shot = runUiPreview(ws, with, report.string());
        std::ifstream f(report, std::ios::binary);
        std::stringstream ss;
        ss << f.rdbuf();
        std::error_code ec;
        fs::remove(report, ec);
        if (ss.str().empty()) throw std::runtime_error("the client wrote no text report (old NemiGame build?)");
        const Json rep = Json::parse(ss.str());
        run.set("overflows", rep["overflows"]);
        if (rep["overflows"].size() && with.getBool("screenshots")) run.set("png_base64", shot["png_base64"]);
        if (shot["log"].size()) run.set("log", shot["log"]);
    } catch (const std::exception& e) {
        run.set("error", Json::string(e.what()));
    }
    return run;
}

} // namespace

std::optional<Json> languageAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (!what.starts_with("i18n.")) return {};
    if (what == "i18n.fit") return fit(ws, with);
    return i18n::projectAnswer(what, with, ws.project.dir, fs::path(ws.engineDir) / "engine/assets");
}

} // namespace nemi::editor

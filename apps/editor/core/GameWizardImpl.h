// Internals of the game wizard (GameWizard.h): the working state of one GameMaker run and the steps, split by topic:
//   GameWizard.cpp         spec, catalog, download, the step list
//   GameWizardContent.cpp  sources: list and copy the user's folder, branding, palette
//   GameWizardMeta.cpp     the kit files, the check with bots
//   ../fledge/wizard_*.fdg template choice, what a file becomes, tutorial and hints, levels, menus, shop, monetization, texts, languages, report
#pragma once
#include "engine/data/JsonCompose.h"
#include <filesystem>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include "GameWizard.h"

namespace nemi::editor::wiz {

// One part of the wizard in Fledge (apps/editor/fledge/Wizard.h).
Json askWizard(const char* part, const Json& game);

bool isText(const std::filesystem::path& file);          // .md, .txt: read as the idea too
Json readJsonFile(const std::string& path);                // comments allowed; null when missing / broken
bool writeText(const std::string& path, const std::string& text, std::string* err = nullptr);
std::string readText(const std::string& path);
std::string slugOf(const std::string& title);
// At most n bytes of s, cut at a UTF-8 character start (a byte 10xxxxxx continues a character).
inline std::string utf8Prefix(const std::string& s, size_t n) {
    if (s.size() <= n) return s;
    while (n > 0 && (static_cast<unsigned char>(s[n]) & 0xC0) == 0x80) --n;
    return s.substr(0, n);
}

} // namespace nemi::editor::wiz

namespace nemi::editor {

struct GameMaker::Ctx {
    std::string engineDir, kitDir;           // engine checkout, tools/wizard/kit
    std::string dir;                         // the new project
    WizardSpec spec;
    Json plan = Json::object();
    std::string templ;                       // template id
    std::string sourceDir;                   // art folder (spec.artDir or the download)
    std::string idea;                        // spec.idea + texts found in the folder
    Json manifest = Json::object(), rules = Json::object();
    JsonOrigin rulesOrigin;   // rules split over files (rules.json "include"): saveRules writes each part back
    std::string baseMapFile;                 // project-relative, the template's first map
    Json baseMap = Json::object();
    std::string mainLang = "ru";
    // results of the content step
    Json files = Json::array();              // of sourceDir: {path, full, size, w, h, lost}
    Json art = Json::object();               // {key, icon, menu}: project-relative pictures
    std::string icon;                        // the one made for the game, project-relative
    Json edge;                               // the colour at the edges of the key art, [r, g, b]
    Json assigned = Json::array();           // {file, to, why}
    // maps
    int tutorialMap = 0;                     // 1-based index in game.json maps (0 = none)
    Json levels = Json::array();             // ui/wizard.json levels
    Json tutorialSteps = Json::array();
    // texts: key -> {lang -> text}
    std::map<std::string, std::map<std::string, std::string>> texts;
    Json warnings = Json::array(), done = Json::array();

    void warn(const std::string& w) { warnings.push(Json::string(w)); }
    void did(const std::string& d) { done.push(Json::string(d)); }
    std::string path(const std::string& rel) const { return dir + "/" + rel; }
    Json ask(const char* part) const;        // what a part of the wizard decides (apps/editor/fledge/Wizard.h)
    void apply(const Json& answer);          // writes and remembers it
    Json run(const char* part);              // both
    void saveManifest();
    void saveRules();
};

namespace wiz {
// GameWizardContent.cpp
void scanSources(GameMaker::Ctx& c);
void importContent(GameMaker::Ctx& c);
void applyBranding(Workspace& ws, GameMaker::Ctx& c);
void applyPalette(GameMaker::Ctx& c);
// GameWizardMeta.cpp
void verifyGame(Workspace& ws, GameMaker::Ctx& c);
void copyKit(GameMaker::Ctx& c);
} // namespace wiz

} // namespace nemi::editor

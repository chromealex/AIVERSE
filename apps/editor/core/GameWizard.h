// "Make a game" (Сделать игру): a whole game project from a few answers. Takes art / music / content from a folder or a
// link, the user's idea (or none), and the choices of the wizard window, and writes a ready project with its .nemi:
// a template's game (picked by the idea when not given), a hard tutorial map (step by step, only the needed commands
// pass, the enemy waits), soft hints in every match, the meta game (levels with stars and rewards, upgrades, shop,
// daily reward, profile, settings, ads and purchases when asked), branding from the art, music and sounds, languages.
// Used by Studio and MCP (game_make*). Format: docs/game-wizard.md.
// The rules are Fledge (apps/editor/fledge/wizard_*.fdg, the steps wizard_work.fdg); this is their host.
// The generated runtime is data: tools/wizard/kit (scripts + RmlUi), configured by files the wizard writes.
#pragma once
#include <optional>
#include <string>
#include "Workspace.h"
#include "engine/data/Json.h"

namespace nemi::editor {

// All answers of the wizard: those given that are of the right kind and within their limits, the usual ones for the others.
// Their names are those of game_make (wizard_ops.fdg), the usual values are in wizard_work.fdg, and besides:
//   agent, agentClient  a connected AI agent rebuilds the starting project into the described game (WizardAgent.h)
//   ai                  the game's own texts per language
Json wizardAnswers(const Json& given);
// The same for the window of Studio, which may name no other folder of art than `approvedArt` and only what the catalog offers.
Json wizardStudioAnswers(const std::string& engineDir, const Json& given, const std::string& approvedArt);

// Everything the window and agents can choose from: templates with their mechanics, features, presets, defaults.
Json wizardCatalog(const std::string& engineDir);

// What the wizard would make (no files written): template + why, features, maps, tutorial archetype, meta.
Json planGame(const std::string& engineDir, const Json& answers);

// Downloads `url` (a file or a .zip / .tar.gz archive; http(s)) into a new staging folder inside `dir` and unpacks archives.
// Blocking (the window runs it on a thread). Returns the folder with the content or "" + `err`.
std::string fetchWizardArt(const std::string& engineDir, const std::string& url, const std::string& dir, std::string* err);
std::string wizardStagingDir(); // the usual `dir`

// Makes the game step by step, so the window can show progress (one step per frame) and MCP can run it at once.
// The workspace opens the new project when the files are written (later steps use its ops: screens, branding, checks).
class GameMaker {
public:
    GameMaker(Workspace& ws, const Json& answers);
    bool step();                              // runs the next step; false when finished (or failed)
    Json runAll();                            // every step; the report
    bool done() const { return next() >= steps() || failed(); }
    bool failed() const { return work_.has("error"); }
    float progress() const { return float(next()) / float(steps()); }
    std::string current() const { return next() < steps() ? work_["labels"][next()].str() : "Готово"; } // what the next step does
    Json report() const;
    std::string projectDir() const { return work_.getStr("dir"); }
    std::string projectFile() const { return work_.getStr("file"); }

private:
    size_t next() const { return size_t(work_.getInt("next")); }
    size_t steps() const { return work_["labels"].size(); }
    Json find(const std::string& what, const Json& with); // what a step asks for
    Workspace& ws_;
    Json work_;
};

// What the operations game_make* ask for.
std::optional<Json> wizardAnswer(Workspace& ws, const std::string& what, const Json& with);

} // namespace nemi::editor

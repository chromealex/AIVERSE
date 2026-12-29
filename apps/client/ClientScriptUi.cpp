// The documents of a match (engine/ui/MatchDocuments.h) between the game's view scripts (engine/view/game/GameViewScript.cpp:
// ui.set / ui.open / ui.close / ui.on) and the commands of the player. docs/scripting.md § Script UI.
#include "GameClient.h"

namespace nemi::client {

void GameClient::initScriptUi() {
    matchDocuments_.init(ui_.context(), {
        [this](const std::string& name, const Json& args) { if (sim_) viewScripts_.uiEvent(*sim_, name, args); },
        [this](const std::string& command) {
            if (!sim_ || spectator_) return;
            Json args = Json::object(), units = Json::array();
            for (Entity e : selection_) units.push(Json::number(int64_t(e.packed())));
            args.set("units", units);
            viewScripts_.send(*sim_, command, args);
        }});
}

// Per frame after the view scripts ran
void GameClient::scriptUiFrame() {
    // values first: RmlUi binds a document's {{names}} when it loads, so the frame's ui.set must be in the
    // model before a ui.open of the same frame loads the document
    auto requests = viewScripts_.takeUiRequests();
    for (auto& r : requests) if (r.kind == game::UiRequest::Set) matchDocuments_.set(r.key, r.value);
    for (auto& r : requests) {
        if (r.kind == game::UiRequest::Open) matchDocuments_.open(r.key, r.value);
        else if (r.kind == game::UiRequest::Close) matchDocuments_.close(r.key);
    }
}

} // namespace nemi::client

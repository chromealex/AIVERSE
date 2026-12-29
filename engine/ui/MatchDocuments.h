// The documents of a match that view scripts drive: ui/hud/<name>.rml and the data model "script" with the values of ui.set
// (docs/scripting.md § Script UI). Which document shows when is engine/fledge/scripts/documents.fdg.
#pragma once
#include <functional>
#include <memory>
#include <string>
#include "engine/data/Json.h"

namespace Rml { class Context; }

namespace nemi::ui {

class MatchDocuments {
public:
    // What a document asks: event('name', a, b) and send('command')
    struct Asked {
        std::function<void(const std::string& name, const Json& args)> event;
        std::function<void(const std::string& command)> send;
    };
    MatchDocuments();
    ~MatchDocuments();
    // Before the first document of the game loads. The context goes before this object.
    bool init(Rml::Context* context, Asked asked);
    void set(const std::string& key, const Json& value);
    bool open(const std::string& name, const Json& params);
    void close(const std::string& name);
    void setScreen(const std::string& screen);
    bool reload();   // after a file changed; false when a document did not load
    void reset();    // the documents of another match; the values stay
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace nemi::ui

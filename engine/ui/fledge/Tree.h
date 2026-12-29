// The documents of RmlUi for ui_tree.fdg.
#pragma once
#include "engine/fledge/AskDoor.h"
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/ObserverPtr.h>
#include <functional>
#include <string>

namespace nemi::ui {

struct Tree : fledge::AskDoor {
    explicit Tree(Rml::Context* context = nullptr);
    Rml::Context* context;
    std::function<void(const std::string& text, bool interrupt)> say;
    std::function<int64_t(int what, int64_t a, int64_t b, const More* more)> window;   // what is not RmlUi, from 60 on
    std::string text;          // the last one given: it is copied at once
    Rml::ElementList found;    // by the last selector
    Rml::ObserverPtr<Rml::Element> watched[2];
};

} // namespace nemi::ui

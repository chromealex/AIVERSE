#include "MatchDocuments.h"
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/ElementDocument.h>
#include <cstdio>
#include "JsonModel.h"
#include "engine/fledge/scripts/Host.h"
#include "nemi_scripts.h"

namespace nemi::ui {
struct MatchDocuments::Impl {
    Rml::Context* context = nullptr;
    Asked asked;
    JsonModel model;
    fl_fn_str_str__bool ask{};
    std::string given;                  // the last text for the Fledge code, which copies it
    static thread_local Impl* running;

    ~Impl() { if (ask.fn) letScriptsGo(); }
    bool tell(const char* what, const std::string& name) {
        Impl* before = std::exchange(running, this);
        const bool fine = ask.fn && ask.fn(ask.ctx, {what, int64_t(std::char_traits<char>::length(what))}, {name.data(), int64_t(name.size())});
        running = before;
        if (const char* error = nemi_scripts_error()) std::fprintf(stderr, "[ui] documents of the match: %s\n", error);
        return fine;
    }
};
thread_local MatchDocuments::Impl* MatchDocuments::Impl::running = nullptr;

MatchDocuments::MatchDocuments() : impl_(std::make_unique<Impl>()) {}
MatchDocuments::~MatchDocuments() = default;

bool MatchDocuments::init(Rml::Context* context, Asked asked) {
    using Run = Impl;
    static const nemi_document_host host = {
        .document_load = [](const char* name) -> int64_t {
            auto* document = Run::running->context->LoadDocument("engine/ui/hud/" + std::string(name) + ".rml");   // the game's ui/hud/<name>.rml
            if (!document) std::fprintf(stderr, "[ui] no document ui/hud/%s.rml\n", name);
            return int64_t(reinterpret_cast<intptr_t>(document));
        },
        .document_show = [](int64_t id, bool visible) {
            auto* document = reinterpret_cast<Rml::ElementDocument*>(intptr_t(id));
            if (visible) document->Show(); else document->Hide();
        },
        .document_close = [](int64_t id) { reinterpret_cast<Rml::ElementDocument*>(intptr_t(id))->Close(); },
        .document_screens = [](int64_t id) -> const char* {
            Run::running->given = reinterpret_cast<Rml::ElementDocument*>(intptr_t(id))->GetAttribute<Rml::String>("screens", "");
            return Run::running->given.c_str();
        }};
    Impl& im = *impl_;
    im.context = context;
    im.asked = std::move(asked);
    if (!im.model.open(context, "script")) return false;
    im.model.rml.BindEventCallback("event", [&im](Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& given) {
        if (given.empty()) return;
        Json args = Json::array();
        for (size_t i = 1; i < given.size(); ++i) args.push(fromVariant(given[i]));
        im.asked.event(given[0].Get<Rml::String>(), args);
    });
    im.model.rml.BindEventCallback("send", [&im](Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& given) {
        if (!given.empty()) im.asked.send(given[0].Get<Rml::String>());
    });
    set("params", Json::object());
    nemi_documents_bind(&host);
    nemi_scripts_keep();
    im.ask = nemi_scripts_documents();
    nemi_scripts_keep();
    holdScripts();
    return im.ask.fn != nullptr;
}

void MatchDocuments::set(const std::string& key, const Json& value) {
    impl_->model.set(key, value);
}
bool MatchDocuments::open(const std::string& name, const Json& params) {
    set("params", params);   // before the document loads: it binds {{params.x}} then
    return impl_->tell("open", name);
}
void MatchDocuments::close(const std::string& name) { impl_->tell("close", name); }
void MatchDocuments::setScreen(const std::string& screen) { impl_->tell("screen", screen); }
bool MatchDocuments::reload() { return impl_->tell("reload", ""); }
void MatchDocuments::reset() { impl_->tell("reset", ""); }

} // namespace nemi::ui

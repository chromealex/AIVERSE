#include "MatchDocuments.h"
#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/DataModelHandle.h>
#include <RmlUi/Core/DataVariable.h>
#include <RmlUi/Core/ElementDocument.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include "engine/fledge/scripts/Host.h"
#include "nemi_scripts.h"

namespace nemi::ui {
namespace {
Json fromVariant(const Rml::Variant& v) {
    switch (v.GetType()) {
    case Rml::Variant::NONE: return Json();
    case Rml::Variant::BOOL: return Json::fromBool(v.Get<bool>());
    case Rml::Variant::BYTE: case Rml::Variant::CHAR: case Rml::Variant::INT: case Rml::Variant::INT64:
    case Rml::Variant::UINT: case Rml::Variant::UINT64: return Json::number(v.Get<int64_t>());
    case Rml::Variant::FLOAT: case Rml::Variant::DOUBLE: {
        const double d = v.Get<double>();
        if (!std::isfinite(d)) return Json();
        if (d == std::floor(d) && std::abs(d) < 1e14) return Json::number(int64_t(d));
        char text[48];
        std::snprintf(text, sizeof text, "%.14g", d);
        return Json::numberText(text);
    }
    default: return Json::string(v.Get<Rml::String>());
    }
}

// Values of the model are JSON; a place in one of them is its address
struct Values final : Rml::VariableDefinition {
    Values() : VariableDefinition(Rml::DataVariableType::Scalar) {}
    bool Get(void* at, Rml::Variant& out) override {
        const Json& j = *static_cast<const Json*>(at);
        if (j.isString()) out = Rml::String(j.str());
        else if (j.type() == Json::Type::Number) out = std::strtod(j.numberLiteral().c_str(), nullptr);
        else if (j.type() == Json::Type::Bool) out = j.boolean();
        else out = Rml::Variant();
        return true;
    }
    bool Set(void* at, const Rml::Variant& value) override { *static_cast<Json*>(at) = fromVariant(value); return true; }
    int Size(void* at) override {
        const Json& j = *static_cast<const Json*>(at);
        return j.isArray() ? int(j.items().size()) : j.isObject() ? 0 : 1;
    }
    Rml::DataVariable Child(void* at, const Rml::DataAddressEntry& entry) override {
        Json& j = *static_cast<Json*>(at);
        Json* child = nullptr;
        if (entry.index < 0) child = j.isObject() ? j.find(entry.name) : nullptr;
        else if (j.isArray() && size_t(entry.index) < j.items().size()) child = &j.itemsMut()[size_t(entry.index)];
        return child && !child->isNull() ? Rml::DataVariable(this, child) : Rml::DataVariable();
    }
};
} // namespace

struct MatchDocuments::Impl {
    Rml::Context* context = nullptr;
    Asked asked;
    Rml::DataModelConstructor model;
    Values values;
    std::map<std::string, Json> kept;   // the addresses of its values stay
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
    im.model = context->CreateDataModel("script");
    if (!im.model) return false;
    im.model.BindEventCallback("event", [&im](Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& given) {
        if (given.empty()) return;
        Json args = Json::array();
        for (size_t i = 1; i < given.size(); ++i) args.push(fromVariant(given[i]));
        im.asked.event(given[0].Get<Rml::String>(), args);
    });
    im.model.BindEventCallback("send", [&im](Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& given) {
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
    Impl& im = *impl_;
    if (!im.model) return;
    const auto [at, fresh] = im.kept.insert_or_assign(key, value);
    if (fresh) im.model.BindCustomDataVariable(key, Rml::DataVariable(&im.values, &at->second));
    else im.model.GetModelHandle().DirtyVariable(key);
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

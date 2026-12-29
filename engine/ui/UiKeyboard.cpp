#include "UiKeyboard.h"

#include <RmlUi/Core.h>

#include <algorithm>

namespace nemi::ui {

namespace {

bool isTextField(Rml::Element* e) {
    if (!e) return false;
    const std::string& tag = e->GetTagName();
    if (tag == "textarea") return true;
    if (tag != "input") return false;
    const std::string type = e->GetAttribute<Rml::String>("type", "text");
    return type == "text" || type == "password";
}

} // namespace

bool UiKeyboard::init(Rml::Context& ctx) {
    ctx_ = &ctx;
    loadLayouts();
    Rml::DataModelConstructor c = ctx.CreateDataModel("keyboard");
    if (!c) return false;
    if (auto h = c.RegisterStruct<Key>()) {
        h.RegisterMember("label", &Key::label);
        h.RegisterMember("cls", &Key::cls);
        h.RegisterMember("id", &Key::id);
    }
    c.RegisterArray<std::vector<Key>>();
    c.Bind("visible", &visible_);
    c.Bind("top", &top_);
    c.Bind("keys", &keys_);
    c.BindEventCallback("press", [this](Rml::DataModelHandle, Rml::Event& ev, const Rml::VariantList& a) {
        if (!a.empty()) press(a[0].Get<int>(-1));
        ev.StopPropagation();
    });
    model_ = c.GetModelHandle();
    rebuild();
    doc_ = ctx.LoadDocument("engine/ui/keyboard.rml");
    if (doc_) doc_->Show(Rml::ModalFlag::None, Rml::FocusFlag::None);
    return doc_ != nullptr;
}

void UiKeyboard::shutdown() {
    doc_ = nullptr; // owned by the context
    ctx_ = nullptr;
}

void UiKeyboard::loadLayouts() {
    std::string text;
    Json file;
    try {
        if (Rml::GetFileInterface()->LoadFile("engine/ui/keyboard.json", text)) file = Json::parse(text);
    } catch (const std::exception& e) {
        Rml::Log::Message(Rml::Log::LT_ERROR, "keyboard.json: %s", e.what());
    }
    file_ = KeyboardFile(file);
    state_.layout = file_.first();
}

void UiKeyboard::setLanguage(const std::string& tag) {
    const int layout = file_.ofLanguage(tag);
    if (layout < 0) return;
    state_.layout = layout;
    rebuild();
}

void UiKeyboard::rebuild() {
    std::vector<Key> keys = file_.keys(state_);
    if (keys == keys_) return;
    keys_ = std::move(keys);
    if (model_) model_.DirtyVariable("keys");
}

void UiKeyboard::typeText(const std::string& s) { if (ctx_) ctx_->ProcessTextInput(s); }

void UiKeyboard::sendKey(int k) {
    if (!ctx_) return;
    ctx_->ProcessKeyDown(Rml::Input::KeyIdentifier(k), 0);
    ctx_->ProcessKeyUp(Rml::Input::KeyIdentifier(k), 0);
}

void UiKeyboard::press(int id) {
    const auto key = std::find_if(keys_.begin(), keys_.end(), [&](const Key& k) { return k.id == id; });
    if (id < 0 || key == keys_.end()) return;
    const std::string out = key->gives;
    using namespace Rml::Input;
    if (out == "{back}") sendKey(KI_BACK);
    else if (out == "{enter}") sendKey(KI_RETURN);
    else if (out == "{left}") sendKey(KI_LEFT);
    else if (out == "{right}") sendKey(KI_RIGHT);
    else if (out == "{space}") typeText(" ");
    else if (out == "{hide}") { if (Rml::Element* f = ctx_->GetFocusElement()) f->Blur(); wantVisible_ = false; }
    else if (!out.empty() && out.front() != '{') typeText(out);
    state_ = file_.press(state_, out, Rml::GetSystemInterface()->GetElapsedTime());
    rebuild();
}

void UiKeyboard::update() {
    if (!ctx_) return;
    // a field that disappears (screen change) does not always report losing focus
    if (wantVisible_ && !isTextField(ctx_->GetFocusElement())) wantVisible_ = false;
    const bool top = caretY_ > float(ctx_->GetDimensions().y) * 0.55f; // keep the caret visible
    if (top != top_) { top_ = top; model_.DirtyVariable("top"); }
    if (wantVisible_ != visible_) {
        visible_ = wantVisible_;
        if (visible_) { state_.shift = state_.caps = 0; rebuild(); }
        model_.DirtyVariable("visible");
        if (visible_ && doc_) doc_->PullToFront();
    }
}

} // namespace nemi::ui

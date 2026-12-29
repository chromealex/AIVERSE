#include "Tree.h"
#include "engine/fledge/Call.h"
#include "engine/ui/UiInternal.h"
#include "engine/ui/UiScreenReader.h"
#include <RmlUi/Core.h>
#include <RmlUi/Core/ElementText.h>
#include <RmlUi/Core/Elements/ElementFormControl.h>
#include <RmlUi/Core/Elements/ElementFormControlSelect.h>
#include <bit>
#include <cstdlib>

namespace nemi::ui {
using namespace fledge::detail;

namespace {
// The order of ui_tree.fdg.
enum Do { DOCUMENTS, DOCUMENT, FOCUS, HOVER, SCREEN, PARENT, CHILDREN, CHILD, OWNER, BY_ID, IS_TEXT, TAG, ID, CLASSES, SOURCE, WORDS, ATTRIBUTE, HAS,
          SHOWN, FLOWS, PLACES, FORM, OFF, VALUE, CHOSEN, FIND, SAY, INLINE,
          MOVE, PRESS, RELEASE, WHEEL, LEAVE, KEY, LETTER, TYPE, BLUR, SCROLL, DRAGS, WATCH, WATCHED, FRONT, CLASS, RESIZE, UPDATE, FILE_TEXT, LOG, SCROLLED };

int64_t number(const void* p) { return int64_t(reinterpret_cast<intptr_t>(p)); }
Rml::Vector2f two(int64_t v) { return {std::bit_cast<float>(uint32_t(v)), std::bit_cast<float>(uint32_t(v >> 32))}; }
int flow(Rml::Style::Overflow o) {
    using enum Rml::Style::Overflow;
    return o == Hidden ? 1 : o == Auto ? 2 : o == Scroll ? 3 : 0;
}

int64_t ask(fledge::AskDoor* door, int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
    Tree& t = *static_cast<Tree*>(door);
    auto* e = reinterpret_cast<Rml::Element*>(intptr_t(a));
    const auto give = [&](std::string s) { t.text = std::move(s); return number(t.text.c_str()); };
    const auto document = [&] { return static_cast<Rml::ElementDocument*>(e); };
    const auto control = [&] { return dynamic_cast<Rml::ElementFormControl*>(e); };
    switch (what) {
    case DOCUMENTS: return t.context->GetNumDocuments();
    case DOCUMENT: return number(static_cast<Rml::Element*>(t.context->GetDocument(int(a))));
    case FOCUS: return number(t.context->GetFocusElement());
    case HOVER: return number(t.context->GetHoverElement());
    case SCREEN: {
        const auto size = Rml::Vector2f(t.context->GetDimensions());
        std::memcpy(more->to(), &size, sizeof size);
        return 0;
    }
    case PARENT: return number(e->GetParentNode());
    case CHILDREN: return e->GetNumChildren();
    case CHILD: return number(e->GetChild(int(b)));
    case OWNER: return number(static_cast<Rml::Element*>(e->GetOwnerDocument()));
    case BY_ID: return number(e->GetElementById(more->text[0]));
    case IS_TEXT: return dynamic_cast<Rml::ElementText*>(e) != nullptr;
    case TAG: return number(e->GetTagName().c_str());
    case ID: return number(e->GetId().c_str());
    case CLASSES: return give(e->GetClassNames());
    case SOURCE: return give(document()->GetSourceURL());
    case WORDS: return number(static_cast<Rml::ElementText*>(e)->GetText().c_str());
    case ATTRIBUTE: return give(e->GetAttribute<Rml::String>(more->text[0], ""));
    case HAS: return e->HasAttribute(more->text[0]);
    case SHOWN: return e->IsVisible(b != 0);
    case FLOWS: return flow(e->GetComputedValues().overflow_x()) + 4 * flow(e->GetComputedValues().overflow_y());
    case INLINE: return e->GetComputedValues().display() == Rml::Style::Display::Inline;
    case PLACES: {
        const Rml::Vector2f x[] = {e->GetAbsoluteOffset(Rml::BoxArea::Border), e->GetBox().GetSize(Rml::BoxArea::Border),
                                   e->GetAbsoluteOffset(Rml::BoxArea::Padding), e->GetBox().GetSize(Rml::BoxArea::Padding),
                                   {e->GetClientWidth(), e->GetClientHeight()}, {e->GetScrollWidth(), e->GetScrollHeight()}};
        std::memcpy(more->to(), x, sizeof x);
        return 0;
    }
    case FORM: return !control() ? 0 : dynamic_cast<Rml::ElementFormControlSelect*>(e) ? 2 : 1;
    case OFF: return control()->IsDisabled();
    case VALUE: {
        if (!b) return give(control()->GetValue());
        char n[32];
        std::snprintf(n, sizeof n, "%g", std::atof(control()->GetValue().c_str()));
        return give(n);
    }
    case CHOSEN: {
        auto* list = static_cast<Rml::ElementFormControlSelect*>(control());
        const int i = list->GetSelection();
        return i >= 0 && i < list->GetNumOptions() ? number(list->GetOption(i)) : 0;
    }
    case FIND:
        if (b >= 0) return number(t.found[size_t(b)]);
        t.found.clear();
        e->QuerySelectorAll(t.found, more->text[0]);
        return int64_t(t.found.size());
    case SAY: if (t.say) t.say(more->text[0], b != 0); return 0;
    case MOVE: return t.context->ProcessMouseMove(int(a), int(b >> 8), int(b & 255));
    case PRESS: return t.context->ProcessMouseButtonDown(int(a), int(b));
    case RELEASE: return t.context->ProcessMouseButtonUp(int(a), int(b));
    case WHEEL: return t.context->ProcessMouseWheel(two(a), int(b));
    case LEAVE: return t.context->ProcessMouseLeave();
    case KEY: {
        const auto key = Rml::Input::KeyIdentifier(a);
        return b & 1 ? t.context->ProcessKeyDown(key, int(b >> 1)) : t.context->ProcessKeyUp(key, int(b >> 1));
    }
    case LETTER: return t.context->ProcessTextInput(Rml::Character(a));
    case TYPE: return t.context->ProcessTextInput(Rml::String(more->text[0]));
    case BLUR: e->Blur(); return 0;
    case SCROLL: e->SetScrollLeft(two(b).x); e->SetScrollTop(two(b).y); return 0;
    case SCROLLED: {
        const Rml::Vector2f at{e->GetScrollLeft(), e->GetScrollTop()};
        std::memcpy(more->to(), &at, sizeof at);
        return 0;
    }
    case DRAGS: return e->GetComputedValues().drag() != Rml::Style::Drag::None;
    case WATCH: {
        auto* seen = reinterpret_cast<Rml::Element*>(intptr_t(b));
        t.watched[a] = seen ? seen->GetObserverPtr() : Rml::ObserverPtr<Rml::Element>{};
        return 0;
    }
    case WATCHED: return number(t.watched[a].get());
    case FRONT: document()->PullToFront(); return 0;
    case CLASS: if (e->IsClassSet(more->text[0]) != (b != 0)) e->SetClass(more->text[0], b != 0); return 0;
    case RESIZE:
        t.context->SetDimensions({int(uint32_t(a)), int(a >> 32)});
        t.context->SetDensityIndependentPixelRatio(two(b).x);
        return 0;
    case UPDATE: t.context->Update(); return 0;
    case FILE_TEXT: if (!Rml::GetFileInterface()->LoadFile(more->text[0], t.text)) t.text.clear(); return number(t.text.c_str());
    case LOG: Rml::Log::Message(Rml::Log::LT_ERROR, "%s", more->text[0]); return 0;
    default: return t.window ? t.window(what, a, b, more) : 0;
    }
}
} // namespace

Tree::Tree(Rml::Context* c) : AskDoor{ask, nullptr, this}, context(c) {}

std::vector<UiLayer::TextOverflow> collectTextOverflows(Rml::Context& context) {
    const ThreadMemory memory;
    Tree tree(&context);
    std::vector<UiLayer::TextOverflow> out;
    nemi_fdg_ui_tight(&tree, {[](void* to, fl_str document, fl_str element, fl_str shown, float wide, float high, bool cut) {
        static_cast<decltype(out)*>(to)->push_back({text(document), text(element), text(shown), wide, high, cut});
    }, &out});
    return out;
}

struct ScreenReader::State {
    Tree tree;
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_ui_reader(nullptr)) reader{};
    State() {
        const InMemory inside(memory);
        reader = nemi_fdg_ui_reader(&tree);
    }
    ~State() { nemi_fdg_memory_free(memory); }
    void call(ReaderDo what, int64_t a = 0) {
        const InMemory inside(memory);
        reader.fn(reader.ctx, what, a);
    }
};

ScreenReader::ScreenReader() : state_(std::make_unique<State>()) {
    state_->tree.say = [this](const std::string& text, bool interrupt) { if (!text.empty() && narrator_) narrator_(text, interrupt); };
}
ScreenReader::~ScreenReader() = default;

void ScreenReader::setSettings(const ScreenReaderSettings& s) {
    settings_ = s;
    state_->call(ReaderDo_SET, s.enabled | s.hover << 1 | s.live << 2 | s.lang.starts_with("ru") << 3);
}
bool ScreenReader::announce(const std::string& text, bool interrupt) {
    if (!settings_.enabled || text.empty()) return false;
    if (narrator_) narrator_(text, interrupt);
    return true;
}
void ScreenReader::readAgain() { state_->call(ReaderDo_AGAIN); }
void ScreenReader::readScreen(Rml::Context* context) { if ((state_->tree.context = context)) state_->call(ReaderDo_SCREEN); }
void ScreenReader::update(Rml::Context* context) { if (settings_.enabled && (state_->tree.context = context)) state_->call(ReaderDo_UPDATE); }
void ScreenReader::forget(const Rml::Element* e) { state_->call(ReaderDo_FORGET, number(e)); }
void ScreenReader::reset() { state_->call(ReaderDo_RESET); }

} // namespace nemi::ui

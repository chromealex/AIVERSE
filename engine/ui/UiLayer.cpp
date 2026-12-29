#include "UiLayer.h"
#include "UiPatch.h"
#include "UiScreenReader.h"

#include <RmlUi/Core.h>
#include <RmlUi/Debugger.h>
#include <RmlUi/Lua.h>

#include <algorithm>
#include <bit>
#include <cctype>
#include <cmath>
#include <map>
#include <chrono>
#include <cstdlib>
#include <cstdio>

#include "UiInternal.h"
#include "UiLinear.h"
#include "engine/fledge/Call.h"
#include "engine/ui/fledge/Tree.h"

namespace nemi::ui {
using namespace fledge::detail;

namespace {

class UiSystem final : public Rml::SystemInterface {
public:
    Rml::String cursorName;
    void SetMouseCursor(const Rml::String& name) override { cursorName = name; }
    double GetElapsedTime() override {
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - start_).count();
    }
    bool LogMessage(Rml::Log::Type type, const Rml::String& message) override {
        static const char* names[] = {"always", "error", "assert", "warning", "info", "debug"};
        if (type > Rml::Log::LT_INFO) return true;
        // Only problems go to stderr: the web build shows stderr as console errors (and the smoke test fails on them).
        const bool problem = type == Rml::Log::LT_ERROR || type == Rml::Log::LT_ASSERT || type == Rml::Log::LT_WARNING;
        std::fprintf(problem ? stderr : stdout, "[ui %s] %s\n", type < 6 ? names[type] : "?", message.c_str());
        return true;
    }
    void JoinPath(Rml::String& out, const Rml::String& documentPath, const Rml::String& path) override {
        if (!path.empty() && path[0] == '#') { out = path; return; } // dynamic texture name
        Rml::SystemInterface::JoinPath(out, documentPath, path);
    }
    int TranslateString(Rml::String& out, const Rml::String& input) override {
        // only whole "@key" strings (surrounding whitespace allowed): plain text stays untouched
        const size_t b = input.find_first_not_of(" \t\r\n"), e = input.find_last_not_of(" \t\r\n");
        if (!translate || b == Rml::String::npos || input[b] != '@' || e == b) { out = input; return 0; }
        for (size_t i = b + 1; i <= e; ++i) {
            const char c = input[i];
            if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '_' || c == '-')) { out = input; return 0; }
        }
        out = translate(input.substr(b + 1, e - b));
        return 1;
    }
    void SetClipboardText(const Rml::String& text) override { platform::setClipboardText(text); }

    void ActivateKeyboard(Rml::Vector2f caret, float) override { if (keyboard) keyboard(true, caret.y); }
    void DeactivateKeyboard() override { if (keyboard) keyboard(false, 0); }

    std::function<std::string(const std::string&)> translate;
    std::function<void(bool wanted, float caret)> keyboard;
    void GetClipboardText(Rml::String& text) override { text = platform::clipboardText(); }

private:
    std::chrono::steady_clock::time_point start_ = std::chrono::steady_clock::now();
};

// Content files through the platform layer; "engine/ui/x" prefers the game's "ui/x" and vice versa
// falls back, so overrides work for documents and everything they link to.
class UiFiles final : public Rml::FileInterface {
public:
    UiLayer::FileReader reader = platform::readContentFile;
    Rml::FileHandle Open(const Rml::String& path) override {
        auto f = std::make_unique<File>();
        if (!read(path, f->data)) return 0;
        return reinterpret_cast<Rml::FileHandle>(f.release());
    }
    void Close(Rml::FileHandle h) override { delete reinterpret_cast<File*>(h); }
    size_t Read(void* buffer, size_t size, Rml::FileHandle h) override {
        File& f = *reinterpret_cast<File*>(h);
        size = std::min(size, f.data.size() - f.pos);
        std::memcpy(buffer, f.data.data() + f.pos, size);
        f.pos += size;
        return size;
    }
    bool Seek(Rml::FileHandle h, long offset, int origin) override {
        File& f = *reinterpret_cast<File*>(h);
        long base = origin == SEEK_SET ? 0 : origin == SEEK_CUR ? long(f.pos) : long(f.data.size());
        long p = base + offset;
        if (p < 0 || size_t(p) > f.data.size()) return false;
        f.pos = size_t(p);
        return true;
    }
    size_t Tell(Rml::FileHandle h) override { return reinterpret_cast<File*>(h)->pos; }
    size_t Length(Rml::FileHandle h) override { return reinterpret_cast<File*>(h)->data.size(); }
    bool LoadFile(const Rml::String& path, Rml::String& out) override { return read(path, out); }

    struct File { std::string data; size_t pos = 0; };
    // LivePatch Kind::Ui (engine/livepatch/UiPatch.h): in-memory texts keyed by "ui/<name>", above the game's
    // file and the engine default. Owner thread only; empty unless a UI patch is previewed or accepted.
    std::map<std::string, std::shared_ptr<const std::string>> overlay;
    bool read(const std::string& path, std::string& out) {
        static const std::string kEngine = "engine/ui/", kGame = "ui/";
        if (!overlay.empty()) {
            const std::string key = path.rfind(kEngine, 0) == 0 ? kGame + path.substr(kEngine.size()) : path;
            if (auto it = overlay.find(key); it != overlay.end() && it->second) { out = *it->second; return true; }
        }
        if (path.rfind(kEngine, 0) == 0 && reader(kGame + path.substr(kEngine.size()), out)) return true;
        if (reader(path, out)) return true;
        if (path.rfind(kGame, 0) == 0) return reader(kEngine + path.substr(kGame.size()), out);
        return false;
    }
};

// RmlUi keeps its interfaces and fonts process-wide. The first UiLayer initialises RmlUi (its system, file and font
// interfaces serve every layer); each further layer gets its own context with its own renderer (X6c: several
// in-world panels, each a UiLayer drawn into its own texture). The first layer shuts RmlUi down; the contexts of
// layers still alive then are gone, and those layers become inert.
struct RmlLayerSlot { Rml::Context** context; bool* shared; };
struct RmlRuntime {
    int layers = 0;
    int nextId = 0;
    std::vector<RmlLayerSlot> secondaries;
};
RmlRuntime& rmlRuntime() { static RmlRuntime r; return r; }

} // namespace

struct UiLayer::Impl {
    ScreenReader reader;   // VOCE S5: reads focus, hover and live regions when enabled
    UiSystem system;
    UiFiles files;
    UiRenderer renderer;
    UiFontEngine fonts;
    UiLinearComposite linear;
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    markup::UiCoverage* markupCoverage=nullptr; // synchronous render call only
#endif
    gfx::TextureHandle targetColor, targetDepth;
    Rml::Context* context = nullptr;
    gfx::Device* dev = nullptr;
    int width = 0, height = 0;
    float density = 1;
    // Events, the finger that scrolls, fields and the keyboard on the screen: engine/fledge/ui_layer.fdg.
    Tree tree;
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_ui_layer(nullptr)) work{};
    // The keyboard as "keyboard.rml" draws it
    struct Key { std::string label, cls; int id = -1; };
    std::vector<Key> keys;
    bool keysVisible = false, keysOnTop = false;
    Rml::DataModelHandle keysModel;
    Rml::ElementDocument* keysDocument = nullptr;
    ~Impl() { nemi_fdg_memory_free(memory); }
    void open();
    int64_t window(int what, int64_t a, int64_t b, const fledge::AskDoor::More* more);
    int64_t call(LayerDo what, int64_t a = 0, int64_t b = 0, float x = 0, float y = 0, std::string_view said = {}) {
        if (!work.fn || !context) return 0;
        const InMemory inside(memory);
        return work.fn(work.ctx, what, a, b, x, y, const_cast<char*>(said.data()), int32_t(said.size()));
    }
    bool debugger = false;
    bool debuggerReady = false;
    bool rtl = false;   // right-to-left UI language (class "rtl" on documents)
    bool owner = false;    // this layer initialised RmlUi (and shuts it down)
    bool shared = false;   // a further layer: own context and renderer on the first layer's RmlUi
    std::string contextName;
};

namespace {
// Questions of ui_tree.fdg about the window
enum { TIME = 60, SCALE, TYPING, IS_TYPING, KEYS, LABEL, LOOK, BOARD };
int64_t bits(float x) { return std::bit_cast<uint32_t>(x); }
float half(int64_t v, int at) { return std::bit_cast<float>(uint32_t(v >> 32 * at)); }
} // namespace

int64_t UiLayer::Impl::window(int what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
    switch (what) {
    case TIME: return int64_t(system.GetElapsedTime() * 1e6);
    case SCALE: return bits(platform::dpiScale());
    case TYPING:
        if (a == -1) platform::stopTextInput(); else platform::startTextInput({half(a, 0), half(a, 1), half(b, 0), half(b, 1)});
        return 0;
    case IS_TYPING: return platform::textInputActive();
    case KEYS:
        if (!a) keys.clear(); else if (keysModel) keysModel.DirtyVariable("keys");
        return 0;
    case LABEL: keys.push_back({more->text[0], {}, int(a)}); return 0;
    case LOOK: keys.back().cls = more->text[0]; return 0;
    case BOARD:
        keysVisible = a; keysOnTop = b;
        for (const char* name : {"visible", "top"}) keysModel.DirtyVariable(name);
        return 0;
    default: return 0;
    }
}

void UiLayer::Impl::open() {
    tree.context = context;
    tree.window = [this](int what, int64_t a, int64_t b, const fledge::AskDoor::More* more) { return window(what, a, b, more); };
    {
        const InMemory inside(memory);
        work = nemi_fdg_ui_layer(&tree);
    }
    Rml::DataModelConstructor c = context->CreateDataModel("keyboard");
    if (!c) return;
    if (auto h = c.RegisterStruct<Key>()) {
        h.RegisterMember("label", &Key::label);
        h.RegisterMember("cls", &Key::cls);
        h.RegisterMember("id", &Key::id);
    }
    c.RegisterArray<std::vector<Key>>();
    c.Bind("visible", &keysVisible);
    c.Bind("top", &keysOnTop);
    c.Bind("keys", &keys);
    c.BindEventCallback("press", [this](Rml::DataModelHandle, Rml::Event& ev, const Rml::VariantList& a) {
        if (!a.empty()) call(LayerDo_PRESS_KEY, a[0].Get<int>(-1));
        ev.StopPropagation();
    });
    keysModel = c.GetModelHandle();
    keysDocument = context->LoadDocument("engine/ui/keyboard.rml");
    if (keysDocument) keysDocument->Show(Rml::ModalFlag::None, Rml::FocusFlag::None);
}

UiLayer::UiLayer() = default;
UiLayer::~UiLayer() { shutdown(); }

bool UiLayer::init(gfx::Device& dev, const char* gameFont, FileReader reader) {
    impl_ = std::make_unique<Impl>();
    Impl& m = *impl_;
    m.dev = &dev;
    if (reader) m.files.reader = std::move(reader);
    if (!m.renderer.init(dev)) { impl_.reset(); return false; }
    RmlRuntime& rt = rmlRuntime();
    if (rt.layers > 0) {
        // A further layer: fonts, files and the system interface are the first layer's.
        m.contextName = "layer" + std::to_string(++rt.nextId);
        m.context = Rml::CreateContext(m.contextName, {platform::framebufferWidth(), platform::framebufferHeight()}, &m.renderer);
        if (!m.context) {
            // CreateContext may allocate a render manager before its context factory fails.
            Rml::ReleaseRenderManagers();
            m.renderer.shutdown();
            impl_.reset();
            return false;
        }
        m.shared = true;
        ++rt.layers;
        rt.secondaries.push_back({&m.context, &m.shared});
        m.context->SetDensityIndependentPixelRatio(platform::dpiScale());
        m.open();
        setOnScreenKeyboard(OnScreenKeyboard::Never);   // the system interface opens the first layer's keyboard
        return true;
    }
    Rml::SetSystemInterface(&m.system);
    Rml::SetFileInterface(&m.files);
    Rml::SetRenderInterface(&m.renderer);
    Rml::SetFontEngineInterface(&m.fonts);
    if (!Rml::Initialise()) { impl_.reset(); return false; }
    registerUiPatch();
    // Every family resolves to the first loaded font when unknown, so the game font goes first.
    std::string ttf;
    if (gameFont && m.files.reader(gameFont, ttf) && !ttf.empty())
        m.fonts.addFont(std::move(ttf), "ui", Rml::Style::FontStyle::Normal, Rml::Style::FontWeight::Auto);
    if (m.files.reader("engine/fonts/ui.ttf", ttf) && !ttf.empty())
        m.fonts.addFont(std::move(ttf), "ui", Rml::Style::FontStyle::Normal, Rml::Style::FontWeight::Auto);
    // headings: the game's display font as family "title" (falls back to "ui" when absent)
    if (m.files.reader("fonts/title.ttf", ttf) && !ttf.empty())
        m.fonts.addFont(std::move(ttf), "title", Rml::Style::FontStyle::Normal, Rml::Style::FontWeight::Auto);

    m.owner = true;
    ++rt.layers;
    m.contextName = "main";
    m.context = Rml::CreateContext("main", {platform::framebufferWidth(), platform::framebufferHeight()});
    if (!m.context) { shutdown(); return false; }
    m.context->SetDensityIndependentPixelRatio(platform::dpiScale());
    m.system.keyboard = [&m](bool wanted, float caret) { m.call(wanted ? LayerDo_CARET : LayerDo_NO_CARET, 0, 0, 0, caret); };
    m.open();   // its document is created last: drawn above the game's documents
    setOnScreenKeyboard(OnScreenKeyboard::Auto);
    return true;
}

void UiLayer::shutdown() {
    if (!impl_) return;
    RmlRuntime& rt = rmlRuntime();
    if (impl_->shared) {   // a further layer: only its context goes
        if (impl_->context) {
            for (auto& e : impl_->tree.watched) e.reset();
            Rml::RemoveContext(impl_->contextName);
            impl_->context = nullptr;
        }
        std::erase_if(rt.secondaries, [&](const RmlLayerSlot& s) { return s.context == &impl_->context; });
        --rt.layers;
        // The global runtime outlives this panel. Drop its unused render manager
        // while the interface that owns its textures and geometry is still alive.
        Rml::ReleaseRenderManagers();
        impl_->renderer.shutdown();
        impl_.reset();
        return;
    }
    if (impl_->owner) {
        // Rml::Shutdown below releases every context: the further layers still alive become inert.
        for (const RmlLayerSlot& s : rt.secondaries) { *s.context = nullptr; *s.shared = false; }
        rt.secondaries.clear();
        rt.layers = 0;
    }
    if (impl_->context) {
        impl_->system.keyboard = nullptr;
        for (auto& e : impl_->tree.watched) e.reset();
        if (impl_->debuggerReady) Rml::Debugger::Shutdown();
        Rml::Shutdown(); // releases contexts, documents and all render resources
        impl_->context = nullptr;
    }
    impl_->linear.shutdown();
    impl_->renderer.shutdown();
    impl_.reset();
}

void UiLayer::attachLua(lua_State* L) {
    if (L && context() && impl_->owner) Rml::Lua::Initialise(L);   // RmlUi is up: the plugin initialises at once (once per process)
}

Rml::Context* UiLayer::context() const { return impl_ ? impl_->context : nullptr; }

void UiLayer::setFileOverlay(const std::string& path, std::shared_ptr<const std::string> text) {
    if (!impl_) return;
    if (text) impl_->files.overlay[path] = std::move(text);
    else impl_->files.overlay.erase(path);
}

std::shared_ptr<const std::string> UiLayer::fileOverlay(const std::string& path) const {
    if (!impl_) return nullptr;
    auto it = impl_->files.overlay.find(path);
    return it == impl_->files.overlay.end() ? nullptr : it->second;
}

bool UiLayer::readFile(const std::string& path, std::string& out) const {
    return impl_ && impl_->files.read(path, out);
}

void UiLayer::clearDocumentCaches() {
    if (!context()) return;
    Rml::Factory::ClearStyleSheetCache();
    Rml::Factory::ClearTemplateCache();
}

Rml::ElementDocument* UiLayer::loadDocument(const std::string& name) {
    if (!context()) return nullptr;
    Rml::ElementDocument* doc = impl_->context->LoadDocument("engine/ui/" + name);
    if (doc) doc->Show(Rml::ModalFlag::None, Rml::FocusFlag::None);
    return doc;
}

void UiLayer::setDynamicTexture(const std::string& name, gfx::TextureHandle tex, int w, int h, bool renderTarget) {
    if (impl_) impl_->renderer.setDynamicTexture(name, tex, w, h, renderTarget);
}

bool UiLayer::usesDynamicTexture(const std::string& name) const {
    return impl_ && impl_->renderer.usesDynamicTexture(name);
}

void UiLayer::setTranslator(std::function<std::string(const std::string&)> fn) {
    if (impl_) impl_->system.translate = std::move(fn);
}

void UiLayer::setOnScreenKeyboard(OnScreenKeyboard mode) {
    if (!impl_) return;
    const char* env = std::getenv("NEMI_OSK");
    const bool on = mode == OnScreenKeyboard::Always ||
                    (mode == OnScreenKeyboard::Auto && (platform::isTouchDevice() || (env && env[0] == '1')));
    impl_->call(LayerDo_KEYBOARD, on);
}

bool UiLayer::addFallbackFont(const std::string& path) {
    if (!impl_) return false;
    if (impl_->fonts.hasFallbackFont(path)) return true;
    std::string ttf;
    if (!impl_->files.reader(path, ttf) || ttf.empty()) {
        std::fprintf(stderr, "[ui] fallback font '%s' not found in content\n", path.c_str());
        return false;
    }
    return impl_->fonts.addFallbackFont(std::move(ttf), path);
}

void UiLayer::addLazyFallbackFont(const std::string& path) {
    if (!impl_) return;
    impl_->fonts.addLazyFallbackFont(path, [reader = impl_->files.reader, path](std::string& out) { return reader && reader(path, out); });
}

void UiLayer::setTextDirection(bool rtl) {
    if (!impl_) return;
    impl_->rtl = rtl;
    impl_->call(LayerDo_RIGHT_TO_LEFT, rtl);
}
bool UiLayer::rightToLeft() const { return impl_ && impl_->rtl; }

std::vector<UiLayer::TextOverflow> UiLayer::textOverflows() const {
    return context() ? collectTextOverflows(*impl_->context) : std::vector<TextOverflow>{};
}

void UiLayer::setKeyboardLanguage(const std::string& tag) { if (impl_) impl_->call(LayerDo_LANGUAGE, 0, 0, 0, 0, tag); }
bool UiLayer::keyboardVisible() const { return impl_ && impl_->call(LayerDo_IS_OPEN); }

void UiLayer::setImageSource(ImageSource source) {
    if (impl_) impl_->renderer.setImageSource(std::move(source));
}

float UiLayer::dpRatio() const { return context() ? impl_->context->GetDensityIndependentPixelRatio() : 1.0f; }

bool UiLayer::textInputFocused() const {
    if (!context()) return false;
    Rml::Element* f = impl_->context->GetFocusElement();
    return f && (f->GetTagName() == "input" || f->GetTagName() == "textarea" || f->GetTagName() == "select");
}

void UiLayer::toggleDebugger() {
    // RmlUi has one process-wide debugger. Shared panels cannot operate it.
    if (!impl_ || !impl_->owner || !impl_->context) return;
    // Created on first use: its hidden documents are updated every frame, and the data model panel
    // holds an element for every bound value.
    if (!impl_->debuggerReady) {
        if (!Rml::Debugger::Initialise(impl_->context)) return;
        impl_->debuggerReady = true;
    }
    impl_->debugger = !impl_->debugger;
    Rml::Debugger::SetVisible(impl_->debugger);
}

std::string UiLayer::pointerCursor() const { return impl_ ? impl_->system.cursorName : std::string{}; }

bool UiLayer::pointerOverUi() const {
    auto* hover=context()?context()->GetHoverElement():nullptr;
    return hover&&hover->GetOwnerDocument();
}

bool UiLayer::pointerHasAttribute(const char* name) const {
    for (Rml::Element* el = context() ? context()->GetHoverElement() : nullptr; el; el = el->GetParentNode())
        if (el->HasAttribute(name)) return true;
    return false;
}

bool UiLayer::handleEvent(const platform::Event& e) {
    using enum platform::EventType;
    if (!context()) return false;
    int64_t what = e.type <= MouseUp ? e.button : e.type == KeyDown || e.type == KeyUp ? int64_t(e.key) : e.type == Char ? int64_t(e.codepoint) : e.touchId;
    const bool wheel = e.type == MouseWheel;
    return impl_->call(LayerDo_EVENT, int64_t(e.type) | int64_t(e.mods) << 8, what, wheel ? e.wheelX : e.x, wheel ? e.wheelY : e.y) != 0;
}

void UiLayer::setViewport(int width, int height, float density) {
    if (!impl_) return;
    impl_->width = width; impl_->height = height; impl_->density = std::max(.01f, density);
}

void UiLayer::update() {
    if (!context()) return;
    Impl& m = *impl_;
    const int64_t wide = m.width > 0 ? m.width : platform::framebufferWidth(), high = m.height > 0 ? m.height : platform::framebufferHeight();
    m.call(LayerDo_FRAME, wide | high << 32, reinterpret_cast<intptr_t>(static_cast<Rml::Element*>(m.keysDocument)), m.width > 0 ? m.density : platform::dpiScale());
    m.reader.update(m.context);
}

bool UiLayer::touchScrolling() const { return impl_ && impl_->call(LayerDo_IS_SCROLLING); }

ScreenReader& UiLayer::screenReader() { return impl_->reader; }

bool UiLayer::setLinearBlending(bool on) {
    if (!impl_) return false;
    Impl& m = *impl_;
    if (on == m.renderer.linear()) return true;
    if (on && !m.linear.ready() && !m.linear.init(*m.dev)) {
        std::fprintf(stderr, "[ui] linear blending: no sRGB render targets on this GPU, UI blends in sRGB\n");
        return false;
    }
    if (!m.renderer.setLinear(on)) { m.linear.shutdown(); return false; }
    if (!on) m.linear.shutdown();
    if (m.context) Rml::ReleaseTextures();   // loaded images change encoding: RmlUi reloads them on use
    return true;
}

bool UiLayer::linearBlending() const { return impl_ && impl_->renderer.linear(); }

void UiLayer::setTarget(gfx::TextureHandle color, gfx::TextureHandle depth) {
    if (impl_) { impl_->targetColor = color; impl_->targetDepth = depth; }
}

#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
std::optional<markup::UiCoverage> UiLayer::renderMarkupCoverage(markup::FrameKey frame) {
    if(!context()||!frame.valid()) {render();return {};}
    Impl& m=*impl_;
    markup::UiCoverage result;result.frame=frame;
    struct Reset {
        Impl& m;
        ~Reset(){m.renderer.setMarkupCoverage(nullptr);m.markupCoverage=nullptr;}
    } reset{m};
    m.markupCoverage=&result;
    m.renderer.setMarkupCoverage(&result);
    render();
    if(!result.recorded)return {};
    return result;
}
#endif

void UiLayer::render() {
    if (!context()) return;
    Impl& m = *impl_;
    const auto dims = m.context->GetDimensions();
    if (m.renderer.linear()) {
        m.dev->endPass();   // the caller's pass: the UI goes into the layer first
        const bool layer = m.linear.beginLayer(dims.x, dims.y);
        if (layer) {
            m.renderer.beginFrame(dims.x, dims.y);
            m.context->Render();
            m.dev->setScissor({});
            m.dev->endPass();
        }
        const bool drew=layer && m.renderer.draws() > 0;
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
        if(drew&&m.markupCoverage&&m.markupCoverage->recorded)
            m.markupCoverage->alphaEvidence=m.linear.captureMarkupAlpha(m.markupCoverage->frame);
#endif
        m.linear.composite(m.targetColor, m.targetDepth, dims.x, dims.y, drew);
        m.dev->setScissor({});
        return;
    }
    m.renderer.beginFrame(dims.x, dims.y);
    m.context->Render();
    m.dev->setScissor({});
}

} // namespace nemi::ui

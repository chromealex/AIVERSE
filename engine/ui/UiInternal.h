// Private RmlUi backends of UiLayer: renderer over gfx::Device and a font engine, both over engine/fledge.
#pragma once
#include <RmlUi/Core/FontEngineInterface.h>
#include <RmlUi/Core/RenderInterface.h>
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
#include "engine/markup/MarkupUiCoverage.h"
#endif

#include <functional>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include "engine/gfx/Gfx.h"
#include "engine/ui/UiLayer.h"

namespace nemi::ui {

class UiRenderer final : public Rml::RenderInterface {
public:
    UiRenderer();
    ~UiRenderer() override;
    bool init(gfx::Device& dev);
    void shutdown();
    void beginFrame(int fbW, int fbH);
    void setDynamicTexture(const std::string& name, gfx::TextureHandle tex, int w, int h, bool renderTarget);
    bool usesDynamicTexture(const std::string& name) const;
    // Linear blending (UiLinear.h): images become RGBA8_sRGB premultiplied in linear light and the linear
    // pipeline draws into an sRGB layer. Applies to textures loaded afterwards. False if unsupported.
    bool setLinear(bool on);
    bool linear() const;
    uint32_t draws() const;   // geometry drawn since beginFrame
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    void setMarkupCoverage(markup::UiCoverage* coverage) noexcept { markupCoverage_=coverage; }
#endif
    using ImageSource = std::function<bool(const std::string& path, int& w, int& h, std::vector<unsigned char>& rgba)>;
    void setImageSource(ImageSource s) { imageSource_ = std::move(s); }

    Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex> vertices, Rml::Span<const int> indices) override;
    void RenderGeometry(Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation, Rml::TextureHandle texture) override;
    void ReleaseGeometry(Rml::CompiledGeometryHandle geometry) override;
    Rml::TextureHandle LoadTexture(Rml::Vector2i& dimensions, const Rml::String& source) override;
    Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte> source, Rml::Vector2i dimensions) override;
    void ReleaseTexture(Rml::TextureHandle texture) override;
    void EnableScissorRegion(bool enable) override;
    void SetScissorRegion(Rml::Rectanglei region) override;
    void SetTransform(const Rml::Matrix4f* transform) override;
    // Clip masks (overflow clipping inside transformed elements) as a scissor rectangle: the screen bounds of the mask
    // geometry, exact for rectangles under translate / scale transforms (rotated or rounded masks clip to their bounds)
    void EnableClipMask(bool enable) override;
    void RenderToClipMask(Rml::ClipMaskOperation operation, Rml::CompiledGeometryHandle geometry, Rml::Vector2f translation) override;

private:
    // Works in engine/fledge/ui_paint.fdg.
    struct State;
    int64_t call(int what, int64_t a = 0, int64_t b = 0, std::span<float> numbers = {}, std::span<const unsigned char> bytes = {}) const;
    std::unique_ptr<State> state_;
#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
    markup::UiCoverage* markupCoverage_=nullptr; // synchronous render only
#endif
    ImageSource imageSource_;
    bool hasTransform_ = false;
};

// TrueType and OpenType fonts (engine/fledge/ui_font.fdg); glyphs are rasterized on demand into one atlas per face size.
// Any family that wasn't loaded falls back to the first loaded font, so documents never lose text.
class UiFontEngine final : public Rml::FontEngineInterface {
public:
    UiFontEngine();
    ~UiFontEngine() override;
    bool addFont(std::string data, const std::string& family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight);
    // A font used only for code points the requested face lacks (per-glyph fallback). `source`
    // de-duplicates; adding drops cached faces so text re-measures with the new glyphs.
    bool addFallbackFont(std::string data, const std::string& source);
    bool hasFallbackFont(const std::string& source) const;
    // A fallback font read only when some text needs a code point no loaded font has: the fonts of
    // the game's other languages, so the language picker draws every language's own name without
    // keeping every CJK font in memory on screens that never show it.
    void addLazyFallbackFont(const std::string& source, std::function<bool(std::string&)> load);

    bool LoadFontFace(const Rml::String& file_name, int face_index, bool fallback_face, Rml::Style::FontWeight weight) override;
    bool LoadFontFace(const Rml::String& file_name, int face_index, const Rml::String& family, Rml::Style::FontStyle style,
                      Rml::Style::FontWeight weight, bool fallback_face) override;   // RCSS @font-face (RmlUi 6.3)
    bool LoadFontFace(Rml::Span<const Rml::byte> data, int face_index, const Rml::String& family, Rml::Style::FontStyle style,
                      Rml::Style::FontWeight weight, bool fallback_face) override;
    Rml::FontFaceHandle GetFontFaceHandle(const Rml::String& family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, int size) override;
    Rml::FontEffectsHandle PrepareFontEffects(Rml::FontFaceHandle handle, const Rml::FontEffectList& font_effects) override;
    const Rml::FontMetrics& GetFontMetrics(Rml::FontFaceHandle handle) override;
    int GetStringWidth(Rml::FontFaceHandle handle, Rml::StringView string, const Rml::TextShapingContext& ctx, Rml::Character prior_character) override;
    int GenerateString(Rml::RenderManager& rm, Rml::FontFaceHandle face, Rml::FontEffectsHandle effects, Rml::StringView string,
                       Rml::Vector2f position, Rml::ColourbPremultiplied colour, float opacity, const Rml::TextShapingContext& ctx,
                       Rml::TexturedMeshList& mesh_list) override;
    int GetVersion(Rml::FontFaceHandle handle) override;
    void ReleaseFontResources() override;
    void Shutdown() override; // atlas textures must go before the render manager

private:
    struct State;
    std::unique_ptr<State> state_;
};

// Where a file of the interface is looked for, the game's own first: engine/fledge/ui_files.fdg.
std::vector<std::string> uiPlaces(std::string_view path);

// Text that overflows its box or is clipped, for every visible document (fledge/Tree.cpp).
std::vector<UiLayer::TextOverflow> collectTextOverflows(Rml::Context& context);

} // namespace nemi::ui

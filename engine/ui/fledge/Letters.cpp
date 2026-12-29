// What RmlUi asks its font engine for goes to engine/fledge/ui_letters.fdg.
#include "engine/fledge/AskDoor.h"
#include "engine/fledge/Call.h"
#include "engine/ui/UiInternal.h"
#include <RmlUi/Core/CallbackTexture.h>
#include <RmlUi/Core/Core.h>
#include <RmlUi/Core/FileInterface.h>
#include <RmlUi/Core/FontEffect.h>
#include <RmlUi/Core/FontGlyph.h>
#include <RmlUi/Core/Log.h>
#include <RmlUi/Core/Mesh.h>
#include <RmlUi/Core/StringUtilities.h>
#include <cstring>
#include <deque>

namespace nemi::ui {
using namespace fledge::detail;

namespace {
int64_t packed(const auto& colour) {
    uint32_t c;
    std::memcpy(&c, &colour, 4);
    return c;
}
int64_t twice(Rml::Style::FontStyle style, Rml::Style::FontWeight weight) { return int64_t(weight) * 2 + (style == Rml::Style::FontStyle::Italic); }
} // namespace

struct UiFontEngine::State {
    enum Ask { Say, Place, Draw, Read, Take };
    struct Picture { int64_t which = 0; std::unique_ptr<Rml::CallbackTextureSource> source; };
    struct Face { Rml::FontMetrics metrics{}; std::vector<Rml::FontEffectList> effects; };   // keeps the effects

    State() {
        const InMemory inside(memory);
        letters = nemi_fdg_ui_letters(&host);
    }
    ~State() { nemi_fdg_memory_free(memory); }

    int64_t call(int what, int64_t a = 0, int64_t b = 0, std::span<float> x = {}, std::string_view bytes = {}, std::span<int64_t> row = {}) {
        const InMemory inside(memory);
        return letters.fn(letters.ctx, LettersDo(what), a, b, x.data(), int32_t(x.size()), const_cast<char*>(bytes.data()), int32_t(bytes.size()), row.data(), int32_t(row.size()));
    }
    int64_t add(int what, std::string data, const std::string& name, int64_t style = 0) {
        const int64_t n = int64_t(data.size());
        data += name;
        return call(what, style, n, {}, data);
    }
    static int64_t answer(fledge::AskDoor* door, int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
        auto& s = *static_cast<State*>(door->self);
        const OutsideMemory memory;
        const auto* effect = reinterpret_cast<const Rml::FontEffect*>(a);   // for Place and Draw
        switch (what) {
            case Say: Rml::Log::Message(Rml::Log::LT_WARNING, "%.*s", int(more->bytes), static_cast<const char*>(more->data)); break;
            case Place: {
                auto* n = static_cast<int64_t*>(more->to());
                float advance;
                const auto word = uint32_t(n[4]);
                std::memcpy(&advance, &word, 4);
                s.glyph = {};
                s.glyph.bearing = {int(n[0]), -int(n[1])};
                s.glyph.advance = int(std::lround(advance));
                s.glyph.bitmap_dimensions = {int(n[2]), int(n[3])};
                Rml::Vector2i origin{0, 0};
                s.size = s.glyph.bitmap_dimensions;
                if (!effect->GetGlyphMetrics(origin, s.size, s.glyph)) return 0;
                n[0] += origin.x;
                n[1] += origin.y;
                n[2] = s.size.x;
                n[3] = s.size.y;
                return 1;
            }
            case Draw: {
                auto* pixels = static_cast<Rml::byte*>(more->to());
                s.glyph.bitmap_data = pixels;
                effect->GenerateGlyphTexture(pixels + b, s.size, s.size.x * 4, s.glyph);
                break;
            }
            case Read:
                s.file.clear();
                return s.later[size_t(a)](s.file) ? int64_t(s.file.size()) : 0;
            case Take:
                std::memcpy(more->to(), s.file.data(), s.file.size());
                s.file = {};
                break;
        }
        return 0;
    }
    // RmlUi may ask for the picture later, and again when a device is new.
    Rml::Texture picture(Rml::RenderManager& rm, int64_t sheet, int64_t which, Rml::Vector2i size) {
        if (size_t(sheet) >= pictures.size()) pictures.resize(size_t(sheet) + 1);
        auto& p = pictures[size_t(sheet)];
        if (p.which != which) {
            auto pixels = std::make_shared<std::string>(size_t(size.x) * size_t(size.y) * 4, '\0');
            call(LettersDo_PICTURE, sheet, 0, {}, *pixels);
            p.source = std::make_unique<Rml::CallbackTextureSource>([pixels, size](const Rml::CallbackTextureInterface& ti) {
                return ti.GenerateTexture({reinterpret_cast<const Rml::byte*>(pixels->data()), pixels->size()}, size);
            });
            p.which = which;
        }
        return p.source->GetTexture(rm);
    }
    void drop() {
        call(LettersDo_DROP);
        pictures.clear();
        faces.clear();
    }

    int64_t none[1]{};
    fledge::AskDoor host{&answer, none, this};
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_ui_letters({})) letters{};
    std::deque<Face> faces;   // RmlUi keeps references to the metrics
    std::vector<Picture> pictures;
    std::vector<std::function<bool(std::string&)>> later;
    std::string file;
    Rml::FontGlyph glyph;   // that an effect is asked about
    Rml::Vector2i size;
    std::vector<float> numbers;
};

UiFontEngine::UiFontEngine() : state_(std::make_unique<State>()) {}
UiFontEngine::~UiFontEngine() = default;

bool UiFontEngine::addFont(std::string data, const std::string& family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight) {
    return state_->add(LettersDo_ADD, std::move(data), family, twice(style, weight)) != 0;
}
bool UiFontEngine::addFallbackFont(std::string data, const std::string& source) { return state_->add(LettersDo_HELP, std::move(data), source) != 0; }
bool UiFontEngine::hasFallbackFont(const std::string& source) const { return state_->call(LettersDo_HAS, 0, 0, {}, source) != 0; }
void UiFontEngine::addLazyFallbackFont(const std::string& source, std::function<bool(std::string&)> load) {
    if (!load) return;
    state_->later.push_back(std::move(load));
    state_->call(LettersDo_LATER, int64_t(state_->later.size()) - 1, 0, {}, source);
}

bool UiFontEngine::LoadFontFace(const Rml::String& file_name, int face_index, bool fallback_face, Rml::Style::FontWeight weight) {
    return LoadFontFace(file_name, face_index, "", Rml::Style::FontStyle::Normal, weight, fallback_face);
}
bool UiFontEngine::LoadFontFace(const Rml::String& file_name, int, const Rml::String& family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, bool) {
    std::string data;
    if (Rml::GetFileInterface()->LoadFile(file_name, data) && !data.empty()) return addFont(std::move(data), family, style, weight);
    Rml::Log::Message(Rml::Log::LT_ERROR, "ui font: cannot read '%s'", file_name.c_str());
    return false;
}
bool UiFontEngine::LoadFontFace(Rml::Span<const Rml::byte> data, int, const Rml::String& family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, bool) {
    return addFont(std::string(reinterpret_cast<const char*>(data.data()), data.size()), family, style, weight);
}

Rml::FontFaceHandle UiFontEngine::GetFontFaceHandle(const Rml::String& family, Rml::Style::FontStyle style, Rml::Style::FontWeight weight, int size) {
    float m[6];
    const int64_t face = state_->call(LettersDo_FACE, size, twice(style, weight), m, family);
    if (face < 0) return 0;
    if (size_t(face) >= state_->faces.size()) {
        auto& to = state_->faces.emplace_back().metrics;
        to.size = size;
        to.ascent = m[0];
        to.descent = m[1];
        to.line_spacing = m[2];
        to.x_height = m[3];
        to.underline_position = m[4];
        to.underline_thickness = m[5];
    }
    return Rml::FontFaceHandle(face + 1);
}
const Rml::FontMetrics& UiFontEngine::GetFontMetrics(Rml::FontFaceHandle handle) { return state_->faces[size_t(handle) - 1].metrics; }

Rml::FontEffectsHandle UiFontEngine::PrepareFontEffects(Rml::FontFaceHandle handle, const Rml::FontEffectList& list) {
    if (!handle || list.empty()) return 0;
    std::vector<int64_t> row;
    for (const auto& e : list)
        row.insert(row.end(), {int64_t(intptr_t(e.get())), int64_t(e->GetFingerprint()), packed(e->GetColour()),
                               (e->GetLayer() == Rml::FontEffect::Layer::Front ? 1 : 0) + (e->HasUniqueTexture() ? 2 : 0)});
    const int64_t set = state_->call(LettersDo_EFFECTS, int64_t(handle) - 1, 0, {}, {}, row);
    auto& kept = state_->faces[size_t(handle) - 1].effects;
    if (size_t(set) >= kept.size()) kept.push_back(list);
    return Rml::FontEffectsHandle(set + 1);
}

int UiFontEngine::GetStringWidth(Rml::FontFaceHandle handle, Rml::StringView string, const Rml::TextShapingContext& ctx, Rml::Character prior) {
    float space[]{ctx.letter_spacing};
    return int(state_->call(LettersDo_WIDTH, int64_t(handle) - 1, int64_t(prior), space, {string.begin(), string.size()}));
}

int UiFontEngine::GenerateString(Rml::RenderManager& rm, Rml::FontFaceHandle handle, Rml::FontEffectsHandle effects, Rml::StringView string, Rml::Vector2f position,
                                 Rml::ColourbPremultiplied colour, float opacity, const Rml::TextShapingContext& ctx, Rml::TexturedMeshList& meshes) {
    const size_t layers = 1 + (effects ? state_->faces[size_t(handle) - 1].effects[size_t(effects) - 1].size() : 0);
    auto& x = state_->numbers;
    x.resize(std::max(x.size(), layers * string.size() * 8 + 4));
    x[0] = position.x;
    x[1] = position.y;
    x[2] = opacity;
    x[3] = ctx.letter_spacing;
    std::vector<int64_t> row(layers * 5);
    row[0] = packed(colour);
    const int64_t r = state_->call(LettersDo_LINE, int64_t(handle) - 1, int64_t(effects) - 1, x, {string.begin(), string.size()}, row);
    const float* v = x.data();
    for (const int64_t* m = row.data(); m != row.data() + (r >> 32) * 5; m += 5) {
        Rml::TexturedMesh mesh;
        mesh.texture = state_->picture(rm, m[0], m[1], {int(uint32_t(m[2])), int(m[2] >> 32)});
        Rml::ColourbPremultiplied tint;
        std::memcpy(static_cast<void*>(&tint), &m[3], 4);
        auto& to = mesh.mesh;
        to.vertices.reserve(size_t(m[4]) * 4);
        to.indices.reserve(size_t(m[4]) * 6);
        for (int64_t i = 0; i < m[4]; ++i, v += 8) {
            const int base = int(to.vertices.size());
            to.vertices.push_back({{v[0], v[1]}, tint, {v[4], v[5]}});
            to.vertices.push_back({{v[2], v[1]}, tint, {v[6], v[5]}});
            to.vertices.push_back({{v[2], v[3]}, tint, {v[6], v[7]}});
            to.vertices.push_back({{v[0], v[3]}, tint, {v[4], v[7]}});
            for (const int k : {0, 1, 2, 0, 2, 3}) to.indices.push_back(base + k);
        }
        meshes.push_back(std::move(mesh));
    }
    return int(int32_t(r));
}

int UiFontEngine::GetVersion(Rml::FontFaceHandle handle) { return int(state_->call(LettersDo_VERSION, int64_t(handle) - 1)); }
void UiFontEngine::ReleaseFontResources() { state_->drop(); }
void UiFontEngine::Shutdown() { state_->drop(); }

} // namespace nemi::ui

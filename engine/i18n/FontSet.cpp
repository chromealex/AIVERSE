#include "FontSet.h"
#include "TextDirection.h"
#include "engine/fledge/Font.h"

#include <algorithm>

namespace nemi::i18n {

struct FontSet::Font {
    std::string bytes, name;
    fledge::Font font; // reads bytes
};

FontSet::FontSet() = default;
FontSet::~FontSet() = default;
FontSet::FontSet(FontSet&&) noexcept = default;
FontSet& FontSet::operator=(FontSet&&) noexcept = default;

bool FontSet::add(std::string bytes, std::string name) {
    auto f = std::make_unique<Font>();
    f->bytes = std::move(bytes);
    f->name = std::move(name);
    if (!f->font.open(f->bytes)) return false;
    fonts_.push_back(std::move(f));
    return true;
}

size_t FontSet::size() const { return fonts_.size(); }
const std::string& FontSet::name(size_t i) const { return fonts_.at(i)->name; }

int FontSet::fontFor(char32_t cp) const {
    for (size_t i = 0; i < fonts_.size(); ++i)
        if (fonts_[i]->font.glyph(uint32_t(cp)) != 0) return int(i);
    return -1;
}

static bool skipForCoverage(char32_t c) {
    // Whitespace, controls, joiners and bidi marks draw nothing.
    return c <= 0x20 || (c >= 0x7F && c <= 0xA0) || (c >= 0x200B && c <= 0x200F) || (c >= 0x202A && c <= 0x202E) ||
           (c >= 0x2060 && c <= 0x206F) || c == 0xFEFF || (c >= 0xFE00 && c <= 0xFE0F) || c == 0x3000;
}

std::vector<char32_t> FontSet::missing(std::string_view utf8) const {
    std::vector<char32_t> out;
    // Shaped forms too: an Arabic font without presentation forms cannot be drawn by the UI.
    std::u32string text = decodeUtf8(utf8);
    if (hasRtl(utf8)) text += shapeArabic(text);
    for (char32_t c : text)
        if (!skipForCoverage(c) && fontFor(c) < 0) out.push_back(c);
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}

float FontSet::measure(std::string_view utf8, float px) const {
    if (fonts_.empty()) return 0;
    const std::u32string text = decodeUtf8(toVisual(utf8));
    float w = 0;
    int prevFont = -1, previous = 0; // font and glyph of prev
    char32_t prev = 0;
    for (char32_t c : text) {
        int fi = fontFor(c);
        if (fi < 0) fi = 0;
        const fledge::Font& font = fonts_[size_t(fi)]->font;
        const float scale = font.scale(px);
        const int glyph = font.glyph(uint32_t(c));
        if (fi == prevFont && prev) w += float(font.kern(previous, glyph)) * scale;
        w += float(font.space(glyph).advance) * scale;
        prevFont = fi;
        prev = c;
        previous = glyph;
    }
    return w;
}

const char* suggestedFont(std::string_view tag) {
    std::string t(tag);
    for (auto& c : t) if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
    auto starts = [&](const char* p) { return t.rfind(p, 0) == 0 && (t.size() == std::char_traits<char>::length(p) || t[std::char_traits<char>::length(p)] == '-'); };
    if (starts("zh")) return (t.find("hant") != std::string::npos || t.find("-tw") != std::string::npos || t.find("-hk") != std::string::npos)
                                 ? "Noto Sans TC" : "Noto Sans SC";
    if (starts("ja")) return "Noto Sans JP";
    if (starts("ko")) return "Noto Sans KR";
    if (starts("ar") || starts("fa") || starts("ur") || starts("ps") || starts("sd") || starts("ug") || starts("ckb")) return "Noto Sans Arabic";
    if (starts("he") || starts("iw") || starts("yi")) return "Noto Sans Hebrew";
    if (starts("th")) return "Noto Sans Thai";
    if (starts("hi") || starts("mr") || starts("ne")) return "Noto Sans Devanagari";
    if (starts("bn")) return "Noto Sans Bengali";
    if (starts("ta")) return "Noto Sans Tamil";
    if (starts("ka")) return "Noto Sans Georgian";
    if (starts("hy")) return "Noto Sans Armenian";
    return "";
}

} // namespace nemi::i18n

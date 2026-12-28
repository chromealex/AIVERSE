#include "TextDirection.h"
#include "engine/fledge/Call.h"

namespace nemi::i18n {
using namespace fledge::detail;

namespace {
// Text that Fledge refuses, longer than 2 GB, stays as it is.
fl_arr_int view(std::u32string_view text) {
    static_assert(sizeof(char32_t) == sizeof(int32_t));
    return {reinterpret_cast<int32_t*>(const_cast<char32_t*>(text.data())), int64_t(text.size())};
}
fl_arr_u8 view(std::string_view text) {
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(text.data())), int64_t(text.size())};
}
std::u32string characters(const fl_arr_int& list) {
    std::u32string out(size_t(list.len), U'\0');
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(char32_t));
    return out;
}
std::string bytes(const fl_arr_u8& list) {
    return list.len ? std::string(reinterpret_cast<const char*>(list.ptr), size_t(list.len)) : std::string();
}
} // namespace

bool isRtlLanguage(std::string_view tag) {
    const ThreadMemory memory;
    return nemi_fdg_rtl_language(given(tag));
}

Direction languageDirection(std::string_view tag, std::string_view meta) {
    if (meta == "rtl") return Direction::Rtl;
    if (meta == "ltr") return Direction::Ltr;
    return isRtlLanguage(tag) ? Direction::Rtl : Direction::Ltr;
}

std::u32string decodeUtf8(std::string_view s) {
    if (s.empty() || s.size() > kMost) return {};
    const ThreadMemory memory;
    return characters(nemi_fdg_text_decode(view(s)));
}

std::string encodeUtf8(std::u32string_view s) {
    if (s.empty() || s.size() > kMost) return {};
    const ThreadMemory memory;
    return bytes(nemi_fdg_text_encode(view(s)));
}

bool isRtlChar(char32_t c) { return nemi_fdg_rtl_char(int32_t(c)); }

bool hasRtl(std::string_view s) {
    // The UI asks for every string in every frame. Every right-to-left block starts at U+0590 or above: lead bytes
    // 0xD6..0xDF, 0xEF, 0xF0. Text without such a byte is not handed over.
    bool candidate = false;
    for (unsigned char c : s)
        if ((c >= 0xD6 && c <= 0xDF) || c == 0xEF || c == 0xF0) { candidate = true; break; }
    if (!candidate || s.size() > kMost) return false;
    const ThreadMemory memory;
    return nemi_fdg_text_has_rtl(view(s));
}

Direction firstStrong(std::u32string_view s) {
    if (s.empty() || s.size() > kMost) return Direction::Ltr;
    const ThreadMemory memory;
    return Direction(nemi_fdg_text_first_strong(view(s)));
}

std::u32string shapeArabic(std::u32string_view logical) {
    if (logical.empty() || logical.size() > kMost) return std::u32string(logical);
    const ThreadMemory memory;
    return characters(nemi_fdg_text_shape(view(logical)));
}

std::u32string visualOrder(std::u32string_view logical, Direction base) {
    if (logical.empty() || logical.size() > kMost) return std::u32string(logical);
    const ThreadMemory memory;
    return characters(nemi_fdg_text_order(view(logical), int32_t(base)));
}

std::string toVisual(std::string_view utf8, Direction base) {
    if ((base != Direction::Rtl && !hasRtl(utf8)) || utf8.empty() || utf8.size() > kMost) return std::string(utf8);
    const ThreadMemory memory;
    return bytes(nemi_fdg_text_drawn(view(utf8), int32_t(base)));
}

} // namespace nemi::i18n

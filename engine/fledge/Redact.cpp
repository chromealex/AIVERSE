#include "Redact.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::string redactText(std::string_view all, std::span<const std::string> terms) {
    std::vector<fl_str> words;
    for (const auto& term : terms) words.push_back(given(term));
    const ThreadMemory memory;
    return text(nemi_fdg_redact_text(given(all), items(std::span(words))));
}

std::optional<std::vector<std::string>> redactTerms(std::string_view list) {
    const ThreadMemory memory;
    auto out = texts(nemi_fdg_redact_terms(given(list)));
    if (out.size() == 1 && out[0].empty()) return {};
    return out;
}

void redactPixels(std::span<uint8_t> rgba, int width, int height, std::span<const float> rects) {
    if (width <= 0 || height <= 0 || rgba.size() != size_t(width) * size_t(height) * 4 || rgba.size() > kMost) return;
    const ThreadMemory memory;
    nemi_fdg_redact_cover(items(rgba), width, height, items(rects));
}

} // namespace nemi::fledge

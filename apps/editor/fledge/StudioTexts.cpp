#include "StudioTexts.h"
#include "Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::string_view text) {
    if (text.size() > kMost) text = {};
    return {const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(text.data())), int64_t(text.size())};
}

std::vector<std::string_view> views(std::string_view text, const fl_arr_int& spots) {
    std::vector<std::string_view> out;
    out.reserve(size_t(spots.len / 2));
    for (int64_t i = 0; i + 1 < spots.len; i += 2) out.push_back(text.substr(size_t(spots.ptr[i]), size_t(spots.ptr[i + 1] - spots.ptr[i])));
    return out;
}
} // namespace

std::vector<std::string_view> namedAssets(std::string_view text) {
    const EditorMemory memory;
    return views(text, nemi_editor_fdg_asset_names(bytes(text)));
}

std::vector<std::string_view> namedBesideModel(std::string_view text) {
    const EditorMemory memory;
    return views(text, nemi_editor_fdg_asset_names_beside(bytes(text)));
}

std::vector<Mention> assetMentions(std::string_view text, std::string_view name, size_t most) {
    const EditorMemory memory;
    const auto spots = nemi_editor_fdg_asset_mentions(bytes(text), bytes(name), int32_t(std::min<size_t>(most, 1'000'000)));
    std::vector<Mention> out;
    out.reserve(size_t(spots.len / 3));
    for (int64_t i = 0; i + 2 < spots.len; i += 3)
        out.push_back({spots.ptr[i], text.substr(size_t(spots.ptr[i + 1]), size_t(spots.ptr[i + 2] - spots.ptr[i + 1]))});
    return out;
}

std::vector<int> rowsThatFit(std::span<const int> sizes, std::span<const int> counts, size_t used, size_t most) {
    const EditorMemory memory;
    return copiedAs<int>(nemi_editor_fdg_rows_that_fit(items(sizes), items(counts), int64_t(used), int64_t(most)));
}

} // namespace nemi::fledge

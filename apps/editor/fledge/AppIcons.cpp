#include "AppIcons.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;

namespace {

template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }

// The blocks of game.json with icons and the splash.
struct Blocks {
    JsonRows rows;
    explicit Blocks(const Json& game) {
        const size_t root = rows.object();
        for (const char* name : {"icon", "icons", "splash"}) {
            if (!game.has(name)) continue;
            rows.member(root, name);
            rows.add(game[name]);
        }
    }
    fl_arr_u8 texts() const { return items(std::span(reinterpret_cast<const uint8_t*>(rows.texts.data()), rows.texts.size())); }
    fl_arr_int spots() const { return {const_cast<int32_t*>(&rows.rows.data()->kind), int64_t(rows.rows.size() * 4)}; }
};

// One array with all pixels and where each picture is in it.
struct Sources {
    std::vector<int32_t> sizes;
    std::vector<uint8_t> px;
    std::vector<fl_str> faults;
    explicit Sources(std::span<const IconSource> all) {
        size_t count = 0;
        for (const auto& s : all) count += s.from.px.size();
        px.reserve(count);
        for (const auto& s : all) {
            sizes.insert(sizes.end(), {s.from.w, s.from.h, int32_t(px.size())});
            px.insert(px.end(), s.from.px.begin(), s.from.px.end());
            faults.push_back(given(s.fault));
        }
    }
};

} // namespace

std::vector<uint8_t> drawnIcon(Pixels from, int size, const AppIconLook& l) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_app_icon_drawn(items(from.px), from.w, from.h, size,
                                                            {l.padding, l.margin, l.corner, value(l.paint), l.hasPaint, l.opaque, l.circle}));
}

std::vector<std::string> wantedIcons(const Json& game, const std::string& usual) {
    const Blocks blocks(game);
    const EditorMemory memory;
    fl_arr_str out{};
    need(nemi_editor_fdg_icon_wanted(blocks.texts(), blocks.spots(), given(usual), &out));
    return texts(out);
}

std::vector<std::string> checkedIcons(const Json& game, const std::string& usual, std::span<const IconSource> sources) {
    const Blocks blocks(game);
    const Sources from(sources);
    const EditorMemory memory;
    fl_arr_str out{};
    need(nemi_editor_fdg_icon_check(blocks.texts(), blocks.spots(), given(usual), all(from.sizes), all(from.px), all(from.faults), &out));
    return texts(out);
}

std::vector<DrawnIcon> shownIcons(const Json& game, const std::string& usual, std::span<const IconSource> sources, const std::string& platform,
                                  std::vector<std::string>& warnings) {
    const Blocks blocks(game);
    const Sources from(sources);
    const EditorMemory memory;
    fl_arr_str drawn{};
    need(nemi_editor_fdg_icon_preview(blocks.texts(), blocks.spots(), given(usual), all(from.sizes), all(from.px), all(from.faults),
                                      given(platform), &drawn));
    int64_t i = 0;
    for (; drawn.ptr[i].len; ++i) warnings.push_back(text(drawn.ptr[i]));
    std::vector<DrawnIcon> out;
    for (++i; i + 3 < drawn.len; i += 4) {
        const auto* px = reinterpret_cast<const uint8_t*>(drawn.ptr[i + 3].ptr);
        out.push_back({text(drawn.ptr[i]), std::stoi(text(drawn.ptr[i + 1])), std::stoi(text(drawn.ptr[i + 2])), {px, px + drawn.ptr[i + 3].len}});
    }
    return out;
}

LaunchLook launchLook(const Json& game) {
    const Blocks blocks(game);
    const EditorMemory memory;
    const auto all = texts(nemi_editor_fdg_launch_look(blocks.texts(), blocks.spots()));
    if (all.empty()) return {};
    return {true, all[0], all.at(1)};
}

std::vector<std::string> firstPictures(const Json& game) {
    const Blocks blocks(game);
    const EditorMemory memory;
    return texts(nemi_editor_fdg_first_pictures(blocks.texts(), blocks.spots()));
}

} // namespace nemi::fledge

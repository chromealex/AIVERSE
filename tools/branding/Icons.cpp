#include "tools/branding/Icons.h"
#include "apps/editor/fledge/AppIcons.h"

#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

namespace nemi::branding {

namespace {

// The pictures that the icons of a game are drawn from.
struct Sources {
    std::string usual;   // icon.png was the name before there were settings
    std::vector<Image> images;
    std::vector<fledge::IconSource> given;

    Sources(const Json& game, const std::string& dir) : usual(fs::exists(fs::path(dir) / "icon.png") ? "icon.png" : "") {
        const auto names = fledge::wantedIcons(game, usual);
        images.resize(names.size());
        for (size_t i = 0; i < names.size(); ++i) {
            std::string fault;
            if (!loadImageFile((fs::path(dir) / names[i]).string(), images[i], &fault)) images[i] = {};
            given.push_back({{images[i].rgba, images[i].width, images[i].height}, std::move(fault)});
        }
    }
};

Image imageOf(fledge::DrawnIcon& icon) {
    Image out;
    out.width = icon.w;
    out.height = icon.h;
    out.rgba = std::move(icon.px);
    return out;
}

} // namespace

// The engine's default icon: the dark mark with the orange diamond on white (the master; platform
// looks add their own margins and corners).
Image defaultIcon(int size) {
    Image img = makeImage(size, size);
    img.rgba = fledge::markPicture(size);
    return img;
}

Image renderIcon(const Image& src, int size, const IconLook& l) {
    if (src.empty()) return renderIcon(makeImage(1, 1), size, l);
    Image out;
    out.width = out.height = std::max(1, size);
    const Color& c = l.background;
    out.rgba = fledge::drawnIcon({src.rgba, src.width, src.height}, out.width,
                                 {l.padding, l.margin, l.cornerRadius, {c.r, c.g, c.b, c.a}, l.hasBackground, l.opaque, l.circle});
    return out;
}

IconCheck checkIcons(const Json& game, const std::string& dir) {
    const Sources sources(game, dir);
    auto said = fledge::checkedIcons(game, sources.usual, sources.given);
    IconCheck out{std::move(said.at(0)), {}};
    out.warnings.assign(std::make_move_iterator(said.begin() + 1), std::make_move_iterator(said.end()));
    return out;
}

std::vector<IconPreview> previewIcons(const Json& game, const std::string& dir, const std::string& platform, std::vector<std::string>& warnings) {
    const Sources sources(game, dir);
    std::vector<IconPreview> out;
    for (auto& icon : fledge::shownIcons(game, sources.usual, sources.given, platform, warnings)) out.push_back({icon.label, imageOf(icon)});
    return out;
}

Image iconsContactSheet(const Json& game, const std::string& dir, std::vector<std::string>& warnings) {
    const Sources sources(game, dir);
    return imageOf(fledge::shownIcons(game, sources.usual, sources.given, {}, warnings).at(0));
}

} // namespace nemi::branding

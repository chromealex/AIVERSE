#include "UiPaint.h"
#include "apps/editor/fledge/UiKit.h"
#include <stdexcept>

namespace nemi::art2d::paint {
std::string kingdomsPng();
std::string depthsPng();
std::string stationsPng();
std::string alienPng();
std::string framesPng();
std::string resourcesPng();

namespace {
using branding::Image;
using branding::Color;

std::vector<fledge::UiPicture> unpack(const std::string& png, int rows, int columns) {
    Image art;
    if (!atlas::decodeImageFile(png,art)) throw std::runtime_error("Invalid UI artwork");
    return fledge::cutUiSheet({art.rgba,art.width,art.height},rows,columns);
}

const fledge::UiPicture& buttonArt(int family, int index) {
    // Decode only the requested family, once per host process.
    switch (family) {
    case 0: { static const auto sheet=unpack(kingdomsPng(),5,5); return sheet.at(index); }
    case 1: { static const auto sheet=unpack(depthsPng(),5,5); return sheet.at(index); }
    case 2: { static const auto sheet=unpack(stationsPng(),5,5); return sheet.at(index); }
    default: { static const auto sheet=unpack(alienPng(),5,5); return sheet.at(index); }
    }
}
const fledge::UiPicture& frameArt(int family, int row) {
    static const auto frames=unpack(framesPng(),5,4);
    return frames.at(row*4+family);
}
const fledge::UiPicture& iconArt(int resource) {
    static const auto icons=unpack(resourcesPng(),5,10);
    return icons.at(resource);
}
} // namespace

Image sprite(std::string_view name, int resource, int width, int height,
             int scale, int variant, Color accent) {
    const int id=variant-1, family=id/25;
    const auto& art=resource>=0 ? iconArt(resource)
        : name=="panel" || name=="slot" || name=="selected" ? frameArt(family,(id%25)/5) : buttonArt(family,id%25);
    Image out;
    out.width=width*scale;
    out.height=height*scale;
    out.rgba=fledge::uiPainted({art.px,art.w,art.h},name,resource>=0,width,height,scale,family>=2,{accent.r,accent.g,accent.b,accent.a});
    return out;
}
} // namespace nemi::art2d::paint

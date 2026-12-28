#include "UiPaint.h"
#include "apps/editor/fledge/UiKit.h"
#include <algorithm>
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

std::vector<Image> unpack(const std::string& png, int rows, int columns) {
    Image art;
    if (!atlas::decodeImageFile(png,art)) throw std::runtime_error("Invalid UI artwork");
    std::vector<Image> cells;
    for (auto& cell : fledge::cutUiSheet({art.rgba,art.width,art.height},rows,columns)) {
        Image& image=cells.emplace_back();
        image.width=cell.w;
        image.height=cell.h;
        image.rgba=std::move(cell.px);
    }
    return cells;
}

const Image& buttonArt(int family, int index) {
    // Decode only the requested family, once per host process.
    switch (family) {
    case 0: { static const auto sheet=unpack(kingdomsPng(),5,5); return sheet.at(index); }
    case 1: { static const auto sheet=unpack(depthsPng(),5,5); return sheet.at(index); }
    case 2: { static const auto sheet=unpack(stationsPng(),5,5); return sheet.at(index); }
    default: { static const auto sheet=unpack(alienPng(),5,5); return sheet.at(index); }
    }
}
const Image& frameArt(int family, int row) {
    static const auto frames=unpack(framesPng(),5,4);
    return frames.at(row*4+family);
}
} // namespace

Image sprite(std::string_view name, int resource, int width, int height,
             int scale, int variant, Color accent) {
    const int id=variant-1, family=id/25;
    const int pad=scale*(resource>=0 ? 4 : 2);
    const int w=width*scale, h=height*scale;
    Image layer;
    if (resource>=0) {
        static const auto icons=unpack(resourcesPng(),5,10);
        layer=branding::fitContain(icons.at(resource),w-2*pad,h-2*pad);
    } else {
        const auto& src=(name=="panel" || name=="slot" || name=="selected")
            ? frameArt(family,(id%25)/5) : buttonArt(family,id%25);
        if (name=="fill" || name=="track") {
            // Resize the ends and center separately. Stretch just the unadorned core.
            const int cut=src.width*42/100, end=34*scale;
            layer=branding::makeImage(w-2*pad,h-2*pad);
            auto strip=[&](int from, int width, int x, int length) {
                Image part=branding::makeImage(width,src.height);
                for (int y=0;y<src.height;++y)
                    std::copy_n(src.px(from,y),4*width,part.px(0,y));
                branding::blit(layer,branding::resize(part,length,layer.height),x,0);
            };
            strip(0,cut,0,end);
            strip(cut,src.width-2*cut,end,layer.width-2*end);
            strip(src.width-cut,cut,layer.width-end,end);
        } else {
            layer=branding::resize(src,w-2*pad,h-2*pad-(name=="pressed" ? 3*scale : 0));
        }
    }
    fledge::shadeUiPicture({layer.rgba,layer.width,layer.height},name,family>=2,resource>=0,{accent.r,accent.g,accent.b,accent.a});
    Image out=branding::makeImage(w,h);
    branding::blit(out,layer,(w-layer.width)/2,name=="pressed" ? pad+3*scale : (h-layer.height)/2);
    return out;
}
} // namespace nemi::art2d::paint

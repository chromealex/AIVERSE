#pragma once
#include "MarkupSession.h"
#include <span>

namespace aiverse::markup {
// Attachment is a copy of the captured image, never a new gameplay frame.
// Output is bounded for chat sharing; normalized marks survive resizing.
struct Image {
    int width{}, height{};
    std::vector<std::uint8_t> rgba;
};
inline std::optional<Image> attachmentImage(FrameKey frame, std::span<const std::uint8_t> rgba,
                                            const std::vector<Stroke>& strokes, int maxSide=1600) {
    if (!frame.valid() || frame.width>4096 || frame.height>4096 ||
        rgba.size()!=std::size_t(frame.width)*frame.height*4 ||
        maxSide<1 || maxSide>2048 || strokes.size()>Session::MaxStrokes) return {};
    for (const auto& s:strokes) {
        if (s.points.size()<2 || s.points.size()>Session::MaxPoints || !bounds(s)) return {};
        switch(s.tool) {
        case Tool::Pen: break;
        case Tool::Rectangle: case Tool::Ellipse: case Tool::Arrow:
            if(s.points.size()!=2) return {};
            break;
        default: return {};
        }
    }
    const double scale=std::min(1.0,double(maxSide)/std::max(frame.width,frame.height));
    Image out{std::max(1,int(frame.width*scale)),std::max(1,int(frame.height*scale)),{}};
    out.rgba.resize(std::size_t(out.width)*out.height*4);
    for(int y=0;y<out.height;++y) for(int x=0;x<out.width;++x) {
        const auto sx=std::min(frame.width-1,std::uint32_t(std::uint64_t(x)*frame.width/out.width));
        const auto sy=std::min(frame.height-1,std::uint32_t(std::uint64_t(y)*frame.height/out.height));
        const auto src=(std::size_t(sy)*frame.width+sx)*4;
        const auto dst=(std::size_t(y)*out.width+x)*4;
        for(int i=0;i<3;++i) out.rgba[dst+i]=rgba[src+i];
        out.rgba[dst+3]=255;
    }
    const int radius=std::clamp(std::max(out.width,out.height)/500,1,4);
    // Bound worst-case raster work even for deliberately adversarial strokes.
    std::size_t budget=std::size_t(out.width)*out.height*8+65536;
    auto dot=[&](int x,int y) {
        for(int dy=-radius;dy<=radius;++dy) for(int dx=-radius;dx<=radius;++dx) {
            if(dx*dx+dy*dy>radius*radius) continue;
            const int xx=x+dx,yy=y+dy;
            if(xx<0||yy<0||xx>=out.width||yy>=out.height) continue;
            if(!budget) return false;
            --budget;
            auto at=(std::size_t(yy)*out.width+xx)*4;
            out.rgba[at]=255;out.rgba[at+1]=66;out.rgba[at+2]=66;out.rgba[at+3]=255;
        }
        return true;
    };
    struct Pixel {double x,y;};
    const auto pixel=[&](Point p){return Pixel{p.x*(out.width-1),p.y*(out.height-1)};};
    auto line=[&](Pixel a,Pixel b) {
        const int steps=std::max(1,int(std::ceil(std::max(std::abs(b.x-a.x),std::abs(b.y-a.y)))));
        for(int i=0;i<=steps;++i) {
            const double t=double(i)/steps;
            if(!dot(int(std::lround(a.x+(b.x-a.x)*t)),int(std::lround(a.y+(b.y-a.y)*t)))) return false;
        }
        return true;
    };
    for(const auto& s:strokes) {
        const auto a=pixel(s.points.front()),b=pixel(s.points.back());
        if(s.tool==Tool::Pen) {
            for(std::size_t i=1;i<s.points.size();++i)
                if(!line(pixel(s.points[i-1]),pixel(s.points[i]))) return {};
        } else if(s.tool==Tool::Rectangle) {
            const Pixel c{a.x,b.y},d{b.x,a.y};
            if(!line(a,c)||!line(c,b)||!line(b,d)||!line(d,a)) return {};
        } else if(s.tool==Tool::Ellipse) {
            const Pixel center{(a.x+b.x)*.5,(a.y+b.y)*.5};
            const double rx=std::abs(a.x-b.x)*.5,ry=std::abs(a.y-b.y)*.5;
            Pixel last{center.x+rx,center.y};
            for(int i=1;i<=96;++i) {
                const double t=6.283185307179586*i/96.;
                const Pixel next{center.x+rx*std::cos(t),center.y+ry*std::sin(t)};
                if(!line(last,next)) return {};
                last=next;
            }
        } else {
            if(!line(a,b)) return {};
            const double dx=b.x-a.x,dy=b.y-a.y,len=std::hypot(dx,dy);
            if(len>1.) {
                const double ux=dx/len,uy=dy/len;
                const double head=std::min(len*.5,double(radius)*7.);
                const Pixel c{b.x-head*ux+head*.45*uy,b.y-head*uy-head*.45*ux};
                const Pixel d{b.x-head*ux-head*.45*uy,b.y-head*uy+head*.45*ux};
                if(!line(b,c)||!line(b,d)||!line(c,d)) return {};
            }
        }
    }
    return out;
}
} // namespace aiverse::markup

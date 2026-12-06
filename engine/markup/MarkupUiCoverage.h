#pragma once
// MARKUP Stage 11A: conservative bounds of actual RmlUi draw submissions.
// Not an ID/alpha pass, not a proof of pixel ownership or final colour.
#include "MarkupSession.h"

namespace aiverse::markup {

struct UiCoverage {
    FrameKey frame{};
    static constexpr std::size_t MaxBounds=512;
    std::vector<Bounds> regions; // normalized, top-down framebuffer coordinates
    bool recorded=false, fullFrame=false;
    std::uint32_t draws=0;

    // Uncertain transforms or capacity overflow conservatively cover the frame.
    void uncertain() {
        fullFrame=true;
        regions.clear();
    }
    void add(double left,double top,double right,double bottom,bool transformed=false) {
        if(draws!=UINT32_MAX)++draws;
        if(fullFrame)return;
        if(!frame.valid()||transformed||!std::isfinite(left)||!std::isfinite(top)||
           !std::isfinite(right)||!std::isfinite(bottom)||left>right||top>bottom) {
            uncertain();return;
        }
        // Expand by a pixel for rasterization and floating-point rounding;
        // clipping/alpha are deliberately ignored (false positives allowed).
        const double w=frame.width,h=frame.height;
        left-=1;top-=1;right+=1;bottom+=1;
        if(right<0||bottom<0||left>w||top>h)return;
        if(regions.size()>=MaxBounds){uncertain();return;}
        regions.push_back({float(std::clamp(left/w,0.,1.)),float(std::clamp(top/h,0.,1.)),
                           float(std::clamp(right/w,0.,1.)),float(std::clamp(bottom/h,0.,1.))});
    }
    bool matches(FrameKey current)const noexcept {
        return recorded&&frame.valid()&&frame==current;
    }
    // nullopt means no certified same-frame bounds or invalid mark.
    std::optional<bool> possibleOverlap(FrameKey current,const Stroke& stroke)const {
        if(!matches(current)||stroke.points.size()<2||stroke.points.size()>Session::MaxPoints||
           (stroke.tool!=Tool::Pen&&stroke.points.size()!=2))return {};
        switch(stroke.tool) {
        case Tool::Pen:case Tool::Rectangle:case Tool::Ellipse:case Tool::Arrow:break;
        default:return {};
        }
        auto b=bounds(stroke);
        if(!b)return {};
        if(fullFrame)return true;
        if(stroke.tool==Tool::Arrow) {
            const auto tip=stroke.points.back();
            b=Bounds{float(tip.x-5./frame.width),float(tip.y-5./frame.height),
                     float(tip.x+5./frame.width),float(tip.y+5./frame.height)};
        } else if(stroke.tool==Tool::Pen) {
            b->left-=2.f/frame.width;b->right+=2.f/frame.width;
            b->top-=2.f/frame.height;b->bottom+=2.f/frame.height;
        }
        for(const auto& region:regions)
            if(b->left<=region.right&&b->right>=region.left&&b->top<=region.bottom&&b->bottom>=region.top)
                return true;
        return false;
    }
};

inline std::optional<std::string> uiCoverageReport(const Annotation& a,const UiCoverage& ui) {
    if(!ui.matches(a.frame)||a.strokes.empty()||a.strokes.size()>Session::MaxStrokes)return {};
    std::ostringstream out;
    out<<"\nRmlUi submitted geometry: "<<ui.draws<<" draws; conservative bounds only (not element IDs or alpha coverage).\n";
    if(ui.fullFrame)out<<"  Bounds uncertain: conservatively cover the full frame.\n";
    for(std::size_t i=0;i<a.strokes.size();++i) {
        const auto overlap=ui.possibleOverlap(a.frame,a.strokes[i]);
        out<<"  Region "<<i+1<<": "<<(!overlap?"unknown":*overlap?"possible RmlUi overlap; opaque owner may be behind UI":"no RmlUi draw bounds overlap")<<"\n";
    }
    out<<"  Other HUD/overlays, transparent scene and post-processing are not certified.\n";
    return out.str();
}

} // namespace aiverse::markup

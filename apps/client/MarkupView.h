#pragma once
// Presentation-only zoom/pan of the frozen MARKUP frame. Marks stay in
// normalized image coordinates; the game camera and paused state are untouched.
#include "engine/markup/MarkupWindow.h"

namespace nemi::client {
struct MarkupView {
    static constexpr float MaxZoom=8.f;
    float zoom=1.f;
    float cx=.5f,cy=.5f; // image point shown at the centre of the fit rectangle
    bool zoomed() const noexcept {return zoom>1.001f;}
    void reset() noexcept {*this=MarkupView{};}
    // On-screen rectangle of the whole image; callers clip drawing and input to `fit`.
    markup::ViewRect apply(markup::ViewRect fit) const noexcept {return markup::nearShown({zoom,cx,cy},fit);}
    // Zoom by `factor`, keeping the image point under (sx,sy) in place.
    void zoomAt(markup::ViewRect fit,float factor,double sx,double sy) noexcept {
        change([&](markup::NearView& v){markup::nearer(v,fit,factor,sx,sy);});
    }
    // Drag the image by a screen delta.
    void pan(markup::ViewRect fit,double dx,double dy) noexcept {
        change([&](markup::NearView& v){markup::pullView(v,fit,dx,dy);});
    }
private:
    void change(const auto& by) noexcept {
        markup::NearView v{zoom,cx,cy};by(v);
        zoom=v[0];cx=v[1];cy=v[2];
    }
};
} // namespace nemi::client

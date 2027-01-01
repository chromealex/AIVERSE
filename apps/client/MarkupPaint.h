#pragma once
// Draws the pieces of MARKUP (engine/markup/MarkupWindow.h).
#include "engine/markup/MarkupWindow.h"
#include "engine/render/FlatDraw.h"
#include <cstdio>
#include <span>

namespace nemi::client {

inline void paint(render::FlatDraw& ui,std::span<const markup::PaintPiece> pieces) {
    using P=markup::PaintPiece;
    for(const auto& p:pieces) {
        const auto a=p.a,b=p.b,c=p.c,d=p.d;
        switch(p.what) {
        case P::Line: ui.line(a.x,a.y,b.x,b.y,p.colour,p.wide);break;
        case P::Box:
            if(p.wide>0)ui.frame(a.x,a.y,b.x,b.y,p.colour,p.soft,p.wide);
            else ui.rect(a.x,a.y,b.x,b.y,p.colour,p.soft);
            break;
        case P::Four: {const float at[]{a.x,a.y,b.x,b.y,c.x,c.y,d.x,d.y};ui.polygon(at,p.colour);break;}
        case P::Three: {const float at[]{a.x,a.y,b.x,b.y,c.x,c.y};ui.polygon(at,p.colour);break;}
        case P::Round: ui.oval(a.x,a.y,b.x,b.y,p.colour,p.sides,p.wide);break;
        case P::Arc: ui.arc(a.x,a.y,b.x,c.x,c.y,p.colour,p.sides,p.wide);break;
        case P::Number: {
            char label[16];std::snprintf(label,sizeof label,"%d",p.sides);
            const auto size=ui.textSize(ui.fontSize(),label);
            ui.text(ui.fontSize(),a.x-size.x*.5f,a.y-size.y*.5f,p.colour,label);
            break;
        }
        }
    }
}

} // namespace nemi::client

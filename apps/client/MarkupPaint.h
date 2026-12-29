#pragma once
// Draws the pieces of MARKUP (engine/markup/MarkupWindow.h) with ImGui.
#include "engine/markup/MarkupWindow.h"
#include "imgui.h"
#include <cstdio>
#include <span>

namespace nemi::client {

inline void paint(ImDrawList* dl,std::span<const markup::PaintPiece> pieces) {
    using P=markup::PaintPiece;
    const auto at=[](markup::Point p){return ImVec2(p.x,p.y);};
    for(const auto& p:pieces) {
        const auto a=at(p.a),b=at(p.b);
        switch(p.what) {
        case P::Line: dl->AddLine(a,b,p.colour,p.wide);break;
        case P::Box:
            if(p.wide>0)dl->AddRect(a,b,p.colour,p.soft,0,p.wide);
            else dl->AddRectFilled(a,b,p.colour,p.soft);
            break;
        case P::Four: dl->AddQuadFilled(a,b,at(p.c),at(p.d),p.colour);break;
        case P::Three: dl->AddTriangleFilled(a,b,at(p.c),p.colour);break;
        case P::Round:
            if(b.x==b.y) {
                if(p.wide>0)dl->AddCircle(a,b.x,p.colour,p.sides,p.wide);
                else dl->AddCircleFilled(a,b.x,p.colour,p.sides);
            } else if(p.wide>0)dl->AddEllipse(a,b,p.colour,0,p.sides,p.wide);
            else dl->AddEllipseFilled(a,b,p.colour,0,p.sides);
            break;
        case P::Arc: dl->PathArcTo(a,b.x,p.c.x,p.c.y,p.sides);dl->PathStroke(p.colour,0,p.wide);break;
        case P::Number: {
            char label[16];std::snprintf(label,sizeof label,"%d",p.sides);
            const auto size=ImGui::CalcTextSize(label);
            dl->AddText(ImVec2(a.x-size.x*.5f,a.y-size.y*.5f),p.colour,label);
            break;
        }
        }
    }
}

} // namespace nemi::client

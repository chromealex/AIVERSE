    std::vector<fledge::FlatMark> marks;
    for(const auto& s:overlayShapes_){
        const uint32_t color=rgba(s.r,s.g,s.bl,235);
        if(s.kind==1)marks.push_back({s.a,s.b,s.thickness*px,0,color});
        else if(s.kind==2)marks.push_back({s.a,{},s.thickness*px,s.radius*px,color,fledge::MarkKind::Ring,32});
        else if(s.kind==3){
            const float r=std::max(1.f,s.radius)*px;
            marks.push_back({s.a,{},r,r,color,fledge::MarkKind::Ring,32});
        }else if(float2 at;s.kind==4&&view.worldToScreen(s.a,W,H,at)){
            o.marks(marks);marks.clear();
            
        }
    }
    o.marks(marks);

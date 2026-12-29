    for(const auto& s:overlayShapes_){
        const uint32_t color=rgba(s.r,s.g,s.bl,235);
        float2 a,b;
        if(!view.worldToScreen(s.a,W,H,a))continue;
        const float t=s.thickness*px;
        if(s.kind==4){
            
            continue;
        }
        if(s.kind==1&&view.worldToScreen(s.b,W,H,b))o.segment(a.x,a.y,b.x,b.y,t,color);
        else if(s.kind==2||s.kind==3){
            const float r=(s.kind==2?s.radius:std::max(1.f,s.radius))*px;constexpr int N=32;
            for(int i=0;i<N;++i){
                const float a0=float(i)/N*6.2831853f,a1=float(i+1)/N*6.2831853f;
                o.segment(a.x+std::cos(a0)*r,a.y+std::sin(a0)*r,a.x+std::cos(a1)*r,a.y+std::sin(a1)*r,s.kind==3?r:t,color);
            }
        }
    }

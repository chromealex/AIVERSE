    void arrow(float3 a,float3 b,float thickness,uint32_t color) const {
        float2 start,end;
        if(!view.worldToScreen(a,W,H,start)||!view.worldToScreen(b,W,H,end))return;
        if(!std::isfinite(start.x)||!std::isfinite(start.y)||!std::isfinite(end.x)||!std::isfinite(end.y))return;
        const float dx=end.x-start.x,dy=end.y-start.y,length=std::hypot(dx,dy);
        if(length<3)return;
        const float head=std::clamp(length*.35f,5.f,14.f),ux=dx/length,uy=dy/length;
        segment(start.x,start.y,end.x,end.y,thickness,color);
        tri(end.x,end.y,end.x-head*(ux+.55f*uy),end.y-head*(uy-.55f*ux),
                    end.x-head*(ux-.55f*uy),end.y-head*(uy+.55f*ux),color);
    }
    void segment(float x0,float y0,float x1,float y1,float w,uint32_t col) const {
        const float lx=x1-x0,ly=y1-y0,l=std::hypot(lx,ly); if(l<1e-3f)return;
        const float nx=-ly/l*w*.5f,ny=lx/l*w*.5f;
        tri(x0+nx,y0+ny,x1+nx,y1+ny,x1-nx,y1-ny,col);tri(x0+nx,y0+ny,x1-nx,y1-ny,x0-nx,y0-ny,col);
    }

#pragma once
#include "Modeling.h"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace aiverse::modeling {
// Pixel centres are integer coordinates here. Callers decide whether z is
// linear or reciprocal and own the depth test and all output attachments.
template<class Emit>
void triangleSamples(render::float3 a,render::float3 b,render::float3 c,
                     int width,int height,uint64_t& budget,Emit emit){
    using V=render::float3;
    auto edge=[](V p,V q,V r){return (q.x-p.x)*(r.y-p.y)-(q.y-p.y)*(r.x-p.x);};
    float area=edge(a,b,c);
    if(std::abs(area)<1e-7f)return;
    int xmax=std::min(width-1,int(std::ceil(std::max({a.x,b.x,c.x}))));
    int ymax=std::min(height-1,int(std::ceil(std::max({a.y,b.y,c.y}))));
    int ymin=std::max(0,int(std::floor(std::min({a.y,b.y,c.y}))));
    int xmin=std::max(0,int(std::floor(std::min({a.x,b.x,c.x}))));
    if(ymin>ymax||xmin>xmax)return;
    const uint64_t work=uint64_t(ymax-ymin+1)*(xmax-xmin+1);
    require(work<=budget,"Mesh overlay exceeds projection budget");
    budget-=work;
    for(int y=ymin;y<=ymax;++y)for(int x=xmin;x<=xmax;++x){
        V p{float(x),float(y),0};
        float u=edge(b,c,p)/area,v=edge(c,a,p)/area,w=1-u-v;
        if(std::min({u,v,w})>=0)emit(y*width+x,u*a.z+v*b.z+w*c.z);
    }
}
}

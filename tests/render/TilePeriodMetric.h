// Tile-period response metric and a deterministic periodic gravel map.
// The metric is the mean-subtracted normalized correlation between the
// shaded ground at a world point and the same point moved by exactly one
// tile along X or Z (PR276 sediment QA used the same lag on native frames).
// A plain repeating map gives 1; ground without a tile period gives ~0.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace aiverse::test {

struct Rgba8Image { int width=0,height=0; std::vector<uint8_t> pixels; };

// Toroidal pebbles: every disc wraps, so the map tiles exactly. Albedo varies
// per pebble; the normal map is derived from the dome height. Deterministic.
struct PeriodicGravel { std::vector<Rgba8Image> albedo,normal; };
inline uint32_t gravelHash(uint32_t v) {
    v^=v>>16u;v*=0x7feb352du;v^=v>>15u;v*=0x846ca68bu;return v^(v>>16u);
}
inline std::vector<Rgba8Image> boxMips(Rgba8Image level0) {
    std::vector<Rgba8Image> out{std::move(level0)};
    while(out.back().width>1&&out.back().height>1) {
        const auto& a=out.back();Rgba8Image b{a.width/2,a.height/2,{}};
        b.pixels.resize(size_t(b.width)*b.height*4);
        for(int y=0;y<b.height;++y)for(int x=0;x<b.width;++x)for(int c=0;c<4;++c) {
            int s=0;
            for(int k=0;k<4;++k)s+=a.pixels[(size_t(2*y+(k>>1))*a.width+size_t(2*x+(k&1)))*4+c];
            b.pixels[(size_t(y)*b.width+x)*4+c]=uint8_t((s+2)/4);
        }
        out.push_back(std::move(b));
    }
    return out;
}
inline PeriodicGravel makePeriodicGravel(int n=256,uint32_t seed=7) {
    std::vector<float> height(size_t(n)*n,0.f);
    std::vector<std::array<float,3>> colour(size_t(n)*n,{.36f,.33f,.29f});
    for(uint32_t k=0;k<uint32_t(n)*n/220u;++k) {
        const auto h=[&](uint32_t i){return float(gravelHash(seed*0x9e3779b9u+k*8u+i)&0xffffu)/65535.f;};
        const float cx=h(0)*n,cy=h(1)*n,r=(.012f+.03f*h(2))*n,tone=.55f+.9f*h(3);
        const std::array<float,3> c{.47f*tone,.42f*tone*(.9f+.2f*h(4)),.34f*tone*(.85f+.3f*h(5))};
        for(int y=int(cy-r)-1;y<=int(cy+r)+1;++y)for(int x=int(cx-r)-1;x<=int(cx+r)+1;++x) {
            const float dx=x+.5f-cx,dy=y+.5f-cy,d=std::sqrt(dx*dx+dy*dy)/r;
            if(d>=1.f)continue;
            const size_t i=size_t((y%n+n)%n)*n+size_t((x%n+n)%n);
            const float dome=r*std::sqrt(1.f-d*d)/n;
            if(dome<height[i])continue;
            height[i]=dome;
            for(int ch=0;ch<3;++ch)colour[i][ch]=c[ch]*(.65f+.35f*std::sqrt(1.f-d*d));
        }
    }
    Rgba8Image a{n,n,std::vector<uint8_t>(size_t(n)*n*4)},nm=a;
    const auto H=[&](int x,int y){return height[size_t((y%n+n)%n)*n+size_t((x%n+n)%n)];};
    for(int y=0;y<n;++y)for(int x=0;x<n;++x) {
        const size_t i=size_t(y)*n+x;
        for(int ch=0;ch<3;++ch)a.pixels[i*4+ch]=uint8_t(std::clamp(colour[i][ch],0.f,1.f)*255.f+.5f);
        a.pixels[i*4+3]=255;
        float gx=(H(x+1,y)-H(x-1,y))*n*.5f,gy=(H(x,y+1)-H(x,y-1))*n*.5f;
        const float len=std::sqrt(gx*gx+gy*gy+1.f);
        const float v[3]={-gx/len,-gy/len,1.f/len};
        for(int ch=0;ch<3;++ch)nm.pixels[i*4+ch]=uint8_t(std::clamp(v[ch]*.5f+.5f,0.f,1.f)*255.f+.5f);
        nm.pixels[i*4+3]=200;
    }
    return {boxMips(std::move(a)),boxMips(std::move(nm))};
}

// Luminance plane plus a sampler that tolerates out-of-frame points.
struct LumaPlane {
    int width=0,height=0; std::vector<float> v;
    bool sample(double x,double y,float& out)const {
        if(x<0||y<0||x>width-1.001||y>height-1.001)return false;
        const int x0=int(x),y0=int(y);const float fx=float(x-x0),fy=float(y-y0);
        const auto at=[&](int a,int b){return v[size_t(b)*width+a];};
        out=(at(x0,y0)*(1-fx)+at(x0+1,y0)*fx)*(1-fy)+(at(x0,y0+1)*(1-fx)+at(x0+1,y0+1)*fx)*fy;
        return true;
    }
};
inline LumaPlane lumaOf(const Rgba8Image& image) {
    LumaPlane p{image.width,image.height,std::vector<float>(size_t(image.width)*image.height)};
    for(size_t i=0;i<p.v.size();++i)
        p.v[i]=(.2126f*image.pixels[i*4]+.7152f*image.pixels[i*4+1]+.0722f*image.pixels[i*4+2])/255.f;
    return p;
}

struct PairStats {
    double sa=0,sb=0,saa=0,sbb=0,sab=0; size_t n=0;
    void add(double a,double b){sa+=a;sb+=b;saa+=a*a;sbb+=b*b;sab+=a*b;++n;}
    double correlation()const {
        if(n<2)return 0;
        const double ma=sa/n,mb=sb/n,va=saa/n-ma*ma,vb=sbb/n-mb*mb;
        return va>0&&vb>0?(sab/n-ma*mb)/std::sqrt(va*vb):0;
    }
    double deviation()const {if(!n)return 0;const double m=sa/n;return std::sqrt(std::max(saa/n-m*m,0.0));}
};

} // namespace aiverse::test

#include <stdexcept>
#include "iface.h"
namespace nemi::view{struct MapProjection {
    float left=0, top=0, right=1, bottom=1;
    bool set(float x0,float z0,float x1,float z1) {
        if(!std::isfinite(x0)||!std::isfinite(z0)||!std::isfinite(x1)||!std::isfinite(z1)||!std::isfinite(x1-x0)||!std::isfinite(z1-z0)||x1<=x0||z1<=z0)return false;
        left=x0;top=z0;right=x1;bottom=z1;return true;
    }
    float width() const {return right-left;}
    float height() const {return bottom-top;}
    render::float2 uv(float x,float z) const {return {(x-left)/width(),(z-top)/height()};}
    render::float3 point(float u,float v) const {return {left+u*width(),0,top+v*height()};}
    bool intersects(float x,float z,float radius=0) const {
        return x+radius>=left&&x-radius<right&&z+radius>=top&&z-radius<bottom;
    }
    bool clipTo(const MapProjection& outer) {
        return set(std::max(left,outer.left),std::max(top,outer.top),
                   std::min(right,outer.right),std::min(bottom,outer.bottom));
    }
    static std::array<render::float3,4> rectangularFrame(const render::float3 (&quad)[4]) {
        float x0=quad[0].x,x1=x0,z0=quad[0].z,z1=z0;
        for(const auto& p:quad){x0=std::min(x0,p.x);x1=std::max(x1,p.x);z0=std::min(z0,p.z);z1=std::max(z1,p.z);}
        return {{{x0,0,z0},{x1,0,z0},{x1,0,z1},{x0,0,z1}}};
    }
};
}
namespace nemi::mm{ constexpr int kCellGround=1,kCellWater=2;
constexpr uint32_t rgba(int r, int g, int b, int a = 255) {
    return uint32_t(r) | uint32_t(g) << 8 | uint32_t(b) << 16 | uint32_t(a) << 24; // bytes in memory: R G B A
}
inline uint32_t darken(uint32_t c, int num, int den) {
    auto ch = [&](int s) { return int((c >> s) & 255u) * num / den; };
    return rgba(ch(0), ch(8), ch(16));
}

struct Mark{float x,z,radius;uint32_t rgba;bool ring;};struct Grid{int w,h;std::vector<uint8_t> flags;int index(int x,int y)const{return y*w+x;}};struct Out{int width,height;std::vector<uint32_t> base;};
struct Ras{std::vector<uint32_t>& base;bool rectangle;};
}
void old_map(const MapArgs& A,std::vector<uint32_t>& B,std::vector<uint32_t>& pixels){using namespace nemi;using namespace nemi::mm;
 nemi::view::MapProjection bounds;bounds.set(A.b[0],A.b[1],A.b[2],A.b[3]);Grid grid{A.cw,A.ch,*A.cells};Out out{A.w,A.h,{}};int iw=A.iw,ih=A.ih;auto&image=*A.img;bool painted=iw>0;
 out.base.assign(size_t(A.w)*A.h,0);
    for (int y = 0; y < out.height; ++y)
        for (int x = 0; x < out.width; ++x) {
            const auto p = bounds.point(float(x) / out.width, float(y) / out.height);
            const int cx = std::clamp(int(p.x), 0, grid.w - 1), cy = std::clamp(int(p.z), 0, grid.h - 1);
            const uint8_t f = grid.flags[size_t(grid.index(cx, cy))];
            uint32_t c = rgba(60, 92, 50);
            if (!(f & kCellGround) && (f & kCellWater)) c = rgba(50, 100, 150);
            else if (!(f & kCellGround)) c = rgba(110, 106, 100);
            if (painted) {
                const size_t sx = std::min(size_t(iw - 1), size_t(std::max(0.0f, p.x) / float(grid.w) * float(iw)));
                const size_t sy = std::min(size_t(ih - 1), size_t(std::max(0.0f, p.z) / float(grid.h) * float(ih)));
                const uint8_t* pixel = image.data() + 4 * (sy * size_t(iw) + sx);
                auto blend = [&](int channel) {
                    const int terrain = int((c >> (channel * 8)) & 255u);
                    return (pixel[channel] * pixel[3] + terrain * (255 - pixel[3]) + 127) / 255;
                };
                c = rgba(blend(0), blend(1), blend(2));
            }
            out.base[size_t(y) * size_t(out.width) + size_t(x)] = c;
        }

 B=out.base; Ras raster{B,A.rect}; const std::vector<uint8_t>* vision=A.seen; const int w=A.w,h=A.h; pixels.resize(B.size());
    const float scaleX = float(w) / bounds.width(), scaleZ = float(h) / bounds.height();
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const size_t i = size_t(y) * size_t(w) + size_t(x);
            uint32_t c = raster.base[i];
            if (vision && vision->size() == grid.flags.size()) {
                const auto p = bounds.point(float(x) / w, float(y) / h);
                const int cx = std::clamp(int(p.x), 0, grid.w - 1), cy = std::clamp(int(p.z), 0, grid.h - 1);
                const uint8_t v = (*vision)[size_t(grid.index(cx, cy))];
                if (v == 0) c = rgba(12, 14, 18);
                else if (v == 1) c = darken(c, 3, 5);
            }
            pixels[i] = c;
        }
    auto fill = [&](float wx, float wz, float r, uint32_t c) {
        if (!bounds.intersects(wx, wz, r)) return;
        wx -= bounds.left; wz -= bounds.top;
        auto span = [&](float lo, float hi, float scale, int n, int& a, int& b) {
            a = int(std::floor(lo * scale));
            b = std::max(a, int(std::ceil(hi * scale)) - 1);
            a = std::clamp(a, 0, n - 1); b = std::clamp(b, 0, n - 1);
        };
        int x0, x1, y0, y1;
        span(wx - r, wx + r, scaleX, w, x0, x1);
        span(wz - r, wz + r, scaleZ, h, y0, y1);
        for (int y = y0; y <= y1; ++y)
            for (int x = x0; x <= x1; ++x) pixels[size_t(y) * size_t(w) + size_t(x)] = c;
    };

 for(size_t i=0;i<A.dc.size();++i)fill(A.dots[i*3],A.dots[i*3+1],A.dots[i*3+2],A.dc[i]);
 std::vector<Mark> M;for(size_t i=0;i<A.mc.size();++i)M.push_back({A.marks[i*3],A.marks[i*3+1],A.marks[i*3+2],A.mc[i],A.rings[i]!=0});auto*marks=&M;
 render::float3 Q[4];for(int i=0;i<4;++i)Q[i]={A.quad[i*2],0,A.quad[i*2+1]};const render::float3(*viewQuad)[4]=&Q;
    if (marks) // overlays with style.space "minimap" (pings, alerts): rings / discs blended over the image
        for (auto& m : *marks) {
            const float a = float(m.rgba >> 24) / 255.0f;
            const float cx = (m.x - bounds.left) * scaleX, cy = (m.z - bounds.top) * scaleZ;
            const float rx = std::max(1.0f, m.radius * scaleX), rz = std::max(1.0f, m.radius * scaleZ);
            const int x0 = std::max(0, int(cx - rx - 1)), x1 = std::min(w - 1, int(cx + rx + 1));
            const int y0 = std::max(0, int(cy - rz - 1)), y1 = std::min(h - 1, int(cy + rz + 1));
            for (int y = y0; y <= y1; ++y)
                for (int x = x0; x <= x1; ++x) {
                    const float d = std::hypot((x + 0.5f - cx) / rx, (y + 0.5f - cy) / rz);
                    if (m.ring ? std::abs(d - 1.0f) > 0.75f / std::min(rx, rz) : d > 1.0f) continue;
                    uint32_t& px = pixels[size_t(y) * size_t(w) + size_t(x)];
                    auto mix = [&](int s) { return int(float((px >> s) & 255u) * (1 - a) + float((m.rgba >> s) & 255u) * a); };
                    px = rgba(mix(0), mix(8), mix(16));
                }
        }
    if (viewQuad) { // camera footprint in the same projection as pointer input
        const auto& q = *viewQuad;
        const auto rectangle = ::nemi::view::MapProjection::rectangularFrame(q);
        for (int k = 0; k < 4; ++k) {
            const render::float3 a = raster.rectangle ? rectangle[size_t(k)] : q[k];
            const render::float3 b = raster.rectangle ? rectangle[size_t((k + 1) % 4)] : q[(k + 1) % 4];
            const int steps = int(std::max(std::abs(b.x - a.x) * scaleX, std::abs(b.z - a.z) * scaleZ)) + 1;
            for (int s = 0; s <= steps; ++s) {
                const float t = float(s) / float(steps);
                const int x = int(std::floor((a.x - bounds.left + (b.x - a.x) * t) * scaleX));
                const int y = int(std::floor((a.z - bounds.top + (b.z - a.z) * t) * scaleZ));
                // The HUD can downsample this raster (desktop 190dp, touch 150dp). A one-texel edge can
                // disappear under nearest sampling: cover two texels for every camera footprint.
                for (int dy = 0; dy < 2; ++dy) for (int dx = 0; dx < 2; ++dx)
                    if (x + dx >= 0 && y + dy >= 0 && x + dx < w && y + dy < h)
                        pixels[size_t(y + dy) * size_t(w) + size_t(x + dx)] = rgba(255, 255, 255);
            }
        }
    }
}



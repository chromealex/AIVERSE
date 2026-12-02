#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace aiverse::render::hybrid {
struct DepthRange { float nearDepth, farDepth; };
struct DepthLevel {
    uint32_t width{}, height{};
    std::vector<DepthRange> cells;
};
class DepthPyramid {
    std::vector<DepthLevel> levels_;
public:
    // Normalize both depth conventions to increasing distance in device depth.
    // This is not linear eye-space depth.
    void build(uint32_t w, uint32_t h, const std::vector<float>& depth, bool reversedZ) {
        if (!w || !h || w > 16384 || h > 16384 ||
            depth.size() != uint64_t(w)*h)
            throw std::invalid_argument("invalid depth extent");
        std::vector<DepthLevel> next;
        DepthLevel base{w,h,{}};
        base.cells.reserve(depth.size());
        for (float z : depth) {
            if (!std::isfinite(z) || z < 0 || z > 1)
                throw std::invalid_argument("invalid device depth");
            z = reversedZ ? 1.f-z : z;
            base.cells.push_back({z,z});
        }
        next.push_back(std::move(base));
        while (w > 1 || h > 1) {
            const auto& src = next.back();
            uint32_t nw=(w+1)/2, nh=(h+1)/2;
            DepthLevel dst{nw,nh,{}};
            dst.cells.reserve(uint64_t(nw)*nh);
            for (uint32_t y=0;y<nh;++y) for(uint32_t x=0;x<nw;++x) {
                DepthRange r{1.f,0.f};
                for(uint32_t dy=0;dy<2;++dy) for(uint32_t dx=0;dx<2;++dx) {
                    uint32_t sx=2*x+dx, sy=2*y+dy;
                    if(sx>=w || sy>=h) continue;
                    const auto& c=src.cells[uint64_t(sy)*w+sx];
                    r.nearDepth=std::min(r.nearDepth,c.nearDepth);
                    r.farDepth=std::max(r.farDepth,c.farDepth);
                }
                dst.cells.push_back(r);
            }
            next.push_back(std::move(dst)); w=nw; h=nh;
        }
        levels_.swap(next);
    }
    const std::vector<DepthLevel>& levels() const noexcept { return levels_; }
};
}

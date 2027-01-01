#pragma once
// Native nav::Source for procedural building walkable floor spans.
// A geometry-to-raster adapter, not another navmesh implementation.
// Stairs and lifts continue to use the explicit off-mesh circulation API.
#include "engine/buildings/BuildingNavMeshBridge.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::building {

struct BuildingNavSourceOptions {
    Real cell=Real::fromRatio(1,2);
    Real actorHeight=Real::fromRatio(9,5);
    Real stepHeight=Real::fromRatio(1,5);
    int32_t maxColumns=1024*1024;
    uint16_t floorArea=1;
};

// engine/fledge/building_ground.fdg; `S` is Fixed or FloatReal.
template<class S> std::vector<S> walkHeights(std::span<const S> building,std::span<const S> boxes,std::span<const int32_t> kinds,
                                             int32_t yaw,int32_t columns,std::span<int32_t> ends);
template<class S> std::vector<uint8_t> walkPasses(std::span<const S> building,std::span<const S> boxes,std::span<const int32_t> kinds,int32_t yaw,
                                                 int32_t columns,std::span<const S> heights,std::span<const int32_t> ends,std::span<int32_t> starts);

class BuildingNavSource final {
public:
    bool initialize(const BuildingStructureGraph& graph,
                    float width,float depth,Vec3 origin,uint32_t yaw,
                    BuildingNavSourceOptions options={},
                    std::string* error=nullptr) {
        auto fail=[&](const char* why) {
            if(error)*error=why;
            return false;
        };
        if(!graph||yaw>3||!std::isfinite(width)||!std::isfinite(depth)||
           width<=0||depth<=0||options.cell <= Real{}||
           options.actorHeight <= Real{}||options.stepHeight < Real{}||
           options.maxColumns<=0||options.floorArea==0)
            return fail("Invalid building source graph, transform or options");
        const auto fixed=[](float value) {
            return Real::fromRatio(int64_t(std::llround(double(value)*1000)),1000);
        };
        const Real w=fixed(width),d=fixed(depth);
        const Real extentX=(yaw%2)?d:w,extentZ=(yaw%2)?w:d;
        const int64_t nx=(q16(extentX)+q16(options.cell)-1)/q16(options.cell);
        const int64_t nz=(q16(extentZ)+q16(options.cell)-1)/q16(options.cell);
        if(nx<=0||nz<=0||nx>INT32_MAX||nz>INT32_MAX||
           nx*nz>options.maxColumns)return fail("Building nav raster budget exceeded");
        // Everything is made first: a failed initialization must not publish
        // a partially initialized Source to the existing nav::Mesh.
        BuildingNavSource candidate;
        const std::array<Real,8> numbers={origin.x,origin.y,origin.z,options.cell,w,d,options.actorHeight,options.stepHeight};
        std::vector<Real> boxes;
        std::vector<int32_t> kinds;
        boxes.reserve(6*graph.solids.size());
        kinds.reserve(graph.solids.size());
        for(const auto& part:graph.solids) {
            if(!(part.x0<part.x1&&part.y0<part.y1&&part.z0<part.z1))
                return fail("Invalid building solid bounds");
            for(const float side:{part.x0,part.y0,part.z0,part.x1,part.y1,part.z1})boxes.push_back(fixed(side));
            // The lift is dynamic and stairs have explicit paths: one stands on floors only. Movable leaves and panels
            // are exclusively owned by the runtime aperture collider layer, never by the static nav source.
            kinds.push_back((part.part==BuildingGraphPart::Floor?1:0)|
                (part.part==BuildingGraphPart::DoorLeaf||part.part==BuildingGraphPart::RoofPanel||
                 part.part==BuildingGraphPart::ElevatorPlatform?0:2));
        }
        nav::Config cfg;
        cfg.width=static_cast<int32_t>(nx);
        cfg.depth=static_cast<int32_t>(nz);
        cfg.originX=origin.x;
        cfg.originZ=origin.z;
        cfg.cell=options.cell;
        cfg.flat=true; // floor layer heights remain explicit
        candidate.config_=cfg;candidate.options_=options;
        candidate.ends_.resize(size_t(nx*nz));
        candidate.starts_.resize(size_t(2*nx*nz));
        candidate.heights_=walkHeights<Real>(numbers,boxes,kinds,int32_t(yaw),cfg.width,candidate.ends_);
        candidate.passes_=walkPasses<Real>(numbers,boxes,kinds,int32_t(yaw),cfg.width,candidate.heights_,candidate.ends_,candidate.starts_);
        *this=std::move(candidate);
        if(error)error->clear();
        return true;
    }

    const nav::Config& config()const noexcept{return config_;}
    Real standingHeight()const noexcept{return options_.actorHeight;}
    void spans(int32_t x,int32_t z,std::vector<nav::Span>& out)const {
        if(!inside(x,z))return;
        for(const Real y:column(x,z))out.push_back({y,options_.floorArea});
    }
    bool link(int32_t x0,int32_t z0,uint32_t i,
              int32_t x1,int32_t z1,uint32_t j)const {
        if(!inside(x0,z0)||!inside(x1,z1)||
           (std::abs(x1-x0)+std::abs(z1-z0))!=1)return false;
        if(x1<x0||z1<z0){std::swap(x0,x1);std::swap(z0,z1);std::swap(i,j);}
        const size_t here=column(x0,z0).size(),there=column(x1,z1).size();
        const size_t start=size_t(starts_[2*(size_t(z0)*size_t(config_.width)+size_t(x0))+(z1>z0?1:0)]);
        return i<here&&j<there&&passes_[start+i*there+j]!=0;
    }
private:
    bool inside(int32_t x,int32_t z)const noexcept{
        return x>=0&&z>=0&&x<config_.width&&z<config_.depth;
    }
    std::span<const Real> column(int32_t x,int32_t z)const {
        const size_t at=size_t(z)*size_t(config_.width)+size_t(x),first=at?size_t(ends_[at-1]):0;
        return {heights_.data()+first,size_t(ends_[at])-first};
    }
    nav::Config config_{};
    BuildingNavSourceOptions options_{};
    std::vector<Real> heights_;     // where one can stand, column after column
    std::vector<int32_t> ends_;     // of the heights of each column
    std::vector<uint8_t> passes_;   // for each pair of neighbouring columns: each height here with each height there
    std::vector<int32_t> starts_;   // of the pairs of each column, with the next in the row and in the next row
};

} // namespace nemi::building

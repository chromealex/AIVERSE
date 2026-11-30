// Whole-cell masked coverage over immutable clipmap blocks. Blocks crossing
// a tile boundary are not clipped or guessed: keep the original tile unless
// complete non-overlapping triangle area and all exposed seams are certified.
#pragma once
#include "engine/render/GeometryClipmapBlocks.h"
#include "engine/render/GeometryClipmapCoverage.h"
#include "engine/render/GeometryClipmapSeamTransition.h"
#include <deque>
#include <limits>

namespace aiverse::render {
struct GeometryClipmapMaskedSettings {
    GeometryClipmapRouteSettings route{};
    uint32_t maxBlocks=16384; // cap planner work across all levels
    GeometryClipmapTransitionSettings transition{};
};
struct GeometryClipmapMaskedPlan {
    GeometryClipmapHeightWindow window{};
    uint64_t coverageVersion=0;
    int64_t tileSpanCm=0;
    GeometryClipmapRouteReason reason=GeometryClipmapRouteReason::Disabled;
    std::vector<GeometryClipmapTileKey> suppressed;
    std::vector<GeometryClipmapBlockDraw> blocks;
    GeometryClipmapTransitionMesh transition;
    float morphCells=0.f;
    uint64_t transitionBlocks=0;
    uint64_t fallbackTriangles=0,fallbackDrawCalls=0,clipmapTriangles=0,clipmapDrawCalls=0;
    bool selected()const noexcept{return reason==GeometryClipmapRouteReason::Selected;}
};

namespace clipmap_mask_detail {
using Profile=std::vector<GeometryClipmapBoundaryPoint>;
using Segment=std::pair<int64_t,int64_t>;
using Profiles=std::array<Profile,4>;
struct Candidate {
    std::vector<GeometryClipmapBlockDraw> blocks;
    Profiles profiles;
    clipmap_transition_detail::Edges corrections{};
    uint64_t area2=0;
    bool selected=false;
};

inline bool equalProfiles(std::span<const GeometryClipmapBoundaryPoint> a,
                          std::span<const GeometryClipmapBoundaryPoint> b,
                          int64_t lo,int64_t hi) {
    using namespace clipmap_coverage_detail;
    if(lo>=hi||hi-lo>409600||!validProfile(a,lo,hi)||!validProfile(b,lo,hi))return false;
    auto knotsMatch=[](auto knots,auto curve) {
        size_t j=1;
        for(const auto& k:knots) {
            while(j<curve.size()&&curve[j].alongCm<k.alongCm)++j;
            if(j==curve.size())return false;
            const auto& u=curve[j-1];const auto& v=curve[j];
            if(interpNumerator(u.heightCm,v.heightCm,u.alongCm,v.alongCm,k.alongCm)!=
               int64_t(k.heightCm)*(v.alongCm-u.alongCm))return false;
        }
        return true;
    };
    return knotsMatch(a,b)&&knotsMatch(b,a);
}

template<class Sample>
bool makeProfiles(Candidate& c,GeometryClipmapTileKey key,int64_t span,
                  const GeometryClipmapPlan& p,const GeometryClipmapBlockTemplates& mesh,
                  Sample& sample) {
    const int64_t x0=int64_t(key.x)*span,z0=int64_t(key.z)*span,x1=x0+span,z1=z0+span;
    std::array<std::vector<Segment>,4> edges;
    for(const auto& d:c.blocks) {
        const auto& l=p.levels[d.level];
        const auto& b=mesh.blocks(l.topology)[d.block];
        const int64_t bx0=l.originXcm+b.minX*l.spacingCm,bx1=l.originXcm+b.maxX*l.spacingCm;
        const int64_t bz0=l.originZcm+b.minZ*l.spacingCm,bz1=l.originZcm+b.maxZ*l.spacingCm;
        if(bx0>x0&&bx1<x1&&bz0>z0&&bz1<z1)continue;
        const auto idx=mesh.indices(l.topology).subspan(b.firstIndex,b.indexCount);
        for(size_t k=0;k<idx.size();k+=3)for(size_t e=0;e<3;++e) {
            const auto a=mesh.vertex(idx[k+e]),v=mesh.vertex(idx[k+(e+1)%3]);
            const int64_t ax=l.originXcm+a.x*l.spacingCm,az=l.originZcm+a.z*l.spacingCm;
            const int64_t vx=l.originXcm+v.x*l.spacingCm,vz=l.originZcm+v.z*l.spacingCm;
            const auto add=[&](size_t side,int64_t u,int64_t w){
                if(u!=w)edges[side].emplace_back(std::min(u,w),std::max(u,w));
            };
            if(ax==vx&&ax==x0)add(0,az,vz);
            if(ax==vx&&ax==x1)add(1,az,vz);
            if(az==vz&&az==z0)add(2,ax,vx);
            if(az==vz&&az==z1)add(3,ax,vx);
        }
    }
    for(size_t side=0;side<4;++side) {
        auto& segments=edges[side];
        std::sort(segments.begin(),segments.end());
        const int64_t lo=side<2?z0:x0,hi=lo+span;
        if(segments.empty()||segments.size()>1024)return false;
        int64_t cursor=lo;
        auto& profile=c.profiles[side];
        profile.clear();profile.reserve(segments.size()+1);
        const auto append=[&](int64_t along){
            const int64_t h=side<2?sample(side==0?x0:x1,along):
                                   sample(along,side==2?z0:z1);
            if(!clipmap_coverage_detail::validHeight(h))return false;
            profile.push_back({along,int32_t(h)});return true;
        };
        if(!append(cursor))return false;
        for(const auto& seg:segments) {
            if(seg.first!=cursor||seg.second<=cursor||seg.second>hi)return false;
            cursor=seg.second;if(!append(cursor))return false;
        }
        if(cursor!=hi)return false;
    }
    return true;
}
inline bool cornerMatches(const Candidate& c,const GeometryClipmapCoverageTile& t,
                          GeometryClipmapTileKey key,int dx,int dz,int64_t span) {
    const auto& own=c.profiles[dx<0?0:1];
    const auto edge=t.edges[dx<0?1:0];
    const int64_t lo=int64_t(key.z+dz)*span,hi=lo+span;
    if(!clipmap_coverage_detail::validProfile(edge,lo,hi))return false;
    return (dz<0?own.front().heightCm:own.back().heightCm)==
           (dz<0?edge.back().heightCm:edge.front().heightCm);
}

// Replace the complete affected block, including its non-edge triangles.
// Unchanged edges keep the same morphed vertex positions as the GPU lattice.
// Only original exterior triangle edges may gain knots; area is preserved.
template<class Sample>
bool emitTransitionBlock(GeometryClipmapTransitionMesh& out,const Candidate& candidate,
        GeometryClipmapTileKey key,int64_t span,const GeometryClipmapPlan& p,
        const GeometryClipmapBlockTemplates& mesh,const GeometryClipmapBlockDraw& draw,
        const GeometryClipmapTransitionSettings& settings,Sample& sample) {
    using namespace clipmap_transition_detail;
    const auto& l=p.levels[draw.level];
    const auto& block=mesh.blocks(l.topology)[draw.block];
    const int64_t x0=int64_t(key.x)*span,z0=int64_t(key.z)*span,x1=x0+span,z1=z0+span;
    auto edgeOf=[&](GeometryClipmapSeamPoint a,GeometryClipmapSeamPoint b,size_t side) {
        return side==0?a.x==x0&&b.x==x0:side==1?a.x==x1&&b.x==x1:
               side==2?a.z==z0&&b.z==z0:a.z==z1&&b.z==z1;
    };
    auto vertex=[&](GeometryClipmapVertex v) {
        GeometryClipmapSeamPoint point{l.originXcm+v.x*l.spacingCm,l.originZcm+v.z*l.spacingCm,
            maskedVertexHeight(p,draw.level,v,span,settings.morphCells,sample)};
        for(size_t side=0;side<4;++side) {
            const auto target=candidate.corrections[side];
            if(target.empty()||!edgeOf(point,point,side))continue;
            const auto h=profileHeightCm(target,side<2?point.z:point.x);
            if(!h)throw std::logic_error("GeometryClipmap correction outside profile");
            point.heightMetres=float(*h)*0.01f;
        }
        return point;
    };
    const auto indices=mesh.indices(l.topology).subspan(block.firstIndex,block.indexCount);
    std::vector<std::array<GeometryClipmapSeamPoint,3>> split;
    for(size_t k=0;k<indices.size();k+=3) {
        const std::array<GeometryClipmapSeamPoint,3> original{
            vertex(mesh.vertex(indices[k])),vertex(mesh.vertex(indices[k+1])),
            vertex(mesh.vertex(indices[k+2]))};
        std::array<std::vector<GeometryClipmapSeamPoint>,3> inserted;
        for(size_t e=0;e<3;++e) {
            const auto& a=original[e];const auto& b=original[(e+1)%3];
            for(size_t side=0;side<4;++side) {
                const auto target=candidate.corrections[side];
                if(target.empty()||!edgeOf(a,b,side))continue;
                const int64_t u=side<2?a.z:a.x,v=side<2?b.z:b.x;
                const int64_t lo=std::min(u,v),hi=std::max(u,v);
                for(const auto& knot:target)if(knot.alongCm>lo&&knot.alongCm<hi)
                    inserted[e].push_back({side<2?a.x:knot.alongCm,
                         side<2?knot.alongCm:a.z,heightMetres(knot.heightCm)});
                if(u>v)std::reverse(inserted[e].begin(),inserted[e].end());
                break; // a nonzero edge cannot lie on two tile sides
            }
        }
        const size_t used=out.indices.size()/3;
        if(used>=settings.maxTransitionTriangles||
           !splitTriangle(original,inserted,split,settings.maxTransitionTriangles-used))
            return false;
        int64_t area=0;
        for(const auto& t:split) {
            area+=area2(t[0],t[1],t[2]);
            for(const auto& v:t) {
                out.indices.push_back(uint32_t(out.vertices.size()));
                out.vertices.push_back(geometryClipmapTransitionVertex(v));
            }
        }
        if(area!=area2(original[0],original[1],original[2]))
            throw std::logic_error("GeometryClipmap transition area mismatch");
    }
    return true;
}
inline bool touchesCorrection(const Candidate& c,GeometryClipmapTileKey key,int64_t span,
        const GeometryClipmapLevel& l,const GeometryClipmapBlock& b) {
    const int64_t x0=int64_t(key.x)*span,z0=int64_t(key.z)*span;
    return (!c.corrections[0].empty()&&l.originXcm+b.minX*l.spacingCm==x0)||
           (!c.corrections[1].empty()&&l.originXcm+b.maxX*l.spacingCm==x0+span)||
           (!c.corrections[2].empty()&&l.originZcm+b.minZ*l.spacingCm==z0)||
           (!c.corrections[3].empty()&&l.originZcm+b.maxZ*l.spacingCm==z0+span);
}
} // namespace clipmap_mask_detail

// Optional masked spatial morph is pinned at every tile boundary; transition
// replacements use the identical morph reference for their interior vertices.
template<class Sample>
GeometryClipmapMaskedPlan planGeometryClipmapMaskedCoverage(
        const GeometryClipmapBlockTemplates& mesh,
        const GeometryClipmapHeightWindow& window,GeometryClipmapHeightStamp current,
        uint64_t coverageVersion,int64_t tileSpanCm,
        std::span<const GeometryClipmapCoverageTile> roster,Sample&& sample,
        GeometryClipmapMaskedSettings settings={}) {
    using namespace clipmap_mask_detail;
    using namespace clipmap_coverage_detail;
    GeometryClipmapMaskedPlan out;
    out.window=window;out.coverageVersion=coverageVersion;out.tileSpanCm=tileSpanCm;
    const auto reject=[&](GeometryClipmapRouteReason reason){
        out.reason=reason;out.blocks.clear();out.suppressed.clear();out.transition={};out.transitionBlocks=0;return out;
    };
    const auto& s=settings.route;
    if(s.mode==GeometryClipmapRouteMode::Disabled)return out;
    if((s.mode!=GeometryClipmapRouteMode::Auto&&s.mode!=GeometryClipmapRouteMode::PreferClipmap)||
       !s.maxTiles||s.maxTiles>65536||!settings.maxBlocks||settings.maxBlocks>262144||
       !s.maxTrianglePermille||s.maxTrianglePermille>4000||
       !s.maxDrawPermille||s.maxDrawPermille>4000||tileSpanCm<1||tileSpanCm>409600)
        throw std::invalid_argument("GeometryClipmap masked settings");
    if(!coverageVersion||roster.empty())return reject(GeometryClipmapRouteReason::NoCompleteRoster);
    if(roster.size()>65536)return reject(GeometryClipmapRouteReason::TooManyTiles);
    if(!current.epoch||current!=window.stamp)return reject(GeometryClipmapRouteReason::StaleHeight);
    const auto& p=window.plan;
    validateGeometryClipmapHeightPlan(p,kGeometryClipmapLimitCm);
    auto tr=settings.transition;
    if(!std::isfinite(tr.morphCells)||tr.morphCells<0||tr.morphCells>float(p.quarterCells-1)||
       tr.maxHeightDeltaCm<0||tr.maxHeightDeltaCm>100000||!tr.maxTransitionTriangles||
       tr.maxTransitionTriangles>262144)throw std::invalid_argument("GeometryClipmap transition settings");
    out.morphCells=tr.morphCells;
    if(mesh.quarterCells()!=p.quarterCells)throw std::invalid_argument("GeometryClipmap masked templates mismatch");
    const std::array<float,16> identity{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
    size_t work=0;
    for(uint32_t i=0;i<p.count;++i) {
        (void)makeGeometryClipmapDrawUniforms(p,i,identity,{},0);
        const auto count=mesh.blocks(p.levels[i].topology).size();
        if(count>settings.maxBlocks-work)return reject(GeometryClipmapRouteReason::TooManyTiles);
        work+=count;
    }
    std::map<GeometryClipmapTileKey,const GeometryClipmapCoverageTile*> lookup;
    for(const auto& t:roster)
        if(!lookup.emplace(t.key,&t).second)throw std::invalid_argument("GeometryClipmap duplicate masked tile");
    std::map<GeometryClipmapTileKey,Candidate> candidates;
    for(uint32_t i=0;i<p.count;++i) {
        const auto& l=p.levels[i];const auto blocks=mesh.blocks(l.topology);
        for(uint32_t j=0;j<blocks.size();++j) {
            const auto& b=blocks[j];
            const int64_t x0=l.originXcm+b.minX*l.spacingCm,x1=l.originXcm+b.maxX*l.spacingCm;
            const int64_t z0=l.originZcm+b.minZ*l.spacingCm,z1=l.originZcm+b.maxZ*l.spacingCm;
            const int64_t tx=geometryClipmapFloorDiv(x0,tileSpanCm),tz=geometryClipmapFloorDiv(z0,tileSpanCm);
            if(geometryClipmapFloorDiv(x1-1,tileSpanCm)!=tx||
               geometryClipmapFloorDiv(z1-1,tileSpanCm)!=tz)continue;
            // Keep collar neighbor arithmetic inside the validated extent.
            if(tx*tileSpanCm< -kGeometryClipmapLimitCm+tileSpanCm||
               tz*tileSpanCm< -kGeometryClipmapLimitCm+tileSpanCm||
               (tx+1)*tileSpanCm>kGeometryClipmapLimitCm-tileSpanCm||
               (tz+1)*tileSpanCm>kGeometryClipmapLimitCm-tileSpanCm)continue;
            const GeometryClipmapTileKey key{int32_t(tx),int32_t(tz)};
            const auto found=lookup.find(key);
            if(found==lookup.end())continue;
            const auto& t=*found->second;
            if(t.kind!=GeometryClipmapSurfaceKind::Heightfield||!knownCurrent(t,current)||
               !t.triangles||!t.drawCalls)continue;
            auto [it,inserted]=candidates.try_emplace(key);
            if(inserted&&candidates.size()>s.maxTiles)return reject(GeometryClipmapRouteReason::TooManyTiles);
            auto& c=it->second;
            // These blocks lie wholly in a single tile (<=409600 cm).
            c.area2+=uint64_t(b.area2)*uint64_t(l.spacingCm)*uint64_t(l.spacingCm);
            c.blocks.push_back({i,j,0,0});
        }
    }
    const uint64_t wantedArea=2*uint64_t(tileSpanCm)*uint64_t(tileSpanCm);
    for(auto& [key,c]:candidates)
        c.selected=c.area2==wantedArea&&makeProfiles(c,key,tileSpanCm,p,mesh,sample);
    // Monotonic elimination: when a candidate is removed, neighbors must
    // match its original fallback rather than assuming it is still clipmap.
    std::deque<GeometryClipmapTileKey> queue;
    for(const auto& [key,c]:candidates)if(c.selected)queue.push_back(key);
    constexpr std::array<std::pair<int,int>,8> neighbours{{
        {-1,0},{1,0},{0,-1},{0,1},{-1,-1},{-1,1},{1,-1},{1,1}}};
    while(!queue.empty()) {
        const auto key=queue.front();queue.pop_front();
        auto& c=candidates.at(key);if(!c.selected)continue;
        bool valid=true;c.corrections={};
        for(size_t i=0;i<neighbours.size()&&valid;++i) {
            const auto [dx,dz]=neighbours[i];
            const GeometryClipmapTileKey neighbor{key.x+dx,key.z+dz};
            const auto candidate=candidates.find(neighbor);
            if(candidate!=candidates.end()&&candidate->second.selected)continue;
            const auto fallback=lookup.find(neighbor);
            if(fallback==lookup.end()||!knownCurrent(*fallback->second,current)){valid=false;break;}
            const auto& t=*fallback->second;
            if(t.kind==GeometryClipmapSurfaceKind::Empty)continue;
            if(i<4) {
                const int64_t lo=int64_t(i<2?key.z:key.x)*tileSpanCm;
                valid=equalProfiles(c.profiles[i],t.edges[i^1],lo,lo+tileSpanCm);
                if(!valid&&tr.enabled&&clipmap_transition_detail::compatibleCorrection(
                        c.profiles[i],t.edges[i^1],lo,lo+tileSpanCm,tr.maxHeightDeltaCm)) {
                    c.corrections[i]=t.edges[i^1];valid=true;
                }
            }else valid=cornerMatches(c,t,key,dx,dz,tileSpanCm);
        }
        if(!valid) {
            c.selected=false;
            for(const auto& [dx,dz]:neighbours) {
                const GeometryClipmapTileKey n{key.x+dx,key.z+dz};
                const auto it=candidates.find(n);
                if(it!=candidates.end()&&it->second.selected)queue.push_back(n);
            }
        }
    }
    // Transition vertices are currently evaluated on the CPU. Keep their
    // adjoining lattice vertices at the exact atlas height, rather than
    // relying on bit-identical CPU/GPU floating point morph arithmetic.
    // The pinned spatial morph remains available for compatible masks.
    for(const auto& [key,c]:candidates) {
        (void)key;
        if(c.selected&&std::any_of(c.corrections.begin(),c.corrections.end(),
                                  [](auto profile){return !profile.empty();})) {
            tr.morphCells=0.f;break;
        }
    }
    out.morphCells=tr.morphCells;
    // Cache canonical vertex heights; morphed bounds include rounding margin.
    const size_t vertexCount=size_t(4*p.quarterCells+1)*(4*p.quarterCells+1);
    struct LevelHeights {std::vector<int32_t> values;std::vector<float> morphed;std::vector<uint8_t> valid;};
    std::array<LevelHeights,kGeometryClipmapMaxLevels> heights;
    for(auto& [key,c]:candidates)if(c.selected) {
        const auto& t=*lookup.at(key);
        out.suppressed.push_back(key);out.fallbackTriangles+=t.triangles;out.fallbackDrawCalls+=t.drawCalls;
        for(auto d:c.blocks) {
            const auto& l=p.levels[d.level];const auto& b=mesh.blocks(l.topology)[d.block];
            if(touchesCorrection(c,key,tileSpanCm,l,b)) {
                if(!emitTransitionBlock(out.transition,c,key,tileSpanCm,p,mesh,d,tr,sample))
                    return reject(GeometryClipmapRouteReason::Cost);
                ++out.transitionBlocks;continue;
            }
            auto& cache=heights[d.level];
            if(cache.values.empty()){cache.values.resize(vertexCount);cache.morphed.resize(vertexCount);cache.valid.resize(vertexCount);}
            d.minHeightCm=std::numeric_limits<int32_t>::max();d.maxHeightCm=std::numeric_limits<int32_t>::min();
            for(auto idx:mesh.indices(l.topology).subspan(b.firstIndex,b.indexCount)) {
                if(!cache.valid[idx]) {
                    const auto v=mesh.vertex(idx);
                    const int64_t h=sample(l.originXcm+v.x*l.spacingCm,l.originZcm+v.z*l.spacingCm);
                    if(!validHeight(h))return reject(GeometryClipmapRouteReason::BoundaryMismatch);
                    cache.values[idx]=int32_t(h);
                    cache.morphed[idx]=clipmap_transition_detail::maskedVertexHeight(p,d.level,v,tileSpanCm,tr.morphCells,sample);
                    cache.valid[idx]=1;
                }
                d.minHeightCm=std::min(d.minHeightCm,cache.values[idx]);
                d.maxHeightCm=std::max(d.maxHeightCm,cache.values[idx]);
                if(tr.morphCells>0) {
                    const double h=double(cache.morphed[idx])*100.0;
                    d.minHeightCm=std::min(d.minHeightCm,int32_t(std::max(-1000000.0,std::floor(h)-2.0)));
                    d.maxHeightCm=std::max(d.maxHeightCm,int32_t(std::min(1000000.0,std::ceil(h)+2.0)));
                }
            }
            out.blocks.push_back(d);out.clipmapTriangles+=b.indexCount/3;
        }
    }
    if(out.blocks.empty()&&out.transition.empty())return reject(GeometryClipmapRouteReason::BoundaryMismatch);
    std::sort(out.blocks.begin(),out.blocks.end(),[](const auto& a,const auto& b){
        return std::pair{a.level,a.block}<std::pair{b.level,b.block};
    });
    // One draw per contiguous range. GPU frustum trimming only trims the
    // first/last invisible blocks in that range, never increases draw count.
    uint32_t prevLevel=UINT32_MAX,prevBlock=UINT32_MAX;
    for(const auto& b:out.blocks) {
        if(b.level!=prevLevel||b.block!=prevBlock+1)++out.clipmapDrawCalls;
        prevLevel=b.level;prevBlock=b.block;
    }
    if(!out.transition.empty()){out.clipmapTriangles+=out.transition.indices.size()/3;++out.clipmapDrawCalls;}
    if(s.mode==GeometryClipmapRouteMode::Auto&&
       (out.clipmapTriangles*1000>out.fallbackTriangles*s.maxTrianglePermille||
        out.clipmapDrawCalls*1000>out.fallbackDrawCalls*s.maxDrawPermille))
        return reject(GeometryClipmapRouteReason::Cost);
    out.reason=GeometryClipmapRouteReason::Selected;return out;
}
} // namespace aiverse::render

// CPU reference only: filtered cutout visibility without texel tessellation.
// Explicit alpha mip bytes/LOD are caller inputs, NOT proof of raster sampling.
// Never publish this BVH as ordinary alpha-blind GPU geometry.
#pragma once
#include "engine/render/GiGpuBvh.h"
#include "engine/render/GiCpuAlphaImage.h"
#include "engine/render/MacroRayGrainVisibility.h"
#include "engine/render/MacroRayReliefVisibility.h"
#include <memory>
#include <span>
#include <optional>
#include <utility>

namespace aiverse::render {
// One sidecar per original triangle. UVs must already include the actual
// submitted material transform. An opaque triangle has no image index.
struct GiCpuAlphaTriangle {
    static constexpr uint32_t Opaque=UINT32_MAX;
    static constexpr uint32_t Grain=UINT32_MAX-1u; // opaque analytical grain, UV is metric
    static constexpr uint32_t Relief=UINT32_MAX-2u; // continuous/composite, UV is normalized
    uint32_t image=Opaque;
    std::array<float2,3> uv{};
    std::array<float,3> vertexAlpha{1,1,1};
    float baseAlpha=1.f,cutoff=.5f;
    macro::RayGrainProfile grain{};
    uint32_t reliefSource=UINT32_MAX; // index into immutable CPU-only relief sources
};
class GiCpuAlphaVisibility {
public:
    static constexpr size_t kMaxImages=256;
    static constexpr size_t kMaxGrainTriangles=8192; // shared analytical/relief triangle cap
    static constexpr size_t kMaxReliefSources=128;
    static constexpr size_t kMaxReliefBytes=32u*1024u*1024u;
    static constexpr size_t kMaxAlphaBytes=64u*1024u*1024u;
    static constexpr uint32_t kMaxDimension=4096;
    // Complete immutable reference snapshot; invalid input returns no
    // candidate. The same image index may be shared by any triangle.
    static std::optional<GiCpuAlphaVisibility> build(
            std::vector<GiGpuBvhTri> triangles,
            std::vector<GiCpuAlphaTriangle> coverage,
            std::vector<GiCpuAlphaImage> images,
            std::vector<macro::RayReliefSource> reliefSources={}) {
        if(images.size()>kMaxImages)return {};
        std::vector<std::shared_ptr<const GiCpuAlphaImage>> shared;
        shared.reserve(images.size());
        for(auto& image:images)shared.push_back(std::make_shared<const GiCpuAlphaImage>(std::move(image)));
        return buildShared(std::move(triangles),std::move(coverage),std::move(shared),std::move(reliefSources));
    }
    // Retained source generations can be shared without copying alpha bytes.
    // The caller must guarantee immutable backing storage.
    static std::optional<GiCpuAlphaVisibility> buildShared(
            std::vector<GiGpuBvhTri> triangles,
            std::vector<GiCpuAlphaTriangle> coverage,
            std::vector<std::shared_ptr<const GiCpuAlphaImage>> images,
            std::vector<macro::RayReliefSource> reliefSources={}) {
        if(triangles.size()>GiGpuBvh::kMaxPagedTriangles||
           coverage.size()!=triangles.size()||images.size()>kMaxImages||
           reliefSources.size()>kMaxReliefSources)return {};
        const auto bytes=validateCoverage(coverage,images,reliefSources);
        if(!bytes)return {};
        size_t reliefBytes=0;
        for(const auto& source:reliefSources){
            if(!macro::validRayReliefSource(source))return {};
            // Charge actual immutable tile payload, even when a caller
            // supplies the same tile under two material source indices.
            const size_t size=source.tile->heights.size()*(sizeof(float)+sizeof(float3));
            if(size>kMaxReliefBytes-reliefBytes||size>kMaxAlphaBytes-*bytes-reliefBytes)return {};
            reliefBytes+=size;
        }
        float padding=0.f,reliefPadding=0.f;
        size_t grainCount=0,reliefCount=0;
        for(size_t i=0;i<triangles.size();++i){
            const auto& t=triangles[i];
            const auto& cov=coverage[i];
            if(cov.image==GiCpuAlphaTriangle::Grain){
                if(!macro::rayGrainChartValid(t,cov.uv,cov.grain))return {};
                padding=std::max(padding,macro::rayGrainPadding(cov.grain));
                ++grainCount;
            }else if(cov.image==GiCpuAlphaTriangle::Relief){
                const auto& source=reliefSources[cov.reliefSource];
                if(!macro::rayReliefChartValid(t,cov.uv,source))return {};
                reliefPadding=std::max(reliefPadding,macro::rayReliefPadding(source));
                ++reliefCount;
            }
            for(const auto& p:{t.a,t.b,t.c})
                if(!finite3({p.x,p.y,p.z})||std::abs(p.x)>50000000.f||
                   std::abs(p.y)>50000000.f||std::abs(p.z)>50000000.f)return {};
            if(!finite3({t.albedo.x,t.albedo.y,t.albedo.z}))return {};
        }
        GiCpuAlphaVisibility result;
        std::vector<uint32_t> order;
        result.bvh_=GiGpuBvh::fromPackedTrianglesWithSourceOrder(std::move(triangles),order);
        result.coverage_.reserve(order.size());
        for(uint32_t index:order)result.coverage_.push_back(coverage[index]);
        result.images_=std::move(images);
        result.alphaBytes_=*bytes;result.grainPadding_=padding;result.grainCount_=grainCount;
        result.reliefSources_=std::move(reliefSources);result.reliefBytes_=reliefBytes;
        result.reliefCount_=reliefCount;result.reliefPadding_=reliefPadding;
        return result;
    }
    size_t triangleCount()const noexcept{return coverage_.size();}
    size_t alphaBytes()const noexcept{return alphaBytes_;}
    size_t grainTriangleCount()const noexcept{return grainCount_;}
    float maxGrainRayPadding()const noexcept{return grainPadding_;}
    size_t reliefTriangleCount()const noexcept{return reliefCount_;}
    size_t reliefBytes()const noexcept{return reliefBytes_;}
    float maxRayPadding()const noexcept{return std::max(grainPadding_,reliefPadding_);}
    // Alpha reference keeps explicit caller LOD. Grain and relief use a bounded ray
    // cone (world radii at receiver/source), not screen derivatives.
    // Invalid rays return no result, not misleading clear visibility.
    std::optional<GiGpuBvh::RayHit> trace(float3 origin,float3 direction,
            float limit,float lod)const {
        return traceWithCone(origin,direction,limit,lod,{});
    }
    std::optional<GiGpuBvh::RayHit> traceWithCone(float3 origin,float3 direction,
            float limit,float lod,float2 cone)const {
        const float d2=dot(direction,direction);
        if(!finite3(origin)||!finite3(direction)||!std::isfinite(limit)||limit<=0.f||
           !std::isfinite(lod)||!std::isfinite(d2)||d2<=0.f||
           !std::isfinite(cone.x)||!std::isfinite(cone.y)||cone.x<0||cone.y<0||
           ((grainCount_||reliefCount_)&&std::abs(d2-1.f)>1e-3f))return {};
        return bvh_.traceAdjusted(origin,direction,limit,maxRayPadding(),
            [&](uint32_t index,float b,float c,float hit){
                const auto& cov=coverage_[index];
                if(cov.image==GiCpuAlphaTriangle::Opaque)return hit;
                if(cov.image==GiCpuAlphaTriangle::Grain)
                    return macro::rayGrainDistance(bvh_.triangles[index],cov.uv,cov.grain,direction,b,c,hit,limit,cone);
                if(cov.image==GiCpuAlphaTriangle::Relief)
                    return macro::rayReliefDistance(bvh_.triangles[index],cov.uv,reliefSources_[cov.reliefSource],
                        direction,b,c,hit,limit,cone);
                const double a=1.-double(b)-double(c);
                const double u=a*cov.uv[0].x+double(b)*cov.uv[1].x+double(c)*cov.uv[2].x;
                const double v=a*cov.uv[0].y+double(b)*cov.uv[1].y+double(c)*cov.uv[2].y;
                const double va=std::clamp(a*cov.vertexAlpha[0]+double(b)*cov.vertexAlpha[1]+
                                          double(c)*cov.vertexAlpha[2],0.,1.);
                return sample(*images_[cov.image],u,v,lod)*double(cov.baseAlpha)*va>=cov.cutoff?hit:limit;
            });
    }
private:
    friend class LumaGpuAlphaPacket;
    friend class LumaGpuReliefPacket;
    friend class LumaGpuTerrainReliefPacket;
    static std::optional<size_t> validateCoverage(std::span<const GiCpuAlphaTriangle> coverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
            std::span<const macro::RayReliefSource> reliefSources={}){
        if(coverage.size()>GiGpuBvh::kMaxPagedTriangles||images.size()>kMaxImages||
           reliefSources.size()>kMaxReliefSources)return {};
        size_t bytes=0;
        for(const auto& ptr:images){
            if(!ptr)return {};
            const auto& image=*ptr;
            if(image.filter!=GiCpuAlphaFilter::Nearest&&image.filter!=GiCpuAlphaFilter::Linear&&
               image.filter!=GiCpuAlphaFilter::Trilinear)return {};
            if(image.levels.empty()||image.levels.size()>13||
               (image.filter!=GiCpuAlphaFilter::Trilinear&&image.levels.size()!=1))return {};
            uint32_t w=image.levels[0].width,h=image.levels[0].height;
            if(!w||!h||w>kMaxDimension||h>kMaxDimension)return {};
            for(size_t i=0;i<image.levels.size();++i){
                const auto& level=image.levels[i];
                if(level.width!=w||level.height!=h||level.alpha.size()!=size_t(w)*h||
                   level.alpha.size()>kMaxAlphaBytes-bytes)return {};
                bytes+=level.alpha.size();
                if(i+1<image.levels.size()&&w==1&&h==1)return {};
                w=std::max(1u,w/2);h=std::max(1u,h/2);
            }
        }
        size_t grains=0;
        for(const auto& c:coverage){
            if(c.image==GiCpuAlphaTriangle::Relief){
                if(++grains>kMaxGrainTriangles||c.reliefSource>=reliefSources.size())return {};
                continue;
            }
            if(c.image==GiCpuAlphaTriangle::Opaque)continue;
            if(c.image==GiCpuAlphaTriangle::Grain){
                if(++grains>kMaxGrainTriangles||!macro::validRayGrain(c.grain))return {};
                for(auto uv:c.uv){
                    const float u=uv.x/c.grain.grain.cellMetres,v=uv.y/c.grain.grain.cellMetres;
                    if(!std::isfinite(u)||!std::isfinite(v)||std::abs(u)>=1048576.f||std::abs(v)>=1048576.f)return {};
                }
                continue;
            }
            if(c.image>=images.size()||!unit(c.baseAlpha)||!unit(c.cutoff))return {};
            for(size_t k=0;k<3;++k)
                if(!std::isfinite(c.uv[k].x)||!std::isfinite(c.uv[k].y)||
                   std::abs(c.uv[k].x)>10000.f||std::abs(c.uv[k].y)>10000.f||
                   !unit(c.vertexAlpha[k]))return {};
        }
        return bytes;
    }
    static bool finite3(float3 p)noexcept {
        return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
    }
    static bool unit(float f)noexcept{return std::isfinite(f)&&f>=0.f&&f<=1.f;}
    static int address(int i,int extent,bool repeat)noexcept {
        if(!repeat)return std::clamp(i,0,extent-1);
        const int mod=i%extent;return mod<0?mod+extent:mod;
    }
    static double texel(const GiCpuAlphaImage& im,const GiCpuAlphaLevel& level,int x,int y)noexcept {
        x=address(x,int(level.width),im.repeatU);
        y=address(y,int(level.height),im.repeatV);
        return double(level.alpha[size_t(y)*level.width+size_t(x)])/255.;
    }
    static double sampleLevel(const GiCpuAlphaImage& im,const GiCpuAlphaLevel& level,
            double u,double v,bool nearest)noexcept {
        // Normalized texel centers at (i+0.5)/extent. Wrapping must occur
        // per tap, including negative UV and bilinear repeat seams.
        if(im.repeatU)u-=std::floor(u);else u=std::clamp(u,0.,1.);
        if(im.repeatV)v-=std::floor(v);else v=std::clamp(v,0.,1.);
        if(nearest)return texel(im,level,int(std::floor(u*level.width)),int(std::floor(v*level.height)));
        const double x=u*level.width-.5,y=v*level.height-.5;
        const int ix=int(std::floor(x)),iy=int(std::floor(y));
        const double fx=x-ix,fy=y-iy;
        const double a=texel(im,level,ix,iy)*(1.-fx)+texel(im,level,ix+1,iy)*fx;
        const double b=texel(im,level,ix,iy+1)*(1.-fx)+texel(im,level,ix+1,iy+1)*fx;
        return a*(1.-fy)+b*fy;
    }
    static double sample(const GiCpuAlphaImage& im,double u,double v,float lod)noexcept {
        if(im.filter!=GiCpuAlphaFilter::Trilinear)
            return sampleLevel(im,im.levels[0],u,v,im.filter==GiCpuAlphaFilter::Nearest);
        const double level=std::clamp(double(lod),0.,double(im.levels.size()-1));
        const size_t lo=size_t(std::floor(level)),hi=std::min(lo+1,im.levels.size()-1);
        const double f=level-double(lo);
        return sampleLevel(im,im.levels[lo],u,v,false)*(1.-f)+
               sampleLevel(im,im.levels[hi],u,v,false)*f;
    }
    GiGpuBvh bvh_;
    std::vector<GiCpuAlphaTriangle> coverage_;
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> images_;
    size_t alphaBytes_=0,grainCount_=0;
    float grainPadding_=0;
    std::vector<macro::RayReliefSource> reliefSources_;
    size_t reliefBytes_=0,reliefCount_=0;
    float reliefPadding_=0;
};
} // namespace aiverse::render

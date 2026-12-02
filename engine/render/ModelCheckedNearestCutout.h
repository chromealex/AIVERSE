// Checked nearest RGBA8 alpha mask: exact texel-cell clipping in original
// triangle barycentric space. Produces BVH triangles only, not raster meshes.
// Linear filtering, mips, repeat and procedural coverage are NOT approximated.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/LumaSceneCasters.h"
#include "engine/render/LumaCasterDrawRoute.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <optional>

namespace aiverse::render {
struct CheckedNearestCutout {
    const Model* model=nullptr;
    uint64_t geometryRevision=0,materialRevision=0;
    int imageIndex=-1,width=0,height=0;
    gfx::TextureHandle texture{};
    std::shared_ptr<const std::vector<uint8_t>> pixels;
    float baseAlpha=1.f,cutoff=.5f;
    float2 scale{1,1},offset{};
    float rotation=0.f;
    bool requiresOpaqueVertexAlpha=false;
    bool current(const gfx::Device& dev)const noexcept{
        if(!model||geometryRevision!=model->geometryRevision||materialRevision!=model->materialRevision||
           imageIndex<0||size_t(imageIndex)>=model->images.size()||!pixels||!texture.valid())return false;
        const auto& im=model->images[size_t(imageIndex)];
        if(im.tex!=texture||im.width!=width||im.height!=height||!im.nearest||im.repeat||
           im.proceduralGraphImage||im.proceduralGraphRetired||im.proceduralGraphPin||
           im.gpuCompressed||im.compressed||im.gpuNormalXY||im.importedLinearRadiance||
           im.virtualFallbackMaxDimension||im.virtualAlphaMask.valid()||im.alphaCoverageMipmaps||
           im.macroNormalRelief||!sameImagePixelGeneration(im.sourcePixelGeneration,pixels))return false;
        gfx::TextureInfo info{};
        return dev.textureInfo(texture,info)&&info.width==width&&info.height==height&&info.format==gfx::PixelFormat::RGBA8;
    }
    bool sameSource(const CheckedNearestCutout& o)const noexcept{
        // Different UV transforms/cutoffs may share the same texture receipt.
        // The caller freezes the actual per-draw material snapshot separately.
        return model==o.model&&geometryRevision==o.geometryRevision&&materialRevision==o.materialRevision&&
            imageIndex==o.imageIndex&&texture==o.texture&&pixels==o.pixels;
    }
    bool uv(const ModelVertex& v,float2& out)const noexcept{
        if(requiresOpaqueVertexAlpha&&((v.color>>24)&255u)!=255u)return false;
        const float u=v.uv.x*scale.x,w=v.uv.y*scale.y;
        const float c=std::cos(rotation),s=std::sin(rotation);
        out={c*u+s*w+offset.x,-s*u+c*w+offset.y};
        return std::isfinite(out.x)&&std::isfinite(out.y)&&std::abs(out.x)<=10000.f&&std::abs(out.y)<=10000.f;
    }
    bool solid(int x,int y)const noexcept{
        return float((*pixels)[(size_t(y)*size_t(width)+size_t(x))*4u+3u])/255.f*baseAlpha>=cutoff;
    }
};
inline std::optional<CheckedNearestCutout> checkedNearestCutout(
        const gfx::Device& dev,const Model& model,const Material& mat){
    if(mat.alpha!=AlphaMode::Mask||mat.transparent||mat.coverageFringe||
       mat.team!=TeamMode::None||
       (mat.shading!=ShadingModel::Pbr&&mat.shading!=ShadingModel::Unlit)||
       !std::isfinite(mat.alphaCutoff)||mat.alphaCutoff<=0.f||mat.alphaCutoff>1.f||
       !std::isfinite(mat.baseColor.w)||mat.baseColor.w<0.f||mat.baseColor.w>1.f||
       !std::isfinite(mat.uvRotation))return {};
    // The calling rigid adapter independently proves any canonical vertex
    // motion graph leaves fragment colour unchanged. Unknown graphs refuse.
    const auto* im=resolveMaterialImage(model,mat,&Material::baseTex);
    if(!im||mat.baseTex<0||im->width<=0||im->height<=0||
       im->width>4096||im->height>4096||
       im->tex!=resolvedMaterialTexture(model,mat,&Material::baseTex))return {};
    CheckedNearestCutout result;
    result.model=&model;result.geometryRevision=model.geometryRevision;result.materialRevision=model.materialRevision;
    result.imageIndex=mat.baseTex;result.width=im->width;result.height=im->height;result.texture=im->tex;
    result.pixels=im->sourcePixelGeneration.lock();
    result.baseAlpha=mat.baseColor.w;result.cutoff=mat.alphaCutoff;
    result.scale=mat.uvScale;result.offset=mat.uvOffset;result.rotation=mat.uvRotation;
    result.requiresOpaqueVertexAlpha=mat.vertexColors&&!mat.vertexOcclusion;
    if(!result.pixels||result.pixels->size()!=size_t(result.width)*size_t(result.height)*4u||
       !result.current(dev))return {};
    return result;
}
inline constexpr size_t kCheckedNearestCutoutReceipts=256;
inline bool appendCheckedNearestCutoutReceipt(std::vector<CheckedNearestCutout>& out,
        const CheckedNearestCutout& source){
    for(const auto& old:out)if(old.sameSource(source))return true;
    if(out.size()>=kCheckedNearestCutoutReceipts)return false;
    out.push_back(source);return true;
}

namespace nearest_cutout_detail {
struct V {double u=0,v=0,b=0,c=0;};
struct Polygon {
    std::array<V,12> v{};size_t count=0;
    bool push(V p)noexcept{if(count==v.size())return false;v[count++]=p;return true;}
};
inline bool clip(Polygon& p,int axis,double boundary,bool greater)noexcept{
    if(!p.count)return true;
    Polygon next;
    const auto dist=[&](V v){const double d=(axis?v.v:v.u)-boundary;return greater?d:-d;};
    V a=p.v[p.count-1];double da=dist(a);
    for(size_t i=0;i<p.count;++i){
        const V b=p.v[i];const double db=dist(b);
        if((da>=0)!=(db>=0)){
            const double t=da/(da-db);
            const V q{a.u+(b.u-a.u)*t,a.v+(b.v-a.v)*t,
                      a.b+(b.b-a.b)*t,a.c+(b.c-a.c)*t};
            if(!next.push(q))return false;
        }
        if(db>=0&&!next.push(b))return false;
        a=b;da=db;
    }
    p=next;return true;
}
inline float4 point(const std::array<float4,3>& p,V b)noexcept{
    const double a=1.-b.b-b.c;
    return {float(a*p[0].x+b.b*p[1].x+b.c*p[2].x),
            float(a*p[0].y+b.b*p[1].y+b.c*p[2].y),
            float(a*p[0].z+b.b*p[1].z+b.c*p[2].z),0.f};
}
inline int texel(double uv,int size)noexcept{
    return int(std::clamp(std::floor(uv*double(size)),0.,double(size-1)));
}
} // namespace nearest_cutout_detail

// Charge all examined texels (even transparent ones) to the same global
// inspection budget. Merge adjacent solid cells in each row before clipping.
// Outside [0,1], edge cells extend to infinity, matching clamp addressing.
inline bool appendNearestCutoutTriangles(const CheckedNearestCutout& mask,
        const std::array<float4,3>& world,const std::array<float2,3>& uv,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit,
        LumaCasterInspectionBudget& work,
        std::optional<GeometryClipmapTileKey> tile={}){
    using namespace nearest_cutout_detail;
    if(out.size()>limit||!mask.pixels||mask.width<=0||mask.height<=0||
       mask.pixels->size()!=size_t(mask.width)*size_t(mask.height)*4u)return false;
    for(const auto& v:uv)if(!std::isfinite(v.x)||!std::isfinite(v.y))return false;
    const double u0=std::min({uv[0].x,uv[1].x,uv[2].x}),u1=std::max({uv[0].x,uv[1].x,uv[2].x});
    const double v0=std::min({uv[0].y,uv[1].y,uv[2].y}),v1=std::max({uv[0].y,uv[1].y,uv[2].y});
    const int x0=texel(u0,mask.width),x1=texel(u1,mask.width);
    const int y0=texel(v0,mask.height),y1=texel(v1,mask.height);
    if(!work.add(size_t(x1-x0+1)*size_t(y1-y0+1)))return false;
    Polygon original;original.count=3;
    original.v[0]={uv[0].x,uv[0].y,0,0};
    original.v[1]={uv[1].x,uv[1].y,1,0};
    original.v[2]={uv[2].x,uv[2].y,0,1};
    // Stage atomically: a late budget refusal must not expose a prefix.
    std::vector<GeometryClipmapLumaSceneCaster> staged;
    for(int y=y0;y<=y1;++y){
        Polygon row=original;
        if((y>0&&!clip(row,1,double(y)/mask.height,true))||
           (y+1<mask.height&&!clip(row,1,double(y+1)/mask.height,false)))return false;
        if(row.count<3)continue;
        for(int x=x0;x<=x1;){
            if(!mask.solid(x,y)){++x;continue;}
            const int begin=x++;
            while(x<=x1&&mask.solid(x,y))++x;
            Polygon p=row;
            if((begin>0&&!clip(p,0,double(begin)/mask.width,true))||
               (x<mask.width&&!clip(p,0,double(x)/mask.width,false)))return false;
            for(size_t k=1;k+1<p.count;++k){
                const V a=p.v[0],b=p.v[k],c=p.v[k+1];
                const double area=(b.b-a.b)*(c.c-a.c)-(b.c-a.c)*(c.b-a.b);
                if(area<=0.)continue; // zero-area boundary (including UV-degenerate edge)
                if(staged.size()>=limit-out.size())return false;
                const auto pa=point(world,a),pb=point(world,b),pc=point(world,c);
                staged.push_back({{pa,pb,pc,{}},tile});
            }
        }
    }
    out.insert(out.end(),staged.begin(),staged.end());return true;
}
} // namespace aiverse::render

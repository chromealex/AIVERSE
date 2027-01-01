#include "MacroGpuScreen.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/macro_screen.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <utility>

namespace nemi::render::macro {
namespace {

float3 xyz(const float* v){return {v[0],v[1],v[2]};}
void row(float* dst,float3 v,float w){dst[0]=v.x;dst[1]=v.y;dst[2]=v.z;dst[3]=w;}
bool finite(float3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
bool unit(float3 v){return finite(v)&&std::abs(dot(v,v)-1)<1e-3f;}
bool finiteMatrix(const float* m){
    for(unsigned i=0;i<16;++i)if(!std::isfinite(m[i]))return false;
    return true;
}
bool validFrame(float3 n,float3 t,float3 b){
    return unit(n)&&unit(t)&&unit(b)&&std::abs(dot(n,t))<=1e-3f&&
           std::abs(dot(n,b))<=1e-3f&&std::abs(dot(t,b))<=1e-3f;
}
bool validSite(const VisibleSurfaceSample& s,float3 normal,float height){
    return finite(s.position)&&finite(s.dPositionDx)&&finite(s.dPositionDy)&&
           std::isfinite(s.uv.x)&&std::isfinite(s.uv.y)&&
           std::isfinite(s.depth01)&&s.depth01>=0&&s.depth01<=1&&
           std::isfinite(height)&&std::abs(height)<=10.f&&normal.z>=0&&unit(normal)&&
           validFrame(s.normal,s.tangent,s.bitangent);
}
bool validTier(uint32_t t){return t>=1&&t<=3;}
bool decodeGrid(const GpuScreenParams& p,ScreenGrid& g){
    if(!validTier(p.detail)||p.zeroToOne>1||p.reserved0||p.reserved1||
       !p.count||p.count>maxGpuScreenBatchSamples||!finiteMatrix(p.worldToClip))return false;
    g.width=p.width;g.height=p.height;g.columns=p.columns;g.rows=p.rows;
    g.stridePixels=p.stridePixels;g.samplesPerAxis=p.samplesPerAxis;
    g.detail=static_cast<DetailLevel>(p.detail);g.clipDepthZeroToOne=p.zeroToOne!=0;
    g.sampleCount=uint64_t(g.columns)*g.rows;
    ScreenLocation first,last;
    return screenLocation(g,p.firstSample,first)&&
        screenLocation(g,uint64_t(p.firstSample)+p.count-1,last);
}

} // namespace

bool packGpuScreenSurface(const VisibleSurfaceSample& s,float3 normal,float height,
                          DetailLevel cap,GpuScreenSurface& out){
    if(!validTier(uint32_t(cap))||!validSite(s,normal,height))return false;
    const float sign=dot(cross(s.normal,s.tangent),s.bitangent)<0?-1.f:1.f;
    GpuScreenSurface next;
    row(next.positionDepth,s.position,float(s.depth01));
    row(next.normalHeight,s.normal,height);
    row(next.tangentSign,s.tangent,sign);
    row(next.mappedNormalDetail,normal,float(uint32_t(cap)));
    row(next.dxU,s.dPositionDx,s.uv.x);row(next.dyV,s.dPositionDy,s.uv.y);
    out=next;return true;
}
bool makeGpuScreenParams(const ScreenGrid& g,const mat4& matrix,
                         uint64_t first,uint32_t count,GpuScreenParams& out){
    if(!count||count>maxGpuScreenBatchSamples||first>std::numeric_limits<uint32_t>::max()||
       uint64_t(count)-1>std::numeric_limits<uint32_t>::max()-first||
       !finiteMatrix(matrix.m))return false;
    ScreenLocation a,b;
    if(!screenLocation(g,first,a)||!screenLocation(g,first+count-1,b))return false;
    GpuScreenParams p;
    std::copy_n(matrix.m,16,p.worldToClip);
    p.width=g.width;p.height=g.height;p.columns=g.columns;p.rows=g.rows;
    p.stridePixels=g.stridePixels;p.samplesPerAxis=g.samplesPerAxis;p.detail=uint32_t(g.detail);
    p.firstSample=uint32_t(first);p.count=count;p.zeroToOne=g.clipDepthZeroToOne?1:0;
    out=p;return true;
}
bool evaluateGpuScreenPoint(const GpuScreenParams& p,uint32_t i,const GpuScreenSurface& in,
                            GpuScreenPoint& out){
    ScreenGrid g;
    if(i>=p.count||!decodeGrid(p,g))return false;
    ScreenLocation location;
    if(!screenLocation(g,uint64_t(p.firstSample)+i,location))return false;
    GpuScreenPoint next;
    const float cap=in.mappedNormalDetail[3],sign=in.tangentSign[3];
    if((cap!=1&&cap!=2&&cap!=3)||(sign!=1&&sign!=-1)){out=next;return true;}
    VisibleSurfaceSample s;
    s.position=xyz(in.positionDepth);s.depth01=in.positionDepth[3];
    s.normal=xyz(in.normalHeight);s.tangent=xyz(in.tangentSign);
    s.bitangent=cross(s.normal,s.tangent)*sign;
    s.dPositionDx=xyz(in.dxU);s.dPositionDy=xyz(in.dyV);
    s.uv={in.dxU[3],in.dyV[3]};
    ScreenPoint point;
    if(!makeScreenPoint(g,location,s,xyz(in.mappedNormalDetail),in.normalHeight[3],point)){
        out=next;return true;
    }
    mat4 matrix;std::copy_n(p.worldToClip,16,matrix.m);
    const auto clip=matrix*float4{point.position.x,point.position.y,point.position.z,1};
    if(!finite({clip.x,clip.y,clip.z})||!std::isfinite(clip.w)||clip.w<=0||
       std::abs(clip.x)>clip.w||std::abs(clip.y)>clip.w){out=next;return true;}
    float depth=clip.z/clip.w;
    if(!std::isfinite(depth)||depth>1||depth<(p.zeroToOne?0.f:-1.f)){out=next;return true;}
    if(!p.zeroToOne)depth=depth*.5f+.5f;
    row(next.positionDepth,point.position,depth);
    row(next.normalDetail,point.normal,std::min(float(p.detail),cap));
    row(next.halfAxisX,point.halfAxisX,0);row(next.halfAxisY,point.halfAxisY,0);
    next.uvBaseDepth[0]=point.uv.x;next.uvBaseDepth[1]=point.uv.y;next.uvBaseDepth[2]=float(s.depth01);
    out=next;return true;
}

bool makeGpuScreenResolveParams(const ScreenGrid& grid,uint64_t firstPixel,
        uint32_t count,GpuScreenResolveParams& out){
    if(!count||firstPixel>std::numeric_limits<uint32_t>::max()||
       uint64_t(count)-1>std::numeric_limits<uint32_t>::max()-firstPixel)return false;
    uint64_t a=0,b=0;
    if(!screenPixelSampleId(grid,firstPixel,0,a))return false;
    const uint32_t rate=grid.samplesPerAxis*grid.samplesPerAxis;
    if(!validPixelResolveCount(rate)||count>maxGpuScreenBatchSamples/rate||
       !screenPixelSampleId(grid,firstPixel+count-1,rate-1,b))return false;
    GpuScreenResolveParams p;
    p.pixelCount=count;p.samplesPerPixel=rate;p.firstPixel=uint32_t(firstPixel);p.viewportWidth=grid.width;
    p.viewportHeight=grid.height;
    out=p;return true;
}

bool makeGpuScreenTileResolveParams(const ScreenGrid& grid,const ScreenTile& tile,
        GpuScreenResolveParams& out){
    if(!validScreenTile(grid,tile)||!tile.pixelCount()||tile.sampleCount()>maxGpuScreenBatchSamples)
        return false;
    uint64_t first=0,last=0;
    if(!screenTilePixelId(grid,tile,0,first)||
       !screenTileSampleId(grid,tile,uint32_t(tile.pixelCount()-1),
                           tile.samplesPerAxis*tile.samplesPerAxis-1,last)||
       last>std::numeric_limits<uint32_t>::max())return false;
    GpuScreenResolveParams p;
    p.pixelCount=uint32_t(tile.pixelCount());p.samplesPerPixel=tile.samplesPerAxis*tile.samplesPerAxis;
    p.firstPixel=uint32_t(first);p.viewportWidth=grid.width;p.viewportHeight=grid.height;
    p.rowPixels=tile.width;
    out=p;return true;
}

GpuScreenEvaluator::~GpuScreenEvaluator(){assert(!pipeline_.valid()&&!resolvePipeline_.valid()&&!capturePipeline_.valid()&&!compositePipeline_.valid()&&!featherPipeline_.valid());}
// The kernels are for Metal and Vulkan only; a page has neither.
bool GpuScreenEvaluator::make(gfx::Device& dev,RenderDeviceLifetime::Lease& lease,gfx::ComputeHandle& pipeline,
                              compute::Kernel (*kernel)(),const char* label){
#if defined(__EMSCRIPTEN__)
    (void)dev;(void)lease;(void)pipeline;(void)kernel;(void)label;
    return false;
#else
    if(!lease.validFor(dev)||!dev.supportsCompute()||!dev.gpuHealthy())return false;
    if((pipeline_.valid()||resolvePipeline_.valid()||capturePipeline_.valid()||compositePipeline_.valid()||featherPipeline_.valid())&&
       (!lease_.validFor(dev)||lease_.generation()!=lease.generation()))return false;
    if(pipeline.valid())return true;
    const auto backend=dev.info().backend;
    if(backend!=gfx::Backend::Metal&&backend!=gfx::Backend::Vulkan)return false;
    const auto made=compute::createPipeline(dev,kernel(),label);
    if(!made.valid())return false;
    pipeline=made;lease_=std::move(lease);return true;
#endif
}
bool GpuScreenEvaluator::init(gfx::Device& dev,RenderDeviceLifetime::Lease lease){
    return make(dev,lease,pipeline_,compute::macro_screen::evaluate,"MACRO meshless screen point evaluation");
}
bool GpuScreenEvaluator::initResolve(gfx::Device& dev,RenderDeviceLifetime::Lease lease){
    return make(dev,lease,resolvePipeline_,compute::macro_screen::resolve,"MACRO exact screen coverage resolve");
}
bool GpuScreenEvaluator::initTileCapture(gfx::Device& dev,RenderDeviceLifetime::Lease lease){
    return make(dev,lease,capturePipeline_,compute::macro_screen::capture,"MACRO exact raster tile capture");
}
bool GpuScreenEvaluator::initTileComposition(gfx::Device& dev,RenderDeviceLifetime::Lease lease){
    return dev.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D)&&
        make(dev,lease,compositePipeline_,compute::macro_screen::compose,"MACRO guarded native HDR tile composition");
}
bool GpuScreenEvaluator::initTileFeather(gfx::Device& dev,RenderDeviceLifetime::Lease lease){
    return make(dev,lease,featherPipeline_,compute::macro_screen::feather,"MACRO local HDR feather");
}
bool GpuScreenEvaluator::dispatch(gfx::Device& dev,const ScreenGrid& grid,const mat4& matrix,
        uint64_t first,uint32_t count,gfx::BufferHandle surfaces,gfx::BufferHandle points,
        GpuScreenBudget& budget,GpuScreenSubmission& out){
    GpuScreenParams params;
    if(!pipeline_.valid()||!lease_.validFor(dev)||!dev.gpuHealthy()||
       !budget.remainingDispatches||count>budget.remainingSamples||
       !surfaces.valid()||!points.valid()||surfaces==points||
       !makeGpuScreenParams(grid,matrix,first,count,params))return false;
    const uint64_t fence=dev.gpuSubmissionFence();
    if(!fence)return false;
    gfx::BufferInfo src,dst;
    if(!dev.bufferInfo(surfaces,src)||!dev.bufferInfo(points,dst)||
       src.logicalBytes<size_t(count)*sizeof(GpuScreenSurface)||
       dst.logicalBytes<size_t(count)*sizeof(GpuScreenPoint))return false;
    // Charge attempts, including begin/encode failures, to avoid a retry loop
    // escaping the shared view budget. Host retains borrowed buffers to fence.
    --budget.remainingDispatches;budget.remainingSamples-=count;
    if(!dev.beginCompute(pipeline_))return false;
    struct End {gfx::Device& dev;~End(){dev.endCompute();}} end{dev};
    dev.setComputeBuffer(0,surfaces);dev.setComputeBuffer(1,points);
    dev.setComputeUniforms(&params,sizeof(params));
    if(!dev.dispatchChecked(count)||!dev.gpuHealthy())return false;
    out={fence,first,count,points};return true;
}
bool GpuScreenEvaluator::dispatchResolve(gfx::Device& dev,const ScreenGrid& grid,
        uint64_t firstPixel,uint32_t count,gfx::BufferHandle samples,gfx::BufferHandle pixels,
        GpuScreenBudget& budget,GpuScreenResolveSubmission& out){
    GpuScreenResolveParams params;
    if(!makeGpuScreenResolveParams(grid,firstPixel,count,params))return false;
    return dispatchResolveParams(dev,params,samples,pixels,budget,out);
}
bool GpuScreenEvaluator::dispatchResolveTile(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
        gfx::BufferHandle samples,gfx::BufferHandle pixels,GpuScreenBudget& budget,GpuScreenResolveSubmission& out){
    GpuScreenResolveParams params;
    if(!makeGpuScreenTileResolveParams(grid,tile,params))return false;
    return dispatchResolveParams(dev,params,samples,pixels,budget,out);
}
bool GpuScreenEvaluator::dispatchResolveParams(gfx::Device& dev,const GpuScreenResolveParams& params,
        gfx::BufferHandle samples,gfx::BufferHandle pixels,GpuScreenBudget& budget,GpuScreenResolveSubmission& out){
    if(!resolvePipeline_.valid()||!lease_.validFor(dev)||!dev.gpuHealthy()||
       !budget.remainingDispatches||!samples.valid()||!pixels.valid()||samples==pixels)return false;
    const uint32_t count=params.pixelCount;
    const uint64_t sampleCount=uint64_t(count)*params.samplesPerPixel;
    if(sampleCount>budget.remainingSamples)return false;
    const uint64_t fence=dev.gpuSubmissionFence();
    if(!fence)return false;
    gfx::BufferInfo src,dst;
    if(!dev.bufferInfo(samples,src)||!dev.bufferInfo(pixels,dst)||
       src.logicalBytes<size_t(sampleCount)*sizeof(ScreenResolveSample)||
       dst.logicalBytes<size_t(count)*sizeof(ScreenResolvedPixel))return false;
    // Budget charges actual samples, including attempts which fail encoding.
    --budget.remainingDispatches;budget.remainingSamples-=sampleCount;
    if(!dev.beginCompute(resolvePipeline_))return false;
    struct End {gfx::Device& dev;~End(){dev.endCompute();}} end{dev};
    dev.setComputeBuffer(0,samples);dev.setComputeBuffer(1,pixels);
    dev.setComputeUniforms(&params,sizeof(params));
    if(!dev.dispatchChecked(count)||!dev.gpuHealthy())return false;
    out={fence,params.firstPixel,count,params.samplesPerPixel,pixels,params.rowPixels,params.viewportWidth};return true;
}
bool GpuScreenEvaluator::dispatchTileCapture(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
        const TileCaptureKey& current,const GpuTileRasterCapture& base,const GpuTileRasterCapture& candidate,
        gfx::BufferHandle samples,GpuScreenBudget& budget,GpuTileCaptureSubmission& out){
    if(!capturePipeline_.valid()||!lease_.validFor(dev)||!dev.gpuHealthy()||
       !budget.remainingDispatches||!samples.valid()||!matchesTileCapture(current,grid,tile)||
       current!=base.key||current!=candidate.key||base.rowZeroTop!=candidate.rowZeroTop||
       current.fence!=dev.gpuSubmissionFence())return false;
    const uint64_t count=tile.sampleCount();
    if(!count||count>maxGpuScreenBatchSamples||count>budget.remainingSamples)return false;
    const auto width=int(tile.width*tile.samplesPerAxis),height=int(tile.height*tile.samplesPerAxis);
    const auto exact=[&](gfx::TextureHandle h,bool metadata){
        gfx::TextureInfo info{};
        return h.valid()&&dev.textureInfo(h,info)&&info.width==width&&info.height==height&&
            (metadata?info.format==gfx::PixelFormat::RGBA32F:
             (info.format==gfx::PixelFormat::RGBA16F||info.format==gfx::PixelFormat::RGBA32F));
    };
    const gfx::TextureHandle textures[]={base.color,base.metadata,candidate.color,candidate.metadata};
    for(unsigned i=0;i<4;++i){
        if(!exact(textures[i],(i&1u)!=0))return false;
        for(unsigned j=0;j<i;++j)if(textures[i]==textures[j])return false;
    }
    gfx::BufferInfo dst;
    if(!dev.bufferInfo(samples,dst)||dst.logicalBytes<size_t(count)*sizeof(ScreenResolveSample))return false;
    GpuTileCaptureParams p;
    p.viewport[0]=grid.width;p.viewport[1]=grid.height;p.viewport[2]=tile.x;p.viewport[3]=tile.y;
    p.tile[0]=tile.width;p.tile[1]=tile.height;p.tile[2]=tile.samplesPerAxis;p.tile[3]=base.rowZeroTop?1u:0u;
    --budget.remainingDispatches;budget.remainingSamples-=count;
    if(!dev.beginCompute(capturePipeline_))return false;
    struct End {gfx::Device& dev;~End(){dev.endCompute();}} end{dev};
    for(unsigned i=0;i<4;++i)dev.setComputeTexture(int(i),textures[i]);
    dev.setComputeBuffer(0,samples);dev.setComputeUniforms(&p,sizeof p);
    if(!dev.dispatchChecked(uint32_t(count))||!dev.gpuHealthy())return false;
    out={current,uint32_t(count),samples};return true;
}
bool GpuScreenEvaluator::dispatchCapturedTileResolve(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
        const TileCaptureKey& current,const GpuTileCaptureSubmission& captured,
        gfx::BufferHandle pixels,GpuScreenBudget& budget,GpuScreenResolveSubmission& out){
    if(!captured.valid()||captured.key!=current||!matchesTileCapture(current,grid,tile)||
       captured.count!=tile.sampleCount()||current.fence!=dev.gpuSubmissionFence())return false;
    GpuScreenResolveSubmission next;
    if(!dispatchResolveTile(dev,grid,tile,captured.samples,pixels,budget,next))return false;
    next.captureKey=current;next.captureSamples=captured.samples;
    out=next;return true;
}
bool GpuScreenEvaluator::dispatchTileComposition(gfx::Device& dev,const ScreenGrid& grid,const ScreenTile& tile,
        const GpuNativeTileTarget& target,const GpuScreenResolveSubmission& resolved,GpuScreenBudget& budget){
    GpuScreenResolveParams params;
    if(!compositePipeline_.valid()||!lease_.validFor(dev)||!dev.gpuHealthy()||
       !budget.remainingDispatches||!resolved.valid()||!target.sceneColor.valid()||
       !target.nativeMetadata.valid()||!target.sceneDepth.valid()||
       target.sceneColor==target.nativeMetadata||target.sceneColor==target.sceneDepth||
       target.nativeMetadata==target.sceneDepth||
       !resolved.captureSamples.valid()||resolved.captureSamples==resolved.pixels||
       !matchesTileCapture(target.key,grid,tile)||target.key!=resolved.captureKey||
       resolved.fence!=target.key.fence||target.key.fence!=dev.gpuSubmissionFence()||
       (tile.samplesPerAxis!=2&&tile.samplesPerAxis!=4)||
       !makeGpuScreenTileResolveParams(grid,tile,params)||
       resolved.firstPixel!=params.firstPixel||resolved.pixelCount!=params.pixelCount||
       resolved.samplesPerPixel!=params.samplesPerPixel||resolved.rowPixels!=params.rowPixels||
       resolved.viewportWidth!=params.viewportWidth||params.pixelCount>budget.remainingSamples)return false;
    gfx::TextureInfo color{},metadata{},depth{};
    if(!dev.textureInfo(target.sceneColor,color)||!dev.textureInfo(target.nativeMetadata,metadata)||
       !dev.textureInfo(target.sceneDepth,depth)||depth.format!=gfx::PixelFormat::Depth||
       depth.width!=int(grid.width)||depth.height!=int(grid.height)||
       color.width!=int(grid.width)||color.height!=int(grid.height)||color.format!=gfx::PixelFormat::RGBA16F||
       metadata.width!=(target.nativeMetadataTileLocal?int(tile.width):color.width)||
       metadata.height!=(target.nativeMetadataTileLocal?int(tile.height):color.height)||
       metadata.format!=gfx::PixelFormat::RGBA32F)return false;
    gfx::BufferInfo src{},dst{};
    if(!dev.bufferInfo(resolved.captureSamples,src)||!dev.bufferInfo(resolved.pixels,dst)||
       src.logicalBytes<size_t(tile.sampleCount())*sizeof(ScreenResolveSample)||
       dst.logicalBytes<size_t(params.pixelCount)*sizeof(ScreenResolvedPixel))return false;
    const bool feather=target.featherPixels!=0;
    gfx::BufferInfo featherInfo{};
    if(target.featherPixels>maxTileFeatherPixels||
       (!feather&&target.featheredPixels.valid())||
       (feather&&(!featherPipeline_.valid()||!target.featheredPixels.valid()||
        target.featheredPixels==resolved.pixels||target.featheredPixels==resolved.captureSamples||
        budget.remainingDispatches<2||uint64_t(params.pixelCount)*2>budget.remainingSamples||
        !dev.bufferInfo(target.featheredPixels,featherInfo)||
        featherInfo.logicalBytes<size_t(params.pixelCount)*sizeof(ScreenResolvedPixel))))return false;
    GpuTileCaptureParams p;
    p.viewport[0]=grid.width;p.viewport[1]=grid.height;p.viewport[2]=tile.x;p.viewport[3]=tile.y;
    p.tile[0]=tile.width;p.tile[1]=tile.height;p.tile[2]=tile.samplesPerAxis;
    const int composed=dev.info().backend==gfx::Backend::Metal?1:0; // the storage image is texture 0 there
    if(feather){
        auto fp=p;fp.tile[3]=(target.rowZeroTop?1u:0u)|(target.featherPixels<<8u);
        --budget.remainingDispatches;budget.remainingSamples-=params.pixelCount;
        if(!dev.beginCompute(featherPipeline_))return false;
        struct EndFeather {gfx::Device& dev;~EndFeather(){dev.endCompute();}} end{dev};
        dev.setComputeTexture(0,target.sceneColor);
        dev.setComputeBuffer(0,resolved.pixels);dev.setComputeBuffer(1,target.featheredPixels);
        dev.setComputeUniforms(&fp,sizeof fp);
        if(!dev.dispatchChecked(params.pixelCount)||!dev.gpuHealthy())return false;
    }
    p.tile[3]=(target.rowZeroTop?1u:0u)|
        (target.nativeMetadataTileLocal?(2u|(target.nativeMetadataRowZeroTop?4u:0u)):0u);
    --budget.remainingDispatches;budget.remainingSamples-=params.pixelCount;
    if(!dev.beginCompute(compositePipeline_))return false;
    struct End {gfx::Device& dev;~End(){dev.endCompute();}} end{dev};
    if(!dev.bindComputeStorageTexture(0,target.sceneColor))return false;
    dev.setComputeTexture(composed,target.nativeMetadata);
    dev.setComputeTexture(composed+1,target.sceneDepth);
    dev.setComputeBuffer(0,resolved.captureSamples);
    dev.setComputeBuffer(1,feather?target.featheredPixels:resolved.pixels);
    dev.setComputeUniforms(&p,sizeof p);
    return dev.dispatchChecked(params.pixelCount)&&dev.gpuHealthy();
}
bool GpuScreenEvaluator::shutdown(gfx::Device& dev){
    if(!pipeline_.valid()&&!resolvePipeline_.valid()&&!capturePipeline_.valid()&&!compositePipeline_.valid()&&!featherPipeline_.valid())return true;
    if(!lease_.validFor(dev)||!dev.waitForResourceIdle())return false;
    if(pipeline_.valid())dev.destroyCompute(pipeline_);
    if(resolvePipeline_.valid())dev.destroyCompute(resolvePipeline_);
    if(capturePipeline_.valid())dev.destroyCompute(capturePipeline_);
    if(compositePipeline_.valid())dev.destroyCompute(compositePipeline_);
    if(featherPipeline_.valid())dev.destroyCompute(featherPipeline_);
    pipeline_={};resolvePipeline_={};capturePipeline_={};compositePipeline_={};featherPipeline_={};lease_={};return true;
}
} // namespace nemi::render::macro

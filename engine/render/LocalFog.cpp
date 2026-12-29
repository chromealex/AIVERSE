// Local fog as a pass over the picture. Where it is and how thick: engine/fledge/fog_regions.fdg.
#include "LocalFog.h"
#include "engine/data/Json.h"
#include "engine/render/fledge/SeenFrames.h"
#include "engine/render/shaders/generated/local_fog.h"
#include "Renderer3D.h"
namespace nemi::render {
using namespace fledge::detail;
using detail::flat;
namespace {
static_assert(sizeof(FogVolume)==sizeof(FogBody)&&offsetof(FogVolume,structure)==offsetof(FogBody,grain)&&offsetof(FogVolume,fieldMask)==offsetof(FogBody,masked));
static_assert(sizeof(FogReveal)==sizeof(FogGap)&&offsetof(FogReveal,id)==offsetof(FogGap,id)&&offsetof(FogRegion,shape)==offsetof(FogSpot,shape));
static_assert(offsetof(FogStructure,edgeErosion)==offsetof(FogGrain,worn)&&offsetof(FogStructure,wind)==offsetof(FogGrain,wind)&&offsetof(LocalFogSettings,enabled)==offsetof(FogChoice,on));
constexpr size_t kRows=147;
template<class T,class S>auto rows(S& list){return items(std::span(reinterpret_cast<T*>(list.data()),list.size()));}
}
bool LocalFogScene::upsert(const FogVolume& v){const ThreadMemory memory;return nemi_fdg_fog_put_body(rows<FogBody>(volumes_),std::bit_cast<FogBody>(v));}
bool LocalFogScene::upsert(const FogReveal& v){const ThreadMemory memory;return nemi_fdg_fog_put_gap(rows<FogGap>(reveals_),std::bit_cast<FogGap>(v));}
bool LocalFogScene::removeVolume(uint32_t id){if(id)for(auto& v:volumes_)if(v.id==id){v={};return true;}return false;}
bool LocalFogScene::removeReveal(uint32_t id){if(id)for(auto& v:reveals_)if(v.id==id){v={};return true;}return false;}
float fogRegionWeight(const FogRegion& region,float3 point){return nemi_fdg_fog_share(std::bit_cast<FogSpot>(region),flat(point));}
float LocalFogScene::densityAt(float3 p,double seconds)const{return nemi_fdg_fog_thickness(rows<const FogBody>(volumes_),rows<const FogGap>(reveals_),flat(p),seconds);}
std::string LocalFogScene::read(const Json& block,LocalFogSettings& settings){
    JsonRows json;json.add(block);
    const ThreadMemory memory;
    LocalFogScene next;LocalFogSettings options;
    const auto wrong=text(nemi_fdg_fog_read(items(std::span(reinterpret_cast<const uint8_t*>(json.texts.data()),json.texts.size())),
        items(std::span(reinterpret_cast<const TextSpot*>(json.rows.data()),json.rows.size())),rows<FogBody>(next.volumes_),items(std::span(reinterpret_cast<FogChoice*>(&options),1))));
    if(wrong.empty()){settings=options;*this=next;}
    return wrong;
}
void LocalFog::shutdown(gfx::Device& d){
    if(pipe_.valid())d.destroyPipeline(pipe_);if(shader_.valid())d.destroyShader(shader_);
    pipe_={};shader_={};failed_=false;error_.clear();
}
bool LocalFog::draw(gfx::Device& d,const PostFrame& f,const LocalFogSettings& settings,const LocalFogScene& scene,int quality,
    gfx::TextureHandle source,gfx::TextureHandle depth,gfx::TextureHandle target,gfx::TextureHandle scratchDepth,gfx::BufferHandle triangle,double seconds,const FogFieldMask* mask){
    if(!settings.enabled||quality<2||failed_||!source.valid()||!depth.valid()||!target.valid()||!scratchDepth.valid()||source==target||depth==scratchDepth)return false;
    bool any=false;for(const auto& v:scene.volumes())any|=v.id&&v.density>0;if(!any)return false;
    if(!pipe_.valid()) {
        gfx::ShaderDesc desc;desc.glslVertex=local_fog::kVertex;desc.glslFragment=local_fog::kFragment;desc.msl=local_fog::kMetal;
        desc.uniformSlots=1;desc.textureSlots=5;desc.label="local volumetric fog";
        shader_=d.createShader(desc);
        if(shader_.valid()) {
            gfx::PipelineDesc p;p.shader=shader_;p.attrs[0]={0,gfx::VertexFormat::Float2,0};
            p.attrCount=1;p.stride=8;p.indexType=gfx::IndexType::None;p.cull=gfx::CullMode::None;
            p.depthTest=p.depthWrite=false;p.colorFormat=gfx::PixelFormat::RGBA16F;
            p.label="local fog HDR";pipe_=d.createPipeline(p);
        }
        if(!pipe_.valid()){failed_=true;error_=d.lastError();return false;}
    }
    const bool useMask=mask&&mask->valid();
    FogMask m{};
    if(useMask)m={mask->originX,mask->originZ,mask->sizeX,mask->sizeZ,mask->unexplored,mask->explored,mask->visible,mask->groundY,mask->height,mask->softTop,mask->billow,mask->billowScale,
        mask->edge,mask->edgeWidth,mask->groundOriginX,mask->groundOriginZ,mask->groundSizeX,mask->groundSizeZ,mask->groundMin,mask->groundRange,mask->shroud,true,mask->ground.valid()};
    std::array<vec4,kRows> u;
    nemi_fdg_fog_rows(std::bit_cast<FogChoice>(settings),rows<const FogBody>(scene.volumes()),rows<const FogGap>(scene.reveals()),m,detail::seenFrame(d,f),quality,seconds,items(std::span(u)));
    const bool ground=u[146].z>.5f;
    gfx::PassDesc pass;pass.colorTarget=target;pass.depthTarget=scratchDepth;pass.clearColorEnabled=pass.clearDepthEnabled=false;
    d.beginPass(pass);d.setViewport({0,0,f.width,f.height});d.setPipeline(pipe_);d.setUniforms(0,u.data(),sizeof u);
    d.setTexture(0,source);d.setTexture(1,depth);d.setTexture(2,f.sunShadow.valid()?f.sunShadow:depth);d.setTexture(3,useMask?mask->field:source);d.setTexture(4,ground?mask->ground:source);
    d.setVertexBuffer(triangle);d.draw(3);d.endPass();return true;
}
}

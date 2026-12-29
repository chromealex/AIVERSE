// Weather one can see as a pass over the picture. Its numbers and its lines: engine/fledge/drawn_weather.fdg.
#include "WeatherVolumes.h"
#include "Renderer3D.h"
#include "engine/render/fledge/SeenFrames.h"
#include "engine/render/shaders/generated/weather_volumes.h"
#include <cstddef>
namespace nemi::render {
using namespace fledge::detail;
using detail::flat;
namespace {
static_assert(sizeof(WeatherFunnel)==sizeof(DrawnFunnel)&&offsetof(WeatherFunnel,id)==offsetof(DrawnFunnel,id)&&offsetof(WeatherFunnel,fire)==offsetof(DrawnFunnel,fire));
static_assert(sizeof(WeatherHurricane)==sizeof(DrawnHurricane)&&offsetof(WeatherHurricane,clockwise)==offsetof(DrawnHurricane,backward));
static_assert(sizeof(WeatherDustFront)==sizeof(DustWall)&&offsetof(WeatherDustFront,color)==offsetof(DustWall,colour)&&offsetof(WeatherDustFront,enabled)==offsetof(DustWall,on));
static_assert(sizeof(WeatherFall)==sizeof(DrawnFall)&&offsetof(WeatherFall,color)==offsetof(DrawnFall,colour)&&offsetof(WeatherFall,grains)==offsetof(DrawnFall,grains));
static_assert(sizeof(WeatherBoltPoint)==sizeof(BoltPoint)&&sizeof(WeatherLineVertex)==56);
constexpr size_t kRows=33;
WeatherNow now(const WeatherView& v){
    return {v.seconds,std::bit_cast<DrawnFall>(v.fall),std::bit_cast<DrawnHurricane>(v.hurricane),std::bit_cast<DustWall>(v.front),v.flash,v.daylight,v.enabled};
}
auto funnels(const WeatherView& v){return items(std::span(reinterpret_cast<const DrawnFunnel*>(v.funnels.data()),v.funnels.size()));}
// The strokes in one row of points.
struct Bolts{
    std::vector<BoltRow> bolts;std::vector<BoltPoint> points;
    explicit Bolts(const WeatherView& v){
        for(const auto& b:v.bolts){
            bolts.push_back({int32_t(points.size()),int32_t(b.points.size()),b.light});
            const auto* p=reinterpret_cast<const BoltPoint*>(b.points.data());points.insert(points.end(),p,p+b.points.size());
        }
    }
};
// Room for `lines` more; `draw` fills it and says how many there are.
template<class F>void addLines(std::vector<WeatherLineVertex>& out,size_t lines,F draw){
    const size_t old=out.size();out.resize(old+lines*6);
    const int used=draw(items(std::span(reinterpret_cast<float*>(out.data()+old),lines*6*14)));
    out.resize(old+size_t(used)*6);
}
struct LineUniforms{mat4 vp;vec4 px;float4 lens;};
}
WeatherView sanitizeWeather(WeatherView v){
    if(v.bolts.size()>WeatherView::kBolts)v.bolts.resize(WeatherView::kBolts);
    for(auto& b:v.bolts)if(b.points.size()>WeatherView::kBoltPoints)b.points.resize(WeatherView::kBoltPoints);
    const ThreadMemory memory;
    WeatherNow all=now(v);Bolts strokes(v);
    nemi_fdg_drawn_weather_limits(items(std::span(&all,1)),items(std::span(reinterpret_cast<DrawnFunnel*>(v.funnels.data()),v.funnels.size())),items(std::span(strokes.bolts)),items(std::span(strokes.points)));
    v.seconds=all.seconds;v.flash=all.flash;v.daylight=all.daylight;
    v.fall=std::bit_cast<WeatherFall>(all.fall);v.hurricane=std::bit_cast<WeatherHurricane>(all.hurricane);v.front=std::bit_cast<WeatherDustFront>(all.front);
    for(size_t i=0;i<v.bolts.size();++i){
        const auto& row=strokes.bolts[i];v.bolts[i].light=row.light;
        for(int k=0;k<row.count;++k)v.bolts[i].points[size_t(k)]=std::bit_cast<WeatherBoltPoint>(strokes.points[size_t(row.from+k)]);
    }
    return v;
}
bool weatherVisible(const WeatherView& v){
    if(!v.enabled)return false;
    const Bolts strokes(v);
    return nemi_fdg_drawn_weather_seen(now(v),funnels(v),items(std::span(strokes.bolts)));
}
float dustFrontInside(const WeatherDustFront& f,float3 p){return nemi_fdg_dust_wall_inside(std::bit_cast<DustWall>(f),flat(p));}
float dustFrontLight(const WeatherDustFront& f,float3 p,float3 sun){return nemi_fdg_dust_wall_light(std::bit_cast<DustWall>(f),flat(p),flat(sun));}
void buildWeatherBolts(const WeatherView& v,std::vector<WeatherLineVertex>& out){
    if(v.bolts.empty())return;
    const Bolts strokes(v);
    addLines(out,strokes.points.size(),[&](auto to){return nemi_fdg_drawn_weather_bolts(items(std::span(strokes.bolts)),items(std::span(strokes.points)),to);});
}
void buildWeatherFall(const WeatherView& v,float3 camera,int drops,float3 light,std::vector<WeatherLineVertex>& out){
    const WeatherNow all=now(v);
    addLines(out,size_t(nemi_fdg_drawn_weather_most(all.fall,drops)),[&](auto to){return nemi_fdg_drawn_weather_fall(all,flat(camera),drops,flat(light),to);});
}
void WeatherVolumes::shutdown(gfx::Device& d){
    for(auto* p:{&volumePipe_,&linePipe_}){if(p->valid())d.destroyPipeline(*p);*p={};}
    for(auto* s:{&volume_,&line_}){if(s->valid())d.destroyShader(*s);*s={};}
    if(buffer_.valid())d.destroyBuffer(buffer_);
    buffer_={};capacity_=0;lines_.clear();failed_=false;error_.clear();
}
bool WeatherVolumes::make(gfx::Device& d){
    {
        gfx::ShaderDesc desc;desc.glslVertex=weather_volumes::volumes::kVertex;desc.glslFragment=weather_volumes::volumes::kFragment;desc.msl=weather_volumes::volumes::kMetal;
        desc.uniformSlots=1;desc.textureSlots=2;desc.label="weather volumes";
        volume_=d.createShader(desc);
        if(volume_.valid()){
            gfx::PipelineDesc p;p.shader=volume_;p.attrs[0]={0,gfx::VertexFormat::Float2,0};
            p.attrCount=1;p.stride=8;p.indexType=gfx::IndexType::None;p.cull=gfx::CullMode::None;
            p.depthTest=p.depthWrite=false;p.colorFormat=gfx::PixelFormat::RGBA16F;p.label="weather volumes HDR";
            volumePipe_=d.createPipeline(p);
        }
    }
    if(volumePipe_.valid()){
        gfx::ShaderDesc desc;desc.glslVertex=weather_volumes::lines::kVertex;desc.glslFragment=weather_volumes::lines::kFragment;desc.msl=weather_volumes::lines::kMetal;
        desc.uniformSlots=1;desc.textureSlots=2;desc.label="weather lines";
        line_=d.createShader(desc);
        if(line_.valid()){
            gfx::PipelineDesc p;p.shader=line_;
            p.attrs[0]={0,gfx::VertexFormat::Float3,0};p.attrs[1]={1,gfx::VertexFormat::Float3,12};
            p.attrs[2]={2,gfx::VertexFormat::Float4,24};p.attrs[3]={3,gfx::VertexFormat::Float4,40};
            p.attrCount=4;p.stride=sizeof(WeatherLineVertex);p.indexType=gfx::IndexType::None;p.cull=gfx::CullMode::None;
            p.blend=gfx::BlendMode::Premultiplied;p.depthTest=p.depthWrite=false;p.colorFormat=gfx::PixelFormat::RGBA16F;p.label="weather lines HDR";
            linePipe_=d.createPipeline(p);
        }
    }
    if(linePipe_.valid())return true;
    const std::string error=d.lastError();shutdown(d);failed_=true;error_=error;return false;
}
bool WeatherVolumes::draw(gfx::Device& d,const PostFrame& f,const WeatherView& authored,int quality,gfx::TextureHandle source,
    gfx::TextureHandle depth,gfx::TextureHandle target,gfx::TextureHandle scratchDepth,gfx::BufferHandle triangle){
    lines_.clear();
    if(quality<2||failed_||!source.valid()||!depth.valid()||!target.valid()||!scratchDepth.valid()||source==target||depth==scratchDepth)return false;
    if(!authored.enabled)return false;
    const WeatherView v=sanitizeWeather(authored);
    if(!weatherVisible(v)||(!volumePipe_.valid()&&!make(d)))return false;
    const auto seen=detail::seenFrame(d,f);
    std::array<vec4,kRows> u;
    const float3 light=std::bit_cast<float3>(nemi_fdg_drawn_weather_rows(now(v),funnels(v),seen,quality,items(std::span(u))));
    buildWeatherFall(v,f.cameraPos,quality==2?3000:6000,light,lines_);
    buildWeatherBolts(v,lines_);
    if(!lines_.empty()){
        const size_t bytes=lines_.size()*sizeof(WeatherLineVertex);
        if(bytes>capacity_){
            if(buffer_.valid())d.destroyBuffer(buffer_);
            gfx::BufferDesc b;b.type=gfx::BufferType::Vertex;b.usage=gfx::Usage::Dynamic;b.size=capacity_=bytes+bytes/2;b.label="weather lines";
            buffer_=d.createBuffer(b);if(!buffer_.valid())capacity_=0;
        }
        if(buffer_.valid())d.updateBuffer(buffer_,lines_.data(),bytes,0);else lines_.clear();
    }
    gfx::PassDesc pass;pass.colorTarget=target;pass.depthTarget=scratchDepth;pass.clearColorEnabled=pass.clearDepthEnabled=false;
    d.beginPass(pass);d.setViewport({0,0,f.width,f.height});d.setPipeline(volumePipe_);d.setUniforms(0,u.data(),sizeof u);
    d.setTexture(0,source);d.setTexture(1,depth);d.setVertexBuffer(triangle);d.draw(3);
    if(!lines_.empty()){
        const LineUniforms l{f.viewProj,u[4],{nemi_fdg_drawn_weather_lens(seen),0,0,0}};
        d.setPipeline(linePipe_);d.setUniforms(0,&l,sizeof l);d.setTexture(0,source);d.setTexture(1,depth);
        d.setVertexBuffer(buffer_);d.draw(uint32_t(lines_.size()));
    }
    d.endPass();return true;
}
}

// Weather volumes without a device: bounds, determinism, drops that never jump, one build of the shaders, failure.
#include "engine/render/Renderer3D.h"
#include "engine/render/WeatherVolumes.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::gfx;
#define CHECK(c) do{if(!(c)){std::fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#c);std::exit(1);}}while(0)
struct DeviceProbe final:Device{
    DeviceInfo deviceInfo;std::string error="injected failure",text;
    int draws=0,shaders=0,destroyed=0,buffers=0,failAt=0;uint32_t lastCount=0;bool open=false;
    TextureHandle attachment,depthAttachment;
    const DeviceInfo& info()const override{return deviceInfo;}
    const std::string& lastError()const override{return error;}
    BufferHandle createBuffer(const BufferDesc& d)override{CHECK(d.usage==Usage::Dynamic);++buffers;return {uint32_t(buffers)};}
    void updateBuffer(BufferHandle,const void*,size_t,size_t)override{}
    void destroyBuffer(BufferHandle)override{++destroyed;}
    TextureHandle createTexture(const TextureDesc&)override{return {1};}
    void updateTexture(TextureHandle,int,int,int,int,const void*,int)override{}
    void destroyTexture(TextureHandle)override{}
    ShaderHandle createShader(const ShaderDesc& s)override{++shaders;text+=s.glslVertex;text+=s.glslFragment;text+=s.msl;return shaders==failAt?ShaderHandle{}:ShaderHandle{uint32_t(shaders)};}
    void destroyShader(ShaderHandle)override{++destroyed;}
    PipelineHandle createPipeline(const PipelineDesc& p)override{CHECK(p.colorFormat==PixelFormat::RGBA16F&&!p.depthWrite&&!p.depthTest);return {uint32_t(shaders)};}
    void destroyPipeline(PipelineHandle)override{++destroyed;}
    void beginFrame(int,int)override{}
    void endFrame()override{}
    void beginPass(const PassDesc& p)override{CHECK(!open);open=true;attachment=p.colorTarget;depthAttachment=p.depthTarget;}
    void endPass()override{CHECK(open);open=false;}
    void setViewport(const Rect&)override{}
    void setScissor(const Rect&)override{}
    void setPipeline(PipelineHandle)override{}
    void setVertexBuffer(BufferHandle,size_t)override{}
    void setIndexBuffer(BufferHandle,size_t)override{}
    void setTexture(int,TextureHandle t)override{CHECK(t.valid()&&t!=attachment&&t!=depthAttachment);}
    void setUniforms(int,const void* p,size_t bytes)override{const auto* f=static_cast<const float*>(p);for(size_t i=0;i<bytes/4;++i)CHECK(std::isfinite(f[i]));}
    void draw(uint32_t count,uint32_t)override{CHECK(open);++draws;lastCount=count;}
    void drawIndexed(uint32_t,uint32_t,int32_t,uint32_t)override{}
};
int main(){
    const float nan=std::numeric_limits<float>::quiet_NaN();
    WeatherView v;CHECK(!weatherVisible(v));v.enabled=true;CHECK(!weatherVisible(v));
    v.funnels[0].id=1;v.funnels[0].foot.x=nan;v.funnels[1].id=2;v.funnels[1].radius=nan;v.funnels[1].ceiling=1;v.funnels[1].turned=nan;
    v.hurricane.enabled=true;v.hurricane.center.y=nan;v.fall.amount=9;v.fall.wind.x=nan;v.fall.carried[0]=nan;v.seconds=nan;v.bolts.resize(9);
    const auto clean=sanitizeWeather(v);
    CHECK(!clean.funnels[0].id&&clean.funnels[1].id==2&&clean.funnels[1].radius==30&&clean.funnels[1].ceiling==90&&clean.funnels[1].turned==0);
    CHECK(!clean.hurricane.enabled&&clean.fall.amount==1&&clean.fall.wind.x==0&&clean.fall.carried[0]==0&&clean.seconds==0&&clean.bolts.size()==WeatherView::kBolts);

    // Drops: the same view gives the same drops; a small step of time or of the eye moves each a small way or takes it to the other side.
    WeatherView rain;rain.enabled=true;rain.fall.amount=.5f;rain.fall.wind={6,0,2};rain.fall.fallen=1e6;rain.fall.carried={1e6,0,-3e5};
    std::vector<WeatherLineVertex> a,b,c;const float3 eye{1234,20,-777};
    buildWeatherFall(rain,eye,4000,{1,1,1},a);buildWeatherFall(rain,eye,4000,{1,1,1},b);
    CHECK(a.size()>4000&&a.size()%6==0&&a.size()<=2000*6&&a.size()==b.size()&&std::memcmp(a.data(),b.data(),a.size()*sizeof a[0])==0);
    for(const auto& p:a){const auto d=p.a-eye;CHECK(length(d)<30&&p.bright>=0&&p.bright<=1&&p.width>0);}
    rain.fall.fallen+=.05;buildWeatherFall(rain,eye,4000,{1,1,1},c);
    double mean=0;size_t same=std::min(a.size(),c.size()),close=0;
    for(size_t i=0;i<same;++i){const float d=length(a[i].a-c[i].a);if(d<.1f){++close;mean+=d;}}
    CHECK(close>100&&mean/double(close)>.02&&mean/double(close)<.08);
    // A faster fall changes the streak, not the place.
    rain.fall.speed=9;b.clear();buildWeatherFall(rain,eye,4000,{1,1,1},b);CHECK(b.size()==c.size());
    for(size_t i=0;i<b.size();++i){const auto p=(b[i].a+b[i].b)*.5f,q=(c[i].a+c[i].b)*.5f;CHECK(length(p-q)<1e-2f);}
    rain.fall.amount=0;a.clear();buildWeatherFall(rain,eye,4000,{1,1,1},a);CHECK(a.empty());

    // Sand: along the wind, as many every time; a wall of dust: bounds, and which side of its edge is which.
    WeatherView dust;dust.enabled=true;dust.fall.grains=1;dust.fall.wind={12,0,0};CHECK(weatherVisible(dust));buildWeatherFall(dust,eye,4000,{1,1,1},a);
    CHECK(a.size()>4000&&a.size()<=2000*6);for(const auto& p:a){const auto way=p.b-p.a;CHECK(way.x>0&&way.y==0&&length(p.a-eye)<30);}a.clear();
    WeatherView wall;wall.enabled=true;wall.front.enabled=true;CHECK(weatherVisible(wall));
    CHECK(dustFrontInside(wall.front,{0,0,0})>0&&dustFrontInside(wall.front,{0,0,30000})<0&&dustFrontLight(wall.front,{0,0,0},{0,1,0})<.01f);
    wall.front.height=nan;wall.front.halfWidth=5;wall.front.way={0,0,0};CHECK(!sanitizeWeather(wall).front.enabled&&sanitizeWeather(wall).front.halfWidth==6000);
    wall.front.way={3,9,4};CHECK(sanitizeWeather(wall).front.enabled&&std::fabs(sanitizeWeather(wall).front.way.x-.6f)<1e-5f&&sanitizeWeather(wall).front.way.y==0);

    WeatherView storm;storm.enabled=true;WeatherBolt bolt;
    bolt.points={{{0,900,0},1},{{10,400,0},1},{{0,0,0},1},{{10,400,0},0},{{90,300,0},.4f},{{160,250,0},.3f}};
    storm.bolts.push_back(bolt);buildWeatherBolts(storm,a);CHECK(a.size()==3*6);    // two of the trunk, one of the branch
    CHECK(weatherVisible(storm));storm.bolts[0].light=0;CHECK(!weatherVisible(storm));storm.bolts[0].light=1;

    DeviceProbe d;WeatherVolumes w;PostFrame f;f.width=320;f.height=180;
    CHECK(!w.draw(d,f,WeatherView{},3,{10},{11},{12},{13},{1})&&!d.shaders);
    CHECK(!w.draw(d,f,storm,1,{10},{11},{12},{13},{1})&&!d.shaders);
    CHECK(!w.draw(d,f,storm,3,{10},{11},{10},{13},{1})&&!d.shaders);
    CHECK(w.draw(d,f,storm,3,{10},{11},{12},{13},{1})&&d.shaders==2&&d.draws==2&&d.lastCount==18&&w.lastLines()==3);
    CHECK(w.draw(d,f,storm,3,{10},{11},{12},{13},{1})&&d.shaders==2&&d.buffers==1&&d.draws==4);
    storm.bolts.clear();storm.funnels[2].id=7;CHECK(w.draw(d,f,storm,2,{10},{11},{12},{13},{1})&&d.draws==5&&d.lastCount==3);
    for(const char* banned:{"tex2D","gl_FragColor","dFdx"})CHECK(d.text.find(banned)==std::string::npos);
    w.shutdown(d);CHECK(d.destroyed==5);
    for(int fail:{1,2}){DeviceProbe broken;broken.failAt=fail;WeatherVolumes x;CHECK(!x.draw(broken,f,storm,3,{10},{11},{12},{13},{1})&&x.lastError()=="injected failure");
        const int tried=broken.shaders;CHECK(!x.draw(broken,f,storm,3,{10},{11},{12},{13},{1})&&broken.shaders==tried&&!broken.draws);x.shutdown(broken);}
    std::printf("weather volumes ok\n");
}

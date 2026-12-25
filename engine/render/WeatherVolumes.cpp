#include "WeatherVolumes.h"
#include "WeatherVolumeShaders.h"
#include "LocalFogShaders.h"
#include "Renderer3D.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
namespace aiverse::render {
namespace {
constexpr float kPi=3.14159265f;
constexpr float kFallBox=26;    // metres round the eye that drops fill
bool finite(float3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
float bounded(float v,float fallback,float lo,float hi){return std::isfinite(v)?std::clamp(v,lo,hi):fallback;}
float3 bounded(float3 v,float lo,float hi){return {bounded(v.x,0,lo,hi),bounded(v.y,0,lo,hi),bounded(v.z,0,lo,hi)};}
double wrap(double a,double by){return a-by*std::floor(a/by);}
uint32_t mix32(uint32_t h){h=(h^(h>>16))*2246822519u;h=(h^(h>>13))*3266489917u;return h^(h>>16);}
float share(uint32_t h){return float(h>>8)/16777216.f;}
struct VolumeUniforms{float4 rayX,rayY,rayZ,eye,px,sun,sunColor,skyColor,params,veil,center,shape,turn,foot[4],how[4],lean[4],dust[4],frontAt,frontWay,frontRoll,frontTint;};
struct LineUniforms{mat4 vp;float4 px,lens;};
static_assert(sizeof(WeatherLineVertex)==56);
// World direction of a pixel = rayX*x + rayY*y + rayZ with one metre along the axis of view, and the two numbers that
// turn a depth back into metres along that axis.
void cameraRays(const PostFrame& f,VolumeUniforms& u){
    const auto& m=f.viewProj;double r[4][4];
    for(int i=0;i<4;++i)for(int j=0;j<4;++j)r[i][j]=double(m.at(i,j));
    const double* x=r[0],*y=r[1],*z=r[2],*w=r[3];
    const auto cross3=[](const double* a,const double* b,double* o){o[0]=a[1]*b[2]-a[2]*b[1];o[1]=a[2]*b[0]-a[0]*b[2];o[2]=a[0]*b[1]-a[1]*b[0];};
    double yw[3],wx[3],xy[3];cross3(y,w,yw);cross3(w,x,wx);cross3(x,y,xy);
    double det=x[0]*yw[0]+x[1]*yw[1]+x[2]*yw[2];if(!(std::fabs(det)>1e-30))det=1;
    const double ww=w[0]*w[0]+w[1]*w[1]+w[2]*w[2],a=(z[0]*w[0]+z[1]*w[1]+z[2]*w[2])/(ww>0?ww:1);
    u.rayX={float(yw[0]/det),float(yw[1]/det),float(yw[2]/det),0};u.rayY={float(wx[0]/det),float(wx[1]/det),float(wx[2]/det),0};
    u.rayZ={float(xy[0]/det),float(xy[1]/det),float(xy[2]/det),float(z[3]-a*w[3])};
    u.eye={f.cameraPos.x,f.cameraPos.y,f.cameraPos.z,float(a)};
}
}
WeatherView sanitizeWeather(WeatherView v){
    if(!std::isfinite(v.seconds)||v.seconds<0)v.seconds=0;
    v.daylight=bounded(v.daylight,1,0,1);v.flash=bounded(v.flash,0,0,4);
    for(auto& f:v.funnels){
        if(!f.id)continue;
        if(!finite(f.foot)){f={};continue;}
        f.radius=bounded(f.radius,30,1,2000);f.ceiling=std::max(bounded(f.ceiling,600,10,20000),f.radius*3);
        f.grown=bounded(f.grown,0,0,1);f.fire=bounded(f.fire,0,0,1);if(!std::isfinite(f.turned))f.turned=0;f.dust=bounded(f.dust,0,1);
    }
    auto& h=v.hurricane;
    if(!finite(h.center))h.enabled=false;
    h.eyeRadius=bounded(h.eyeRadius,2000,20,200000);h.outerRadius=bounded(h.outerRadius,40000,h.eyeRadius*2,2000000);
    h.height=bounded(h.height,9000,50,30000);h.strength=bounded(h.strength,0,0,1);if(!std::isfinite(h.turned))h.turned=0;
    auto& d=v.front;d.way.y=0;
    if(!finite(d.center)||!finite(d.way)||!(length(d.way)>1e-6f))d.enabled=false;
    else d.way=normalize(d.way);
    d.height=bounded(d.height,1500,10,10000);d.halfWidth=bounded(d.halfWidth,20000,d.height*4,1000000);
    d.grown=bounded(d.grown,0,0,1);d.strength=bounded(d.strength,0,0,1);d.color=bounded(d.color,0,1);if(!std::isfinite(d.rolled))d.rolled=0;
    if(v.bolts.size()>WeatherView::kBolts)v.bolts.resize(WeatherView::kBolts);
    for(auto& b:v.bolts){
        if(b.points.size()>WeatherView::kBoltPoints)b.points.resize(WeatherView::kBoltPoints);
        b.light=bounded(b.light,0,0,4);
        for(auto& p:b.points)if(!finite(p.position))p={};else p.bright=bounded(p.bright,0,0,1);
    }
    auto& r=v.fall;
    r.amount=bounded(r.amount,0,0,1);r.grains=bounded(r.grains,0,0,1);r.snow=bounded(r.snow,0,0,1);r.speed=bounded(r.speed,6.5f,.05f,60);
    r.wind=bounded(r.wind,-120,120);r.extinction=bounded(r.extinction,0,0,1);r.color=bounded(r.color,0,1);if(!std::isfinite(r.fallen))r.fallen=0;
    for(auto& c:r.carried)if(!std::isfinite(c))c=0;
    return v;
}
bool weatherVisible(const WeatherView& v){
    if(!v.enabled)return false;
    for(const auto& f:v.funnels)if(f.id&&f.grown>.01f)return true;
    for(const auto& b:v.bolts)if(b.light>0&&b.points.size()>1)return true;
    return (v.hurricane.enabled&&v.hurricane.strength>0)||v.fall.amount>0||v.fall.grains>0||v.fall.extinction>0||(v.front.enabled&&v.front.grown>.01f&&v.front.strength>0);
}
namespace {
float smooth(float a,float b,float x){x=std::clamp((x-a)/(b-a),0.f,1.f);return x*x*(3-2*x);}
float lobeSize(const WeatherDustFront& f){return std::min(f.height/2500,f.halfWidth/120000);}
}
float dustFrontInside(const WeatherDustFront& f,float3 p){
    const float wide=f.halfWidth,deep=wide*.5f,dx=p.x-f.center.x,dz=p.z-f.center.z;
    const float u=(dx*f.way.z-dz*f.way.x)/wide,v=(dx*f.way.x+dz*f.way.z)/deep,k=std::hypot(u,v),slope=std::hypot(u*.5f,v);
    const float s=std::atan2(u,v)*wide*.75f/lobeSize(f);
    const float lobes=9000*std::sin(s/67000+.4f)+5000*std::sin(s/23000+2.6f)+2600*std::sin(s/38000+1.1f)
        +2300*std::fabs(std::sin(s/11000+.6f*std::sin(s/27000)))+800*std::fabs(std::sin(s/2700+.9f*std::sin(s/7100)));
    return (slope>1e-3f?deep*k*(1-k)/slope:deep)+lobes*lobeSize(f)*smooth(-.5f,.3f,v);
}
float dustFrontLight(const WeatherDustFront& f,float3 p,float3 sun){
    if(!f.enabled||f.grown<=0||f.strength<=0||!(sun.y>.01f))return 1;
    float open=1;
    for(int i=1;i<=10;++i){
        const float share=float(i)/10,t=(f.center.y+f.height*f.grown*share-p.y)/sun.y;if(t<=0)continue;
        const float back=f.height*(.16f*share+.95f*share*share*share*share);
        open=std::min(open,1-smooth(-.08f*f.height,.2f*f.height,dustFrontInside(f,p+sun*t)-back));
    }
    return 1-(1-open)*f.strength;
}
namespace {
void quad(std::vector<WeatherLineVertex>& out,float3 a,float3 b,float width,float brightA,float brightB,float4 color){
    WeatherLineVertex v;v.a=a;v.b=b;v.width=width;v.color=color;
    const float corners[6][2]={{-1,0},{1,0},{-1,1},{-1,1},{1,0},{1,1}};
    for(const auto& c:corners){v.side=c[0];v.end=c[1];v.bright=c[1]>.5f?brightB:brightA;out.push_back(v);}
}
}
void buildWeatherBolts(const WeatherView& v,std::vector<WeatherLineVertex>& out){
    for(const auto& bolt:v.bolts){
        if(!(bolt.light>0))continue;
        for(size_t i=0;i+1<bolt.points.size();++i){
            const auto& a=bolt.points[i],&b=bolt.points[i+1];
            if(a.bright<=0||b.bright<=0)continue;
            const float light=bolt.light*14;
            quad(out,a.position,b.position,4.f*std::max(a.bright,b.bright),a.bright,b.bright,{.80f*light,.86f*light,light,1});
        }
    }
}
void buildWeatherFall(const WeatherView& v,float3 camera,int drops,float3 light,std::vector<WeatherLineVertex>& out){
    const auto& r=v.fall;const int count=int(std::lround(float(std::clamp(drops,0,20000))*r.amount));
    if(!finite(camera))return;
    const double span=2.0*kFallBox;
    // Sand flies along the wind in gusts, close to the ground of the box and to the eye alike.
    const int grains=int(std::lround(float(std::clamp(drops,0,20000))*r.grains*.5f));
    for(int i=0;i<grains;++i){
        const uint32_t h=mix32(uint32_t(i)*2654435761u+91u);const double own=.75+.5*share(mix32(h+4u));
        const auto axis=[&](uint32_t salt,double moved,float eye){return float(wrap(double(share(mix32(h+salt)))*span+moved-double(eye)+kFallBox,span)-kFallBox);};
        const float bob=.5f*std::sin(float(wrap(v.seconds*(1.1+own),2.0*kPi))+6.2832f*share(mix32(h+6u)));
        const float3 p{axis(1u,r.carried[0]*own,camera.x),axis(2u,r.carried[1]*own,camera.y)+bob,axis(3u,r.carried[2]*own,camera.z)};
        const float away=length(p);if(away<.35f||away>kFallBox)continue;
        const float3 half=r.wind*float(own/90.0),at=camera+p;const float alpha=.55f*std::min(1.f,(kFallBox-away)/12.f)*std::min(1.f,(away-.35f)/1.5f);
        quad(out,at-half,at+half,.005f,alpha,alpha,{light.x*r.color.x*1.8f,light.y*r.color.y*1.8f,light.z*r.color.z*1.8f,0});
    }
    for(int i=0;i<count;++i){
        const uint32_t h=mix32(uint32_t(i)*2654435761u+17u);
        const bool flake=share(mix32(h+5u))<r.snow;
        const float own=.8f+.4f*share(mix32(h+4u)),down=r.speed*own;
        // Flakes are carried by the wind whole; large drops lag behind it near the ground.
        const double carried=flake?1.0:.75;
        const float3 way{r.wind.x*float(carried),-down+r.wind.y*float(carried),r.wind.z*float(carried)};
        // The same drop stays in its place of the world while the eye goes through; it comes back on the other side of the box.
        const auto axis=[&](uint32_t salt,double moved,float eye){
            const double at=double(share(mix32(h+salt)))*span+moved;
            return float(wrap(at-double(eye)+kFallBox,span)-kFallBox);
        };
        float3 p{axis(1u,r.carried[0]*carried,camera.x),axis(2u,r.carried[1]*carried-r.fallen*double(own),camera.y),axis(3u,r.carried[2]*carried,camera.z)};
        if(flake){const float turn=float(wrap(v.seconds*(.7+own),2.0*kPi))+6.2832f*share(mix32(h+6u));p.x+=.18f*std::cos(turn);p.z+=.18f*std::sin(turn);}
        const float away=length(p);if(away<.35f||away>kFallBox)continue;
        const float rim=std::min(1.f,(kFallBox-away)/6.f)*std::min(1.f,(away-.35f)/.8f);
        const float exposure=flake?1/220.f:1/45.f;      // seconds an eye blurs into a streak
        const float shine=flake?1.25f:1.5f;             // a drop gathers the light of the whole sky
        const float3 half=way*(exposure*.5f),at=camera+p;
        const float alpha=rim*(flake?.85f:.55f);
        quad(out,at-half,at+half,flake?.013f:.004f,alpha,alpha,{light.x*shine,light.y*shine,light.z*shine,0});
    }
}
void WeatherVolumes::shutdown(gfx::Device& d){
    for(auto* p:{&volumePipe_,&linePipe_}){if(p->valid())d.destroyPipeline(*p);*p={};}
    for(auto* s:{&volume_,&line_}){if(s->valid())d.destroyShader(*s);*s={};}
    if(buffer_.valid())d.destroyBuffer(buffer_);
    buffer_={};capacity_=0;lines_.clear();failed_=false;error_.clear();
}
bool WeatherVolumes::make(gfx::Device& d){
    const std::string metal="#include <metal_stdlib>\nusing namespace metal;\n#define mat4 float4x4\n#define vec2 float2\n#define vec3 float3\n#define vec4 float4\n#define atan2_ atan2\n#define RETURN(c) return (c)\n#define DISCARD discard_fragment()\n#define DEPTH(p) tex1.sample(s1,p)\n";
    const std::string gles="#define atan2_ atan\n#define RETURN(c) {o_color=(c);return;}\n#define DISCARD discard\n#define DEPTH(p) texture(tex1,p).r\n";
    const std::string uv="#define UV(p) (px.z>.5?vec2((p).x,1.0-(p).y):(p))\n";
    {
        const std::string fields="vec4 rayX;vec4 rayY;vec4 rayZ;vec4 eye;vec4 px;vec4 sun;vec4 sunColor;vec4 skyColor;vec4 params;vec4 veil;vec4 center;vec4 shape;vec4 turn;vec4 foot[4];vec4 how[4];vec4 lean[4];vec4 dust[4];vec4 frontAt;vec4 frontWay;vec4 frontRoll;vec4 frontTint;";
        const std::string vs="layout(location=0) in vec2 a_pos;out vec2 v_screen;void main(){v_screen=a_pos*.5+.5;gl_Position=vec4(a_pos,0,1);}";
        const std::string fs="layout(std140) uniform U0{"+fields+"};\nuniform sampler2D tex0;uniform highp sampler2D tex1;\nin vec2 v_screen;out vec4 o_color;\n#define COLOR(p) texture(tex0,p)\n"
            +gles+uv+localfog::helpers+weather::helpers+"void main(){vec2 s=v_screen;"+weather::body+"}";
        const std::string msl=metal+"struct U0{"+fields+"};\nstruct VIn{float2 pos [[attribute(0)]];};struct VOut{float4 pos [[position]];float2 screen;};\n"
            "vertex VOut vs_main(VIn in [[stage_in]]){VOut o;o.pos=float4(in.pos,0,1);o.screen=in.pos*.5+.5;return o;}\n#define COLOR(p) tex0.sample(s0,p)\n"
            +uv+localfog::helpers+weather::helpers+
            "fragment float4 fs_main(VOut in [[stage_in]],constant U0& u [[buffer(1)]],texture2d<float> tex0 [[texture(0)]],sampler s0 [[sampler(0)]],depth2d<float> tex1 [[texture(1)]],sampler s1 [[sampler(1)]]){"
            "const vec4 rayX=u.rayX,rayY=u.rayY,rayZ=u.rayZ,eye=u.eye,px=u.px,sun=u.sun,sunColor=u.sunColor,skyColor=u.skyColor,params=u.params,veil=u.veil,center=u.center,shape=u.shape,turn=u.turn,frontAt=u.frontAt,frontWay=u.frontWay,frontRoll=u.frontRoll,frontTint=u.frontTint;constant vec4 *foot=u.foot,*how=u.how,*lean=u.lean,*dust=u.dust;vec2 s=in.screen;"
            +weather::body+"}";
        gfx::ShaderDesc desc;desc.glslVertex=vs.c_str();desc.glslFragment=fs.c_str();desc.msl=msl.c_str();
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
        const std::string fields="mat4 vp;vec4 px;vec4 lens;";
        const std::string vs="layout(std140) uniform U0{"+fields+"};\nlayout(location=0) in vec3 a_a;layout(location=1) in vec3 a_b;layout(location=2) in vec4 a_style;layout(location=3) in vec4 a_tint;out vec2 v_across;out vec4 v_tint;\n"
            "void main(){vec3 a=a_a,b=a_b;vec4 style=a_style,tint=a_tint;"+std::string(weather::lineVertex)+"v_across=vec2(style.x,fade);v_tint=tint;gl_Position=pos;}";
        const std::string fs="layout(std140) uniform U0{"+fields+"};\nuniform sampler2D tex0;uniform highp sampler2D tex1;\nin vec2 v_across;in vec4 v_tint;out vec4 o_color;\n#define FRAG gl_FragCoord\n"
            +gles+"void main(){vec2 across=v_across;vec4 tint=v_tint;"+weather::lineFragment+"}";
        const std::string msl=metal+"struct U0{"+fields+"};\nstruct VIn{float3 a [[attribute(0)]];float3 b [[attribute(1)]];float4 style [[attribute(2)]];float4 tint [[attribute(3)]];};struct VOut{float4 pos [[position]];float2 across;float4 tint;};\n#define FRAG in.pos\n"
            "vertex VOut vs_main(VIn in [[stage_in]],constant U0& u [[buffer(1)]]){const mat4 vp=u.vp;const vec4 px=u.px,lens=u.lens;vec3 a=in.a,b=in.b;vec4 style=in.style,tint=in.tint;"+std::string(weather::lineVertex)+"VOut o;o.pos=pos;o.across=vec2(style.x,fade);o.tint=tint;return o;}\n"
            "fragment float4 fs_main(VOut in [[stage_in]],constant U0& u [[buffer(1)]],depth2d<float> tex1 [[texture(1)]],sampler s1 [[sampler(1)]]){const vec4 px=u.px;vec2 across=in.across;vec4 tint=in.tint;"
            +weather::lineFragment+"}";
        gfx::ShaderDesc desc;desc.glslVertex=vs.c_str();desc.glslFragment=fs.c_str();desc.msl=msl.c_str();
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
    VolumeUniforms u{};cameraRays(f,u);
    u.px={1.f/float(std::max(f.width,1)),1.f/float(std::max(f.height,1)),d.info().renderTargetFlipY?1.f:0.f,d.info().clipDepthZeroToOne?1.f:2.f};
    const auto sun=normalize(f.lighting.sunDir);const float strong=std::max(f.lighting.sunIntensity,0.f);
    u.sun={sun.x,sun.y,sun.z,0};u.sunColor={f.lighting.sunColor.x*strong,f.lighting.sunColor.y*strong,f.lighting.sunColor.z*strong,0};
    const auto sky=f.lighting.skyColor;u.skyColor={sky.x,sky.y,sky.z,0};
    const float flash=v.flash;const auto& w=v.front;
    const float daylight=v.daylight*dustFrontLight(w,f.cameraPos,sun);
    u.params={quality==2?40.f:72.f,daylight,flash,0};
    u.veil={v.fall.color.x,v.fall.color.y,v.fall.color.z,v.fall.extinction};
    const auto& h=v.hurricane;const double t=v.seconds;
    if(h.enabled&&h.strength>0){
        u.center={h.center.x,h.center.y,h.center.z,0};u.shape={h.eyeRadius,h.outerRadius,h.height,h.strength};
        u.turn={float(wrap(h.turned,2.0*kPi)),h.clockwise?-1.f:1.f,0,0};
    }
    // As the eye goes in, the veil round it (WeatherFall) takes the place of the wall.
    const float wall=w.height*w.grown,up=wall>0?std::max(0.f,(f.cameraPos.y-w.center.y)/wall):2;
    const float in=w.enabled?dustFrontInside(w,f.cameraPos)-w.height*(.16f*up+.95f*up*up*up*up):0,outside=1-smooth(0,.45f*w.height,in)*(1-smooth(.6f,.9f,up));
    if(w.enabled&&w.grown>.01f&&w.strength>0&&outside>.004f){
        u.frontAt={w.center.x,w.center.y,w.center.z,wall};u.frontWay={w.way.x,w.way.z,w.halfWidth,w.height};u.frontTint={w.color.x,w.color.y,w.color.z,w.strength*outside};
        // At its very edge the eye must not see the dark heart of it first and the lit air round itself after.
        u.params.w=smooth(-.06f*w.height,.10f*w.height,in)*(1-smooth(.6f,.9f,up));
        // Metres the noise has risen, in cells of its three sizes; the shader folds a cell at 256.
        u.frontRoll={float(wrap(w.rolled*.30/(.62*w.height),256.0)),float(wrap(w.rolled*.42/(.20*w.height),256.0)),float(wrap(w.rolled*.50/(.06*w.height),256.0)),lobeSize(w)};
    }
    // Everything that repeats is folded here in double precision, so the shader sees small numbers even after hours.
    for(size_t i=0;i<v.funnels.size();++i){
        const auto& w=v.funnels[i];if(!w.id||w.grown<=.01f)continue;
        const double phase=double(w.id%97u)*.7;
        u.foot[i]={w.foot.x,w.foot.y,w.foot.z,w.ceiling};
        u.how[i]={w.radius,w.grown,w.waterspout?1.f:0.f,float(wrap(w.clockwise?w.turned:-w.turned,2.0*kPi))};
        u.lean[i]={float(std::sin(t*.021+phase)*.35+.12),float(std::cos(t*.016+phase)*.30),float(wrap(t*.31+phase,2.0*kPi)),float(wrap(w.turned*.35,256.0))};
        const auto dust=w.waterspout?float3{.80f,.85f,.88f}:w.dust;u.dust[i]={dust.x,dust.y,dust.z,w.fire};
    }
    const float3 light{(sky.x*.75f+u.sunColor.x*.25f*daylight)*.95f+flash*.2f,(sky.y*.75f+u.sunColor.y*.25f*daylight)*.97f+flash*.23f,(sky.z*.75f+u.sunColor.z*.25f*daylight)+flash*.27f};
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
    d.beginPass(pass);d.setViewport({0,0,f.width,f.height});d.setPipeline(volumePipe_);d.setUniforms(0,&u,sizeof u);
    d.setTexture(0,source);d.setTexture(1,depth);d.setVertexBuffer(triangle);d.draw(3);
    if(!lines_.empty()){
        LineUniforms l{};l.vp=f.viewProj;l.px=u.px;
        const auto& m=f.viewProj.m;l.lens={std::sqrt(m[1]*m[1]+m[5]*m[5]+m[9]*m[9])*float(f.height)*.5f,0,0,0};   // pixels of a metre at distance 1
        d.setPipeline(linePipe_);d.setUniforms(0,&l,sizeof l);d.setTexture(0,source);d.setTexture(1,depth);
        d.setVertexBuffer(buffer_);d.draw(uint32_t(lines_.size()));
    }
    d.endPass();return true;
}
}

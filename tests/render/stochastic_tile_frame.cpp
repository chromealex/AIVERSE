// Native tile-period capture: renders a perspective ground (camera 1.6 m above
// a plane, 25 degrees down, 60 degree vertical FOV) through the PRODUCTION
// terrain material function terrainControlSampleMaterial (TerraWeave clipmap
// PBR) with a periodic 0.5 m gravel map, in three modes:
//   plain      noDetile = true            (the map repeats as authored)
//   legacy     4-tile detile               (main before this feature)
//   stochastic slot stochasticTiling = on  (StochasticTileSampling.h)
// The colour is albedo times a fixed sun on the sampled tangent normal, so the
// frame carries both the colour and the normal response. Readback pixels are
// reprojected to the ground and correlated at a one-tile lag along X and Z in
// near / mid / far distance bands. Writes PNGs and metrics.csv to the folder
// in AIVERSE_STOCHASTIC_TILE_CAPTURE (skips with 77 when unset).
#include "engine/platform/Platform.h"
#include "engine/gfx/Gfx.h"
#include "engine/render/CameraPng.h"
#include "engine/render/TerrainControlSamplingShaders.h"
#include "tests/render/TilePeriodMetric.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace aiverse;
namespace {
constexpr int kW=1280,kH=720;
constexpr float kEye=1.6f,kPitch=-25.f*3.14159265f/180.f,kTanHalf=0.57735027f,kPeriod=0.5f;

const std::string kVS=R"GLSL(
layout(location = 0) in vec2 a_pos;
layout(std140) uniform U0 { vec4 u_params; vec4 u_camera; };
out vec2 v_uv;
void main() { v_uv = a_pos * 0.5 + 0.5; gl_Position = vec4(a_pos, 0.0, 1.0); }
)GLSL";
const std::string kFS=std::string(R"GLSL(
layout(std140) uniform U0 { vec4 u_params; vec4 u_camera; };
uniform highp sampler2DArray tex0;
uniform highp sampler2DArray tex1;
in vec2 v_uv;
out vec4 o_color;
)GLSL")+render::shaders::kTerrainControlGLSL+R"GLSL(
void main() {
    float sx=(2.0*v_uv.x-1.0)*u_params.w*u_camera.w,sy=(2.0*v_uv.y-1.0)*u_camera.w;
    vec3 d=vec3(0.0,u_camera.y,u_camera.z)+vec3(sx,0.0,0.0)+sy*vec3(0.0,u_camera.z,-u_camera.y);
    float t=d.y<-1e-4?-u_camera.x/d.y:1e6;
    vec2 uv=(t*d.xz)/u_params.z;
    vec2 dx=dFdx(uv),dy=dFdy(uv);
    if(t>400.0){o_color=vec4(0.0,0.0,1.0,1.0);return;}
    int mode=int(u_params.y+0.5);
    TerrainControlSurface s=terrainControlSampleMaterial(tex0,tex1,tex1,vec3(0.0),ivec2(0),uv,dx,dy,0u,mode==0,mode==2);
    float sun=0.35+0.65*max(dot(s.normal,normalize(vec3(0.55,0.35,0.76))),0.0);
    o_color=vec4(clamp(s.base*sun,0.0,1.0),1.0);
}
)GLSL";
const std::string kMSL=std::string("#include <metal_stdlib>\nusing namespace metal;\n")+render::shaders::kTerrainControlMSL+R"MSL(
struct U0 { float4 params; float4 camera; };
struct VIn { float2 pos [[attribute(0)]]; };
struct VOut { float4 pos [[position]]; float2 uv; };
vertex VOut vs_main(VIn in [[stage_in]], constant U0& u [[buffer(1)]]) {
    VOut o; o.uv = in.pos * 0.5 + 0.5; o.pos = float4(in.pos, 0.0, 1.0); return o;
}
fragment float4 fs_main(VOut in [[stage_in]], constant U0& u [[buffer(1)]],
                        texture2d_array<float> tex0 [[texture(0)]], texture2d_array<float> tex1 [[texture(1)]]) {
    constexpr sampler repeatSampler(address::repeat,filter::linear,mip_filter::linear);
    float sx=(2.0*in.uv.x-1.0)*u.params.w*u.camera.w,sy=(2.0*in.uv.y-1.0)*u.camera.w;
    float3 d=float3(0.0,u.camera.y,u.camera.z)+float3(sx,0.0,0.0)+sy*float3(0.0,u.camera.z,-u.camera.y);
    float t=d.y<-1e-4?-u.camera.x/d.y:1e6;
    float2 uv=(t*d.xz)/u.params.z;
    float2 dx=dfdx(uv),dy=dfdy(uv);
    if(t>400.0)return float4(0.0,0.0,1.0,1.0);
    int mode=int(u.params.y+0.5);
    TerrainControlSurface s=terrainControlSampleMaterial(tex0,tex1,tex1,repeatSampler,float3(0.0),int2(0),uv,dx,dy,0u,mode==0,mode==2);
    float sun=0.35+0.65*max(dot(s.normal,normalize(float3(0.55,0.35,0.76))),0.0);
    return float4(clamp(s.base*sun,0.0,1.0),1.0);
}
)MSL";

struct Uniforms { float params[4]; float camera[4]; };

// Same camera as the shaders; row 0 = top of the image.
struct Camera {
    double sp=std::sin(kPitch),cp=std::cos(kPitch),aspect=double(kW)/kH;
    bool ground(double px,double py,double& X,double& Z)const {
        const double sx=(2*(px+.5)/kW-1)*aspect*kTanHalf,sy=(1-2*(py+.5)/kH)*kTanHalf;
        const double dy=sp+sy*cp,dz=cp-sy*sp;
        if(dy>=-1e-4)return false;
        const double t=-kEye/dy;X=t*sx;Z=t*dz;return true;
    }
    bool pixel(double X,double Z,double& px,double& py)const {
        const double vy=-kEye,vz=Z,depth=vy*sp+vz*cp;
        if(depth<=1e-3)return false;
        const double sx=X/depth,sy=(vy*cp-vz*sp)/depth;
        px=(sx/(aspect*kTanHalf)+1)*kW/2-.5;py=(1-sy/kTanHalf)*kH/2-.5;return true;
    }
};
struct Band{const char* name;double z0,z1;};
constexpr Band kBands[]={{"near",1.8,3.5},{"mid",5,10},{"far",12,30}};
} // namespace

int aiverseMain(int,char**) {
    const char* out=std::getenv("AIVERSE_STOCHASTIC_TILE_CAPTURE");
    if(!out)return 77;
    const std::filesystem::path output(out);
    std::filesystem::create_directories(output);
    gfx::Device* device=nullptr;
    gfx::ShaderHandle shader;gfx::PipelineHandle pipe;gfx::BufferHandle vb;
    gfx::TextureHandle albedo,normal,color[3],depth[3];
    std::array<test::Rgba8Image,3> images;
    bool failed=false;int frame=0,completed=0;
    auto require=[](bool ok,const char* message){if(!ok)throw std::runtime_error(message);};
    platform::AppConfig app;app.title="Stochastic tiling";app.width=kW;app.height=kH;
    platform::AppCallbacks callbacks;
    callbacks.init=[&](gfx::Device& gpu){
        device=&gpu;
        try{
            require(gpu.supportsTextureDimension(gfx::TextureDimension::Texture2DArray),"2D arrays");
            gfx::ShaderDesc sd;sd.glslVertex=kVS.c_str();sd.glslFragment=kFS.c_str();sd.msl=kMSL.c_str();
            sd.textureSlots=2;sd.uniformSlots=1;sd.label="stochastic tile frame";sd.requireLinkedProgram=true;
            shader=gpu.createShader(sd);require(shader.valid(),"shader compile");
            gfx::PipelineDesc p;p.shader=shader;p.attrs[0]={0,gfx::VertexFormat::Float2,0};p.attrCount=1;p.stride=8;
            p.indexType=gfx::IndexType::None;p.cull=gfx::CullMode::None;p.depthTest=false;p.depthWrite=false;
            p.label="stochastic tile frame";
            pipe=gpu.createPipeline(p);require(pipe.valid(),"pipeline");
            const float tri[6]={-1,-1,3,-1,-1,3};
            gfx::BufferDesc bd;bd.size=sizeof tri;bd.data=tri;bd.label="stochastic tile frame";
            vb=gpu.createBuffer(bd);require(vb.valid(),"vertex buffer");
            const auto gravel=test::makePeriodicGravel(256,7);
            auto upload=[&](const std::vector<test::Rgba8Image>& levels,gfx::PixelFormat format){
                gfx::TextureDesc d{};d.width=levels[0].width;d.height=levels[0].height;d.format=format;
                d.dimension=gfx::TextureDimension::Texture2DArray;d.arrayLayers=1;d.mipLevels=int(levels.size());
                d.repeat=true;d.filter=gfx::Filter::Linear;d.label="periodic gravel";
                auto h=gpu.createTexture(d);require(h.valid(),"gravel array");
                for(size_t m=0;m<levels.size();++m){
                    gfx::TextureUploadDesc u{};u.mipLevel=int(m);u.width=levels[m].width;u.height=levels[m].height;
                    u.rowPitchBytes=levels[m].width*4;u.slicePitchBytes=u.rowPitchBytes*levels[m].height;
                    u.data=levels[m].pixels.data();require(gpu.updateTextureRegion(h,u),"gravel mip upload");
                }
                return h;
            };
            albedo=upload(gravel.albedo,gfx::PixelFormat::RGBA8);
            normal=upload(gravel.normal,gfx::PixelFormat::RGBA8);
            for(int i=0;i<3;++i){
                gfx::TextureDesc c{};c.width=kW;c.height=kH;c.format=gfx::PixelFormat::RGBA8;c.renderTarget=true;c.label="stochastic tile target";
                color[i]=gpu.createTexture(c);
                gfx::TextureDesc z=c;z.format=gfx::PixelFormat::Depth;z.filter=gfx::Filter::Nearest;
                depth[i]=gpu.createTexture(z);
                require(color[i].valid()&&depth[i].valid(),"targets");
            }
        }catch(const std::exception& e){std::cerr<<e.what()<<'\n';failed=true;}
    };
    callbacks.frame=[&](gfx::Device& gpu,double){
        try{
            if(failed){platform::requestQuit();return;}
            require(++frame<240,"GPU readback timed out");
            if(frame==2){
                for(int i=0;i<3;++i){
                    gfx::PassDesc pass;pass.colorTarget=color[i];pass.depthTarget=depth[i];pass.requireLinkedPrograms=true;
                    gpu.beginPass(pass);gpu.setViewport({0,0,kW,kH});gpu.setPipeline(pipe);
                    Uniforms u{{0.f,float(i),kPeriod,float(kW)/kH},{kEye,std::sin(kPitch),std::cos(kPitch),kTanHalf}};
                    gpu.setUniforms(0,&u,sizeof u);gpu.setTexture(0,albedo);gpu.setTexture(1,normal);
                    gpu.setVertexBuffer(vb);gpu.draw(3);gpu.endPass();
                    require(gpu.captureTexture(color[i],[&,i](int w,int h,std::vector<uint8_t> pixels){
                        images[i]={w,h,std::move(pixels)};++completed;}),"submit capture");
                }
            }
            if(completed<3)return;
            const char* names[]={"plain","legacy","stochastic"};
            const Camera cam;
            std::ofstream csv(output/"metrics.csv");
            csv<<"backend,mode,band,footprintTilesPerPixel,lumaCorrX,lumaCorrZ,lumaStd,samples\n";
            double corr[3][3]={},deviation[3][3]={};
            for(int i=0;i<3;++i){
                auto& img=images[i];
                require(img.width==kW&&img.height==kH&&img.pixels.size()==size_t(kW)*kH*4,"readback size");
                // Orient rows top-down: the sky (pure blue) must be at the top.
                const auto blue=[&](int row){const auto* q=&img.pixels[(size_t(row)*kW+kW/2)*4];return q[2]>250&&q[0]<5&&q[1]<5;};
                if(blue(kH-1)&&!blue(0))
                    for(int y=0;y<kH/2;++y)std::swap_ranges(img.pixels.begin()+size_t(y)*kW*4,img.pixels.begin()+size_t(y+1)*kW*4,
                                                            img.pixels.begin()+size_t(kH-1-y)*kW*4);
                require(blue(0)&&!blue(kH-1),"frame orientation (sky on top)");
                require(render::cameraWritePngRgba8((output/(std::string(names[i])+".png")).string(),kW,kH,img.pixels),"write png");
                const auto luma=test::lumaOf(img);
                for(int b=0;b<3;++b){
                    test::PairStats sx,sz;double footprint=0;size_t fpN=0;
                    for(int py=0;py<kH;++py)for(int px=0;px<kW;++px){
                        double X,Z;if(!cam.ground(px,py,X,Z)||Z<kBands[b].z0||Z>kBands[b].z1)continue;
                        float a,c;double qx,qy;
                        if(fpN<4096){double X2,Z2;if(cam.ground(px+1,py,X2,Z2)){footprint+=std::hypot(X2-X,Z2-Z)/kPeriod;++fpN;}}
                        if(cam.pixel(X+kPeriod,Z,qx,qy)&&luma.sample(qx,qy,c)&&luma.sample(px,py,a))sx.add(a,c);
                        if(cam.pixel(X,Z+kPeriod,qx,qy)&&luma.sample(qx,qy,c)&&luma.sample(px,py,a))sz.add(a,c);
                    }
                    corr[i][b]=std::max(std::abs(sx.correlation()),std::abs(sz.correlation()));
                    deviation[i][b]=sx.deviation();
                    csv<<(gpu.info().backend==gfx::Backend::Metal?"metal":"other")<<','<<names[i]<<','<<kBands[b].name<<','
                       <<footprint/std::max<size_t>(fpN,1)<<','<<sx.correlation()<<','<<sz.correlation()<<','<<sx.deviation()<<','<<sx.n<<'\n';
                    std::printf("%-10s %-4s corrX=%+.3f corrZ=%+.3f std=%.4f n=%zu\n",names[i],kBands[b].name,
                                sx.correlation(),sz.correlation(),sx.deviation(),sx.n);
                }
            }
            for(int b=0;b<2;++b){
                require(corr[0][b]>.6,"plain repeat shows the tile period (near/mid)");
                require(corr[1][b]>.5,"legacy detile keeps the tile period (near/mid)");
            }
            for(int b=0;b<3;++b){
                require(corr[2][b]<.12,"stochastic tiling has no tile-period response");
                require(deviation[2][b]>.8*deviation[0][b],"stochastic tiling keeps the ground contrast");
            }
            std::puts("PASS: stochastic tile frame");
            platform::requestQuit();
        }catch(const std::exception& e){std::cerr<<"FAILED: "<<e.what()<<'\n';failed=true;platform::requestQuit();}
    };
    callbacks.shutdown=[&]{
        if(device&&device->waitForResourceIdle()){
            for(int i=0;i<3;++i){if(color[i].valid())device->destroyTexture(color[i]);if(depth[i].valid())device->destroyTexture(depth[i]);}
            if(albedo.valid())device->destroyTexture(albedo);
            if(normal.valid())device->destroyTexture(normal);
            if(pipe.valid())device->destroyPipeline(pipe);
            if(shader.valid())device->destroyShader(shader);
            if(vb.valid())device->destroyBuffer(vb);
        }else failed=true;
        if(failed||completed!=3){std::fflush(nullptr);std::exit(1);}
    };
    platform::run(app,callbacks);
    return failed||completed!=3?1:0;
}

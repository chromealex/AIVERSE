#include "engine/platform/Platform.h"
#include "engine/render/Prisma.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
using namespace aiverse;
namespace {
void require(bool ok, const std::string& message) { if (!ok) throw std::runtime_error(message); }
}

// Separate opt-in mode of the existing native PRISMA fixture. Draw real
// HDR/depth-tested raster sites, then compare the resolved presentation to
// a native-resolution analytic colour reference. No fake depth resolve.
static int runMacroRasterAcceptance() {
    constexpr int width=65,height=67;
    constexpr uint64_t nativePixels=uint64_t(width)*height;
    constexpr std::array<uint32_t,5> requests{1,2,4,4,4};
    constexpr std::array<uint32_t,5> rates{1,2,4,2,1};
    constexpr std::array<uint64_t,5> budgets{
        render::macro::maxRasterSampleBudget,render::macro::maxRasterSampleBudget,
        render::macro::maxRasterSampleBudget,nativePixels*4,0};
    render::Prisma prisma;
    gfx::Device* device=nullptr;
    gfx::PassDesc output;
    gfx::ShaderHandle shader;
    gfx::PipelineHandle pipeline;
    gfx::BufferHandle triangle;
    std::array<std::vector<uint8_t>,5> captures;
    int frame=0;bool done=false,failed=false;
    platform::AppConfig cfg;
    cfg.title="MACRO raster HDR resolve";cfg.width=width;cfg.height=height;cfg.highDpi=false;
    platform::AppCallbacks app;
    app.init=[&](gfx::Device& dev){
        device=&dev;
        require(dev.info().backend==gfx::Backend::Metal&&prisma.init(dev),"MACRO Metal init");
        gfx::TextureDesc target;target.width=width;target.height=height;target.renderTarget=true;
        output.colorTarget=dev.createTexture(target);
        target.format=gfx::PixelFormat::Depth;output.depthTarget=dev.createTexture(target);
        require(output.colorTarget.valid()&&output.depthTarget.valid(),"MACRO output targets");
        prisma.setViewId(7);prisma.setQuality(render::PrismaQuality::High);
        render::PrismaSettings settings;settings.hdr=render::HdrMode::On;
        prisma.setSettings(settings);
        constexpr const char* msl=R"MSL(#include <metal_stdlib>
using namespace metal;
struct VIn { float2 p [[attribute(0)]]; };
struct VOut { float4 pos [[position]]; };
struct U0 { float4 args; };
vertex VOut vs_main(VIn in [[stage_in]],constant U0& u [[buffer(1)]]) {
    VOut o;o.pos=float4(in.p,u.args.y,1.0);return o;
}
fragment float4 fs_main(VOut in [[stage_in]],constant U0& u [[buffer(1)]]) {
    const uint rate=uint(u.args.x);
    const uint2 site=uint2(in.pos.xy),pixel=site/rate;
    const float4 back=float4(0.125,0.25,0.5,1.0);
    const float4 front=(pixel.x+2u*pixel.y)%3u==0u?
        float4(3.125,1.25,0.5,1.0):float4(0.625,2.25,1.5,1.0);
    if(u.args.z==0.0)return back;
    // The later farther draw must fail depth at ALL sites.
    if(u.args.z==2.0)return float4(1.0,0.0,1.0,1.0);
    if(rate==1u)return mix(back,front,0.25);
    if(site.x%rate>=rate/2u||site.y%rate>=rate/2u)discard_fragment();
    return front;
}
)MSL";
        gfx::ShaderDesc sd;sd.msl=msl;sd.uniformSlots=1;sd.label="MACRO raster sample acceptance";
        shader=dev.createShader(sd);require(shader.valid(),dev.lastError());
        gfx::PipelineDesc pd;pd.shader=shader;pd.attrs[0]={0,gfx::VertexFormat::Float2,0};
        pd.attrCount=1;pd.stride=8;pd.indexType=gfx::IndexType::None;pd.cull=gfx::CullMode::None;
        pd.depthTest=true;pd.depthWrite=true;pd.colorFormat=gfx::PixelFormat::RGBA16F;
        pd.label="MACRO raster sample HDR depth";pipeline=dev.createPipeline(pd);
        const float verts[6]={-1,-1,3,-1,-1,3};
        gfx::BufferDesc bd;bd.data=verts;bd.size=sizeof verts;bd.label="MACRO raster triangle";
        triangle=dev.createBuffer(bd);
        require(pipeline.valid()&&triangle.valid(),dev.lastError());
    };
    app.frame=[&](gfx::Device& dev,double){
        try {
            require(frame<120,"MACRO capture timeout");
            if(frame<int(requests.size())){
                const int index=frame;const auto rate=rates[index];
                require(prisma.setMacroRasterSampling(requests[index],budgets[index]),"MACRO request");
                const auto [w,h]=prisma.renderSizeForOutput(width,height);
                require(w==width*int(rate)&&h==height*int(rate),"MACRO exact extent");
                require(prisma.macroRasterSamplingActive()==(rate>1),"MACRO admission");
                auto scene=prisma.scenePass(output,w,h);
                require(prisma.linearScene()&&scene.colorTarget.valid()&&scene.depthTarget.valid(),"MACRO scene targets");
                dev.beginPass(scene);dev.setViewport({0,0,w,h});
                dev.setPipeline(pipeline);dev.setVertexBuffer(triangle);
                const auto draw=[&](float depth,float layer){
                    const float u[4]={float(rate),depth,layer,0};
                    dev.setUniforms(0,u,sizeof u);dev.draw(3);
                };
                draw(.75f,0);draw(.25f,1);draw(.9f,2);
                dev.endPass();
                render::PostFrame data{};data.width=w;data.height=h;
                data.viewProj=render::mat4::identity();data.lightViewProj=render::mat4::identity();
                data.lighting.tonemap=true;
                prisma.resolve(dev,output,data);dev.endPass();
                const auto& stats=prisma.stats();
                require(stats.macroRasterSamplesPerAxis==rate&&stats.macroRasterResolved==(rate>1)&&
                    stats.macroRasterBudgetLimited==(requests[index]!=rate),"MACRO resolve diagnostics");
                require(dev.gpuHealthy()&&dev.captureTexture(output.colorTarget,
                    [&,index](int cw,int ch,std::vector<uint8_t> image){
                        if(cw==width&&ch==height)captures[index]=std::move(image);
                    }),"MACRO capture submission");
            }
            ++frame;
            if(std::all_of(captures.begin(),captures.end(),[](const auto& image){return !image.empty();})){
                int maxError=0,minRed=255,maxRed=0;
                for(const auto& image:captures){
                    require(image.size()==nativePixels*4,"MACRO output dimensions");
                    for(size_t i=0;i<image.size();++i)
                        maxError=std::max(maxError,std::abs(int(image[i])-int(captures[0][i])));
                }
                for(size_t i=0;i<captures[0].size();i+=4){
                    minRed=std::min(minRed,int(captures[0][i]));maxRed=std::max(maxRed,int(captures[0][i]));
                    require(captures[0][i+1]>30,"MACRO late occluder overwrote depth-tested sample");
                }
                require(maxRed-minRed>20,"MACRO pattern lost");
                require(maxError<=2,"MACRO linear resolve differs from native reference");
                std::printf("[macro-raster] PASS 65x67 native/2x/4x/budget-2x/budget-native, max byte error %d\n",maxError);
                done=true;platform::requestQuit();
            }
        } catch(const std::exception& e){std::fprintf(stderr,"[macro-raster] FAIL %s\n",e.what());failed=true;platform::requestQuit();}
    };
    app.shutdown=[&]{
        if(device){
            prisma.shutdown();
            if(pipeline.valid())device->destroyPipeline(pipeline);
            if(shader.valid())device->destroyShader(shader);
            if(triangle.valid())device->destroyBuffer(triangle);
            device->destroyTexture(output.colorTarget);device->destroyTexture(output.depthTarget);
        }
        if(failed||!done)std::exit(1);
    };
    platform::run(cfg,app);
    return done&&!failed?0:1;
}

int aiverseMain(int, char**) {
    if (std::getenv("AIVERSE_MACRO_SSAA_GPU")) return runMacroRasterAcceptance();
    if (!std::getenv("AIVERSE_PRISMA_COMPOSITOR_GPU")) return 77;
    constexpr int width = 96, height = 64;
    render::Prisma prisma;
    gfx::Device* device = nullptr;
    gfx::PassDesc output;
    std::array<std::vector<uint8_t>, 4> captures;
    gfx::TextureHandle camera;
    int frame = 0;
    bool done = false, failed = false;
    platform::AppConfig cfg;
    cfg.title = "PRISMA authored compositor"; cfg.width = width; cfg.height = height; cfg.highDpi = false;
    platform::AppCallbacks app;
    app.init = [&](gfx::Device& dev) {
        device = &dev;
        require(dev.info().backend == gfx::Backend::Metal && prisma.init(dev), "Metal initialization");
        gfx::TextureDesc tex; tex.width = width; tex.height = height; tex.renderTarget = true;
        output.colorTarget = dev.createTexture(tex);
        camera = dev.createTexture(tex);
        tex.format = gfx::PixelFormat::Depth;
        output.depthTarget = dev.createTexture(tex);
        require(output.colorTarget.valid() && output.depthTarget.valid(), "output targets");
        prisma.setViewId(1); prisma.setQuality(render::PrismaQuality::Low);
    };
    app.frame = [&](gfx::Device& dev, double) {
        try {
            require(frame < 120, "readback timeout");
            if (frame < 4) {
                const int index = frame;
                const Json base = Json::parse(R"({"hdr":"off","effects":[{"type":"colorGrade"}]})");
                Json map = index ? Json::parse(R"({"compositor":{
                    "targets":[{"id":"bright","divisor":2},{"id":"output"}],"passes":[
                    {"id":"extract","op":"bright","inputs":["scene"],"target":"bright","amount":4},
                    {"id":"up","op":"blurX","inputs":["bright"],"target":"output"}],"output":"output"}})") : Json{};
                if (index >= 2) map = Json::parse(R"({"compositor":{
                    "sources":[{"id":"mask","cameraInput":0}],"targets":[{"id":"output"}],
                    "passes":[{"id":"shade","op":"shaderGraph","inputs":["mask"],"target":"output","graph":{
                    "version":1,"domain":"postfx","nodes":[{"id":"src","op":"input"}],"outputs":{"color":"src"}}}],
                    "output":"output"}})");
                if (index < 3) prisma.configure(base, map);
                if (index == 2) {
                    gfx::PassDesc external = output;
                    external.colorTarget = camera;
                    external.clearColor[0] = 0; external.clearColor[1] = 1; external.clearColor[2] = 0;
                    dev.beginPass(external); dev.endPass();
                    render::Prisma::CameraInputs inputs{};
                    inputs[0] = camera;
                    prisma.setCompositorCameraInputs(inputs);
                }
                require(prisma.active(), "active compositor");
                auto scene = prisma.scenePass(output,width,height);
                scene.clearColor[0] = .55f; scene.clearColor[1] = .35f; scene.clearColor[2] = .1f;
                dev.beginPass(scene); dev.endPass();
                render::PostFrame data{}; data.width = width; data.height = height;
                prisma.resolve(dev,output,data); dev.endPass();
                const auto* report = prisma.effectReport(1);
                require(report && report->compositorPasses == std::array<int,4>{0,2,1,0}[index], prisma.lastError() + " pass count");
                require(dev.captureTexture(output.colorTarget,[&,index](int, int, std::vector<uint8_t> image) {
                    captures[index] = std::move(image);
                }), "capture submission");
            }
            ++frame;
            if (!captures[3].empty()) {
                for (const auto& image : captures) require(image.size() == width*height*4, "dimensions");
                for (size_t i = 0; i < captures[0].size(); i += 4) {
                    require(captures[0][i] > 30 && captures[1][i] < 4, "two-pass mismatch");
                    require(captures[2][i] < 4 && captures[2][i+1] > 245, "camera graph mismatch");
                }
                int maxError = 0;
                for (size_t i = 0; i < captures[3].size(); ++i)
                    maxError = std::max(maxError, std::abs(int(captures[3][i]) - int(captures[0][i])));
                std::printf("Fallback versus baseline maximum byte error %d\n", maxError);
                // The standard final composite applies frame-dependent output dithering.
                require(maxError <= 2, "stale camera input or lost fallback scene");
                done = true; platform::requestQuit();
            }
        } catch (const std::exception& e) {
            std::fprintf(stderr,"FAIL %s\n",e.what()); failed = true; platform::requestQuit();
        }
    };
    app.shutdown = [&] {
        if (device) {
            prisma.shutdown();
            device->destroyTexture(camera);
            device->destroyTexture(output.colorTarget);
            device->destroyTexture(output.depthTarget);
        }
        if (failed || !done) std::exit(1);
        std::puts("PASS Metal compositor GPU readback: 6144 pixels each for baseline, two passes, camera shader and missing-camera fallback");
    };
    platform::run(cfg,app);
    return done && !failed ? 0 : 1;
}

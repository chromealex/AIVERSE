// Native production Device::copyColorDepth acceptance, not a duplicate blit.
// EGL + raw GL are used only to prepare nonuniform fixtures and inspect the
// actual RHI attachments. No raw glBlitFramebuffer call in this test.
#include "engine/gfx/Gfx.h"
#include "engine/render/shaders/generated/scene_copy.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

using namespace nemi::gfx;
namespace {
void require(bool ok,const char* why,const Device* d=nullptr) {
    if(!ok) throw std::runtime_error(std::string(why)+(d?": "+d->lastError():""));
}
void clean(const char* why) { require(glGetError()==GL_NO_ERROR,why); }
struct Context {
    EGLDisplay display=EGL_NO_DISPLAY;
    EGLSurface surface=EGL_NO_SURFACE;
    EGLContext context=EGL_NO_CONTEXT;
    bool init() {
        display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if(display==EGL_NO_DISPLAY||!eglInitialize(display,nullptr,nullptr)||
           !eglBindAPI(EGL_OPENGL_ES_API)) return false;
        const EGLint ca[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,0x40,EGL_NONE};
        EGLConfig config=nullptr; EGLint count=0;
        if(!eglChooseConfig(display,ca,&config,1,&count)||count<1) return false;
        const EGLint sa[]={EGL_WIDTH,16,EGL_HEIGHT,16,EGL_NONE};
        surface=eglCreatePbufferSurface(display,config,sa);
        const EGLint attrs[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
        context=eglCreateContext(display,config,EGL_NO_CONTEXT,attrs);
        return surface!=EGL_NO_SURFACE&&context!=EGL_NO_CONTEXT&&
            eglMakeCurrent(display,surface,surface,context);
    }
    ~Context() {
        if(display==EGL_NO_DISPLAY) return;
        eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
        if(context!=EGL_NO_CONTEXT) eglDestroyContext(display,context);
        if(surface!=EGL_NO_SURFACE) eglDestroySurface(display,surface);
        eglTerminate(display);
    }
};
struct Pair { TextureHandle color,depth; };
struct Names { GLuint color,depth; };
TextureHandle texture(Device& d,int w,int h,PixelFormat format,bool target=true,bool compare=false) {
    TextureDesc desc{}; desc.width=w; desc.height=h; desc.format=format;
    desc.renderTarget=target; desc.compare=compare; desc.filter=Filter::Nearest;
    auto t=d.createTexture(desc); require(t.valid(),"texture creation",&d); return t;
}
Pair pair(Device& d,int w,int h,PixelFormat format) {
    return {texture(d,w,h,format),texture(d,w,h,PixelFormat::Depth)};
}
PassDesc pass(Pair p,bool clear=true) {
    PassDesc desc{}; desc.colorTarget=p.color; desc.depthTarget=p.depth;
    desc.clearColorEnabled=desc.clearDepthEnabled=clear;
    return desc;
}
GLuint attachment(GLenum slot) {
    GLint type=0,name=0;
    glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER,slot,GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE,&type);
    glGetFramebufferAttachmentParameteriv(GL_FRAMEBUFFER,slot,GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME,&name);
    require(type==GL_TEXTURE&&name!=0,"expected real texture attachment");
    return GLuint(name);
}
Names names() {
    require(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"RHI FBO complete");
    return {attachment(GL_COLOR_ATTACHMENT0),attachment(GL_DEPTH_ATTACHMENT)};
}
Names seed(Device& d,Pair p,int w,int h,bool alternate) {
    d.beginPass(pass(p)); const auto n=names();
    glDisable(GL_DITHER);
    // Four nonuniform quadrants including the final odd row/column.
    glEnable(GL_SCISSOR_TEST); glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
    glDepthMask(GL_TRUE);
    for(int y=0;y<2;++y) for(int x=0;x<2;++x) {
        const int x0=x?w/2:0, y0=y?h/2:0;
        glScissor(x0,y0,(x?w:w/2)-x0,(y?h:h/2)-y0);
        const float k=float(1+x+2*y)/8.f;
        glClearColor(alternate?1.f-k:k,alternate?k:1.f-k,.25f,1.f);
        glClearDepthf(alternate?1.f-k:k);
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    }
    clean("nonuniform RHI fixture"); d.endPass(); return n;
}
GLuint shader(GLenum type,const char* source) {
    GLuint s=glCreateShader(type); glShaderSource(s,1,&source,nullptr); glCompileShader(s);
    GLint ok=0; glGetShaderiv(s,GL_COMPILE_STATUS,&ok);
    if(!ok) { char log[2048]={}; glGetShaderInfoLog(s,sizeof log,nullptr,log); throw std::runtime_error(log); }
    return s;
}
using Pixels=std::vector<uint32_t>;
struct Probe {
    GLuint program=0,fbo=0,tex=0,vao=0;
    int w,h;
    Probe(int width,int height):w(width),h(height) {
        const char* vs=R"(#version 300 es
void main(){ vec2 p=vec2(float((gl_VertexID<<1)&2),float(gl_VertexID&2));
gl_Position=vec4(p*2.0-1.0,0.0,1.0); })";
        const char* fs=R"(#version 300 es
precision highp float;
precision highp int;
uniform highp sampler2D source;
layout(location=0) out highp uvec4 bits;
void main(){ bits=floatBitsToUint(texelFetch(source,ivec2(gl_FragCoord.xy),0)); })";
        GLuint v=shader(GL_VERTEX_SHADER,vs),f=shader(GL_FRAGMENT_SHADER,fs);
        program=glCreateProgram(); glAttachShader(program,v); glAttachShader(program,f);
        glLinkProgram(program); glDeleteShader(v); glDeleteShader(f);
        GLint ok=0; glGetProgramiv(program,GL_LINK_STATUS,&ok);
        if(!ok){char log[2048]={};glGetProgramInfoLog(program,sizeof log,nullptr,log);throw std::runtime_error(log);}
        glGenVertexArrays(1,&vao); glGenTextures(1,&tex); glGenFramebuffers(1,&fbo);
        glBindTexture(GL_TEXTURE_2D,tex);
        glTexStorage2D(GL_TEXTURE_2D,1,GL_RGBA32UI,w,h);
        glBindFramebuffer(GL_FRAMEBUFFER,fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex,0);
        require(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"integer probe FBO");
        glBindFramebuffer(GL_FRAMEBUFFER,0); clean("probe creation");
    }
    Pixels read(GLuint name) {
        glBindFramebuffer(GL_FRAMEBUFFER,fbo); glViewport(0,0,w,h);
        glDisable(GL_SCISSOR_TEST); glDisable(GL_DEPTH_TEST); glDisable(GL_BLEND);
        glDisable(GL_CULL_FACE); glDisable(GL_DITHER);
        glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
        glUseProgram(program); glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D,name);
        glBindSampler(0,0); glUniform1i(glGetUniformLocation(program,"source"),0);
        glBindVertexArray(vao); glDrawArrays(GL_TRIANGLES,0,3);
        glBindBuffer(GL_PIXEL_PACK_BUFFER,0); glPixelStorei(GL_PACK_ALIGNMENT,4);
        glPixelStorei(GL_PACK_ROW_LENGTH,0); glPixelStorei(GL_PACK_SKIP_PIXELS,0); glPixelStorei(GL_PACK_SKIP_ROWS,0);
        Pixels result(size_t(w)*size_t(h)*4);
        glReadPixels(0,0,w,h,GL_RGBA_INTEGER,GL_UNSIGNED_INT,result.data());
        glBindFramebuffer(GL_FRAMEBUFFER,0); clean("GPU sampled-bit probe");
        return result;
    }
    ~Probe(){glDeleteFramebuffers(1,&fbo);glDeleteTextures(1,&tex);glDeleteVertexArrays(1,&vao);glDeleteProgram(program);}
};
void verifyFixture(const Pixels& color,const Pixels& depth,int w,int h,bool alternate) {
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
        const float k=float(1+(x>=w/2)+2*(y>=h/2))/8.f;
        const auto i=(size_t(y)*size_t(w)+size_t(x))*4;
        const float r=std::bit_cast<float>(color[i]), z=std::bit_cast<float>(depth[i]);
        require(std::isfinite(r)&&std::abs(r-(alternate?1.f-k:k))<.005f,"nonuniform source color fixture");
        require(std::isfinite(z)&&std::abs(z-(alternate?1.f-k:k))<.00001f,"nonuniform source depth fixture");
    }
}
// Test actual failed FBO setup, not just early descriptor rejection.
// Simulate loss of cached attachment state without deleting the textures.
// No renderbench/Renderer3D behavior is mocked or claimed by this RHI test.
void invalidateCachedPair(Device& d,Pair src) {
    d.beginPass(pass(src,false));
    (void)names();
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,0,0);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,0,0);
    require(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE,"injected incomplete FBO");
    clean("injected FBO state"); d.endPass();
}
void fallbackDraw(Device& d,Pair dst,Pair source,int w,int h) {
    // Test the production shader and RHI, not a second restore shader.
    ShaderDesc desc{};
    desc.glslVertex=nemi::render::scene_copy::kVertex;
    desc.glslFragment=nemi::render::scene_copy::kFragment;
    desc.uniformSlots=1;desc.textureSlots=2;
    desc.requireLinkedProgram=true;desc.label="NEREID production restore acceptance";
    const auto program=d.createShader(desc);require(program.valid(),"production restore shader",&d);
    PipelineDesc pd{};pd.shader=program;pd.attrs[0]={0,VertexFormat::Float2,0};
    pd.attrCount=1;pd.stride=8;pd.indexType=IndexType::None;pd.cull=CullMode::None;
    pd.depthTest=true;pd.depthWrite=true;
    const auto pipeline=d.createPipeline(pd);require(pipeline.valid(),"production restore pipeline",&d);
    const float tri[6]={-1,-1,3,-1,-1,3};
    BufferDesc bd{};bd.size=sizeof tri;bd.data=tri;
    const auto vb=d.createBuffer(bd);require(vb.valid(),"production restore triangle",&d);
    auto restore=pass(dst);restore.clearColorEnabled=false;restore.clearDepthEnabled=true;
    d.beginPass(restore);(void)names();d.setViewport({0,0,w,h});
    d.setPipeline(pipeline);
    const float params[4]={0,1,0,0};
    d.setUniforms(0,params,sizeof params);d.setTexture(0,source.color);d.setTexture(1,source.depth);
    d.setVertexBuffer(vb);d.draw(3);d.endPass();clean("production fallback fullscreen restore");
    // GLES defers native GL deletion of objects referenced by queued commands.
    d.destroyBuffer(vb);d.destroyPipeline(pipeline);d.destroyShader(program);
}
void rejectExtended(Device& d,Pair src,Pair dst,int w,int h,PixelFormat format) {
    TextureDesc desc{};desc.width=w;desc.height=h;desc.format=format;desc.renderTarget=true;desc.filter=Filter::Nearest;
    auto rejectColor=[&](const TextureDesc& spec,const char* why){
        const auto hnd=d.createTexture(spec);require(hnd.valid(),"negative-test resource allocation",&d);
        require(!d.copyColorDepth(hnd,src.depth,dst.color,dst.depth),why);
        require(!d.copyColorDepth(src.color,src.depth,hnd,dst.depth),why);
        d.destroyTexture(hnd);
    };
    desc.mipLevels=2;rejectColor(desc,"explicit mip chain rejection");
    desc.mipLevels=0;desc.dimension=TextureDimension::Texture2DArray;desc.arrayLayers=2;
    rejectColor(desc,"array target rejection");
    desc.dimension=TextureDimension::Texture2D;desc.arrayLayers=1;
    if(format==PixelFormat::RGBA8){
        desc.format=PixelFormat::RGBA8_sRGB;rejectColor(desc,"sRGB conversion rejection");
        desc.format=PixelFormat::RGBA8;
        GLint maxSamples=0;glGetIntegerv(GL_MAX_SAMPLES,&maxSamples);
        require(maxSamples>=4,"ES3 multisample baseline");
        desc.sampleCount=4;
        auto msColor=d.createTexture(desc);require(msColor.valid(),"MSAA color allocation",&d);
        desc.format=PixelFormat::Depth;
        auto msDepth=d.createTexture(desc);require(msDepth.valid(),"MSAA depth allocation",&d);
        for(auto hnd:{msColor,msDepth}){
            TextureInfo info{};require(d.textureInfo(hnd,info)&&info.sampleCount==4&&!info.depthReplay,"MSAA RHI metadata");
        }
        require(!d.copyColorDepth(msColor,src.depth,dst.color,dst.depth),"MSAA source color rejection");
        require(!d.copyColorDepth(src.color,msDepth,dst.color,dst.depth),"MSAA source depth rejection");
        require(!d.copyColorDepth(src.color,src.depth,msColor,dst.depth),"MSAA destination color rejection");
        require(!d.copyColorDepth(src.color,src.depth,dst.color,msDepth),"MSAA destination depth rejection");
        d.destroyTexture(msColor);d.destroyTexture(msDepth);
    }else if(d.supportsStorageTexture(format,TextureDimension::Texture2D)){
        desc.storage=true;rejectColor(desc,"storage image rejection");
    }else std::puts("OPTIONAL SKIP storage image: not advertised by RHI");
    if(format!=PixelFormat::RGBA8)return;
    if(!d.supportsGlesComputeResources(1,0)){
        std::puts("OPTIONAL SKIP compute encoder: not advertised by RHI");return;
    }
    ComputeDesc compute{};compute.glesPortable=true;compute.glesBufferMask=1;
    compute.vulkanLayout=VulkanComputeLayout::StorageUniforms;
    compute.glsl=R"(#version 450
layout(local_size_x=64) in;
layout(std430,binding=0) buffer Dst{uint dst[];};
layout(std140,binding=8) uniform Params{uvec4 values;};
void main(){uint i=gl_GlobalInvocationID.x;if(i<values.x)dst[i]=values.y;})";
    auto kernel=d.createCompute(compute);require(kernel.valid(),"compute guard kernel",&d);
    BufferDesc buffer{};buffer.type=BufferType::Storage;buffer.size=16;
    auto data=d.createBuffer(buffer);require(data.valid(),"compute guard buffer",&d);
    require(d.beginCompute(kernel),"open actual compute encoder",&d);
    require(!d.copyColorDepth(src.color,src.depth,dst.color,dst.depth),"active compute rejection");
    const std::array<uint32_t,4> params{1,37,0,0};
    d.setComputeBuffer(0,data);d.setComputeUniforms(params.data(),sizeof params);
    require(d.dispatchChecked(1),"compute encoder survives rejection",&d);
    d.endCompute();d.destroyCompute(kernel);d.destroyBuffer(data);
}
void run(Device& d,int w,int h,PixelFormat format) {
    TextureDesc sourceColor{};sourceColor.width=w;sourceColor.height=h;
    sourceColor.format=format;sourceColor.renderTarget=true;sourceColor.filter=Filter::Linear;
    auto src=Pair{d.createTexture(sourceColor),texture(d,w,h,PixelFormat::Depth)},dst=pair(d,w,h,format);
    require(src.color.valid(),"linear capture color allocation",&d);
    const auto wrong=texture(d,w+1,h,format),plain=texture(d,w,h,format,false);
    const auto compare=texture(d,w,h,PixelFormat::Depth,true,true);
    auto copy=[&](){return d.copyColorDepth(src.color,src.depth,dst.color,dst.depth);};
    require(!copy(),"outside-frame rejection");
    d.beginFrame(w,h);
    const auto sn=seed(d,src,w,h,false),dn=seed(d,dst,w,h,true);
    require(sn.color!=dn.color&&sn.depth!=dn.depth,"distinct GL resources");
    d.beginPass(pass(src,false));
    require(!copy(),"active-pass rejection");
    d.endPass();
    require(!d.copyColorDepth({},src.depth,dst.color,dst.depth),"default target rejection");
    require(!d.copyColorDepth(src.color,src.depth,src.color,dst.depth),"color alias rejection");
    require(!d.copyColorDepth(src.color,src.depth,dst.color,src.depth),"depth alias rejection");
    require(!d.copyColorDepth(src.color,src.depth,wrong,dst.depth),"size mismatch rejection");
    require(!d.copyColorDepth(src.color,src.depth,plain,dst.depth),"non-render-target rejection");
    require(!d.copyColorDepth(src.color,compare,dst.color,dst.depth),"compare-depth rejection");
    require(!d.copyColorDepth(src.depth,src.color,dst.color,dst.depth),"format rejection");
    if(w==17&&h==13){
        rejectExtended(d,src,dst,w,h,format);
        invalidateCachedPair(d,src);
        require(!copy(),"incomplete FBO must reject copy");
        require(d.gpuHealthy(),"ordinary FBO failure is not device loss");
        // Production beginPass must rebuild the bad cache entry and load
        // original contents, not silently use the default framebuffer.
        d.beginPass(pass(src,false));const auto rebuilt=names();
        require(rebuilt.color==sn.color&&rebuilt.depth==sn.depth,"source FBO rebuilt after failure");
        d.endPass();
    }
    // Exercise actual restore at every extent and color format.
    {
        fallbackDraw(d,dst,src,w,h);
        {
            Probe probe(w,h);
            const auto sc=probe.read(sn.color),sd=probe.read(sn.depth);
            verifyFixture(sc,sd,w,h,false);
            require(sc==probe.read(dn.color),"fallback restored all color samples");
            const auto dd=probe.read(dn.depth);
            // Shader depth writes can round by one Depth24 ULP on a driver;
            // the native-copy test below still requires bit-exact equality.
            for(size_t i=0;i<sd.size();i+=4)
                require(std::abs(std::bit_cast<float>(sd[i])-std::bit_cast<float>(dd[i]))<=1.2e-7f,
                    "fallback restored depth within two Depth24 steps");
        }
        seed(d,dst,w,h,true);
    }
    for(bool alternate:{false,true}) {
        if(alternate) seed(d,src,w,h,true); // exercise cached FBOs with new contents
        glEnable(GL_SCISSOR_TEST); glScissor(0,0,1,1);
        require(copy(),"actual RHI color/depth transfer",&d);
        d.beginPass(pass(dst,false)); // production load semantics after transfer
        const auto loaded=names(); require(loaded.color==dn.color&&loaded.depth==dn.depth,"load original destination");
        d.endPass();
        Probe probe(w,h);
        const auto sc=probe.read(sn.color),sd=probe.read(sn.depth);
        const auto dc=probe.read(dn.color),dd=probe.read(dn.depth);
        verifyFixture(sc,sd,w,h,alternate);
        require(sc==dc,"all sampled color float bits identical");
        require(sd==dd,"all sampled depth float bits identical");
    }
    d.endFrame();
    require(d.waitForSubmittedGpuWork()&&d.gpuHealthy(),"GPU completion",&d);
    for(auto hnd:{src.color,src.depth,dst.color,dst.depth,wrong,plain,compare}) d.destroyTexture(hnd);
    clean("resource cleanup");
    std::printf("GLES capture transfer %dx%d %s PASS\n",w,h,format==PixelFormat::RGBA8?"RGBA8":"RGBA16F");
}
}
int main() {
    setenv("NEMI_GLES_GPU_TIMING","1",1);
    Context ctx;
    if(!ctx.init()){std::fprintf(stderr,"FAIL: EGL ES3 context unavailable\n");return 2;}
    try {
        GLint version=0;glGetIntegerv(GL_MAJOR_VERSION,&version);
        require(version>=3,"expected ES3");
        auto dev=createGLDevice(Backend::GLES3); require(bool(dev),"create production GLDevice");
        // Two independent tagged intervals. Missing extension is explicit;
        // a driver that accepts the query must deliver its tag, even on disjoint.
        bool timerAvailable=false;
        for(uint64_t tag:{101u,102u}){
            dev->beginFrame(16,16);
            require(dev->framebufferWidth()==16&&dev->framebufferHeight()==16,"size of the frame");
            const bool accepted=dev->timeGpuFrame(tag);
            if(accepted){
                timerAvailable=true;
                require(!dev->timeGpuFrame(tag+1000),"nested timer rejection");
                PassDesc p{};dev->beginPass(p);dev->endPass();
                require(dev->takeGpuTimings().empty(),"no result while timer active");
            }
            dev->endFrame();require(dev->waitForSubmittedGpuWork(),"timer frame completion");
            if(accepted){
                auto samples=dev->takeGpuTimings();
                require(samples.size()==1&&samples.front().tag==tag,"completed timer identity");
                const auto& t=samples.front();
                require(!t.valid||(std::isfinite(t.milliseconds)&&t.milliseconds>0),"valid GPU sample is positive");
                std::printf("GLES timer tag=%llu valid=%d ms=%.6f\\n",static_cast<unsigned long long>(tag),t.valid,t.milliseconds);
            }
        }
        if(!timerAvailable)std::puts("OPTIONAL SKIP GLES elapsed timer: unavailable");
        for(const auto& size:std::array<std::array<int,2>,3>{{{17,13},{127,65},{1200,540}}}) {
            run(*dev,size[0],size[1],PixelFormat::RGBA8);
            if(dev->supports(PixelFormat::RGBA16F)) run(*dev,size[0],size[1],PixelFormat::RGBA16F);
        }
        if(!dev->supports(PixelFormat::RGBA16F)) std::puts("OPTIONAL SKIP RGBA16F: not advertised by RHI");
        std::puts("GLES capture transfer acceptance PASS"); return 0;
    } catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}
}

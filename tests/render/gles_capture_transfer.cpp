// Native production Device::copyColorDepth acceptance, not a duplicate blit.
// EGL + raw GL are used only to prepare nonuniform fixtures and inspect the
// actual RHI attachments. No raw glBlitFramebuffer call in this test.
#include "engine/gfx/Gfx.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

using namespace aiverse::gfx;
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
void run(Device& d,int w,int h,PixelFormat format) {
    auto src=pair(d,w,h,format),dst=pair(d,w,h,format);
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
    Context ctx;
    if(!ctx.init()){std::fprintf(stderr,"FAIL: EGL ES3 context unavailable\n");return 2;}
    try {
        GLint version=0;glGetIntegerv(GL_MAJOR_VERSION,&version);
        require(version>=3,"expected ES3");
        auto dev=createGLDevice(Backend::GLES3); require(bool(dev),"create production GLDevice");
        for(const auto& size:std::array<std::array<int,2>,3>{{{17,13},{127,65},{1200,540}}}) {
            run(*dev,size[0],size[1],PixelFormat::RGBA8);
            if(dev->supports(PixelFormat::RGBA16F)) run(*dev,size[0],size[1],PixelFormat::RGBA16F);
        }
        if(!dev->supports(PixelFormat::RGBA16F)) std::puts("OPTIONAL SKIP RGBA16F: not advertised by RHI");
        std::puts("GLES capture transfer acceptance PASS"); return 0;
    } catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}
}

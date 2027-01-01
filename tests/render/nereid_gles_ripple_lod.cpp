// Native GLES probe of the exact shared production ripple LOD helper.
#include "engine/render/shaders/generated/lit.h"
#include "tests/render/metal_functions.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
namespace {
void require(bool ok,const char* why){if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
GLuint compile(GLenum type,const std::string& code){
    GLuint s=glCreateShader(type);const char* p=code.c_str();glShaderSource(s,1,&p,nullptr);glCompileShader(s);
    GLint ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);char log[4096]={};
    if(!ok)glGetShaderInfoLog(s,sizeof(log),nullptr,log);
    require(ok,log);return s;
}
}
int main(){
    auto display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
    require(eglInitialize(display,nullptr,nullptr)&&eglBindAPI(EGL_OPENGL_ES_API),"EGL init");
    const EGLint attr[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
    EGLConfig config{};EGLint count=0;require(eglChooseConfig(display,attr,&config,1,&count)&&count==1,"EGL config");
    const EGLint size[]={EGL_WIDTH,1,EGL_HEIGHT,1,EGL_NONE},version[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    auto surface=eglCreatePbufferSurface(display,config,size);auto context=eglCreateContext(display,config,EGL_NO_CONTEXT,version);
    require(surface!=EGL_NO_SURFACE&&context!=EGL_NO_CONTEXT&&eglMakeCurrent(display,surface,surface,context),"EGL context");
    const auto vs=compile(GL_VERTEX_SHADER,"#version 300 es\nvoid main(){vec2 p=vec2(float((gl_VertexID<<1)&2),float(gl_VertexID&2));gl_Position=vec4(p*2.0-1.0,0,1);}");
    const std::string metal=nemi::render::lit::whole::kMetal;
    const std::string fs=std::string("#version 300 es\nprecision highp float;precision highp int;\n#define NEMI_MOBILE_SINGLE_COMPARE 1\n#define NEMI_NEREID_OPTICS_LOD 1\n")+
        metalFunction(metal,"float ring_seen")+metalFunction(metal,"float2 wide_ring")+
        "uniform float footprint;uniform float radius;uniform float radial;out vec4 color;void main(){float v=ring_seen(footprint,radius);color=vec4(wide_ring(radial,footprint,v),v,1);}";
    const auto frag=compile(GL_FRAGMENT_SHADER,fs);GLuint p=glCreateProgram();glAttachShader(p,vs);glAttachShader(p,frag);glLinkProgram(p);
    GLint linked=0;glGetProgramiv(p,GL_LINK_STATUS,&linked);require(linked,"link helper probe");
    glUseProgram(p);glDisable(GL_DITHER);glViewport(0,0,1,1);
    const auto fp=glGetUniformLocation(p,"footprint"),rr=glGetUniformLocation(p,"radius"),rad=glGetUniformLocation(p,"radial");
    unsigned checks=0;
    for(float radius:{0.f,.5f,4.f,24.f})for(int n=0;n<=40;++n){
        const float footprint=float(n)*.25f;glUniform1f(fp,footprint);glUniform1f(rr,radius);
        const float t=std::fmin(1.f,std::fmax(0.f,(footprint/std::fmax(radius+.5f,.5f)-1.f)/3.f));
        const float v=1.f-t*t*(3.f-2.f*t),s=1.f+footprint*footprint/3.f;
        for(float r:{-2.f,-.5f,0.f,.5f,2.f}){
            glUniform1f(rad,r);glDrawArrays(GL_TRIANGLES,0,3);
            std::array<unsigned char,4> px{};glReadPixels(0,0,1,1,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
            const float e=v/std::sqrt(s)*std::exp(-2.f*r*r/s);
            require(std::abs(float(px[0])/255.f-e)<=1.1f/255.f,"filtered envelope reference");
            require(std::abs(float(px[1])/255.f-e/s)<=1.1f/255.f,"filtered gradient reference");
            require(std::abs(float(px[2])/255.f-v)<=1.1f/255.f,"subpixel visibility reference");
            if(v==0.f)require(px[0]==0&&px[1]==0&&px[2]==0,"subpixel zero");
            ++checks;
        }
    }
    require(glGetError()==GL_NO_ERROR,"GL error");
    glDeleteProgram(p);glDeleteShader(vs);glDeleteShader(frag);
    eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(display,surface);eglDestroyContext(display,context);eglTerminate(display);
    std::printf("PASS ripple LOD GPU helper: %u samples\n",checks);
}

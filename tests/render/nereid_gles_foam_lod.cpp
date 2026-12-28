// Native GLES probe of the exact shared production foam LOD helper.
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
    const std::string lit=nemi::render::lit::whole::kFragment; // its functions, with another main
    const std::string fs=std::string("#version 300 es\nprecision highp float;precision highp int;\n#define NEMI_MOBILE_SINGLE_COMPARE 1\n#define NEMI_NEREID_OPTICS_LOD 1\n#define NEMI_HDR 0\n")+
        lit.substr(0,lit.find("void main()"))+metalFunction(metal,"float4 foam_weights")+
        "uniform float footprint;uniform float detail;uniform int route;void main(){vec4 w=foam_weights(footprint);if(route==0){_fs2p_location0=w;return;}float f=seen_foam(vec2(12.37,-8.19),vec2(.9,-.3),2.0,detail,w);float c=mix(foam_mean(detail),smoothstep(.48,.78,f),w.y);_fs2p_location0=vec4(f,c,w.y,1);}";
    const auto frag=compile(GL_FRAGMENT_SHADER,fs);GLuint p=glCreateProgram();glAttachShader(p,vs);glAttachShader(p,frag);glLinkProgram(p);
    GLint linked=0;glGetProgramiv(p,GL_LINK_STATUS,&linked);require(linked,"link helper probe");
    glUseProgram(p);glDisable(GL_DITHER);glViewport(0,0,1,1);
    const auto fp=glGetUniformLocation(p,"footprint"),dt=glGetUniformLocation(p,"detail"),route=glGetUniformLocation(p,"route");
    std::array<unsigned char,4> previous{255,255,255,255};
    for(int n=0;n<=200;++n){
        float x=float(n)/100.f;glUniform1f(fp,x);glUniform1i(route,0);
        glDrawArrays(GL_TRIANGLES,0,3);std::array<unsigned char,4> px{};
        glReadPixels(0,0,1,1,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
        require(px[0]>=px[1]&&px[1]>=px[2]&&px[2]>=px[3],"fine octaves fade first");
        for(int i=0;i<4;++i){
            require(px[i]<=previous[i],"weight monotonic");
            require(int(previous[i])-int(px[i])<=18,"weight smooth");
        }
        if(n==0)require(px==std::array<unsigned char,4>{255,255,255,255},"near full weights");
        if(n>=110)require(px[1]==0&&px[2]==0&&px[3]==0,"unresolved base/octaves disabled");
        previous=px;
    }
    glUniform1f(fp,2.f);glUniform1i(route,1);
    for(int detail=0;detail<=2;++detail){
        glUniform1f(dt,float(detail));glDrawArrays(GL_TRIANGLES,0,3);
        std::array<unsigned char,4> px{};glReadPixels(0,0,1,1,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
        const int expected=detail==0?56:detail==1?46:41;
        require(std::abs(int(px[0])-128)<=1&&std::abs(int(px[1])-expected)<=1&&px[2]==0,"unresolved field and mean coverage");
    }
    require(glGetError()==GL_NO_ERROR,"GL error");
    glDeleteProgram(p);glDeleteShader(vs);glDeleteShader(frag);
    eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(display,surface);eglDestroyContext(display,context);eglTerminate(display);
    std::puts("PASS foam LOD GPU helper: 201 footprints plus three coverage levels");
}

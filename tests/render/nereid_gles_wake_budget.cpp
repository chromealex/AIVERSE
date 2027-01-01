// Direct GPU execution of the same GLSL weight helper used by lit.fdg.
#include "engine/render/shaders/generated/lit.h"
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
    if(!ok)glGetShaderInfoLog(s,sizeof(log),nullptr,log);require(ok,log);return s;
}
}
int main(){
    EGLDisplay display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
    require(eglInitialize(display,nullptr,nullptr)&&eglBindAPI(EGL_OPENGL_ES_API),"EGL init");
    const EGLint attr[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
    EGLConfig config{};EGLint count=0;require(eglChooseConfig(display,attr,&config,1,&count)&&count==1,"EGL config");
    const EGLint size[]={EGL_WIDTH,16,EGL_HEIGHT,1,EGL_NONE},version[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    auto surface=eglCreatePbufferSurface(display,config,size);auto context=eglCreateContext(display,config,EGL_NO_CONTEXT,version);
    require(surface!=EGL_NO_SURFACE&&context!=EGL_NO_CONTEXT&&eglMakeCurrent(display,surface,surface,context),"EGL context");
    const auto vs=compile(GL_VERTEX_SHADER,"#version 300 es\nvoid main(){vec2 p=vec2(float((gl_VertexID<<1)&2),float(gl_VertexID&2));gl_Position=vec4(p*2.0-1.0,0,1);}");
    const std::string lit=nemi::render::lit::whole::kFragment; // its functions, with another main
    const std::string fs=std::string("#version 300 es\nprecision highp float;precision highp int;\n#define NEMI_MOBILE_SINGLE_COMPARE 1\n#define NEMI_NEREID_OPTICS_LOD 1\n#define NEMI_HDR 0\n")+
        lit.substr(0,lit.find("void main()"))+
        "uniform float footprint;uniform int taps;void main(){int i=int(gl_FragCoord.x);float w=i<taps?place_weight(i,taps,fewer_places(footprint,taps)):0.0;_fs2p_location0=vec4(w/4.0,w>0.0?1.0:0.0,0,1);}";
    const auto frag=compile(GL_FRAGMENT_SHADER,fs);GLuint p=glCreateProgram();glAttachShader(p,vs);glAttachShader(p,frag);glLinkProgram(p);
    GLint linked=0;glGetProgramiv(p,GL_LINK_STATUS,&linked);require(linked,"link helper probe");
    glUseProgram(p);glDisable(GL_DITHER);glViewport(0,0,16,1);
    const auto fp=glGetUniformLocation(p,"footprint"),tc=glGetUniformLocation(p,"taps");
    for(int taps:{4,8,16}){
        glUniform1i(tc,taps);
        std::array<float,16> previous{};
        for(int n=0;n<=160;++n){
            const float footprint=float(n)/100.f;glUniform1f(fp,footprint);glDrawArrays(GL_TRIANGLES,0,3);
            std::array<unsigned char,64> px{};glReadPixels(0,0,16,1,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
            float total=0;int active=0;
            for(int i=0;i<16;++i){
                const float weight=4.f*float(px[4*i])/255.f;total+=weight;active+=px[4*i+1]==255;
                if(i>=taps)require(weight==0,"out-of-range tap");
                if(n>0)require(std::abs(weight-previous[i])<.17f,"weight transition discontinuity");
                previous[i]=weight;
            }
            require(std::abs(total-float(taps))<=float(taps)*2.1f/255.f,"quadrature weight conservation");
            require(px[1]==255&&px[4*(taps-1)+1]==255,"endpoint retained");
            const int expected=taps==16&&n>=120?4:taps>4&&n>=80?(taps==16&&n>80?8: taps/2):taps;
            // Intermediate nonzero weights can quantize to zero in red;
            // green independently encodes whether the real loop fetches.
            require(active==expected,"adaptive tap count");
        }
    }
    require(glGetError()==GL_NO_ERROR,"GL error");
    glDeleteProgram(p);glDeleteShader(vs);glDeleteShader(frag);
    eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(display,surface);eglDestroyContext(display,context);eglTerminate(display);
    std::puts("PASS wake budget GPU helper: 483 footprint/count combinations");
}

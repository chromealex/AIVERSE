// Opt-in EGL test. Build with C++20, the repository include root, EGL and GLESv3.
// An optional argument supplies a previously exported fragment text of lit.fdg.
// --profile: synchronized fragment-only timing at 1200x540; no scene capture or FPS claim.
// --wave-lod / --optics-lod / --combined-lod: fixed-time image comparisons.
// Add -profile to also time both variants.
// --refraction-reuse: exact same-optics A/B with real nearest depth and route probes.
// --mobile-lite: the lite NEREID program (NEMI_NEREID_MOBILE_LITE) must match the mobile program
//   exactly for every eligible packet (no local flow, whitewater, contact wake or cascade).
// --variant-profile: GPU throughput of the mobile variants (back-to-back full-coverage draws at 1200x540,
//   one glFinish per batch, interleaved rounds); indicative synthetic ms per draw, not FPS.
#include "engine/gfx/ColorSpace.h"
#include "engine/render/shaders/generated/lit.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

namespace {
int width=256, height=144;
using Vec=std::array<float,4>;
using Image=std::vector<unsigned char>;
using nemi::render::lit::whole::kVertex;
const std::string kFragment=nemi::render::lit::whole::kFragment;
void require(bool ok, const char* message) {
    if (!ok) { std::fprintf(stderr,"FAIL: %s\n",message); std::exit(1); }
}

GLuint program(bool hdr, bool mobile, bool hardware, const std::string& fragment,bool waveLod=false,bool opticsLod=false,
               bool disableReuse=false,bool probeReuse=false,bool disableWakeBudget=false,bool disableFoamLod=false,bool disableRippleLod=false,
               bool lite=false,bool basecolor=false) {
    const std::string prefix=std::string("#version 300 es\nprecision highp float;\nprecision highp int;\n")+
        (hardware ? "#define NEMI_HW_SHADOW 1\n" : "")+nemi::gfx::colorShaderPrefix(false,hdr);
    GLuint p=glCreateProgram();
    for (auto type : {GL_VERTEX_SHADER,GL_FRAGMENT_SHADER}) {
        GLuint shader=glCreateShader(type);
        const auto source=prefix+(type==GL_VERTEX_SHADER ? std::string(kVertex) :
            std::string(mobile ? "#define NEMI_MOBILE_SINGLE_COMPARE 1\n" : "")+
            (waveLod ? "#define NEMI_NEREID_WAVE_LOD 1\n" : "")+
            (opticsLod ? "#define NEMI_NEREID_OPTICS_LOD 1\n" : "")+
            (disableReuse ? "#define NEMI_NEREID_REFRACTION_REUSE_DISABLED 1\n" : "")+
            (probeReuse ? "#define NEMI_NEREID_REFRACTION_REUSE_PROBE 1\n" : "")+
            (disableWakeBudget ? "#define NEMI_NEREID_WAKE_BUDGET_DISABLED 1\n" : "")+
            (disableFoamLod ? "#define NEMI_NEREID_FOAM_LOD_DISABLED 1\n" : "")+
            (disableRippleLod ? "#define NEMI_NEREID_RIPPLE_LOD_DISABLED 1\n" : "")+
            (lite ? "#define NEMI_NEREID_MOBILE_LITE 1\n" : "")+
            (basecolor ? "#define NEMI_NEREID_SHOW_BASECOLOR 1\n" : "")+fragment);
        const char* code=source.c_str();
        glShaderSource(shader,1,&code,nullptr);
        glCompileShader(shader);
        GLint ok=0;
        glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);
        char log[4096]={};
        if (!ok) glGetShaderInfoLog(shader,sizeof(log),nullptr,log);
        require(ok,log);
        glAttachShader(p,shader);
        glDeleteShader(shader);
    }
    glLinkProgram(p);
    GLint linked=0;
    glGetProgramiv(p,GL_LINK_STATUS,&linked);
    char log[4096]={};
    if (!linked) glGetProgramInfoLog(p,sizeof(log),nullptr,log);
    require(linked,log);
    glUseProgram(p);
    for (int i=0;i<7;++i)
        glUniform1i(glGetUniformLocation(p,("tex"+std::to_string(i)).c_str()),i);
    for (int i=0;i<3;++i) {
        GLuint block=glGetUniformBlockIndex(p,("U"+std::to_string(i)).c_str());
        if(block==GL_INVALID_INDEX){require(probeReuse,"missing production uniform block");continue;}
        glUniformBlockBinding(p,block,i);
    }
    return p;
}

void inputs(bool hardware, GLuint& vbo, GLuint (&textures)[7],bool nearestDepth=false,bool realDepth=false) {
    const float plane[]={-12,0,-8, 12,0,-8, -12,0,8, 12,0,8};
    glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(plane),plane,GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,0,nullptr);
    glVertexAttrib3f(1,0,1,0);
    glVertexAttrib4f(2,.14f,.48f,.66f,.94f);
    glBindBuffer(GL_ARRAY_BUFFER,0);
    glGenTextures(7,textures);
    for (int i=0;i<7;++i) {
        glActiveTexture(GL_TEXTURE0+i);
        glBindTexture(GL_TEXTURE_2D,textures[i]);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        if (i==0 && hardware) {
            std::array<unsigned short,64*64> depth{};
            for (size_t j=0;j<depth.size();++j) depth[j]=static_cast<unsigned short>((j%64)*1024);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_MODE,GL_COMPARE_REF_TO_TEXTURE);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_FUNC,GL_LEQUAL);
            glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT16,64,64,0,GL_DEPTH_COMPONENT,GL_UNSIGNED_SHORT,depth.data());
            continue;
        }
        if(i==5&&nearestDepth){
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
            if(realDepth){
                std::array<uint32_t,64*64> depth{};
                for(int y=0;y<64;++y)for(int x=0;x<64;++x){
                    // Nonuniform depth, sharp submerged/land boundaries
                    // and sky rejection; normalized 32-bit upload to Depth24.
                    const unsigned d=(y/8)%4==3?255u:unsigned(112+2*x+(y%3));
                    depth[size_t(y)*64+x]=uint32_t(uint64_t(d)*0xffffffffull/255u);
                }
                glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,64,64,0,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,depth.data());
                continue;
            }
        }
        Image data(64*64*4);
        for (int y=0;y<64;++y) for (int x=0;x<64;++x) {
            auto* pixel=data.data()+4*(64*y+x);
            // Depth spans emergent land, foam and deep water. Flow varies in X and Z.
            pixel[0]=i==5 ? 120+2*x : 4*x;
            pixel[1]=4*y;
            pixel[2]=i==6 ? x+y : 178;
            pixel[3]=255;
        }
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,64,64,0,GL_RGBA,GL_UNSIGNED_BYTE,data.data());
    }
}

// Time the actual production fragment path on the same EGL surface and uniforms.
// glFinish includes CPU submission/wait and driver overhead, not GPU timestamps.
// Clearing and readback are outside the timed interval. Scissor changes coverage,
// not the projection, texture sizes or uniform data.
void profileDraws(int mode) {
    using Clock=std::chrono::steady_clock;
    constexpr int warmup=5, samples=21;
    glEnable(GL_SCISSOR_TEST);
    for (int divisor : {4,2,1}) {
        const int w=width/divisor,h=height/divisor;
        glScissor((width-w)/2,(height-h)/2,w,h);
        auto measure=[]() {
            glClear(GL_COLOR_BUFFER_BIT);
            glFinish();
            const auto start=Clock::now();
            glDrawArrays(GL_TRIANGLE_STRIP,0,4);
            glFinish();
            return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
        };
        for (int i=0;i<warmup;++i) (void)measure();
        std::array<double,samples> ms{};
        for (auto& sample : ms) sample=measure();
        std::sort(ms.begin(),ms.end());
        require(glGetError()==GL_NO_ERROR,"profile draw");
        std::printf("profile mode=%d coverage=%dx%d pixels=%d samples=%d sync_wall_ms_p50=%.6f p90=%.6f\n",
                    mode,w,h,w*h,samples,ms[samples/2],ms[(samples-1)*9/10]);
        std::fflush(stdout);
    }
    glDisable(GL_SCISSOR_TEST);
}

Image render(GLuint p,float time,int mode,bool profile=false,float scale=1.f,
             float cameraHeight=8.f,float waterTag=-1.f,bool flip=false,float wakeDetail=2.f,float rapidScale=1.f,float rippleRadius=4.f,bool directionalWake=true,
             int throughputDraws=0,double* throughputMs=nullptr,bool packedRipples=false) {
    // std140 offsets are vec4 slots in NEMI_GLSL_BLOCKS and NEMI_GLSL_LIGHTS.
    std::array<Vec,42> draw{};
    std::array<Vec,29> frame{};
    std::array<Vec,83> lights{};
    for (int i=0;i<4;++i) draw[i][i]=1;
    draw[0][0]=draw[2][2]=scale;
    draw[4]={.35f,.6f,.8f,.9f};
    draw[5]={waterTag,.9f,1,.7f};
    // Profile-only constant-color debug branch: submission/fill reference.
    if (mode<0) draw[5][0]=2.f;
    draw[38]={2,1,.4f,.6f};
    if (mode==4) {
        // Three events with gaps (slots 3, 9, 15); the lite program gets them packed first (0, 1, 2)
        // as Renderer3D uploads them for it.
        const int slots[3]={packedRipples?0:3,packedRipples?1:9,packedRipples?2:15};
        draw[6+slots[0]]={-3,1,rippleRadius*.5f,.35f}; draw[22+slots[0]]={0,0,0,0};
        draw[6+slots[1]]={4,-2,rippleRadius,.45f};    draw[22+slots[1]]={-.6f,.8f,1.1f,1};
        draw[6+slots[2]]={0,0,rippleRadius,.55f};     draw[22+slots[2]]={.8f,.6f,1.3f,directionalWake?1.f:0.f};
        draw[40]={.8f,.9f,1,wakeDetail};
    } else if (mode>=2) {
        draw[6+15]={0,0,rippleRadius,.55f};
        draw[22+15]={.8f,.6f,1.3f,directionalWake?1.f:0.f};
        draw[39]={.9f,-.3f,.7f,rapidScale};
        draw[40]={.8f,.9f,1,wakeDetail};
    }
    if (mode==3) draw[41]={-12*scale,-8*scale,1.f/(24*scale),1.f/(16*scale)};
    // Orthographic XZ surface with matched inverse for depth reconstruction.
    frame[0][0]=1.f/(12*scale); frame[1][2]=-1.f/8; frame[2][1]=1.f/(8*scale); frame[3][3]=1;
    std::copy_n(frame.begin(),4,frame.begin()+4);
    frame[8][0]=12*scale; frame[9][2]=8*scale; frame[10][1]=-8; frame[11][3]=1;
    frame[12]={-.5f,.8f,-.3f,1};
    frame[13]={1,.9f,.8f,1};
    frame[14]={.55f,.65f,.8f,1};
    frame[15]={.13f,.15f,.2f,1};
    frame[16]={.2f,.4f,.6f,.001f};
    frame[17]={0,cameraHeight,4,time};
    frame[18]={flip?1.f:0.f,.5f,.5f,1.f/64};
    frame[19]={1,1,0,0};
    frame[22]={0,-1,0,mode>0 ? .25f : 0.f};
    lights[2]={.1f,.2f,.4f,.3f};
    lights[3]={.4f,.5f,1.f/width,1.f/height};
    GLuint buffers[3];
    glGenBuffers(3,buffers);
    auto upload=[&](int i,const auto& data) {
        glBindBuffer(GL_UNIFORM_BUFFER,buffers[i]);
        glBufferData(GL_UNIFORM_BUFFER,sizeof(data),data.data(),GL_STREAM_DRAW);
        glBindBufferBase(GL_UNIFORM_BUFFER,i,buffers[i]);
    };
    upload(0,draw); upload(1,frame); upload(2,lights);
    glUseProgram(p);
    if (profile) profileDraws(mode);
    if (throughputDraws>0 && throughputMs) {
        // Keep the GPU busy (clocks up): one batch of back-to-back draws, one wait.
        glClear(GL_COLOR_BUFFER_BIT);
        glFinish();
        const auto start=std::chrono::steady_clock::now();
        for (int i=0;i<throughputDraws;++i) glDrawArrays(GL_TRIANGLE_STRIP,0,4);
        glFinish();
        *throughputMs=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()/throughputDraws;
    }
    glClear(GL_COLOR_BUFFER_BIT);
    glDrawArrays(GL_TRIANGLE_STRIP,0,4);
    Image image(width*height*4);
    glReadPixels(0,0,width,height,GL_RGBA,GL_UNSIGNED_BYTE,image.data());
    require(glGetError()==GL_NO_ERROR,"GLES draw or readback");
    glDeleteBuffers(3,buffers);
    return image;
}
}

int main(int argc,char** argv) {
    require(argc<=2,"usage: nereid_gles_parity [reference-shader | --profile | --{wave,optics,combined}-lod[-profile] | --refraction-reuse | --wake-budget | --foam-lod | --ripple-lod | --mobile-lite | --variant-profile]");
    const std::string option=argc==2?argv[1]:"";
    const bool profile=option=="--profile";
    const bool refractionReuse=option=="--refraction-reuse";
    const bool wakeBudget=option=="--wake-budget";
    const bool foamLod=option=="--foam-lod";
    const bool rippleLod=option=="--ripple-lod";
    const bool mobileLite=option=="--mobile-lite";
    const bool variantProfile=option=="--variant-profile";
    const bool combined=option=="--combined-lod"||option=="--combined-lod-profile";
    const bool waveLod=combined||option=="--wave-lod"||option=="--wave-lod-profile";
    const bool opticsLod=combined||option=="--optics-lod"||option=="--optics-lod-profile";
    const bool lodProfile=option=="--wave-lod-profile"||option=="--optics-lod-profile"||option=="--combined-lod-profile";
    const bool lod=waveLod||opticsLod;
    if (profile||lodProfile||variantProfile) { width=1200; height=540; }
    std::string reference=kFragment;
    if (argc==2 && !profile && !lod && !refractionReuse && !wakeBudget && !foamLod && !rippleLod && !mobileLite && !variantProfile) {
        std::ifstream input(argv[1]);
        reference.assign(std::istreambuf_iterator<char>(input),{});
        require(!reference.empty(),"empty reference shader");
    }
    auto display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
    require(eglInitialize(display,nullptr,nullptr) && eglBindAPI(EGL_OPENGL_ES_API),"EGL display");
    const EGLint attributes[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
    EGLConfig config{};
    EGLint count=0;
    require(eglChooseConfig(display,attributes,&config,1,&count) && count==1,"EGL config");
    const EGLint size[]={EGL_WIDTH,width,EGL_HEIGHT,height,EGL_NONE};
    const EGLint version[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    auto surface=eglCreatePbufferSurface(display,config,size);
    auto context=eglCreateContext(display,config,EGL_NO_CONTEXT,version);
    require(surface!=EGL_NO_SURFACE && context!=EGL_NO_CONTEXT &&
            eglMakeCurrent(display,surface,surface,context),"EGL context");
    std::printf("GPU %s\n",glGetString(GL_RENDERER));
    EGLint actualWidth=0,actualHeight=0;
    require(eglQuerySurface(display,surface,EGL_WIDTH,&actualWidth) &&
            eglQuerySurface(display,surface,EGL_HEIGHT,&actualHeight) &&
            actualWidth==width && actualHeight==height,"EGL pbuffer dimensions");
    glViewport(0,0,width,height);
    glDisable(GL_DITHER);
    int worst=0;
    bool filteredDifference=false;
    bool foamDifference=false,rippleDifference=false;
    uint64_t freshSamples=0,reusedTexels=0,reusedPositions=0;
    int liteImages=0;
    if (variantProfile) {
        // Synthetic GPU throughput of the NEREID mobile variants on one plane (hardware shadow compare, LDR).
        GLuint vbo=0, textures[7]={};
        inputs(true,vbo,textures,true,true);
        struct Variant { const char* name; GLuint program; int mode; };
        const GLuint mobile=program(false,true,true,kFragment);
        const GLuint lite=program(false,true,true,kFragment,false,false,false,false,false,false,false,true);
        const GLuint liteWave=program(false,true,true,kFragment,true,false,false,false,false,false,false,true);
        const GLuint liteOptics=program(false,true,true,kFragment,false,true,false,false,false,false,false,true);
        const GLuint liteCombined=program(false,true,true,kFragment,true,true,false,false,false,false,false,true);
        const GLuint mobileCombined=program(false,true,true,kFragment,true,true);
        const GLuint basecolor=program(false,true,true,kFragment,false,false,false,false,false,false,false,false,true);
        for (float scale : {1.f,16.f}) for (int mode : {0,1,4}) {
            const float cameraHeight=scale==1.f?8.f:60.f;
            const std::vector<Variant> variants={{"fill",mobile,-1},{"mobile",mobile,mode},{"lite",lite,mode},
                {"lite_wave",liteWave,mode},{"lite_optics",liteOptics,mode},{"lite_combined",liteCombined,mode},
                {"mobile_combined",mobileCombined,mode},{"basecolor",basecolor,mode}};
            const float tag=scale==1.f?-1.f:-1.25f;   // far plane: governor/LOD marker as on ring packets
            std::vector<std::vector<double>> ms(variants.size());
            for (int round=0;round<5;++round) for (size_t v=0;v<variants.size();++v) {
                double t=0;
                const bool packed=std::string(variants[v].name).rfind("lite",0)==0;
                (void)render(variants[v].program,1.5f,variants[v].mode,false,scale,cameraHeight,tag,false,2.f,1.f,4.f,true,12,&t,packed);
                ms[v].push_back(t);
            }
            for (size_t v=0;v<variants.size();++v) {
                std::sort(ms[v].begin(),ms[v].end());
                std::printf("variant-profile scale=%.0f mode=%d variant=%s ms_per_draw_p50=%.3f min=%.3f max=%.3f\n",
                            scale,mode,variants[v].name,ms[v][2],ms[v][0],ms[v][4]);
            }
            std::fflush(stdout);
        }
        for (GLuint p : {mobile,lite,liteWave,liteOptics,liteCombined,mobileCombined,basecolor}) glDeleteProgram(p);
        glDeleteBuffers(1,&vbo);
        glDeleteTextures(7,textures);
        eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
        eglDestroySurface(display,surface);
        eglDestroyContext(display,context);
        eglTerminate(display);
        std::puts("VARIANT PROFILE COMPLETE (synthetic GPU throughput; no scene capture, not FPS)");
        return 0;
    }
    for (bool hardware : {false,true}) for (bool hdr : {false,true}) {
        GLuint vbo=0, textures[7]={};
        inputs(hardware,vbo,textures,opticsLod||refractionReuse||wakeBudget||foamLod||rippleLod,refractionReuse||wakeBudget||foamLod||rippleLod);
        auto before=profile ? 0u : program(hdr,argc==2,hardware,reference,false,refractionReuse||wakeBudget||foamLod||rippleLod,refractionReuse,false,wakeBudget,foamLod,rippleLod);
        auto after=program(hdr,true,hardware,kFragment,waveLod,opticsLod||refractionReuse||wakeBudget||foamLod||rippleLod);
        if (mobileLite) {
            // Every eligible packet: still/drifting water with optics, ripples and wakes, both reflection
            // planes, near and far (LOD-marked) footprints, all four LOD program variants.
            for(bool wave:{false,true})for(bool optics:{false,true}){
                const GLuint mobile=program(hdr,true,hardware,kFragment,wave,optics);
                const GLuint lite=program(hdr,true,hardware,kFragment,wave,optics,false,false,false,false,false,true);
                for(float tag:{-1.f,-1.25f,-2.f,-2.25f})for(float scale:{1.f,16.f,64.f})for(int mode:{0,1,4})
                    for(float time:{0.f,1.5f,4.5f}){
                        const float cameraHeight=scale==1.f?8.f:200.f;
                        auto a=render(mobile,time,mode,false,scale,cameraHeight,tag);
                        auto b=render(lite,time,mode,false,scale,cameraHeight,tag,false,2.f,1.f,4.f,true,0,nullptr,true);
                        require(a==b,"lite NEREID program differs from the mobile program on an eligible packet");
                        ++liteImages;
                    }
                std::printf("mobile-lite hw=%d hdr=%d wave=%d optics=%d exact\n",hardware,hdr,wave,optics);
                glDeleteProgram(mobile);glDeleteProgram(lite);
            }
        } else if (rippleLod) {
            for(float tag:{-1.f,-1.25f})for(float scale:{1.f,4.f,12.f,64.f})
                for(float radius:{.5f,4.f,24.f})for(bool wake:{false,true}){
                    const float cameraHeight=scale==1.f?8.f:200.f;
                    auto a=render(before,1.5f,2,false,scale,cameraHeight,tag,false,2.f,1.f,radius,wake);
                    auto b=render(after,1.5f,2,false,scale,cameraHeight,tag,false,2.f,1.f,radius,wake);
                    if(tag==-1.f||scale==1.f)require(a==b,"near/unmarked ripple drift");
                    uint64_t sum=0;int peak=0;size_t alphaChanged=0;
                    for(size_t i=0;i<a.size();++i){
                        if(i%4==3){alphaChanged+=a[i]!=b[i];continue;}
                        const int delta=std::abs(int(a[i])-int(b[i]));sum+=delta;peak=std::max(peak,delta);
                    }
                    if(scale==64.f&&tag==-1.25f)require(alphaChanged==0,"zero-distortion ripple alpha drift");
                    if(tag==-1.25f&&scale>1.f)rippleDifference|=peak>0;
                    std::printf("ripple-lod hw=%d hdr=%d tag=%.2f scale=%.0f radius=%.1f wake=%d peak=%d mean=%.6f alphaChanged=%zu\n",
                                hardware,hdr,tag,scale,radius,wake,peak,double(sum)/a.size(),alphaChanged);
                }
        } else if (foamLod) {
            for(float tag:{-1.f,-1.25f})for(float scale:{1.f,8.f,32.f,64.f})
                for(float detail:{0.f,1.f,2.f})for(int mode:{2,3})
                    for(float rapidScale:{0.5f,2.f}){
                    const float cameraHeight=scale==1.f?8.f:200.f;
                    auto a=render(before,1.5f,mode,false,scale,cameraHeight,tag,false,detail,rapidScale);
                    auto b=render(after,1.5f,mode,false,scale,cameraHeight,tag,false,detail,rapidScale);
                    if(tag==-1.f||scale==1.f)require(a==b,"near/unmarked foam drift");
                    uint64_t sum=0;int peak=0;size_t alphaChanged=0;
                    for(size_t i=0;i<a.size();++i){
                        if(i%4==3){alphaChanged+=a[i]!=b[i];continue;}
                        const int delta=std::abs(int(a[i])-int(b[i]));sum+=delta;peak=std::max(peak,delta);
                    }
                    if(scale==64.f&&tag==-1.25f)require(alphaChanged==0,"distant zero-distortion alpha drift");
                    if(tag==-1.25f&&scale>1.f)foamDifference|=peak>0;
                    std::printf("foam-lod hw=%d hdr=%d tag=%.2f scale=%.0f detail=%.0f mode=%d rapidScale=%.1f peak=%d mean=%.6f alphaChanged=%zu\n",
                                hardware,hdr,tag,scale,detail,mode,rapidScale,peak,double(sum)/a.size(),alphaChanged);
                }
        } else if (wakeBudget) {
            for(float tag:{-1.f,-1.25f})for(float scale:{1.f,6.f,10.f,14.f,64.f})
                for(float detail:{0.f,1.f,2.f})for(int mode:{2,3}){
                    const float cameraHeight=scale==1.f?8.f:200.f;
                    auto a=render(before,1.5f,mode,false,scale,cameraHeight,tag,false,detail);
                    auto b=render(after,1.5f,mode,false,scale,cameraHeight,tag,false,detail);
                    if(tag==-1.f||scale==1.f||detail==0.f||scale==64.f)
                        require(a==b,"near/unmarked/four-tap/faded wake drift");
                    uint64_t sum=0;int peak=0;
                    for(size_t i=0;i<a.size();++i){
                        if(i%4==3)require(a[i]==b[i],"wake budget changed shoreline alpha");
                        else {const int delta=std::abs(int(a[i])-int(b[i]));sum+=delta;peak=std::max(peak,delta);}
                    }
                    std::printf("wake-budget hw=%d hdr=%d tag=%.2f scale=%.0f detail=%.0f mode=%d peak=%d mean=%.6f\n",
                                hardware,hdr,tag,scale,detail,mode,peak,double(sum)/a.size());
                }
        } else if (refractionReuse) {
            auto probe=program(hdr,true,hardware,kFragment,false,true,false,true);
            for(float tag:{-1.f,-1.25f})for(float scale:{1.f,8.f,12.f,16.f,64.f})
                for(bool flip:{false,true})for(int mode:{1,3}){
                    const float cameraHeight=scale==1.f?8.f:200.f;
                    auto a=render(before,1.5f,mode,false,scale,cameraHeight,tag,flip);
                    auto b=render(after,1.5f,mode,false,scale,cameraHeight,tag,flip);
                    require(a==b,"same-optics refraction reuse changed image");
                    auto route=render(probe,1.5f,mode,false,scale,cameraHeight,tag,flip);
                    for(size_t i=0;i<route.size();i+=4){
                        freshSamples+=route[i]==255&&route[i+1]==0&&route[i+2]==0;
                        reusedTexels+=route[i]==0&&route[i+1]==255&&route[i+2]==0;
                        reusedPositions+=route[i]==0&&route[i+1]==0&&route[i+2]==255;
                    }
                    std::printf("refraction-reuse hw=%d hdr=%d tag=%.2f scale=%.0f flip=%d mode=%d exact\n",
                                hardware,hdr,tag,scale,flip,mode);
                }
            glDeleteProgram(probe);
        } else if (lod) {
            std::printf("LOD variant waves=%d optics=%d\n",waveLod,opticsLod);
            // Orthographic fixtures vary projected metres/pixel independently
            // of camera height. The far candidates retain identical geometry.
            for (float tag : {-1.f,-1.25f,-2.f,-2.25f}) {
                const bool marked=tag==-1.25f||tag==-2.25f;
                for (float scale : {1.f,64.f,256.f}) {
                    const float cameraHeight=scale==1.f?8.f:200.f;
                    for (int mode : {0,1,2,3}) for (float time : {0.f,1.5f,4.5f}) {
                        // Limit timing to marked near/far endpoints, one fixed
                        // time and two modes; the image sweep is always complete.
                        const bool timed=lodProfile&&marked&&(scale!=64.f)&&time==1.5f&&(mode==1||mode==3);
                        if(timed)std::printf("wave-lod timing variant=full hw=%d hdr=%d tag=%.2f scale=%.0f\n",hardware,hdr,tag,scale);
                        auto a=render(before,time,mode,timed,scale,cameraHeight,tag);
                        if(timed)std::printf("wave-lod timing variant=filtered hw=%d hdr=%d tag=%.2f scale=%.0f\n",hardware,hdr,tag,scale);
                        auto b=render(after,time,mode,timed,scale,cameraHeight,tag);
                        int peak=0;uint64_t sum=0;
                        bool variation=false;
                        for(size_t i=0;i<a.size();++i){
                            const int diff=std::abs(int(a[i])-int(b[i]));
                            peak=std::max(peak,diff);sum+=diff;
                            if(i>=4&&i%4!=3&&b[i]!=b[i%4])variation=true;
                        }
                        require(variation,"uniform wave LOD candidate");
                        // Optics-only cannot change a frame without a capture.
                        if(!marked||scale==1.f||(!waveLod&&mode==0))
                            require(peak<=1,"near/unmarked/no-optics LOD drift");
                        else filteredDifference|=peak>1;
                        std::printf("wave-lod hw=%d hdr=%d tag=%.2f scale=%.0f mode=%d t=%.1f peak=%d mean=%.6f\n",
                                    hardware,hdr,tag,scale,mode,time,peak,double(sum)/a.size());
                    }
                }
            }
        } else if (profile) {
            std::printf("profile hw=%d hdr=%d target=%dx%d fixed_time=1.5 timer=sync_wall\n",
                        hardware,hdr,width,height);
            // -1 constant fill, 0 no opaque optics, 1 optics, 2 wakes,
            // 3 local current. All water cases use the production mobile shader.
            Image prior;
            for (int mode=-1;mode<4;++mode) {
                auto img=render(after,1.5f,mode,true);
                bool variation=false;
                for (size_t i=4;i<img.size();i+=4)
                    if (img[i]!=img[0] || img[i+1]!=img[1] || img[i+2]!=img[2]) {
                        variation=true; break;
                    }
                require(variation==(mode>=0),"unexpected profile frame variation");
                require(prior.empty() || prior!=img,"profile input had no effect");
                prior=std::move(img);
            }
        } else {
            Image prior;
            for (int mode=0;mode<4;++mode) {
                Image earlier;
                for (float t : {0.f,1.5f,4.5f}) {
                    auto a=render(before,t,mode), b=render(after,t,mode);
                    int peak=0;
                    long sum=0;
                    for (size_t i=0;i<a.size();++i) {
                        int diff=std::abs(int(a[i])-int(b[i]));
                        peak=std::max(peak,diff);
                        sum+=diff;
                    }
                    bool spatialVariation=false;
                    for (size_t i=4;i<a.size();i+=4)
                        if (a[i]!=a[0] || a[i+1]!=a[1] || a[i+2]!=a[2]) { spatialVariation=true; break; }
                    require(spatialVariation,"uniform frame");
                    require(earlier.empty() || earlier!=a,"no time variation");
                    if (t==0) {
                        require(prior.empty() || prior!=a,"water input had no effect");
                        prior=a;
                    }
                    earlier=a;
                    std::printf("hw=%d hdr=%d mode=%d t=%.1f peak=%d mean=%.6f\n",hardware,hdr,mode,t,peak,double(sum)/a.size());
                    worst=std::max(worst,peak);
                }
            }
        }
        glUseProgram(0);
        glDeleteBuffers(1,&vbo);
        glDeleteTextures(7,textures);
        if (before) glDeleteProgram(before);
        glDeleteProgram(after);
    }
    eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(display,surface);
    eglDestroyContext(display,context);
    eglTerminate(display);
    if (mobileLite) {
        std::printf("PASS mobile lite exact on %d eligible images\n",liteImages);
    } else if (rippleLod) {
        require(rippleDifference,"ripple fixture never exercised filtered RGB");
        std::puts("PASS ripple LOD near/unmarked and distant alpha gates (RGB review required)");
    } else if (foamLod) {
        require(foamDifference,"foam fixture never exercised filtered RGB");
        std::puts("PASS foam LOD full-shader near/unmarked and distant alpha gates (RGB review required)");
    } else if (wakeBudget) {
        std::puts("PASS wake budget full-shader near/alpha parity (distant RGB differences require review)");
    } else if (refractionReuse) {
        require(freshSamples>0&&reusedTexels>0&&reusedPositions>0,"missing fresh/reused depth route coverage");
        std::printf("PASS refraction reuse exact images fresh=%llu texel=%llu position=%llu\n",
            static_cast<unsigned long long>(freshSamples),static_cast<unsigned long long>(reusedTexels),
            static_cast<unsigned long long>(reusedPositions));
    } else if (lod) {
        require(filteredDifference,"LOD never changed the distant marked fixture");
        std::puts("LOD COMPLETE (near/unmarked parity; distant quality review required)");
    } else if (profile) std::puts("PROFILE COMPLETE (synthetic sync wall time; no scene capture)");
    else require(worst<=1,"more than one code value of drift");
}

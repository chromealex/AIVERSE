// NEREID spectral sea in the production renderer: headless GLES 3 (NEREID_SEA_GLES), Vulkan (NEREID_SEA_VULKAN) or Metal.
//   (no arguments)                               checks: picture above, at the shore and under water, LDR and HDR, heights on the
//                                                CPU against the sheets of the GPU, old scenes untouched
//   --still OUT.ppm X Y Z PITCH YAW [WIDTH HEIGHT SECONDS WIND hdr|ldr|mesh|dry]
//   --bench [WIDTH HEIGHT FRAMES]                whole frames, waited for one by one: no sea, wave mesh, spectral sea
#include "engine/render/Prisma.h"
#include "engine/render/PrismaData.h"
#include "engine/world/NereidSeaScene.h"
#include "engine/world/NereidWaterManifest.h"
#ifdef NEREID_SEA_VULKAN
#include "engine/gfx/vulkan/Vulkan.h"
#endif
#ifdef NEREID_SEA_GLES
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#endif
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdexcept>

using namespace nemi;
using namespace nemi::render;
namespace {
void require(bool ok,const std::string& why){if(!ok)throw std::runtime_error(why);}
#ifdef NEREID_SEA_GLES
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
#endif
// Land to the -Z side, a bay, an island; metres.
bool rock=false;      // a stack in the sea, 45 m high
float ground(float x,float z) {
    const float line=-z-40+18*std::sin(x*.021f)+6*std::sin(x*.063f+1);
    float h=line>0?std::min(line*.06f+line*line*4e-4f,40.f):std::max(line*.035f,-30.f);
    const float i=(x-60)*(x-60)+(z-70)*(z-70);h=std::max(h,13*std::exp(-i*9e-4f)-7);if(rock)h=std::max(h,std::clamp((20-std::hypot(x+120,z-230))*6,-60.f,45.f));
    return h+.18f*std::sin(x*.31f)*std::sin(z*.27f+x*.1f);
}
Mesh land(gfx::Device& d) {
    MeshBuilder b;constexpr int n=300;constexpr float step=2;
    for(int j=0;j<=n;++j)for(int i=0;i<=n;++i) {
        const float x=(float(i)-n/2)*step,z=(float(j)-n/2)*step,h=ground(x,z);
        const float3 normal=normalize(float3{ground(x-1,z)-ground(x+1,z),2,ground(x,z-1)-ground(x,z+1)});
        b.addVertex({x,h,z},normal,h>2.5f?rgba(92,120,58):rgba(205,186,140));
    }
    for(uint32_t j=0;j<n;++j)for(uint32_t i=0;i<n;++i){const uint32_t a=j*(n+1)+i,c=a+n+1;b.addTriangle(a,c,a+1);b.addTriangle(a+1,c,c+1);}
    return b.upload(d);
}
struct Image {int w=0,h=0;std::vector<uint8_t> p;
    std::array<double,3> mean(double x0,double y0,double x1,double y1)const {
        std::array<double,3> s{};size_t n=0;
        for(int y=int(y0*h);y<int(y1*h);++y)for(int x=int(x0*w);x<int(x1*w);++x,++n)for(size_t c=0;c<3;++c)s[c]+=p[(size_t(y)*size_t(w)+size_t(x))*4+c];
        for(double& v:s)v/=double(std::max<size_t>(n,1));
        return s;
    }};
struct Shot {float3 eye;float pitch=0,yaw=0;int w=320,h=180;double seconds=20;float wind=7;bool hdr=false,sea=true,spectral=true,still=false,inland=false;int bench=0;};

world::NereidManifest water(float wind,bool spectral) {
    std::string s=R"({"nereidWater":{"surfaces":[{"id":1,"kind":"ocean","shape":"infinite","surfaceY":0,"bottomY":-60)";
    if(spectral)s+=",\"waves\":{\"mode\":\"spectral\",\"wind\":"+std::to_string(int(wind))+",\"direction\":200}";
    return world::parseNereidWaterManifest(Json::parse(s+"}]}}"));
}
Image take(gfx::Device& d,const Shot& s) {
    Renderer3D r;Prisma post;world::NereidWaterScene mesh;world::NereidSeaScene sea;
    d.beginFrame(s.w,s.h);
    require(r.init(d),"renderer: "+d.lastError());
    r.setShadowQuality(ShadowQuality::Low);r.setMaterialQuality(MaterialQuality::Medium);
    if(s.hdr) {
        require(post.init(d),"PRISMA: "+d.lastError());post.setQuality(PrismaQuality::High);
        auto ps=parsePrisma(Json::parse(R"({"hdr":"on","effects":[{"type":"bloom","threshold":2,"intensity":0.1}]})"),Json());ps.hdr=HdrMode::On;post.setSettings(ps);
        post.setFixedSamplingSeed(true);
    }
    const Mesh floor=land(d);
    if(s.sea)mesh.setSurfaces(water(s.wind,s.spectral).surfaces);
    sea.setBed([&s](double x,double z,double){return s.inland?50.0:double(ground(float(x),float(z)));});sea.setInstant(!s.inland);sea.setTime(s.seconds);
    const auto colour=[&](gfx::PixelFormat f){gfx::TextureDesc t;t.width=s.w;t.height=s.h;t.format=f;t.renderTarget=true;return d.createTexture(t);};
    const auto target=colour(gfx::PixelFormat::RGBA8),depth=colour(gfx::PixelFormat::Depth);
    Image out;
    double best=1e9,total=0,work=1e9;const int frames=3+s.bench+(s.inland?30:0);
    for(int frame=0;frame<frames;++frame) {
        if(s.bench&&!s.still)sea.setTime(s.seconds+frame/60.0);
        const auto began=std::chrono::steady_clock::now();
        if(frame)d.beginFrame(s.w,s.h);
        Camera cam;cam.zNear=.1f;cam.zFar=600;cam.fovY=.95f;cam.setPose(s.eye,quat::axisAngle({0,1,0},s.yaw)*quat::axisAngle({1,0,0},s.pitch));
        r.beginScene(cam,s.w,s.h);
        r.lighting.sunDir={-.5f,.75f,.55f};r.lighting.fogDensity=.0004f;r.lighting.skyDome=true;r.setPresentationTime(float(s.seconds));
        r.drawMesh(floor,mat4{},{1,1,1,1},kDrawNoCastShadow);
        const auto fixed=[](float v){return fromQ16(int64_t(std::llround(double(v)*kQ16One)));};
        const Vec3 at{fixed(s.eye.x),fixed(s.eye.y),fixed(s.eye.z)};
        const bool drawn=sea.update(d,mesh);
        require(drawn==(s.sea&&s.spectral),"spectral sea "+sea.error());
        mesh.setSpectralDrawn(drawn);mesh.update(d,&at);mesh.draw(r,{},1);sea.draw(r,{},1);
        gfx::PassDesc pass;pass.colorTarget=target;pass.depthTarget=depth;
        r.render(pass,s.hdr?&post:nullptr);
        if(s.hdr)r.resolvePostFx();
        d.endPass();
        if(frame==frames-1)require(d.captureTexture(target,[&](int w,int h,std::vector<uint8_t> p){out.w=w;out.h=h;out.p=std::move(p);}),"capture");
        d.endFrame();
        if(s.bench&&frame>2&&frame<frames-1) {
            work=std::min(work,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count());
            d.waitIdle();const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count();
            best=std::min(best,ms);total+=ms;
        }
        if(s.sea&&s.spectral)require(mesh.drawStats().surfaces==0,"the mesh of a spectral sea must not be drawn too");
    }
    if(s.inland&&s.sea)require(!sea.sea()->shown(),"no waves are counted where land reaches past the horizon");
#ifdef NEREID_SEA_GLES
    require(glGetError()==GL_NO_ERROR,"GL error");
#endif
    require(d.lastError().empty(),"device: "+d.lastError());
    for(int i=0;i<4&&!out.w;++i){d.waitIdle();d.beginFrame(s.w,s.h);d.endFrame();}      // the picture may arrive a frame later
    require(out.w==s.w&&out.h==s.h,"no picture");
    if(s.bench>1)std::printf("%dx%d %s: mean %.2f ms, best %.2f ms, best without the wait for the GPU %.2f ms\n",s.w,s.h,!s.sea?"no sea":!s.spectral?"wave mesh":s.still?"spectral sea, waves held":s.eye.y<0?"spectral sea, under water":"spectral sea",total/(s.bench-1),best,work);
    d.waitIdle();sea.shutdown(d);mesh.shutdown(d);if(s.hdr)post.shutdown();r.shutdown();d.destroyBuffer(floor.vb);d.destroyBuffer(floor.ib);d.destroyTexture(target);d.destroyTexture(depth);
    return out;
}
void heights(gfx::Device& d) {
    namespace sea=nereidsea;
    sea::SeaWaves w;sea::Program probe;sea::SeaModel m=sea::SeaModel::plane();m.windMS=8;m.heading=.7;
    d.beginFrame(16,16);
    require(w.init(d,256)&&probe.init(d,"probe",{sea::SeaWaves::glsl(0)+"in vec2 vUv; layout(location=0) out vec4 o; void main(){ vec2 q=vec2(0.); vec3 m=vec3(0.); for(int i=0;i<5;i++){ m=seaMove(q,900.,900.,.02,vec2(1.),0.); q=-m.xy; } float z=clamp((m.z+8.)/16.,0.,1.)*255.; o=vec4(floor(z)/255.,fract(z),0.,1.); }\n",2,2,{gfx::PixelFormat::RGBA8}}),"waves "+w.error()+probe.error());
    gfx::TextureDesc t;t.width=t.height=4;t.format=gfx::PixelFormat::RGBA8;t.renderTarget=true;const auto one=d.createTexture(t);d.endFrame();
    w.set(m);double worst=0,rms=0;int n=0;
    for(const double time:{3.0,44.0,333.0,1400.0})for(const double x:{0.0,731.5,-52000.0}) {
        const sea::Vec eye{x,m.radius+3,x*.7+11};double got=0;
        d.beginFrame(16,16);w.prepare(d,eye,3,time,true);require(sea::openTargets(d,{one}),"probe pass");
        probe.use(d);w.bind(d,0);d.draw(3);d.endPass();
        bool here=false;
        d.captureTexture(one,[&](int,int,std::vector<uint8_t> p){got=(p[0]+p[1]/255.0)/255*16-8;here=true;});d.endFrame();
        for(int i=0;i<4&&!here;++i){d.waitIdle();d.beginFrame(16,16);d.endFrame();}
        const double own=w.height(eye,900);worst=std::max(worst,std::fabs(own-got));rms+=got*got;++n;
    }
    d.waitIdle();w.shutdown(d);probe.shutdown(d);d.destroyTexture(one);
    std::printf("heights: worst %.3f m of waves %.3f m\n",worst,std::sqrt(rms/n));
    require(worst<.15&&std::sqrt(rms/n)>.1,"CPU and GPU waves differ");
}
// Waves need water to run over: a beach has those of the open sea, a pond behind it and a bay with a narrow mouth do not.
void shelter(gfx::Device& d) {
    namespace sea=nereidsea;
    sea::SeaHost h;h.place="vec3 place(vec3 p){ return p; } float unplace(float t){ return t; }\n";
    h.air=[](int){return std::string("vec3 airSun(float r,float mu){ return vec3(3.); } vec3 airSky(float mu){ return vec3(1.); } void airHaze(vec3 d,float t,out vec3 L,out vec3 T){ L=vec3(0.); T=vec3(1.); }\n"
        "vec3 seaOut(vec3 c){ return c; } vec3 seaSky(vec3 d,vec3 s,float at){ return vec3(.5); }\n");};
    long asked=0;h.heights=[&asked](sea::Vec at,double) {
        ++asked;const double R=1e9,x=at.x*R,z=at.z*R,beach=z>0?-std::min(z*.03,40.0):std::min(-z*.05,6.0);
        const double pond=std::hypot(x,z+200)-40,bay=std::max(std::hypot(x-900,z+320)-250,-1e9),mouth=std::max(std::fabs(x-900)-12,-z-400);
        return std::min({beach,std::clamp(pond*.05,-2.0,6.0),std::clamp(bay*.05,-4.0,6.0),std::clamp(mouth*.5,-3.0,6.0)});};
    bool winter=false;h.ice=[&winter](sea::Vec at){return winter&&at.x*1e9<-3000?.9:0.0;};
    sea::NereidSea s;d.beginFrame(16,16);
    if(!s.init(d,std::move(h))){d.endFrame();throw std::runtime_error("the sea alone: "+s.error());}
    s.set(sea::SeaModel::plane());s.instant(true);
    const auto open=[&](double x,double z){sea::SeaFrame f;f.eye={x,1e9+20,z};f.x={1,0,0};f.y={0,1,0};f.z={0,0,1};s.prepare(d,f);return s.open({x,1e9,z});};
    const double beach=open(0,30),pond=open(0,-200),bay=open(900,-320),far=s.open({0,1e9,-200});
    winter=true;const double pack=open(-9000,30),edge=open(-3300,3000),lee=open(9000,3000);winter=false;const double thaw=open(-9000,30);d.endFrame();
    // The same without waiting: a little in every frame, and next to nothing once all is known.
    s.instant(false);int frames=0;double slow=1,still=1;
    const auto frame=[&](double x,double z){d.beginFrame(16,16);const double v=open(x,z);d.endFrame();return v;};
    frame(5e6,30);for(;frames<4000&&(std::fabs(slow-bay)>.02||std::fabs(still-far)>.02);++frames){slow=frame(900,-320);still=s.open({0,1e9,-200});}
    for(int i=0;i<1600;++i)frame(900,-320);
    asked=0;for(int i=0;i<60;++i)frame(900,-320);      // one level in its turn and the places probed on the two levels by the eye
    std::printf("a little in every frame: the bay %.2f and the pond %.2f after %d frames, then %ld questions about the ground in a frame\n",slow,still,frames,asked/60);
    require(frames<4000&&asked<=60*(256+2*24),"the bed is learnt a little at a time and then left in peace");
    d.waitIdle();s.shutdown(d);
    std::printf("waves of the open sea: beach %.2f, pond %.2f, bay with a mouth %.2f\n",beach,pond,bay);
    std::printf("waves in winter: deep in the ice %.3f, behind its edge %.2f, open water %.2f, after the thaw %.2f\n",pack,edge,lee,thaw);
    require(pack<.08&&edge>pack+.1&&edge<.8&&lee>.9&&thaw>.9,"no waves under ice, they die out behind its edge");
    require(beach>.9&&pond<.15&&bay<.35,"waves are as large as the water they run over");
}
// Behind an island the share of the waves grows back little by little: where it jumped from one cell to the next, the edge of the sea had steps
// and dark bands ran out from them.
void shade(gfx::Device& d) {
    namespace sea=nereidsea;constexpr double R=1e9;
    sea::SeaHost h;h.place="vec3 place(vec3 p){ return p; } float unplace(float t){ return t; }\n";
    h.air=[](int){return std::string("vec3 airSun(float r,float mu){ return vec3(3.); } vec3 airSky(float mu){ return vec3(1.); } void airHaze(vec3 d,float t,out vec3 L,out vec3 T){ L=vec3(0.); T=vec3(1.); }\n"
        "vec3 seaOut(vec3 c){ return c; } vec3 seaSky(vec3 d,vec3 s,float at){ return vec3(.5); }\n");};
    h.heights=[](sea::Vec at,double){return double(ground(float(at.x*R),float(at.z*R)));};
    d.beginFrame(16,16);sea::NereidSea s;if(!s.init(d,std::move(h))){d.endFrame();throw std::runtime_error("the sea alone: "+s.error());}
    s.set(sea::SeaModel::plane());s.instant(true);sea::SeaFrame f;f.eye={60,R+20,20};f.x={1,0,0};f.y={0,1,0};f.z={0,0,1};s.prepare(d,f);
    double least=1,most=0,jump=0;
    for(double z=0;z<=36;z+=2)for(double x=0;x<=120;x+=2)if(ground(float(x),float(z))<-.3f) {
        const double a=s.open({x,R,z}),b=s.open({x+2,R,z}),c=s.open({x,R,z+2});least=std::min(least,a);most=std::max(most,a);
        if(ground(float(x+2),float(z))<-.3f)jump=std::max(jump,std::fabs(a-b));
        if(ground(float(x),float(z+2))<-.3f)jump=std::max(jump,std::fabs(a-c));
    }
    d.endFrame();d.waitIdle();s.shutdown(d);
    std::printf("behind an island: %.2f to %.2f of the waves, %.3f from one cell to the next at most\n",least,most,jump);
    require(least<.7&&most>.9&&jump<.12,"the shelter of an island ends little by little");
}
// Over the deep a ray that meets the sea close under the horizon sees no ground behind it, or land that lies under the horizon: the sea
// still reaches its horizon. Land nearer than the water stays dry. height: of the ground in sight, m; away: how far it is.
void horizon(gfx::Device& d,float height,double away,bool wet) {
    namespace sea=nereidsea;constexpr int n=64;constexpr double R=6371000,high=40;constexpr float fov=.02f;
    sea::SeaHost h;h.place="vec3 place(vec3 p){ return p; } float unplace(float t){ return t; }\n";
    h.air=[](int){return std::string("vec3 airSun(float r,float mu){ return vec3(3.); } vec3 airSky(float mu){ return vec3(1.); } void airHaze(vec3 d,float t,out vec3 L,out vec3 T){ L=vec3(0.); T=vec3(1.); }\n"
        "vec3 seaOut(vec3 c){ return vec3(1.,0.,0.); } vec3 seaSky(vec3 d,vec3 s,float at){ return vec3(.5); }\n");};
    h.heights=[](sea::Vec,double){return -4000.0;};
    d.beginFrame(n,n);sea::NereidSea s;
    if(!s.init(d,std::move(h))){d.endFrame();throw std::runtime_error("the sea alone: "+s.error());}
    sea::SeaModel m;m.radius=R;m.windMS=0;s.set(m);s.instant(true);
    const auto picture=[&](gfx::PixelFormat f){gfx::TextureDesc t;t.width=t.height=n;t.format=f;t.renderTarget=true;return d.createTexture(t);};
    const auto out=picture(gfx::PixelFormat::RGBA8),depth=picture(gfx::PixelFormat::Depth),sheet=picture(gfx::PixelFormat::RGBA16F),behind=picture(gfx::PixelFormat::Depth);
    constexpr double zNear=1,zFar=1e6;
    {gfx::PassDesc p;p.colorTarget=sheet;p.clearColor[3]=height;p.depthTarget=behind;p.clearDepth=float(std::min(1.0,1-(zNear*zFar/away-zNear)/(zFar-zNear)));d.beginPass(p);d.endPass();}
    Camera cam;cam.zNear=float(zNear);cam.zFar=float(zFar);cam.fovY=fov;cam.setPose({0,0,0},quat{});
    sea::SeaFrame f;f.eye={0,R+high,0};f.x={1,0,0};f.y={0,1,0};f.z={0,0,1};f.wide[0]=f.wide[1]=std::tan(fov/2);f.clip=cam.proj(1,d.info().clipDepthZeroToOne)*cam.view();f.zNear=cam.zNear;f.zFar=cam.zFar;f.width=f.height=n;f.depth=behind;f.sheet=sheet;
    s.prepare(d,f);
    {gfx::PassDesc p;p.colorTarget=out;p.depthTarget=depth;for(int i=0;i<4;++i)p.clearColor[i]=0;d.beginPass(p);s.draw(d,f);d.endPass();}
    std::vector<uint8_t> got;d.captureTexture(out,[&](int,int,std::vector<uint8_t> p){got=std::move(p);});d.endFrame();
    for(int i=0;i<4&&got.empty();++i){d.waitIdle();d.beginFrame(n,n);d.endFrame();}
    d.waitIdle();s.shutdown(d);for(const auto t:{out,depth,sheet,behind})d.destroyTexture(t);
    require(got.size()==size_t(n*n*4),"picture of the horizon");
    const double want=wet?n*(.5-std::sqrt(2*high/R)/fov):0;double least=n,most=0;
    for(int x=0;x<n;++x){double rows=0;for(int y=0;y<n;++y)rows+=got[size_t(y*n+x)*4]/255.0;least=std::min(least,rows);most=std::max(most,rows);}
    std::printf("ground of %.0f m at %.0f km: rows of sea under the horizon %.1f to %.1f, %.1f expected\n",double(height),away/1e3,least,most,want);
    require(std::fabs(least-want)<1.5&&std::fabs(most-want)<1.5,"the sea reaches its horizon, and no further");
}
// Right under a rough surface the water above the eye may have been carried there by metres: it must be drawn whichever way one looks.
void beneath(gfx::Device& d) {
    namespace sea=nereidsea;constexpr int n=48;constexpr double R=1e9;constexpr float fov=.92f;
    // Red where the surface itself is drawn: what lies over the whole picture has a depth of its own.
    sea::SeaHost h;h.place="vec3 place(vec3 p){ return p; } float unplace(float t){ return t; }\n";
    h.air=[](int){return std::string("vec3 airSun(float r,float mu){ return vec3(3.); } vec3 airSky(float mu){ return vec3(1.); } void airHaze(vec3 d,float t,out vec3 L,out vec3 T){ L=vec3(0.); T=vec3(1.); }\n"
        "vec3 seaOut(vec3 c){ return vec3(abs(gl_FragCoord.z-.5)>1e-4&&gl_FragCoord.z>0.&&gl_FragCoord.z<1.?1.:0.,0.,0.); } vec3 seaSky(vec3 d,vec3 s,float at){ return vec3(.5); }\n");};
    h.heights=[](sea::Vec,double){return -4000.0;};
    d.beginFrame(n,n);sea::NereidSea s;
    if(!s.init(d,std::move(h))){d.endFrame();throw std::runtime_error("the sea alone: "+s.error());}
    d.endFrame();
    sea::SeaModel m=sea::SeaModel::plane();m.windMS=17;s.set(m);s.instant(true);
    const auto picture=[&](gfx::PixelFormat f){gfx::TextureDesc t;t.width=t.height=n;t.format=f;t.renderTarget=true;return d.createTexture(t);};
    const auto out=picture(gfx::PixelFormat::RGBA8),depth=picture(gfx::PixelFormat::Depth),sheet=picture(gfx::PixelFormat::RGBA16F),behind=picture(gfx::PixelFormat::Depth);
    int holes=0,shots=0,views=0;
    for(int k=0;k<24;++k) {
        Camera cam;cam.zNear=.05f;cam.zFar=4000;cam.fovY=fov;cam.setPose({0,0,0},quat::axisAngle({0,1,0},float(k)*1.7f)*quat::axisAngle({1,0,0},.8f));
        const mat4 v=cam.view();sea::SeaFrame f;f.seconds=20+k*3.1;const double x=k*37.0,z=k*-61.0;
        f.x={v.at(0,0),v.at(0,1),v.at(0,2)};f.y={v.at(1,0),v.at(1,1),v.at(1,2)};f.z={v.at(2,0),v.at(2,1),v.at(2,2)};
        f.wide[0]=f.wide[1]=std::tan(fov/2);f.clip=cam.proj(1,d.info().clipDepthZeroToOne)*v;f.zNear=cam.zNear;f.zFar=cam.zFar;f.width=f.height=n;f.depth=behind;f.sheet=sheet;
        d.beginFrame(n,n);
        f.eye={x,R-2,z};s.prepare(d,f);f.eye.y=R+s.heightAt(f.eye)-.9;s.prepare(d,f);
        {gfx::PassDesc p;p.colorTarget=sheet;p.clearColor[3]=-4000;p.depthTarget=behind;p.clearDepth=1;d.beginPass(p);d.endPass();}
        {gfx::PassDesc p;p.colorTarget=out;p.depthTarget=depth;for(int i=0;i<4;++i)p.clearColor[i]=0;d.beginPass(p);s.draw(d,f);d.endPass();}
        std::vector<uint8_t> got;d.captureTexture(out,[&](int,int,std::vector<uint8_t> p){got=std::move(p);});d.endFrame();
        for(int i=0;i<4&&got.empty();++i){d.waitIdle();d.beginFrame(n,n);d.endFrame();}
        require(got.size()==size_t(n*n*4),"picture from beneath");
        int empty=0;for(size_t i=0;i<got.size();i+=4)empty+=got[i]<40;
        shots+=s.under();if(empty>n*n/200){++views;holes=std::max(holes,empty);}
    }
    d.waitIdle();s.shutdown(d);for(const auto t:{out,depth,sheet,behind})d.destroyTexture(t);
    std::printf("beneath a rough sea: %d of 24 views under water, %d with holes, the largest %d of %d pixels\n",shots,views,holes,n*n);
    require(shots==24&&!views,"the surface has no holes from right beneath it");
}
// A front of the surf on a shore that runs aslant to the mesh and to the cells of the bed is a line, not a saw. Seen: what stands over
// the still sea by a hand, white. A saw falls into short pieces along a row.
void surf(gfx::Device& d) {
    namespace sea=nereidsea;constexpr int w=640,n=360;constexpr double R=1e9,high=6;constexpr float fov=.7f,zNear=.05f,zFar=6000;
    Camera cam;cam.zNear=zNear;cam.zFar=zFar;cam.fovY=fov;cam.setPose({0,0,0},quat::axisAngle({0,1,0},3.f)*quat::axisAngle({1,0,0},-.2f));
    const mat4 v=cam.view();sea::SeaFrame f;f.eye={0,R+high,0};
    f.x={v.at(0,0),v.at(0,1),v.at(0,2)};f.y={v.at(1,0),v.at(1,1),v.at(1,2)};f.z={v.at(2,0),v.at(2,1),v.at(2,2)};
    f.wide[1]=std::tan(fov/2);f.wide[0]=f.wide[1]*w/n;f.clip=cam.proj(float(w)/n,d.info().clipDepthZeroToOne)*v;f.zNear=zNear;f.zFar=zFar;f.width=w;f.height=n;f.rowsDown=d.info().renderTargetFlipY;
    char glue[700];std::snprintf(glue,sizeof glue,
        "vec3 seaOut(vec3 c){ vec2 a=vec2(gl_FragCoord.x/%d.*2.-1.,(gl_FragCoord.y/%d.*2.-1.)*%d.)*vec2(%f,%f); float t=gl_FragCoord.z*2.-1., far=2.*%f*%f/(%f+%f-t*(%f-%f));\n"
        "float y=%f+far*dot(vec3(%f,%f,%f),vec3(a,-1.)); return vec3(y>.12?1.:0.); } vec3 seaSky(vec3 d,vec3 s,float at){ return vec3(.5); }\n",
        w,n,d.info().renderTargetFlipY?-1:1,f.wide[0],f.wide[1],zNear,zFar,zFar,zNear,zFar,zNear,high,f.x.y,f.y.y,f.z.y);
    const std::string own=glue;
    sea::SeaHost h;h.place="vec3 place(vec3 p){ return p; } float unplace(float t){ return t; }\n";
    h.air=[own](int){return "vec3 airSun(float r,float mu){ return vec3(3.); } vec3 airSky(float mu){ return vec3(1.); } void airHaze(vec3 d,float t,out vec3 L,out vec3 T){ L=vec3(0.); T=vec3(1.); }\n"+own;};
    // Land of three metres, the line of the shore, then a bed that sinks by 4.5 cm a metre.
    h.heights=[](sea::Vec at,double){const double s=at.x*R*.848+at.z*R*.530-14;return s>0?-.25-.045*std::min(s,60.):std::min(.35-s*.35,3.);};
    d.beginFrame(w,n);sea::NereidSea s;if(!s.init(d,std::move(h))){d.endFrame();throw std::runtime_error("the sea alone: "+s.error());}d.endFrame();
    sea::SeaModel m=sea::SeaModel::plane();m.windMS=7;s.set(m);s.instant(true);
    const auto picture=[&](gfx::PixelFormat p){gfx::TextureDesc t;t.width=w;t.height=n;t.format=p;t.renderTarget=true;return d.createTexture(t);};
    const auto out=picture(gfx::PixelFormat::RGBA8),depth=picture(gfx::PixelFormat::Depth),behind=picture(gfx::PixelFormat::Depth);f.depth=behind;
    long teeth=0,raised=0;
    for(int k=0;k<4;++k) {
        f.seconds=20+k*2.3;d.beginFrame(w,n);s.prepare(d,f);
        {gfx::PassDesc p;p.colorTarget=out;p.depthTarget=behind;p.clearDepth=1;d.beginPass(p);d.endPass();}
        {gfx::PassDesc p;p.colorTarget=out;p.depthTarget=depth;for(int i=0;i<4;++i)p.clearColor[i]=0;d.beginPass(p);s.draw(d,f);d.endPass();}
        std::vector<uint8_t> got;d.captureTexture(out,[&](int,int,std::vector<uint8_t> p){got=std::move(p);});d.endFrame();
        for(int i=0;i<4&&got.empty();++i){d.waitIdle();d.beginFrame(w,n);d.endFrame();}
        require(got.size()==size_t(w*n*4),"picture of the surf");
        // Close enough for a front to be many pixels thick: pieces shorter than eight of them are teeth.
        for(int y=n*3/10;y<n;++y)for(int x=0,run=0;x<=w;++x)if(x<w&&got[size_t(y*w+x)*4]>127){++run;++raised;}else{teeth+=run>0&&run<8;run=0;}
        if(std::getenv("SURF_OUT")){FILE* o=std::fopen((std::string(std::getenv("SURF_OUT"))+std::to_string(k)+".ppm").c_str(),"wb");std::fprintf(o,"P6 %d %d 255\n",w,n);for(size_t i=0;i<got.size();i+=4)std::fwrite(&got[i],1,3,o);std::fclose(o);}
    }
    d.waitIdle();s.shutdown(d);for(const auto t:{out,depth,behind})d.destroyTexture(t);
    std::printf("surf on an aslant shore: %ld short pieces, %ld pixels raised\n",teeth,raised);
    require(raised>15000&&teeth<300,"the surf breaks in lines, not in teeth");
}
// Thick water (SeaHost::murk), seen from right above: clear water shows how deep its bed lies and is blue, thick water looks the same over four metres and
// over twelve and has the colour of the sheet, silt or algae, and a host that does not ask for it sees no difference. Then an eye two metres under the
// surface: with a sight of a metre (NereidSea::water) it sees water of the colour that was measured.
void murk(gfx::Device& d) {
    namespace sea=nereidsea;constexpr int n=32;constexpr double R=1e9;constexpr float fov=.3f,zNear=1,zFar=1e4;
    const auto look=[&](bool asks,float silt,std::array<float,3> bed,double deep,double sight=-1) {
        const bool diver=sight>=0;const double high=diver?-2:60;
        sea::SeaHost h;h.murk=asks;h.place="vec3 place(vec3 p){ return p; } float unplace(float t){ return t; }\n";
        h.air=[](int){return std::string("vec3 airSun(float r,float mu){ return vec3(3.); } vec3 airSky(float mu){ return vec3(1.); } void airHaze(vec3 d,float t,out vec3 L,out vec3 T){ L=vec3(0.); T=vec3(1.); }\n"
            "vec3 seaOut(vec3 c){ return sqrt(c); } vec3 seaSky(vec3 d,vec3 s,float at){ return vec3(0.); }\n");};
        h.heights=[deep](sea::Vec,double){return -deep;};
        d.beginFrame(n,n);sea::NereidSea s;if(!s.init(d,std::move(h))){d.endFrame();throw std::runtime_error("the sea alone: "+s.error());}
        sea::SeaModel m=sea::SeaModel::plane();m.windMS=0;s.set(m);s.instant(true);if(sight>0)s.water({sight,{bed[0],bed[1],bed[2]}});
        const auto picture=[&](gfx::PixelFormat p){gfx::TextureDesc t;t.width=t.height=n;t.format=p;t.renderTarget=true;return d.createTexture(t);};
        const auto out=picture(gfx::PixelFormat::RGBA8),depth=picture(gfx::PixelFormat::Depth),sheet=picture(gfx::PixelFormat::RGBA16F),marks=picture(gfx::PixelFormat::RGBA8),behind=picture(gfx::PixelFormat::Depth);
        {gfx::PassDesc p;p.colorTarget=sheet;for(int i=0;i<3;++i)p.clearColor[i]=bed[size_t(i)];p.clearColor[3]=-float(deep);p.depthTarget=behind;p.clearDepth=float((zFar-zNear*zFar/(high+deep))/(zFar-zNear));d.beginPass(p);d.endPass();}
        {gfx::PassDesc p;p.colorTarget=marks;p.clearColor[0]=p.clearColor[2]=0;p.clearColor[1]=silt;p.clearColor[3]=1;p.depthTarget=depth;d.beginPass(p);d.endPass();}
        Camera cam;cam.zNear=zNear;cam.zFar=zFar;cam.fovY=fov;cam.setPose({0,0,0},quat::axisAngle({1,0,0},-1.4f));const mat4 v=cam.view();
        sea::SeaFrame f;f.eye={0,R+high,0};f.seconds=20;f.x={v.at(0,0),v.at(0,1),v.at(0,2)};f.y={v.at(1,0),v.at(1,1),v.at(1,2)};f.z={v.at(2,0),v.at(2,1),v.at(2,2)};
        f.wide[0]=f.wide[1]=std::tan(fov/2);f.clip=cam.proj(1,d.info().clipDepthZeroToOne)*v;f.zNear=zNear;f.zFar=zFar;f.width=f.height=n;f.depth=behind;f.sheet=sheet;f.marks=marks;
        s.prepare(d,f);{gfx::PassDesc p;p.colorTarget=out;p.depthTarget=depth;for(int i=0;i<4;++i)p.clearColor[i]=diver?1.f:0.f;d.beginPass(p);s.draw(d,f);d.endPass();}
        std::vector<uint8_t> got;d.captureTexture(out,[&](int,int,std::vector<uint8_t> p){got=std::move(p);});d.endFrame();
        for(int i=0;i<4&&got.empty();++i){d.waitIdle();d.beginFrame(n,n);d.endFrame();}
        d.waitIdle();s.shutdown(d);for(const auto t:{out,depth,sheet,marks,behind})d.destroyTexture(t);
        require(got.size()==size_t(n*n*4),"picture of the silt");
        std::array<double,3> c{};for(size_t i=0;i<got.size();++i)if(i%4<3)c[i%4]+=got[i]/double(n*n);
        std::printf("%s %.0f%s, bed %.2f %.2f %.2f at %.0f m: %.0f %.0f %.0f\n",diver?"a diver, metres of sight":"thick",diver?sight:double(silt),asks?"":" not asked for",double(bed[0]),double(bed[1]),double(bed[2]),deep,c[0],c[1],c[2]);return c;
    };
    const std::array<float,3> sand{.5f,.5f,.5f},mud{.108f,.107f,.072f},algae{.02f,.06f,.03f};
    const auto clear=look(true,0,sand,4),dark=look(true,0,sand,12),thick=look(true,1,mud,4),hidden=look(true,1,mud,12),green=look(true,1,algae,4),old=look(false,1,sand,4);
    require(clear[2]>clear[0]+20&&clear[1]>dark[1]+15,"clear water is blue and shows its bed");
    require(thick[0]>thick[2]+10&&std::fabs(thick[1]-hidden[1])<8,"thick water has the colour of mud and hides its bed");
    require(green[1]>green[0]+25&&green[1]>green[2]+10,"thick water has the colour the host gives it");
    const auto far=look(true,0,mud,9,0),near=look(true,0,mud,9,1),bloom=look(true,0,algae,9,1);
    require(near[0]>near[2]&&bloom[1]>bloom[0]+10&&bloom[1]>bloom[2]+5&&far[2]>far[0],"a diver sees water of the colour it was measured to have");
    for(size_t i=0;i<3;++i)require(std::fabs(old[i]-clear[i])<1,"without SeaHost::murk nothing changes");
}
// A rock in the sea 265 m away: the water behind it knows nothing of its height, no white dashes run along its sides.
void stack(gfx::Device& d) {
    Shot s;s.eye={-170,160,20};s.pitch=-.384f;s.yaw=3.14159f;s.w=1920;s.h=1080;const Image open=take(d,s);rock=true;const Image now=take(d,s);s.sea=false;const Image dry=take(d,s);rock=false;s.sea=false;const Image bed=take(d,s);
    const auto off=[&](const Image& a,const Image& b,int x,int y){const auto at=(size_t(y)*size_t(s.w)+size_t(x))*4;double o=0;for(size_t c=0;c<3;++c)o+=std::fabs(double(a.p[at+c])-double(b.p[at+c]));return o;};
    int low=0,high=s.h;long side=0,dashes=0;const auto stone=[&](int x,int y){return x>=0&&x<s.w&&off(now,dry,x,y)<2&&off(dry,bed,x,y)>30;};
    for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x)if(stone(x,y)){low=std::max(low,y);high=std::min(high,y);}
    // Down to two thirds of it: at its foot there is surf.
    for(int y=0;y<high+(low-high)*2/3;++y)for(int x=0;x<s.w;++x)if(!stone(x,y)) {
        bool by=false;for(int k=1;k<4;++k)by|=stone(x-k,y)||stone(x+k,y);
        if(by){++side;dashes+=off(now,open,x,y)>90;}
    }
    std::printf("rock in the sea: %ld of %ld points beside it are not the water behind it\n",dashes,side);
    // At its foot the water is darker or greener than the open sea, but there is no white line.
    long white=0;for(int y=high+(low-high)*2/3;y<std::min(s.h,low+12);++y)for(int x=0;x<s.w;++x)if(!stone(x,y)) {
        bool by=false;for(int k=1;k<6;++k)by|=stone(x-k,y)||stone(x+k,y)||(y>=k&&stone(x,y-k));
        const auto at=(size_t(y)*size_t(s.w)+size_t(x))*4;double least=1e9;for(size_t c=0;c<3;++c)least=std::min(least,double(now.p[at+c])-double(open.p[at+c]));
        white+=by&&least>30;
    }
    std::printf("foot of the rock: %ld white points\n",white);
    require(white<8,"no white line at the foot of a rock");
    // Nor does a wave run up a wall as it does up sand: light spots stood on the rock itself.
    long spots=0;for(int y=high;y<low;++y)for(int x=0;x<s.w;++x)if(off(dry,bed,x,y)>30) {
        const auto at=(size_t(y)*size_t(s.w)+size_t(x))*4;double least=1e9;for(size_t c=0;c<3;++c)least=std::min(least,double(now.p[at+c])-double(dry.p[at+c]));spots+=least>12;
    }
    std::printf("wall of the rock: %ld light points\n",spots);
    require(spots<6,"no beach on the wall of a rock");
    require(side>300&&dashes*100<side,"no dashes along the sides of a rock");
}
// The sheltered side of the island, where the run up the sand fades out. How far the water comes changes with the waves, but its edge is a line:
// the cells of the mesh stood over it as teeth. Seen: in every column the highest point that is not dry sand, against the columns around it.
void lee(gfx::Device& d) {
    Shot s;s.eye={60,7,20};s.pitch=-.1745f;s.yaw=3.14159f;s.w=1600;s.h=900;s.sea=false;const Image dry=take(d,s);s.sea=true;
    constexpr int from=400,to=1200,top=470,low=600,by=12;long worst=0;
    for(const double t:{17.0,20.0,22.0,24.0}) {
        s.seconds=t;const Image now=take(d,s);std::vector<int> edge;long teeth=0,bare=0;
        for(int x=from;x<to;++x) {
            int y=top;for(;y<low;++y){const auto at=(size_t(y)*size_t(s.w)+size_t(x))*4;double off=0;for(size_t c=0;c<3;++c)off+=std::fabs(double(now.p[at+c])-double(dry.p[at+c]));if(off>12)break;}
            edge.push_back(y);bare+=y==top||y==low;
        }
        require(bare==0,"the edge of the water in the picture");
        for(size_t x=by;x+by<edge.size();++x){std::vector<int> near(edge.begin()+long(x)-by,edge.begin()+long(x)+by+1);std::nth_element(near.begin(),near.begin()+by,near.end());teeth+=std::abs(edge[x]-near[by])>2;}
        worst=std::max(worst,teeth);
    }
    std::printf("sheltered beach: %ld of %d columns stand out of the edge of the water at the worst moment\n",worst,to-from);
    require(worst<4,"the edge of a sheltered sea is a line, not teeth");
}
// The last way of a wave: up the sand over the still sea and back, foam at its edge, wet sand after it. Seen from right above, so that each pixel is a known place.
void runUp(gfx::Device& d) {
    Shot s;s.eye={0,24,-44};s.pitch=-1.5707f;s.sea=false;const Image dry=take(d,s);s.sea=true;
    const float half=std::tan(.95f/2)*s.eye.y;std::array<double,8> washed{},moved{};double high=0;Image last=dry;
    for(size_t k=0;k<washed.size();++k) {
        s.seconds=20+double(k)*1.12;const Image now=take(d,s);long sand=0,above=0;
        for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x) {
            const float wx=s.eye.x+((float(x)+.5f)/float(s.w)*2-1)*half*float(s.w)/float(s.h),wz=s.eye.z+((float(y)+.5f)/float(s.h)*2-1)*half,h=ground(wx,wz);
            if(h<.01f||(h>.07f&&h<1.f)) continue;
            const auto at=(size_t(y)*size_t(s.w)+size_t(x))*4;double off=0,way=0;for(size_t c=0;c<3;++c){off+=std::fabs(double(now.p[at+c])-double(dry.p[at+c]));way+=std::fabs(double(now.p[at+c])-double(last.p[at+c]));}
            if(h>1){++above;high+=off;}else{++sand;washed[k]+=off>30;moved[k]+=way>30;}
        }
        require(sand>400&&above>400,"sand in the picture");washed[k]/=double(sand);moved[k]/=double(sand);high/=double(above);last=now;
    }
    const double wet=*std::min_element(washed.begin(),washed.end()),most=*std::max_element(moved.begin()+1,moved.end());
    std::printf("up the sand: wet at least %.2f of it, up to %.2f of it changed in a second, dry sand off by %.2f\n",wet,most,high);
    require(wet>.5,"sand stays wet between the waves");require(most>.15,"water runs up the sand and back");require(high<1,"dry sand stays as it was");
}
void checks(gfx::Device& d) {
    heights(d);shelter(d);shade(d);horizon(d,60000,1e6,true);horizon(d,80,1e5,true);horizon(d,80,3e3,false);beneath(d);surf(d);murk(d);stack(d);lee(d);runUp(d);
    for(const bool hdr:{false,true}) {
        const std::string mode=hdr?" (HDR)":" (LDR)";
        // Over the open sea, from the beach: water under the horizon, the land above it as it was.
        Shot s;s.hdr=hdr;s.eye={0,4,-20};s.yaw=3.14159f;s.pitch=-.12f;
        const auto open=take(d,s);s.sea=false;const auto dry=take(d,s);s.sea=true;
        const auto w=open.mean(.1,.6,.5,.9),b=dry.mean(.1,.6,.5,.9);
        require(w[1]+w[2]>2*w[0]+16,"open water is green and blue"+mode);
        require(std::fabs(w[0]-b[0])+std::fabs(w[1]-b[1])+std::fabs(w[2]-b[2])>25,"the sea covers the bed"+mode);
        const auto up=open.mean(0,0,1,.3),upDry=dry.mean(0,0,1,.3);
        for(size_t c=0;c<3;++c)require(std::fabs(up[c]-upDry[c])<1.5,"the sky stays"+mode);
        // From above: land untouched, shallow water lighter than deep.
        s.eye={0,60,-30};s.pitch=-1.35f;s.yaw=0;
        const auto top=take(d,s);s.sea=false;const auto topDry=take(d,s);s.sea=true;
        const auto land=top.mean(.1,.0,.9,.05),landDry=topDry.mean(.1,.0,.9,.05);
        for(size_t c=0;c<3;++c)require(std::fabs(land[c]-landDry[c])<4,"the land stays dry"+mode);
        s.eye={0,60,170};s.pitch=-1.4f;const auto deep=take(d,s).mean(.1,.3,.4,.7);
        require(land[0]>deep[0]+20&&deep[1]>deep[0],"deep water is dark and green blue"+mode);
        // Under water: the far bed is lost in blue.
        s.eye={0,-3,40};s.yaw=3.14159f;s.pitch=.05f;const auto below=take(d,s);
        const auto u=below.mean(.2,.5,.8,.7);require(u[2]>u[0]*1.3,"under water it is blue"+mode);
    }
    {Shot s;s.eye={0,60,-30};s.pitch=-1.35f;s.inland=true;const auto with=take(d,s);s.sea=false;const auto without=take(d,s);
     const auto a=with.mean(0,0,1,1),b=without.mean(0,0,1,1);for(size_t c=0;c<3;++c)require(std::fabs(a[c]-b[c])<.5,"far inland the sea changes nothing");}
    // The wave mesh of a scene that did not ask for the spectral sea still draws.
    Shot s;s.eye={0,4,-20};s.yaw=3.14159f;s.pitch=-.12f;s.spectral=false;const auto old=take(d,s);s.sea=false;const auto dry=take(d,s);
    const auto a=old.mean(.1,.6,.5,.9),b=dry.mean(.1,.6,.5,.9);
    require(std::fabs(a[0]-b[0])+std::fabs(a[1]-b[1])+std::fabs(a[2]-b[2])>10,"the wave mesh draws");
}
} // namespace

int nemiMain(int argc,char** argv) try {
#if defined(NEREID_SEA_GLES)
    Context context;
    if(!context.init()){std::fprintf(stderr,"no GLES 3 context\n");return 77;}
    auto d=gfx::createGLDevice(gfx::Backend::GLES3);
#elif defined(NEREID_SEA_VULKAN)
    std::string error;auto d=gfx::createVulkanDevice(gfx::VulkanWindow{},&error);
    if(!d){std::fprintf(stderr,"no Vulkan: %s\n",error.c_str());return 77;}
#else
    auto d=gfx::createMetalDevice(nullptr);
#endif
    require(bool(d),"device");
    if(argc>1&&!std::strcmp(argv[1],"--bench")) {
        Shot s;s.eye={0,4,-20};s.yaw=3.14159f;s.pitch=-.12f;s.hdr=true;s.w=argc>2?std::atoi(argv[2]):2560;s.h=argc>3?std::atoi(argv[3]):1440;s.bench=argc>4?std::atoi(argv[4]):120;
        std::printf("%s\n",d->info().name.c_str());
        s.sea=false;take(*d,s);s.sea=true;s.spectral=false;take(*d,s);s.spectral=true;s.still=true;take(*d,s);s.still=false;take(*d,s);
        s.eye={-60,-2,60};s.yaw=0;s.pitch=.2f;take(*d,s);
        return 0;
    }
    if(argc>7&&!std::strcmp(argv[1],"--still")) {rock=std::getenv("SEA_ROCK")!=nullptr;
        const auto arg=[&](int i,double other){return argc>i?std::atof(argv[i]):other;};
        Shot s;s.eye={float(arg(3,0)),float(arg(4,0)),float(arg(5,0))};s.pitch=float(arg(6,0)*.0174533);s.yaw=float(arg(7,0)*.0174533);
        s.w=int(arg(8,960));s.h=int(arg(9,540));s.seconds=arg(10,20);s.wind=float(arg(11,7));
        const std::string mode=argc>12?argv[12]:"ldr";s.hdr=mode=="hdr";s.spectral=mode!="mesh";s.sea=mode!="dry";
        const auto i=take(*d,s);FILE* f=std::fopen(argv[2],"wb");require(f,"output file");
        std::fprintf(f,"P6 %d %d 255\n",i.w,i.h);for(size_t k=0;k<i.p.size();k+=4)std::fwrite(&i.p[k],1,3,f);
        std::fclose(f);return 0;
    }
    checks(*d);
    std::puts("nereid spectral sea: PASS");return 0;
} catch(const std::exception& e) {std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}

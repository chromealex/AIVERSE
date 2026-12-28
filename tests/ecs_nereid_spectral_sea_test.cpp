// NEREID spectral sea without a GPU: the shader rewriter, the wave sum on every SIMD path, the manifest, and that a scene which
// does not ask for it is what it was.
#include "engine/render/NereidSeaWaves.h"
#include "engine/render/PortableShader.h"
#include "engine/world/NereidUnderwaterView.h"
#include "engine/world/NereidWaterManifest.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
using namespace aiverse;
namespace sea=aiverse::render::nereidsea;
static void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
static bool has(const std::string& s,const char* part){return s.find(part)!=std::string::npos;}

static void shaders() {
    const std::string vertex="layout(std140) uniform U0 { mat4 uM; vec4 uA,uB[2]; };\nout vec3 vP;\nvoid main(){ vP=uA.xyz; gl_Position=uM*vec4(vP,1.); }\n";
    const std::string fragment=
        "layout(std140) uniform U0 { mat4 uM; vec4 uA,uB[2]; };\nlayout(std140) uniform U2 { ivec4 uK; };\n"
        "uniform highp sampler2D tex0,tex3; uniform highp samplerDepth tex1;\nuniform highp sampler2DArray tex2;\nin vec3 vP;\nlayout(location=0) out vec4 o; layout(location=1) out vec4 p;\n"
        "#define TWO 2.\nvoid pair(vec2 u,out vec3 a,inout float b){ a=vec3(u,atan(u.y,u.x)); b+=mod(b,TWO); }\n"
        "void main(){ vec3 a; float b=1.; pair(vP.xy,a,b); o=texture(tex0,a.xy)+texelFetch(tex1,ivec2(gl_FragCoord.xy),0)+textureLod(tex2,a,1.)+uB[1]*float(uK.x); p=texture(tex3,a.xy); if(b<0.) discard; }\n";
    const std::string g=render::portableGlsl(fragment);
    check(!has(g,"samplerDepth")&&has(g,"uniform highp sampler2D tex0;uniform highp sampler2D tex3;")&&has(g,"uniform highp sampler2D tex1;"),"GLSL: a texture a line");
    check(render::portableGlsl("vec3 uniformly=vec3(1.,2.,3.); layout(std140) uniform U0 { vec4 a,b; };")=="vec3 uniformly=vec3(1.,2.,3.); layout(std140) uniform U0 { vec4 a,b; };","GLSL: the rest is left alone");
    const std::string m=render::portableMsl(vertex,fragment),t=render::portableMsl(vertex,fragment,true);
#if AIVERSE_MSL_SOURCE_KEPT
    check(has(m,"[[buffer(1)]]")&&has(m,"[[buffer(3)]]")&&has(m,"depth2d<float> t1 [[texture(1)]]")&&has(m,"texture2d_array<float> t2")&&has(m,"[[color(1)]]"),"MSL: slots");
    check(has(m,"s.vP=in.vP"),"MSL: what the vertex hands over reaches the fragment");
    check(has(m,"thread float3& a")&&has(m,"thread float& b")&&has(m,"discard_fragment()")&&has(m,"nsAtan(u.y,u.x)")&&!has(m,"vec3 ")&&!has(m,"texelFetch"),"MSL: names");
    check(!has(m,"o.pos.y=-o.pos.y")&&has(t,"o.pos.y=-o.pos.y"),"MSL: rows of a texture");
#endif
}
static void waves() {
    sea::WaveList w;
    for(int i=0;i<1003;++i) {
        const double a=std::fmod(i*2.399963,6.2831853),k=.0005+i*.00031;
        w.add(k*std::cos(a),k*std::sin(a),std::cos(a),std::sin(a),.03+i*.0007,std::fmod(i*.618034,1.),.7/(1+i*.05));
    }
    w.near=401;w.pad();
    check(w.size()==1004&&w.near==404,"padding");
    for(const double e:{0.,-52341.7,1e6})for(const double t:{0.,17.25,1023.9})for(const size_t n:{w.near,w.size()}) {
        const auto a=sea::sumWaves(w,n,e,e*.31-7,t,simd::SimdBackend::Scalar);
        for(const auto b:{simd::SimdBackend::Auto,simd::SimdBackend::Sse2,simd::SimdBackend::Avx2,simd::SimdBackend::Neon,simd::SimdBackend::Wasm128}) {
            const auto c=sea::sumWaves(w,n,e,e*.31-7,t,b);
            check(!std::memcmp(&a,&c,sizeof(a)),"every path gives the bits of the scalar loop");
        }
        double up=0;
        for(size_t i=0;i<n;++i)up+=std::cos(6.283185307179586*(w.kx[i]*e+w.ky[i]*(e*.31-7)-w.pace[i]*t+w.phase[i]))*w.height[i];
        check(std::fabs(up-a.up)<.03,"the quick sine follows the true one");
    }
}
// The starting waves: a few rows at a time or all at once, the same bits; the numbers of the first version, worked out in one piece.
static void spectrum() {
    for(const int n:{128,256}) {
        sea::SeaSpectrum a,b;const sea::SeaWind wind{9.81,7,1,.4,1};
        a.begin(wind,n);check(a.step(true)&&!a.busy(),"all at once");
        b.begin(wind,n);int steps=1;while(!b.step())check(++steps<40,"the steps come to an end");
        check(n==128||steps>9,"no step does much of the work");
        check(a.start==b.start&&!std::memcmp(a.scale,b.scale,sizeof(a.scale))&&!std::memcmp(a.steep,b.steep,sizeof(a.steep))&&a.rest==b.rest,"steps change nothing");
        size_t waves=0;for(size_t i=0;i<a.big.size();++i){waves+=a.big[i].size();check(a.big[i].height==b.big[i].height&&a.big[i].phase==b.big[i].phase&&a.big[i].near==b.big[i].near,"nor the waves a body rides on");}
        check(waves>800&&a.start.size()==size_t(n)*size_t(n)*sea::kSeaBands*4,"size");
        for(int band=0;band<sea::kSeaBands;++band) {
            const size_t y=5,x=9,at=(y*size_t(n)*sea::kSeaBands+size_t(band*n)+x)*4,other=((size_t(n)-y)*size_t(n)*sea::kSeaBands+size_t(band*n+n)-x)*4;
            check(a.start[at]==a.start[other+2]&&a.start[at+1]==-a.start[other+3],"a point lies beside the one that runs against it");
        }
        if(n==256) {
            constexpr struct {int x,y;float a,b;} was[sea::kSeaBands]={{20,9,-0.021619584f,-0.0033355777f},{30,21,-0.032764439f,0.0075871749f},{30,21,-0.0063067302f,-0.018494075f},{30,21,-0.014028958f,0.0068366807f},{70,21,0.0057767266f,0.0070213019f}};
            constexpr float scale[]={17.000572f,16.707895f,72.937943f,482.0032f,3407.1331f};
            for(size_t i=0;i<sea::kSeaBands;++i) {
                const size_t o=(size_t(was[i].y)*256*sea::kSeaBands+i*256+size_t(was[i].x))*4;
                check(was[i].a!=0&&std::fabs(a.start[o]-was[i].a)<2e-6f&&std::fabs(a.start[o+1]-was[i].b)<2e-6f&&std::fabs(a.scale[i]/scale[i]-1)<1e-5f,"the waves of the first version");
            }
        }
        b.stop();check(!b.busy()&&b.start.empty(),"its memory goes");
    }
}
// A device that draws nothing.
class Nothing final:public gfx::Device {
public:
    gfx::DeviceInfo info_{};std::string err;uint32_t next=1;int spectra=0;
    const gfx::DeviceInfo& info()const override{return info_;}
    const std::string& lastError()const override{return err;}
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&)override{return {next++};}
    void updateBuffer(gfx::BufferHandle,const void*,size_t,size_t)override{}
    void destroyBuffer(gfx::BufferHandle)override{}
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d)override{spectra+=d.label&&std::string(d.label)=="sea spectrum";return {next++};}
    void updateTexture(gfx::TextureHandle,int,int,int,int,const void*,int)override{}
    void destroyTexture(gfx::TextureHandle)override{}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&)override{return {next++};}
    void destroyShader(gfx::ShaderHandle)override{}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&)override{return {next++};}
    void destroyPipeline(gfx::PipelineHandle)override{}
    void beginFrame(int,int)override{}
    void endFrame()override{}
    void beginPass(const gfx::PassDesc&)override{}
    void endPass()override{}
    void setViewport(const gfx::Rect&)override{}
    void setScissor(const gfx::Rect&)override{}
    void setPipeline(gfx::PipelineHandle)override{}
    void setVertexBuffer(gfx::BufferHandle,size_t)override{}
    void setIndexBuffer(gfx::BufferHandle,size_t)override{}
    void setTexture(int,gfx::TextureHandle)override{}
    void setUniforms(int,const void*,size_t)override{}
    void draw(uint32_t,uint32_t)override{}
    void drawIndexed(uint32_t,uint32_t,int32_t,uint32_t)override{}
};
// Another belt of wind: the old sea stands, whole, until the new one is; then place and wind change together.
static void belts() {
    Nothing d;sea::SeaWaves w;(void)w.init(d,256);sea::SeaModel m;w.set(m);
    const auto at=[&](double lat){lat*=sea::kPi/180;return sea::Vec{std::cos(lat)*m.radius,std::sin(lat)*m.radius,0};};
    double now=0;const auto frame=[&](double lat,bool instant=false){w.settle(d,at(lat),instant);w.prepare(d,at(lat),100,now+=.016,instant);};
    frame(20);check(d.spectra==1&&!w.settling(),"the first sea is there at once");
    const auto old=w.origin();
    frame(45);check(d.spectra==1&&w.settling()&&sea::length(w.origin()-old)==0,"the old sea stands");
    int frames=1;while(w.settling()){frame(45);check(++frames<40,"the new wind comes");}
    check(frames>9&&d.spectra==2&&sea::dot(w.origin(),sea::normalize(at(45)))>.9999,"a little in every frame, then wind and place");
    frame(20);check(w.settling(),"back again");frame(45);check(!w.settling()&&d.spectra==2,"turned round: nothing to do");
    frame(20,true);check(!w.settling()&&d.spectra==3,"a still waits for nothing");
    // Another wind over the same sea, one that never stops changing too; another sea at once.
    m.windMS=11;w.set(m);frame(20);check(w.settling()&&d.spectra==3,"another wind comes by and by");
    for(int i=0;i<60;++i){m.windMS=11+.01*i;w.set(m);frame(20);}
    check(d.spectra>=5,"a wind that goes on changing is followed");
    for(int i=0;i<60;++i)frame(20);
    const int before=d.spectra;for(int i=0;i<40;++i)frame(20);
    check(!w.settling()&&d.spectra==before,"and comes to rest");
    m.clarity=1;w.set(m);frame(20);check(!w.settling()&&d.spectra==before,"the colour of the water is not its waves");
    m.radius=2e6;w.set(m);frame(20);check(!w.settling()&&d.spectra==before+1,"another planet at once");
    // The caller that only prepares.
    for(int i=0;i<40;++i)w.prepare(d,at(45),100,now+=.016,false);
    check(!w.settling()&&d.spectra==before+2,"settled by prepare() alone");
}
static world::NereidManifest parse(const std::string& body) {
    return world::parseNereidWaterManifest(Json::parse(R"({"nereidWater":{"surfaces":[)"+body+"]}}"));
}
static bool refused(const std::string& body){try{(void)parse(body);return false;}catch(const std::exception&){return true;}}
static void manifest() {
    const std::string ocean=R"({"id":1,"kind":"ocean","shape":"infinite","surfaceY":0,"bottomY":-60)";
    const auto old=parse(ocean+"}").surfaces[0];
    check(!old.waves.enabled&&!parse(ocean+R"(,"waves":{"mode":"sines"}})").surfaces[0].waves.enabled,"off unless asked for");
    const auto s=parse(ocean+R"(,"waves":{"mode":"spectral","wind":12,"direction":90,"swell":0.5,"clarity":1,"gravity":3.7,"seed":9}})").surfaces[0];
    check(s.waves.enabled&&s.waves.wind==12&&s.waves.direction==90&&s.waves.swell==.5f&&s.waves.clarity==1&&std::fabs(s.waves.gravity-3.7f)<1e-3f&&s.waves.seed==9,"keys");
    check(!world::sameNereidSceneSurface(old,s),"a change of the waves is a change of the surface");
    check(refused(ocean+R"(,"waves":{"mode":"fft"}})")&&refused(ocean+R"(,"waves":{"wind":3}})")&&refused(ocean+R"(,"waves":{"mode":"spectral","wind":400}})"),"bad keys");
    check(refused(R"({"id":2,"kind":"lake","shape":"box","center":[0,0,0],"halfExtents":[9,9],"surfaceY":0,"bottomY":-4,"waves":{"mode":"spectral"}})"),"only an infinite body");
    check(refused(ocean+R"(,"waves":{"mode":"spectral"}},)"+std::string(R"({"id":2,"kind":"ocean","shape":"infinite","surfaceY":0,"bottomY":-60,"waves":{"mode":"spectral"}})")),"one sea");
    // Under water the sea draws its own water: nothing is left for the compositor, for the wave mesh all is as it was.
    const Vec3 eye{0_fx,-5_fx,0_fx};
    const auto a=world::sampleNereidUnderwater({old},eye),b=world::sampleNereidUnderwater({s},eye);
    check(a.submerged&&a.surfaceBlend==1&&b.submerged&&b.surfaceBlend==0&&b.absorption==0&&b.transmission==1,"one owner of the water before the eye");
}
int main() try {shaders();waves();spectrum();belts();manifest();std::puts("nereid spectral sea, CPU: PASS");return 0;}
catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}

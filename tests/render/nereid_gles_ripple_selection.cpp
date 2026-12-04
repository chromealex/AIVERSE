// Actual GLES compute Top-K and image handoff. CPU readback is diagnostic only.
#include "engine/render/NereidRippleGpuSelection.h"
#include <EGL/egl.h>
#include <array>
#include <cstdio>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::render;
void check(bool b,const char* why){if(!b)throw std::runtime_error(why);}
int main(){
    auto display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if(!eglInitialize(display,nullptr,nullptr)||!eglBindAPI(EGL_OPENGL_ES_API))return 1;
    const EGLint attr[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,EGL_NONE};
    EGLConfig cfg{};EGLint count=0;if(!eglChooseConfig(display,attr,&cfg,1,&count)||count!=1)return 1;
    const EGLint size[]={EGL_WIDTH,4,EGL_HEIGHT,4,EGL_NONE},ver[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    auto surface=eglCreatePbufferSurface(display,cfg,size);auto context=eglCreateContext(display,cfg,EGL_NO_CONTEXT,ver);
    if(surface==EGL_NO_SURFACE||context==EGL_NO_CONTEXT||!eglMakeCurrent(display,surface,surface,context))return 1;
    int rc=0;
    try{
        auto d=gfx::createGLDevice(gfx::Backend::GLES3);
        check(bool(d)&&supportsNereidRippleSelection(*d),"native compute capability required");
        auto kernel=createNereidRippleSelection(*d);check(kernel.valid(),"actual Top-K kernel");
        constexpr const char* readCS=R"(
layout(local_size_x=64,local_size_y=1,local_size_z=1) in;
layout(std430,binding=12) buffer Result { uvec4 result[]; };
layout(binding=4) uniform sampler2D selected;
layout(std140,binding=16) uniform Params { uvec4 info; };
void main(){uint i=gl_GlobalInvocationID.x;if(i>=info.x)return;
result[i]=uvec4(texelFetch(selected,ivec2(int(i%256u),int(i/256u)),0));}
)";
        gfx::ComputeDesc cd{};cd.glsl=readCS;cd.glesPortable=true;cd.glesBufferMask=1;cd.glesSampledMask=1;
        auto reader=d->createCompute(cd);check(reader.valid(),"diagnostic reader");
        NereidRippleSelectionSource source;
        source.events.resize(256);
        for(unsigned i=0;i<256;++i){
            auto& e=source.events[i];e.ring={1000.f+float(i),0,1,1};e.body={7,1,0,0};
        }
        // 20 candidates all touching the tile, equal-score ties; other body
        // has same low word but different generation/high word.
        for(unsigned i=0;i<20;++i){source.events[i].ring={0,0,1,1};}
        source.events[0].body={7,2,0,0};
        source.events[1].ring[3]=0; // retains ranking despite inactive amplitude
        source.events[20].ring={5,0,2,1};source.events[20].shape={1,0,1.35f,1};
        source.events[255].ring={0,0,0,1}; // best event is last in full source
        check(validRippleSelectionSource(source),"valid full source");
        std::array<NereidRippleSelectionRow,65> rows{};
        for(auto& r:rows){r.bounds={-1,-1,1,1};r.bodyBudget={7,1,16,1};}
        rows[1].bodyBudget[2]=4;
        rows[2].bodyBudget[3]=0;
        rows[3].bodyBudget={7,2,16,1};
        rows[4].bounds={5,0,5,0};rows[4].bodyBudget[2]=1;
        rows[64].bodyBudget[2]=8;
        d->beginFrame(4,4);
        gfx::BufferDesc bd{};bd.type=gfx::BufferType::Storage;
        bd.size=source.events.size()*sizeof(source.events[0]);bd.data=source.events.data();
        auto events=d->createBuffer(bd);check(events.valid(),"source storage");
        bd.size=sizeof(rows);bd.data=rows.data();auto queries=d->createBuffer(bd);check(queries.valid(),"query storage");
        bd.size=65*16*sizeof(uint32_t);bd.data=nullptr;auto result=d->createBuffer(bd);check(result.valid(),"diagnostic storage");
        gfx::TextureDesc td{};td.width=kRippleSelectionWidth;td.height=kRippleSelectionRows;
        td.format=gfx::PixelFormat::RGBA16F;td.filter=gfx::Filter::Nearest;td.storage=true;td.renderTarget=true;
        auto selected=d->createTexture(td);check(selected.valid(),"index image");
        check(dispatchNereidRippleSelection(*d,kernel,events,queries,selected,65,256),"actual Top-K dispatch");
        check(d->beginCompute(reader),"sample selected image");
        std::array<uint32_t,4> params{65*4,0,0,0};
        d->setComputeBuffer(0,result);d->setComputeTexture(0,selected);d->setComputeUniforms(params.data(),sizeof(params));
        check(d->dispatchChecked(65*4),"ordered image read");d->endCompute();d->endFrame();
        check(d->waitForSubmittedGpuWork(),"GPU completion");
        std::array<uint32_t,65*16> out{};
        check(d->readBuffer(result,out.data(),sizeof(out)),"diagnostic readback");
        for(unsigned j=0;j<16;++j){
            const unsigned expected=j==0?256:j+1;
            check(out[j]==expected,"full source stable Top-K");
            check(out[16+j]==(j<4?expected:0),"four-slot budget");
            check(out[32+j]==0,"invalid query empty");
            check(out[48+j]==(j==0?1u:0u),"body high word");
            check(out[64*16+j]==(j<8?expected:0),"second image row");
        }
        check(out[64]==21,"directional annulus candidate");
        d->destroyBuffer(events);d->destroyBuffer(queries);d->destroyBuffer(result);
        d->destroyTexture(selected);d->destroyCompute(kernel);d->destroyCompute(reader);
        std::puts("PASS GPU ripple Top-K full 256 events / 65 queries");
    }catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());rc=1;}
    eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(display,surface);eglDestroyContext(display,context);eglTerminate(display);return rc;
}

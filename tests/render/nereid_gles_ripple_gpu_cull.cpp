// Real GLES production compute shader + storage image -> sample -> SSBO check.
#include "engine/render/NereidRippleGpuCull.h"
#include <EGL/egl.h>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::render;
void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
int main(){
    EGLDisplay display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if(!eglInitialize(display,nullptr,nullptr)||!eglBindAPI(EGL_OPENGL_ES_API))return 1;
    const EGLint attr[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,EGL_NONE};
    EGLConfig cfg{};EGLint count=0;if(!eglChooseConfig(display,attr,&cfg,1,&count)||count!=1)return 1;
    const EGLint size[]={EGL_WIDTH,4,EGL_HEIGHT,4,EGL_NONE},ver[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    auto surface=eglCreatePbufferSurface(display,cfg,size);auto context=eglCreateContext(display,cfg,EGL_NO_CONTEXT,ver);
    if(surface==EGL_NO_SURFACE||context==EGL_NO_CONTEXT||!eglMakeCurrent(display,surface,surface,context))return 1;
    int rc=0;
    try{
        auto d=gfx::createGLDevice(gfx::Backend::GLES3);check(bool(d),"create GLES device");
        check(supportsNereidRippleCull(*d),"native compute/storage capability required");
        auto kernel=createNereidRippleCull(*d);check(kernel.valid(),"compile actual cull kernel");
        constexpr const char* readCS=R"(
layout(local_size_x=64,local_size_y=1,local_size_z=1) in;
layout(std430,binding=12) buffer Result { uint masks[]; };
layout(binding=4) uniform sampler2D maskInput;
layout(std140,binding=16) uniform Params { uvec4 info; };
void main(){uint i=gl_GlobalInvocationID.x;if(i>=info.x)return;
uvec4 n=uvec4(texelFetch(maskInput,ivec2(int(i%64u),int(i/64u)),0));
masks[i]=n.x|(n.y<<4u)|(n.z<<8u)|(n.w<<12u);}
)";
        gfx::ComputeDesc cd{};cd.glsl=readCS;cd.glesPortable=true;cd.glesBufferMask=1;cd.glesSampledMask=1;
        auto reader=d->createCompute(cd);check(reader.valid(),"compile readback-only diagnostic");
        std::array<std::array<float,4>,256> texels{};
        texels[0]={0,0,2,1};texels[2]={100,0,2,1};
        texels[4]={100,0,2,1};texels[5]={1,0,1.35f,1};
        texels[6]={0,0,100,1};
        std::array<NereidRippleCullRow,65> rows{};
        for(auto& r:rows){r.bounds={-1,-1,1,1};r.range={0,4,1,0};}
        rows[1].range[2]=0;rows[2].range={0,0,1,0};rows[3].bounds={99,-1,101,1};
        rows[64].range={2,2,1,0};
        d->beginFrame(4,4);
        gfx::TextureDesc td{};td.width=256;td.height=1;td.format=gfx::PixelFormat::RGBA32F;
        td.filter=gfx::Filter::Nearest;td.data=texels.data();
        auto atlas=d->createTexture(td);check(atlas.valid(),"atlas upload");
        td={};td.width=64;td.height=64;td.format=gfx::PixelFormat::RGBA16F;td.filter=gfx::Filter::Nearest;
        td.storage=true;td.renderTarget=true;
        auto mask=d->createTexture(td);check(mask.valid(),"storage output");
        gfx::BufferDesc bd{};bd.type=gfx::BufferType::Storage;bd.size=sizeof(rows);bd.data=rows.data();
        auto input=d->createBuffer(bd);check(input.valid(),"input rows");
        bd.size=sizeof(uint32_t)*65;bd.data=nullptr;auto result=d->createBuffer(bd);check(result.valid(),"diagnostic buffer");
        check(dispatchNereidRippleCull(*d,kernel,input,atlas,mask,65,4),"actual GPU cull dispatch");
        check(d->beginCompute(reader),"sample mask");
        std::array<uint32_t,4> params{65,0,0,0};
        d->setComputeBuffer(0,result);d->setComputeTexture(0,mask);d->setComputeUniforms(params.data(),sizeof(params));
        check(d->dispatchChecked(65),"compute-to-texture visibility");d->endCompute();d->endFrame();
        check(d->waitForSubmittedGpuWork(),"GPU completion");
        std::array<uint32_t,65> out{};
        check(d->readBuffer(result,out.data(),sizeof(out)),"diagnostic only readback");
        check(out[0]==5&&out[1]==15&&out[2]==0&&out[3]==14&&out[64]==1,"mask values and second row");
        for(size_t i=4;i<64;++i)check(out[i]==5,"all dispatched rows");
        d->destroyBuffer(input);d->destroyBuffer(result);d->destroyTexture(atlas);d->destroyTexture(mask);
        d->destroyCompute(kernel);d->destroyCompute(reader);
        std::puts("PASS NEREID GPU ripple mask / compute texture handoff (65 rows)");
    }catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());rc=1;}
    eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroySurface(display,surface);eglDestroyContext(display,context);eglTerminate(display);return rc;
}

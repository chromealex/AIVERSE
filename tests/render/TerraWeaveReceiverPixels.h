#pragma once
#include "engine/bake/Half.h"
#include "engine/render/LumaWeavePostProcess.h"
#include "tests/AlwaysCheck.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace aiverse::test {
struct TerrainReceiverPixels {
    int width, height, completed=0;
    std::array<std::vector<uint8_t>,3> depths;
    std::array<gfx::TextureReadbackResult,2> attributes;
    TerrainReceiverPixels(int w,int h):width(w),height(h) {}

    void capture(gfx::Device& d,gfx::TextureHandle scene,render::LumaWeavePostProcess::ReceiverAttachments a) {
        const std::array depthHandles{scene,a.materialDepth,a.surfaceDepth};
        for(size_t i=0;i<depthHandles.size();++i) {
            AIVERSE_TEST_CHECK(d.readDepthTextureAsync(depthHandles[i],[this,i](int w,int h,auto bytes) {
                AIVERSE_TEST_CHECK(w==width&&h==height&&bytes.size()==size_t(w)*h*sizeof(float));
                depths[i]=std::move(bytes); ++completed;
            }));
        }
        const std::array handles{a.material,a.surface};
        for(size_t i=0;i<handles.size();++i) {
            AIVERSE_TEST_CHECK(d.readTextureAsync(handles[i],{},[this,i](auto result) {
                AIVERSE_TEST_CHECK(result.success()&&result.width==width&&result.height==height&&
                    result.format==gfx::PixelFormat::RGBA16F&&result.pixels.size()==size_t(width)*height*8);
                attributes[i]=std::move(result); ++completed;
            }));
        }
    }

    void verify(gfx::Device& d,unsigned mode,bool model) {
        for(int i=0;i<12&&completed<5;++i){d.beginFrame(width,height);d.endFrame();AIVERSE_TEST_CHECK(d.waitForResourceIdle());}
        AIVERSE_TEST_CHECK(completed==5);
        size_t hits=0, mismatch=0, negative=0, terrainSamples=0, modelSamples=0;
        float maximum=0,lightest=0,darkest=1;
        for(size_t i=0;i<size_t(width)*height;++i) {
            std::array<float,3> z;
            for(size_t k=0;k<z.size();++k)std::memcpy(&z[k],depths[k].data()+i*4,4);
            for(float v:z)AIVERSE_TEST_CHECK(std::isfinite(v)&&v>=0&&v<=1);
            if(z[0]==1.f&&z[1]==1.f&&z[2]==1.f)continue;
            ++hits;
            const float delta=std::max(std::abs(z[0]-z[1]),std::abs(z[0]-z[2]));
            maximum=std::max(maximum,delta);
            if(delta>2e-6f)++mismatch;
            if(z[2]==1.f)continue;
            std::array<float,8> values;
            for(size_t k=0;k<8;++k){
                uint16_t bits;std::memcpy(&bits,attributes[k/4].pixels.data()+i*8+(k%4)*2,2);
                values[k]=bake::halfToFloat(bits); AIVERSE_TEST_CHECK(std::isfinite(values[k]));
            }
            for(size_t k:{0u,1u,2u,3u,7u})AIVERSE_TEST_CHECK(values[k]>=0&&values[k]<=1.001f);
            const float norm=values[4]*values[4]+values[5]*values[5]+values[6]*values[6];
            AIVERSE_TEST_CHECK(norm>.98f&&norm<1.02f);
            if(std::abs(values[0]-160.f/255.f)<.035f&&std::abs(values[1]-150.f/255.f)<.035f&&
               std::abs(values[2]-130.f/255.f)<.035f&&std::abs(values[3])<.001f&&
               values[5]>.7f&&std::abs(values[7]-200.f/255.f)<.035f){
                ++terrainSamples;lightest=std::max(lightest,values[0]);darkest=std::min(darkest,values[0]);
            }
            if(values[0]<.24f&&values[1]>.55f&&values[2]<.36f)++modelSamples;
            if(std::min({values[4],values[5],values[6]})<-.001f)++negative;
        }
        std::fprintf(stderr,"receiver pixels terrain=%u model=%d hits=%zu depthMismatch=%zu maxD32=%g signedNegative=%zu authoredTerrain=%zu authoredModel=%zu pigmentSpan=%g\n",
                     mode,int(model),hits,mismatch,maximum,negative,terrainSamples,modelSamples,lightest-darkest);
        AIVERSE_TEST_CHECK(hits>16&&mismatch==0&&negative>0&&terrainSamples>8);
        if(model)AIVERSE_TEST_CHECK(modelSamples>0);
        if(mode)AIVERSE_TEST_CHECK(lightest-darkest>.015f);
    }
};
}

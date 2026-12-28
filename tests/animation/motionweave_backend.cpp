#include <nemilib/animation/AnimationBackendPolicy.h>
#include "../AlwaysCheck.h"
using namespace nemi::lib::animation;
int main(){
    AnimationBackendOptions opt;
    opt.gpuAvailable=true;
    opt.visibleActors=3;
    auto cpu=selectAnimationBackend(AnimationBackendPreference::Auto,
        AnimationBackend::CpuGraph,opt);
    NEMI_TEST_CHECK(cpu==AnimationBackend::CpuGraph);
    opt.visibleActors=24;
    auto gpu=selectAnimationBackend(AnimationBackendPreference::Auto,cpu,opt);
    NEMI_TEST_CHECK(gpu==AnimationBackend::GpuBaked);
    opt.visibleActors=14;
    NEMI_TEST_CHECK(selectAnimationBackend(AnimationBackendPreference::Auto,gpu,opt)==gpu);
    opt.visibleActors=12;
    NEMI_TEST_CHECK(selectAnimationBackend(AnimationBackendPreference::Auto,gpu,opt)==cpu);
    opt.visibleActors=50;opt.requiresCustomGraph=true;
    NEMI_TEST_CHECK(selectAnimationBackend(AnimationBackendPreference::GpuBaked,gpu,opt)==cpu);
    opt.requiresCustomGraph=false;opt.gpuAvailable=false;
    NEMI_TEST_CHECK(selectAnimationBackend(AnimationBackendPreference::GpuBaked,gpu,opt)==cpu);
    NEMI_TEST_CHECK(parseAnimationBackend("auto")==AnimationBackendPreference::Auto);
    NEMI_TEST_CHECK(parseAnimationBackend("cpu")==AnimationBackendPreference::CpuGraph);
    NEMI_TEST_CHECK(parseAnimationBackend("gpu")==AnimationBackendPreference::GpuBaked);
}

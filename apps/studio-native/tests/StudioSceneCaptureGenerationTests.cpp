#include "apps/studio-native/StudioSceneCaptureGeneration.h"

using aiverse::studio::StudioSceneCaptureGeneration;
constexpr bool regression(){
    StudioSceneCaptureGeneration gate;
    const auto a=gate.acquire(1,0);
    if(!a||!gate.accept(1,a,1)||gate.accept(1,a,1)||gate.accept(2,a,2))return false;
    const auto b=gate.acquire(1,a);
    if(b<=a||gate.accept(1,a,99)||gate.accept(1,b,0)||!gate.accept(1,b,2)||gate.accept(1,b,1))return false;
    if(gate.acquire(1,a)||gate.acquire(1,0)||gate.generation()!=b)return false;
    gate.retire();
    if(gate.accept(1,b,3)||gate.acquire(1,b))return false;
    const auto c=gate.acquire(1,0);
    if(c<=b||!gate.accept(1,c,1))return false;
    const auto d=gate.acquire(2,0);
    if(d<=c||gate.accept(1,c,2)||gate.acquire(1,c)||!gate.accept(2,d,1))return false;
    gate.retire();
    const auto e=gate.acquire(1,0);
    return e>d&&!gate.accept(2,d,2)&&gate.accept(1,e,1);
}
static_assert(regression(),"Scene capture generation regression");
int main(){return regression()?0:1;}

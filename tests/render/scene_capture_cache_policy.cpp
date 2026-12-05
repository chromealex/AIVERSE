#include "engine/render/SceneCaptureCachePolicy.h"
#include <climits>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace aiverse::render;
struct Entry {int w,h;bool hdr;uint64_t lastUse;};
static void check(bool b,const char* why){if(!b)throw std::runtime_error(why);}
int main(){
    check(sceneCapturePairBytes(1920,1080,false)==16588800,"SDR bytes");
    check(sceneCapturePairBytes(1920,1080,true)==24883200,"HDR bytes");
    check(sceneCapturePairBytes(INT_MAX,INT_MAX,true)==UINT64_MAX,"saturating pair");
    check(sceneCapturePairBytes(0,3,false)==0,"invalid extent");
    std::vector<Entry> v{{10,10,false,8},{10,10,true,2},{10,10,false,9},{10,10,false,7}};
    check(sceneCaptureCacheBytes(v)==3600,"mixed formats");
    check(chooseSceneCaptureEviction(v,9)==kNoSceneCaptureEviction,"warm cache");
    check(chooseSceneCaptureEviction(v,9,UINT64_MAX,3)==1,"oldest not insertion order");
    check(chooseSceneCaptureEviction(v,9,3000)==1,"byte pressure");
    check(chooseSceneCaptureEviction(v,9,UINT64_MAX,4,3)==1,"age sweep");
    check(chooseSceneCaptureEviction(v,9,UINT64_MAX,4,7)==kNoSceneCaptureEviction,"age boundary");
    // Active target never evicted, including if its cost alone exceeds budget.
    while(true){
        const auto i=chooseSceneCaptureEviction(v,9,0);
        if(i==kNoSceneCaptureEviction)break;
        check(v[i].lastUse!=9,"protected active entry");v.erase(v.begin()+i);
    }
    check(v.size()==1&&v[0].lastUse==9,"soft budget retains active");
    std::vector<Entry> huge{{INT_MAX,INT_MAX,true,1},{INT_MAX,INT_MAX,true,2}};
    check(sceneCaptureCacheBytes(huge)==UINT64_MAX,"saturating total");
    check(chooseSceneCaptureEviction(huge,2,1)==0,"huge active stays");
    // Resize churn with five alternating camera sizes: count bound never
    // exceeds four after trimming, and a hit does not allocate/evict.
    v.clear();
    for(uint64_t epoch=1;epoch<=200;++epoch){
        const int w=100+int(epoch%5);
        bool hit=false;
        for(auto& e:v)if(e.w==w){e.lastUse=epoch;hit=true;break;}
        if(!hit)v.push_back({w,65,false,epoch});
        for(;;){
            const auto i=chooseSceneCaptureEviction(v,epoch);
            if(i==kNoSceneCaptureEviction)break;
            check(v[i].lastUse!=epoch,"churn protects active");v.erase(v.begin()+i);
        }
        check(v.size()<=kSceneCaptureCacheEntries,"count bound");
    }
    std::cout<<"PASS scene capture cache policy\n";
}

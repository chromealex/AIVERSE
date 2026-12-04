#include <aiverselib/BehaviorCapture.h>
#include <cstdlib>
#include <iostream>
using namespace aiverse::lib;
static void check(bool value){if(!value)std::abort();}
int main(){
    using R=AiCaptureStatus;
    AiTrainingCapture capture{2,{1,2},{}};
    const AiTrainingSample first{9007199254740993ULL,{-1000,0,0,0,0,0,0,0},1};
    const AiTrainingSample second{UINT64_MAX,{1000,0,0,0,0,0,0,0},2};
    check(validAiCapture(capture));
    check(recordAiSample(capture,first)==R::Recorded);
    auto checkpoint=capture;
    check(recordAiSample(capture,first)==R::Duplicate);
    auto conflict=first;conflict.demonstrated=2;
    check(recordAiSample(capture,conflict)==R::Invalid);
    auto stale=first;--stale.id;
    check(recordAiSample(capture,stale)==R::Stale);
    auto unknown=second;unknown.demonstrated=3;
    check(recordAiSample(capture,unknown)==R::Invalid);
    unknown=second;unknown.features[0]=1001;
    check(recordAiSample(capture,unknown)==R::Invalid);
    check(recordAiSample(capture,second)==R::Recorded);
    check(recordAiSample(capture,first)==R::Duplicate);
    check(capture.samples.size()==2 && recordAiSample(checkpoint,second)==R::Recorded);
    check(checkpoint.samples.back().id==capture.samples.back().id);
    const auto model=trainAiImitation({1,{{1,{}},{2,{}}}},capture.samples,4,1);
    check(model.has_value());
    for(const auto& row:capture.samples)
        check(chooseLearnedAction(*model,row.features,[](auto){return true;})==row.demonstrated);
    AiTrainingCapture one{1,{1},{}};
    check(recordAiSample(one,{1,{},1})==R::Recorded);
    check(recordAiSample(one,{2,{},1})==R::Full && one.samples.size()==1);
    check(recordAiSample(one,{1,{},1})==R::Duplicate);
    one.labels={2,1};check(!validAiCapture(one));
    std::cout<<"AI committed demonstration capture passed\n";
}

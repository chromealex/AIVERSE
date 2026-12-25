#include "Renderer3D.h"

namespace aiverse::render {

void ModelSubmissionLog::track(std::span<const Model* const> models) noexcept {
    trackedModelCount_=0;
    for(auto& model:trackedModels_)model=nullptr;
    modelSubmitted_.clear();
    modelSubmissionTruncated_=
        modelDrawInvocation_!=0 || modelSubmissionMainEncoded_ ||
        models.empty() || models.size()>trackedModels_.size();
    if(modelSubmissionTruncated_)return;
    for(const auto* model:models) {
        if(!model) {
            modelSubmissionTruncated_=true;
            return;
        }
        for(std::size_t i=0;i<trackedModelCount_;++i)
            if(trackedModels_[i]==model) {
                modelSubmissionTruncated_=true;
                return;
            }
        trackedModels_[trackedModelCount_++]=model;
    }
}

} // namespace aiverse::render

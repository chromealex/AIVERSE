#pragma once
#include <aiverselib/BehaviorAdaptive.h>
#include <algorithm>
#include <cstdint>
#include <vector>

namespace aiverse::lib {

// Opt-in deterministic recording of confirmed command-owner demonstrations.
// IDs are globally monotonic accepted-event IDs supplied by that owner.
// No player identifiers, timestamps, text or live model mutation are stored.
struct AiTrainingCapture {
    std::uint32_t capacity{4096};
    std::vector<std::uint32_t> labels;
    std::vector<AiTrainingSample> samples;
};
enum class AiCaptureStatus : std::uint8_t { Recorded, Duplicate, Stale, Invalid, Full, Refused };
inline bool validAiCapture(const AiTrainingCapture& c) {
    if (!c.capacity || c.capacity>4096 || c.labels.empty() || c.labels.size()>32 ||
        !c.labels.front() || !std::is_sorted(c.labels.begin(),c.labels.end()) ||
        std::adjacent_find(c.labels.begin(),c.labels.end())!=c.labels.end() ||
        c.samples.size()>c.capacity) return false;
    std::uint64_t previous=0;
    for (const auto& s:c.samples) {
        if (s.id<=previous || !validFeatures(s.features) ||
            !std::binary_search(c.labels.begin(),c.labels.end(),s.demonstrated)) return false;
        previous=s.id;
    }
    return true;
}
inline AiCaptureStatus recordAiSample(AiTrainingCapture& c,const AiTrainingSample& sample) {
    if (!validAiCapture(c) || !sample.id || !validFeatures(sample.features) ||
        !std::binary_search(c.labels.begin(),c.labels.end(),sample.demonstrated))
        return AiCaptureStatus::Invalid;
    if (!c.samples.empty() && sample.id<=c.samples.back().id) {
        const auto it=std::lower_bound(c.samples.begin(),c.samples.end(),sample.id,
            [](const auto& row,auto id){return row.id<id;});
        if (it==c.samples.end() || it->id!=sample.id) return AiCaptureStatus::Stale;
        return it->features==sample.features && it->demonstrated==sample.demonstrated?
            AiCaptureStatus::Duplicate:AiCaptureStatus::Invalid;
    }
    if (c.samples.size()==c.capacity) return AiCaptureStatus::Full;
    c.samples.push_back(sample);
    return AiCaptureStatus::Recorded;
}

} // namespace aiverse::lib

#pragma once
#include "VolumeRenderer.h"

namespace aiverse::modeling::imaging {
struct Exam {
    std::string date; // Gregorian YYYY-MM-DD
    Layer image;
};
struct Comparison {
    volume::Field delta,coverage;
    uint64_t compared=0,changed=0;
    double baselineMm3=0,followupMm3=0,peakAbsolute=0;
    std::optional<float3> peakMm;
    std::string csv;
};
// Both volumes are evaluated on the original reference grid, in the shared region only.
Comparison compareExams(const Exam& baseline,const Exam& followup,double low,double high,double tolerance=0);
} // namespace aiverse::modeling::imaging

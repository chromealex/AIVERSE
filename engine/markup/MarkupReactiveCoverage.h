#pragma once
// MARKUP observes the existing PRISMA motion-reactive mask. Its red
// channel is a conservative suppression weight, NOT alpha or ownership.
#include "MarkupSession.h"
#include "MarkupAlphaStats.h"
#include <memory>

namespace nemi::markup {
struct ReactiveDrawCounts {
    std::uint32_t rigid=0,animated=0,mesh=0,water=0,callbacks=0;
};
struct ReactiveCoverage {
    FrameKey frame{};
    ReactiveDrawCounts draws{};
    bool done=false;
    std::vector<std::uint8_t> weights;
    bool available(FrameKey current)const noexcept {
        return done&&frame.valid()&&current==frame&&validUiAlphaSize(frame.width,frame.height)&&
            weights.size()==std::size_t(frame.width)*frame.height;
    }
    std::optional<Unorm8RegionStats> inspect(FrameKey current,const Stroke& stroke,std::uint64_t& budget)const;
};
std::optional<std::string> reactiveCoverageReport(const Annotation& a,const ReactiveCoverage& m);
} // namespace nemi::markup

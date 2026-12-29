#pragma once
#include "MarkupSession.h"
#include "MarkupPixelIdentity.h"
#include <span>

namespace nemi::markup {

struct PixelHit {
    PixelOwner owner;
    std::uint64_t pixels{}, depthPixels{};
    float minDepth=1.f,maxDepth=0.f;
};
struct RegionPixelReport {
    enum class Shape { Box, Ellipse, Polygon, ArrowTip, OpenPenBounds };
    Shape shape=Shape::Box;
    std::uint64_t pixels{}, nonEcs{}, unresolved{};
    bool budgetExceeded=false, invalidToken=false;
    std::vector<PixelHit> hits;
};

// Closed freehand is evaluated using even-odd polygon coverage. Open marks
// use their bounds, explicitly labeled; arrows sample a 5-pixel tip disk.
// The caller shares a work budget across regions. A failed budget never
// returns partial hits that could be mistaken for a complete selection.
std::optional<RegionPixelReport> inspectPixelRegion(
        const PixelOwnership& map,FrameKey frame,const Stroke& stroke,std::uint64_t& budget,
        PixelOwnerDomain expected=PixelOwnerDomain::RuntimeEcs);

std::optional<std::string> pixelOwnershipReport(const Annotation& a,const PixelOwnership& map);
} // namespace nemi::markup

#pragma once
// MARKUP Stage 11A: conservative bounds of actual RmlUi draw submissions.
// Bounds and optional real linear-layer alpha, not proof of element identity or final colour.
#include "MarkupSession.h"
#include "MarkupAlphaStats.h"
#include <memory>

namespace nemi::markup {

// The RHI completion callback runs on the graphics owner thread. No GPU
// handle or borrowed scene/UI pointer is retained by this shared snapshot.
struct UiAlphaEvidence {
    FrameKey frame{};
    bool done=false;
    std::vector<std::uint8_t> alpha;
    bool available(FrameKey current)const noexcept {
        return done&&frame.valid()&&current==frame&&validUiAlphaSize(frame.width,frame.height)&&
            alpha.size()==std::size_t(frame.width)*frame.height;
    }
    std::optional<UiAlphaStats> inspect(FrameKey current,const Stroke& stroke,std::uint64_t& budget)const;
};

struct UiCoverage {
    FrameKey frame{};
    static constexpr std::size_t MaxBounds=512;
    std::vector<Bounds> regions; // normalized, top-down framebuffer coordinates
    bool recorded=false, fullFrame=false;
    std::uint32_t draws=0;
    std::shared_ptr<UiAlphaEvidence> alphaEvidence;

    // Uncertain transforms or capacity overflow conservatively cover the frame.
    void uncertain() {
        fullFrame=true;
        regions.clear();
    }
    // Expanded by a pixel for rasterization and floating-point rounding;
    // clipping/alpha are deliberately ignored (false positives allowed).
    void add(double left,double top,double right,double bottom,bool transformed=false);
    bool matches(FrameKey current)const noexcept {
        return recorded&&frame.valid()&&frame==current;
    }
    // nullopt means no certified same-frame bounds or invalid mark.
    std::optional<bool> possibleOverlap(FrameKey current,const Stroke& stroke)const;
};

std::optional<std::string> uiCoverageReport(const Annotation& a,const UiCoverage& ui);

} // namespace nemi::markup

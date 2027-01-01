#pragma once
// MARKUP Stage 7A: redaction before anything leaves the device (clipboard,
// saved bundle, Agent Bridge upload). Paint-over regions are opaque black in
// every exported image; text scrubbing replaces developer-listed terms
// (names, project words), absolute local paths and e-mail addresses. The
// original capture in memory is never altered. Redaction is best effort for
// text: it cannot recognise every secret, so the preview stays mandatory.
#include "MarkupImage.h"
#include "engine/fledge/Redact.h"
#include <algorithm>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::markup {

struct RedactRect { Point a{}, b{}; }; // normalized, top-left origin, any corner order

class Redactions {
public:
    static constexpr std::size_t MaxRects=32;
    bool addRect(RedactRect r) {
        if(rects_.size()>=MaxRects||!validPoint(r.a)||!validPoint(r.b)||r.a.x==r.b.x||r.a.y==r.b.y)return false;
        rects_.push_back(r);return true;
    }
    void undoRect() {if(!rects_.empty())rects_.pop_back();}
    // Comma separated list; whitespace trimmed; empty entries ignored.
    bool setTerms(std::string_view list) {
        auto terms=fledge::redactTerms(list);
        if(!terms)return false;
        terms_=std::move(*terms);return true;
    }
    const std::vector<RedactRect>& rects()const noexcept{return rects_;}
    const std::vector<std::string>& terms()const noexcept{return terms_;}
    // Pixel masks are frame-local; text scrub terms remain in the session.
    void clearRects(){rects_.clear();}
    void clear(){clearRects();terms_.clear();}
private:
    std::vector<RedactRect> rects_;
    std::vector<std::string> terms_;
};

// Conservative cover: every pixel touched by a rectangle becomes opaque black.
inline void applyRedactions(Image& image,std::span<const RedactRect> rects) {
    std::vector<float> corners;
    for(const auto& r:rects)corners.insert(corners.end(),{r.a.x,r.a.y,r.b.x,r.b.y});
    fledge::redactPixels(image.rgba,image.width,image.height,corners);
}

inline std::string scrubText(std::string_view s,std::span<const std::string> terms) {return fledge::redactText(s,terms);}

} // namespace nemi::markup

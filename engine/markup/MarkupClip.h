#pragma once
// MARKUP Stage 9A: short clip. Opt-in, Debug-only ring buffer of the last few
// seconds of presented frames, downscaled on the CPU after the existing tagged
// frame readback, each with its device frame serial and simulation tick, so
// the developer can annotate a frame that has already passed. Bounded memory;
// older frames are evicted first. Clip frames carry only image provenance:
// scene candidates, GPU ownership, repro and performance belong to the live
// paused frame and are reported unavailable for clip frames.
#include "MarkupSession.h"
#include <array>
#include <cstdint>
#include <cmath>
#include <deque>
#include <optional>
#include <span>
#include <vector>

namespace nemi::markup {

// One pending readback may refer to a later submission. Keep a short
// history of presentation metadata only. Unmatched serials have no known tick.
class ClipSubmissions {
public:
    struct Stamp {
        std::uint64_t serial=0;
        std::optional<std::uint64_t> tick;
        double seconds=0;
    };
    void remember(std::uint64_t serial,std::optional<std::uint64_t> tick,double seconds) {
        if(serial)stamps_[serial%stamps_.size()]={serial,tick,seconds};
    }
    std::optional<Stamp> find(std::uint64_t serial) const {
        const auto& stamp=stamps_[serial%stamps_.size()];
        if(serial&&stamp.serial==serial)return stamp;
        return {};
    }
private:
    std::array<Stamp,8> stamps_{};
};

struct ClipFrame {
    std::uint64_t serial=0;
    std::optional<std::uint64_t> tick;
    double seconds=0; // host monotonic time of capture
    int width=0,height=0;
    std::vector<std::uint8_t> rgba;
};

// Box-filter downscale of a tightly packed RGBA8 image so the longer side is
// at most maxSide (never upscales). Alpha forced opaque.
std::optional<ClipFrame> clipDownscale(std::span<const std::uint8_t> rgba,int w,int h,int maxSide);

class ClipRing {
public:
    struct Limits {
        double seconds=4.0;                 // keep frames newer than this
        std::size_t maxFrames=150;          // hard frame cap
        std::size_t maxBytes=48u<<20;       // hard memory cap
        double minInterval=1.0/15.0;        // sample at most 15 fps
    };
    ClipRing():limits_(Limits{}) {}
    explicit ClipRing(Limits l):limits_(l) {}
    const Limits& limits()const noexcept{return limits_;}
    // True when the host should request a readback for a frame presented at now.
    bool wants(double now)const noexcept {
        return std::isfinite(now)&&now>=0&&limits_.maxFrames>0&&limits_.maxBytes>0&&
            (frames_.empty()||now-frames_.back().seconds>=limits_.minInterval);
    }
    bool push(ClipFrame f);
    void clear(){frames_.clear();bytes_=0;}
    std::size_t size()const noexcept{return frames_.size();}
    std::size_t bytes()const noexcept{return bytes_;}
    const ClipFrame* at(std::size_t i)const noexcept{return i<frames_.size()?&frames_[i]:nullptr;}
    // Frame key for annotating clip frame i inside the given MARKUP epoch.
    std::optional<FrameKey> key(std::size_t i,std::uint64_t epoch)const noexcept {
        const auto* f=at(i);
        if(!f||!epoch)return {};
        return FrameKey{epoch,f->serial,std::uint32_t(f->width),std::uint32_t(f->height)};
    }
private:
    Limits limits_;
    std::deque<ClipFrame> frames_;
    std::size_t bytes_=0;
};

} // namespace nemi::markup

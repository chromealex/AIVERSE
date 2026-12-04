#pragma once
// Development-only annotation model. No renderer, ECS mutation, network or filesystem ownership.
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace aiverse::markup {

struct FrameKey {
    std::uint64_t epoch{}, serial{};
    std::uint32_t width{}, height{};
    friend bool operator==(const FrameKey&, const FrameKey&) = default;
    bool valid() const noexcept {
        return epoch && serial && width && height && width <= 16384 && height <= 16384;
    }
};
struct Point {
    float x{}, y{}; // normalized, top-left origin, relative to the captured image
    friend bool operator==(const Point&, const Point&) = default;
};
struct ViewRect { double x{}, y{}, width{}, height{}; };

// Maps the actual image rectangle (excluding letterbox bars), not the window.
inline std::optional<Point> imagePoint(ViewRect r, double x, double y) noexcept {
    if (!std::isfinite(r.x) || !std::isfinite(r.y) ||
        !std::isfinite(r.width) || !std::isfinite(r.height) ||
        !std::isfinite(x) || !std::isfinite(y) || r.width <= 0 || r.height <= 0)
        return {};
    const double u = (x - r.x) / r.width, v = (y - r.y) / r.height;
    if (!std::isfinite(u) || !std::isfinite(v) || u < 0 || u > 1 || v < 0 || v > 1)
        return {};
    return Point{static_cast<float>(u), static_cast<float>(v)};
}
inline bool validPoint(Point p) noexcept {
    return std::isfinite(p.x) && std::isfinite(p.y) &&
        p.x >= 0 && p.x <= 1 && p.y >= 0 && p.y <= 1;
}

enum class Tool : std::uint8_t { Pen, Rectangle, Ellipse, Arrow };
struct Stroke {
    Tool tool{};
    std::vector<Point> points;
};
struct Bounds { float left{}, top{}, right{}, bottom{}; };
inline std::optional<Bounds> bounds(const Stroke& s) noexcept {
    if (s.points.empty() || !validPoint(s.points.front())) return {};
    const auto p = s.points.front();
    Bounds b{p.x, p.y, p.x, p.y};
    for (auto v : s.points) {
        if (!validPoint(v)) return {};
        b.left = std::min(b.left, v.x); b.right = std::max(b.right, v.x);
        b.top = std::min(b.top, v.y); b.bottom = std::max(b.bottom, v.y);
    }
    return b;
}

struct Annotation {
    FrameKey frame;
    std::vector<Stroke> strokes;
    std::string comment;
};

// Owner-thread pause lifecycle. The adapter uses the existing authoritative
// pause controller, not a second simulation clock. Acknowledge only after the
// host confirms that simulation is paused; capture must be requested after that.
class PauseGate {
public:
    enum class Phase { Idle, AwaitPause, AwaitFrame, Drawing, AwaitResume };
    enum class Action { Rejected, None, Pause, Capture, Resume };

    Action enter(std::uint64_t epoch, bool controllable, bool alreadyPaused) noexcept {
        if (!epoch || !controllable || phase_ != Phase::Idle) return Action::Rejected;
        epoch_ = epoch;
        ownsPause_ = !alreadyPaused;
        phase_ = alreadyPaused ? Phase::AwaitFrame : Phase::AwaitPause;
        return alreadyPaused ? Action::Capture : Action::Pause;
    }
    Action pauseConfirmed(std::uint64_t epoch, bool paused) noexcept {
        if (epoch != epoch_ || phase_ != Phase::AwaitPause) return Action::Rejected;
        if (!paused) return Action::Rejected; // caller retries/aborts, never draws
        phase_ = Phase::AwaitFrame;
        return Action::Capture;
    }
    bool frameReady(FrameKey frame, bool stillPaused) noexcept {
        if (phase_ != Phase::AwaitFrame || !stillPaused || !frame.valid() ||
            frame.epoch != epoch_) return false;
        phase_ = Phase::Drawing;
        return true;
    }
    bool canDraw(std::uint64_t epoch, bool stillPaused) const noexcept {
        return phase_ == Phase::Drawing && epoch == epoch_ && stillPaused;
    }
    // Cancel/submit/capture failure: restore only the pause acquired by MARKUP.
    // The host serializes external pause/resume/step while this gate is active.
    // If pause was asynchronous, wait for its completion before calling leave.
    Action leave(std::uint64_t epoch, bool stillPaused) noexcept {
        if (phase_ == Phase::Idle || phase_ == Phase::AwaitResume || epoch != epoch_)
            return Action::Rejected;
        if (phase_ == Phase::AwaitPause && !stillPaused) return Action::Rejected;
        if (ownsPause_ && stillPaused) {
            phase_ = Phase::AwaitResume;
            return Action::Resume;
        }
        reset();
        return Action::None;
    }
    bool resumeConfirmed(std::uint64_t epoch, bool stillPaused) noexcept {
        if (phase_ != Phase::AwaitResume || epoch != epoch_ || stillPaused) return false;
        reset();
        return true;
    }
    // Only after a failed pause request is definitively cancelled/rejected.
    bool pauseRejected(std::uint64_t epoch) noexcept {
        if (phase_ != Phase::AwaitPause || epoch != epoch_) return false;
        reset(); return true;
    }
    // Stop/restart destroys the old authority. Never resume the new session.
    void runtimeReplaced() noexcept { reset(); }
    Phase phase() const noexcept { return phase_; }
    bool blocksGameplayInput() const noexcept { return phase_ != Phase::Idle; }
private:
    void reset() noexcept { phase_ = Phase::Idle; epoch_ = 0; ownsPause_ = false; }
    Phase phase_ = Phase::Idle;
    std::uint64_t epoch_ = 0;
    bool ownsPause_ = false;
};

// Single UI-owner thread. The host must provide a genuine captured frame key.
// Replacing or invalidating the frame discards its draft; never rebind coordinates
// from an earlier runtime epoch or camera frame to a later capture.
class Session {
public:
    static constexpr std::size_t MaxStrokes = 128;
    static constexpr std::size_t MaxPoints = 1024;
    static constexpr std::size_t MaxCommentBytes = 8192;

    bool beginFrame(FrameKey frame) {
        if (!frame.valid()) return false;
        if (frame_ && *frame_ == frame) return true;
        invalidate();
        frame_ = frame;
        return true;
    }
    void invalidate() noexcept {
        frame_.reset(); strokes_.clear(); active_.reset(); comment_.clear();
    }
    bool matches(FrameKey frame) const noexcept { return frame_ && *frame_ == frame; }
    bool beginStroke(FrameKey frame, Tool tool, Point p) {
        if (!matches(frame) || active_ || strokes_.size() >= MaxStrokes || !validPoint(p))
            return false;
        switch (tool) {
        case Tool::Pen: case Tool::Rectangle: case Tool::Ellipse: case Tool::Arrow: break;
        default: return false;
        }
        active_ = Stroke{tool, {p}};
        return true;
    }
    bool appendPoint(FrameKey frame, Point p) {
        if (!matches(frame) || !active_ || !validPoint(p)) return false;
        auto& points = active_->points;
        if (active_->tool != Tool::Pen) {
            if (points.size() == 1) points.push_back(p);
            else points.back() = p;
            return true;
        }
        if (points.back() == p) return true;
        if (points.size() >= MaxPoints) return false;
        points.push_back(p);
        return true;
    }
    bool finishStroke(FrameKey frame) {
        if (!matches(frame) || !active_) return false;
        const auto b = bounds(*active_);
        const bool nonempty = b && (b->left != b->right || b->top != b->bottom);
        if (!nonempty) { active_.reset(); return false; }
        strokes_.push_back(std::move(*active_));
        active_.reset();
        return true;
    }
    bool cancelStroke(FrameKey frame) noexcept {
        if (!matches(frame) || !active_) return false;
        active_.reset(); return true;
    }
    bool undo(FrameKey frame) noexcept {
        if (!matches(frame) || active_ || strokes_.empty()) return false;
        strokes_.pop_back(); return true;
    }
    bool setComment(FrameKey frame, std::string value) {
        if (!matches(frame) || value.size() > MaxCommentBytes ||
            value.find('\0') != std::string::npos) return false;
        comment_ = std::move(value); return true;
    }
    const std::vector<Stroke>& strokes() const noexcept { return strokes_; }
    const std::optional<Stroke>& activeStroke() const noexcept { return active_; }
    const std::string& comment() const noexcept { return comment_; }
    std::optional<Annotation> snapshot(FrameKey frame) const {
        if (!matches(frame) || active_ || strokes_.empty() ||
            comment_.find_first_not_of(" \t\r\n") == std::string::npos) return {};
        return Annotation{frame, strokes_, comment_};
    }
private:
    std::optional<FrameKey> frame_;
    std::vector<Stroke> strokes_;
    std::optional<Stroke> active_;
    std::string comment_;
};
} // namespace aiverse::markup

#pragma once
// Development-only annotation model. No renderer, ECS mutation, network or filesystem ownership.
#include "MarkupFrameKey.h"
#include "MarkupPauseGate.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::markup {

struct Point {
    float x{}, y{}; // normalized, top-left origin, relative to the captured image
    friend bool operator==(const Point&, const Point&) = default;
};
struct ViewRect { double x{}, y{}, width{}, height{}; };

// Maps the actual image rectangle (excluding letterbox bars), not the window. The rules of this folder are in Fledge: markup_shapes.fdg
// (marks and pixels), markup_report.fdg (texts), markup_picture.fdg, markup_changes.fdg and markup_story.fdg in engine/fledge.
std::optional<Point> imagePoint(ViewRect r, double x, double y) noexcept;
inline bool validPoint(Point p) noexcept { return p.x >= 0 && p.x <= 1 && p.y >= 0 && p.y <= 1; }

enum class Tool : std::uint8_t { Pen, Rectangle, Ellipse, Arrow };
struct Stroke {
    Tool tool{};
    std::vector<Point> points;
    std::string note{}; // optional per-mark instruction, one line, exported with its region
};
inline constexpr std::size_t MaxNoteBytes = 512;
// One printable line: no control characters, so the exported text stays line-based.
bool validNote(std::string_view v) noexcept;
bool hasText(std::string_view v) noexcept;
// A submission needs words: the overall comment or at least one mark note.
bool hasInstruction(const std::vector<Stroke>& strokes, std::string_view comment) noexcept;
struct Bounds { float left{}, top{}, right{}, bottom{}; };
std::optional<Bounds> bounds(const Stroke& s) noexcept;

struct Annotation {
    FrameKey frame;
    std::vector<Stroke> strokes;
    std::string comment;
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
    // Deletes one completed mark (0-based) with its note; later marks keep their order (numbers shift down).
    bool removeStroke(FrameKey frame, std::size_t index) noexcept {
        if (!matches(frame) || active_ || index >= strokes_.size()) return false;
        strokes_.erase(strokes_.begin() + std::ptrdiff_t(index)); return true;
    }
    bool setComment(FrameKey frame, std::string value) {
        if (!matches(frame) || value.size() > MaxCommentBytes ||
            value.find('\0') != std::string::npos) return false;
        comment_ = std::move(value); return true;
    }
    // Note for a completed mark (0-based); bounded single line, cleared with the mark.
    bool setNote(FrameKey frame, std::size_t index, std::string value) {
        if (!matches(frame) || index >= strokes_.size() || !validNote(value)) return false;
        strokes_[index].note = std::move(value); return true;
    }
    const std::vector<Stroke>& strokes() const noexcept { return strokes_; }
    const std::optional<Stroke>& activeStroke() const noexcept { return active_; }
    const std::string& comment() const noexcept { return comment_; }
    std::optional<Annotation> snapshot(FrameKey frame) const {
        if (!matches(frame) || active_ || strokes_.empty() ||
            !hasInstruction(strokes_, comment_)) return {};
        return Annotation{frame, strokes_, comment_};
    }
private:
    std::optional<FrameKey> frame_;
    std::vector<Stroke> strokes_;
    std::optional<Stroke> active_;
    std::string comment_;
};
// Bounding rectangle for conservative geometry and mask diagnostics.
// Ellipses and closed pen paths use their bounds, not a shape rasterization.
std::optional<Bounds> diagnosticMarkBounds(FrameKey frame,const Stroke& stroke);

// Portable clipboard text; screenshot data travels as a separate attachment.
// Context is supplied by the native capture owner, never guessed by the UI.
// Read-only presentation snapshot. Projected entity origins are candidates,
// not proof of visible surface intersection or GPU depth ownership.
struct ProjectedEntity {
    std::uint64_t entity{}; // packed generational ECS reference
    Point screen{};
    std::array<float,3> position{}; // render-view space
    std::uint32_t type{};
};
struct SceneContext {
    std::uint64_t serial{};
    std::array<float,3> cameraEye{}, cameraTarget{};
    float fovY{};
    bool orthographic{}, truncated{};
    std::vector<ProjectedEntity> candidates;
    static constexpr std::size_t MaxCandidates=8192;
};
inline bool finitePosition(const std::array<float,3>& p) noexcept {
    return std::all_of(p.begin(),p.end(),[](float v){return std::isfinite(v);});
}
bool validSceneContext(const SceneContext& s,FrameKey key) noexcept;
struct ClipboardContext {
    FrameKey frame;
    std::optional<std::uint64_t> tick;
    std::string commit; // optional full Git SHA, never a filesystem path
    std::optional<std::uint64_t> mapIndex{}; // actual local runtime map index, not a path
    const SceneContext* scene=nullptr; // borrowed immutable snapshot, serial checked
};
std::optional<std::string> agentClipboardText(const Annotation& a, const ClipboardContext& ctx);
} // namespace nemi::markup

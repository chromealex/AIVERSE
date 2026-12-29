#pragma once
#include "MarkupFrameKey.h"
#include <array>

namespace nemi::markup {

// Owner-thread pause lifecycle. The adapter uses the existing authoritative
// pause controller, not a second simulation clock. Acknowledge only after the
// host confirms that simulation is paused; capture must be requested after that.
class PauseGate {
public:
    enum class Phase { Idle, AwaitPause, AwaitFrame, Drawing, AwaitResume };
    enum class Action { Rejected, None, Pause, Capture, Resume };

    Action enter(std::uint64_t epoch, bool controllable, bool alreadyPaused) noexcept { return step(0, epoch, controllable, alreadyPaused); }
    // The caller retries or aborts while the game is not paused yet; it never draws.
    Action pauseConfirmed(std::uint64_t epoch, bool paused) noexcept { return step(1, epoch, paused); }
    bool frameReady(FrameKey frame, bool stillPaused) noexcept { return step(2, 0, stillPaused, false, frame) != Action::Rejected; }
    // Reacquire a newly rendered frame without releasing the original pause.
    bool requestRefresh(FrameKey previous, bool stillPaused) noexcept { return step(3, 0, stillPaused, false, previous) != Action::Rejected; }
    bool canDraw(std::uint64_t epoch, bool stillPaused) const noexcept { return phase() == Phase::Drawing && epoch == state_[1] && stillPaused; }
    // Cancel/submit/capture failure: restore only the pause acquired by MARKUP.
    // The host serializes external pause/resume/step while this gate is active.
    // If pause was asynchronous, wait for its completion before calling leave.
    Action leave(std::uint64_t epoch, bool stillPaused) noexcept { return step(4, epoch, stillPaused); }
    bool resumeConfirmed(std::uint64_t epoch, bool stillPaused) noexcept { return step(5, epoch, stillPaused) != Action::Rejected; }
    // Only after a failed pause request is definitively cancelled/rejected.
    bool pauseRejected(std::uint64_t epoch) noexcept { return step(6, epoch, true) != Action::Rejected; }
    // Stop/restart destroys the old authority. Never resume the new session.
    void runtimeReplaced() noexcept { state_ = {}; }
    Phase phase() const noexcept { return Phase(state_[0]); }
    bool blocksGameplayInput() const noexcept { return phase() != Phase::Idle; }
private:
    // The steps are in markup_changes.fdg.
    Action step(int what, std::uint64_t epoch, bool yes, bool still = false, FrameKey frame = {}) noexcept;
    std::array<std::uint64_t, 7> state_{};   // phase, epoch, 1 if the pause is ours, the frame that is shown
};

} // namespace nemi::markup

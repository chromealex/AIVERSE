#pragma once
// Android input while a frame runs long. The system shows "app not responding" when an input event is not
// finished within 5 s, and the game thread reads its input queue only between frames: one touch during a
// long frame (a world build, the first frames on a cold shader cache: up to 150 s on an Adreno 610) was
// enough. A watchdog thread (PlatformAndroid.cpp) finishes the events itself, unread, once the game thread
// has not polled for InputStall::kStallNs, and the game thread then releases what those dropped events may
// have left held: touches it saw begin are cancelled, keys it saw go down come up.
//
// Pure state, no Android types, so it is testable on any host (tests/android_input_watchdog.cpp).
// The rules are Fledge (engine/fledge/host_rules.fdg).
#include <cstdint>
#include <utility>
#include <vector>

namespace nemi::platform::detail {

struct InputStall {
    static constexpr int64_t kStallNs = 2'000'000'000;   // well inside the 5 s input dispatch timeout
    static bool stalled(int64_t lastPollNs, int64_t nowNs);
};

// Touches and keys the game has seen begin and not yet end. Game thread only.
class HeldInput {
public:
    struct Touch { int32_t id = 0; float x = 0, y = 0; };
    void touchBegin(int32_t id, float x, float y) { touchMove(id, x, y); }
    void touchMove(int32_t id, float x, float y);
    void touchEnd(int32_t id);
    void keyDown(int key);
    void keyUp(int key);
    // After a drain: what to cancel and release, once (both lists are empty afterwards).
    std::vector<Touch> takeTouches() { return std::exchange(touches_, {}); }
    std::vector<int> takeKeys() { return std::exchange(keys_, {}); }
    size_t touches() const { return touches_.size(); }
    size_t keys() const { return keys_.size(); }

private:
    std::vector<Touch> touches_;
    std::vector<int> keys_;
};

} // namespace nemi::platform::detail

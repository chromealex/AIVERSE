// REEL media clock and frame selection (docs/video.md).
//
// Integer microseconds only, so playback position is reproducible from the same inputs. Two masters:
//  - game time (no sound, or muted): advance(dt) with the presentation delta of the frame;
//  - audio (clip with sound): syncToAudio(heardUs) with how much of the clip's sound the device has played,
//    so the picture follows the sound and never drifts away from it.
// Rate is in 1/1000 (1000 = normal speed). Looping wraps the position and counts loops.
//
// GPU-TWIN: exempt — control code (one clock per playing video), no bulk computation.
#pragma once
#include <cstdint>
#include <span>

namespace nemi::video {

// The rules are Fledge: engine/fledge/video_play.fdg.
class MediaClock {
    struct Time {   // MediaTime of the rules
        int64_t duration = 0, position = 0;
        int32_t rate = 1000;
        uint32_t loops = 0;
        bool playing = false, loop = false, ended = false;
    } t_;
    friend struct MediaClockRows;
    friend class VideoPlayer;

public:
    void setDuration(int64_t us);
    void setLoop(bool on) { t_.loop = on; }
    void setRate(int32_t permille);
    void play();
    void pause() { t_.playing = false; }
    void seek(int64_t us);

    // Game-time master.
    void advance(int64_t dtUs);
    // Audio master: the clip time of the sound the device has played, counted across loops (monotonic while
    // playing: loop n of a clip of length D covers [n*D, (n+1)*D)).
    void syncToAudio(int64_t heardUs);

    int64_t position() const { return t_.position; }
    int64_t duration() const { return t_.duration; }
    int32_t rate() const { return t_.rate; }
    uint32_t loops() const { return t_.loops; }
    bool playing() const { return t_.playing; }
    bool ended() const { return t_.ended; }
    bool looping() const { return t_.loop; }
};

// Choice of the frame to show from a decode-ahead queue whose presentation times are ascending.
struct FramePick {
    int index = -1;      // frame to show now; -1 = all queued frames are in the future, keep the current one
    int dropped = 0;     // queued frames before `index` that are already late (drop them undisplayed)
    bool starving = false;   // the chosen frame is the last queued one: decode more
};

FramePick pickFrame(std::span<const int64_t> queuedPtsUs, int64_t mediaUs);

// What the clock hears of the mixer's voice that plays the sound of a video.
struct VoiceClock {
    int64_t stallUs = 0;       // game time the voice's time has stood still
    int64_t heardUs = -1;      // for VideoPlayer::update; -1 = game time drives
    float time = 0;
    uint32_t loops = 0;
    bool seekPending = false;  // the mixer reports the old voice time until it applies a seek
    // voiceSeconds: the time of a voice that plays. leads = false: game time drives in any case.
    void hear(float voiceSeconds, int64_t dtUs, int64_t durationUs, bool leads);
};

} // namespace nemi::video

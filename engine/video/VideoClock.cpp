// The code of VideoClock.h is Fledge (engine/fledge/video_play.fdg).
#include "VideoClock.h"

#include "engine/fledge/Call.h"

namespace nemi::video {
using namespace fledge::detail;

struct MediaClockRows {
    using Time = MediaClock::Time;
    static_assert(sizeof(Time) == sizeof(MediaTime) && offsetof(Time, rate) == offsetof(MediaTime, rate) &&
                  offsetof(Time, loops) == offsetof(MediaTime, loops) && offsetof(Time, ended) == offsetof(MediaTime, ended));
    static MediaTime row(const Time& t) { return value(t); }
};
using Rows = MediaClockRows;

static_assert(sizeof(VoiceClock) == sizeof(VideoVoice) && offsetof(VoiceClock, time) == offsetof(VideoVoice, time) &&
              offsetof(VoiceClock, seekPending) == offsetof(VideoVoice, seeking));

void MediaClock::setDuration(int64_t us) { t_ = value(nemi_fdg_media_lasting(Rows::row(t_), us)); }
void MediaClock::setRate(int32_t permille) { t_.rate = nemi_fdg_media_rate(permille); }
void MediaClock::play() { t_ = value(nemi_fdg_media_play(Rows::row(t_))); }
void MediaClock::seek(int64_t us) { t_ = value(nemi_fdg_media_seek(Rows::row(t_), us)); }
void MediaClock::advance(int64_t dtUs) { t_ = value(nemi_fdg_media_advance(Rows::row(t_), dtUs)); }
void MediaClock::syncToAudio(int64_t heardUs) { t_ = value(nemi_fdg_media_follow(Rows::row(t_), heardUs)); }

FramePick pickFrame(std::span<const int64_t> queuedPtsUs, int64_t mediaUs) {
    const auto p = nemi_fdg_media_pick(items(queuedPtsUs), mediaUs);
    return {p.index, p.dropped, p.starving};
}

void VoiceClock::hear(float voiceSeconds, int64_t dtUs, int64_t durationUs, bool leads) {
    const VideoVoice was = value(*this);
    *this = value(nemi_fdg_media_voice(was, voiceSeconds, dtUs, durationUs, leads));
}

} // namespace nemi::video

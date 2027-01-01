// The code of VideoAudio.h is Fledge (engine/fledge/video_play.fdg).
#include "VideoAudio.h"

#include "engine/fledge/Call.h"

#include <algorithm>

namespace nemi::video {
using namespace fledge::detail;

std::shared_ptr<audio::Clip> makeVideoClip(const VideoPlayer& p) {
    AudioBlock b;
    if (!p.readAllAudio(b) || !b.channels || !b.sampleRate) return nullptr;
    auto c = std::make_shared<audio::Clip>();
    c->channels = std::min<int>(b.channels, 2);
    c->sampleRate = int(b.sampleRate);
    c->pcm.resize(b.frames() * size_t(c->channels));
    nemi_fdg_media_clip(view(b.samples), b.channels, c->channels, items(std::span(c->pcm)));
    c->rms = audio::measureRms(*c);
    return c;
}

int64_t heardMicroseconds(float voiceSeconds, uint32_t completedLoops, int64_t durationUs) {
    return nemi_fdg_media_heard(voiceSeconds, int32_t(completedLoops), durationUs);
}

} // namespace nemi::video

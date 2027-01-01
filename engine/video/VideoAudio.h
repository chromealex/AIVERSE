// REEL: the sound of a video as a mixer clip (docs/video.md, stage V2). The clip is played as an ordinary voice of
// the AudioEngine (bus, volume, 3D position, ducking all apply), and the voice's play time is the audio master of
// the VideoPlayer clock, so the picture follows what the listener hears.
#pragma once
#include "VideoPlayer.h"
#include "engine/audio/Audio.h"
#include <memory>

namespace nemi::video {

// Whole sound of the clip as 16-bit PCM (nullptr without a decodable audio track). Long clips are streamed in a
// later stage; V2 decodes the full track once at open.
std::shared_ptr<audio::Clip> makeVideoClip(const VideoPlayer& p);

// Clip time the listener has heard, for VideoPlayer::update(dt, heardUs): voice time plus completed loops.
// Returns -1 when the voice is not playing (the player then falls back to game time).
int64_t heardMicroseconds(float voiceSeconds, uint32_t completedLoops, int64_t durationUs);

} // namespace nemi::video

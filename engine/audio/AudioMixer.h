// What the mixer and the engine share: music streams, playlists, the place of a source around the listener.
#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "Audio.h"
#include "AudioFeed.h"
#include "propagation/SoundSpace.h"

namespace nemi::audio {

// Streaming decoder for music (implemented on top of miniaudio in AudioDecode.cpp).
class StreamDecoder {
public:
    StreamDecoder();
    ~StreamDecoder();
    StreamDecoder(const StreamDecoder&) = delete;
    StreamDecoder& operator=(const StreamDecoder&) = delete;
    // Decodes to interleaved stereo float at `sampleRate`. `bytes` must outlive the decoder.
    bool open(std::shared_ptr<const std::string> bytes, int sampleRate);
    void close();
    bool isOpen() const;
    int read(float* stereo, int frames);   // returns frames produced; < frames at end of track
    bool seek(int64_t frame);              // in output frames
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    std::shared_ptr<const std::string> bytes_;
};

struct MusicTrack {
    std::shared_ptr<const std::string> bytes;
    float loopStart = -1;   // seconds; >= 0: after the end (or loopEnd) play on from here, forever
    float loopEnd = 0;      // seconds; 0 = end of file
    float intensity = 0;    // layers: fades in as the music intensity passes this value
};

enum class Quantize : uint8_t { Now, Beat, Bar };

struct Playlist {
    std::string name;
    std::vector<MusicTrack> tracks;   // played in order (or shuffled)
    std::vector<MusicTrack> layers;   // adaptive: synchronized stems mixed by intensity (instead of tracks)
    float layerLoopStart = 0, layerLoopEnd = 0;  // the layer set loops between these (seconds)
    bool shuffle = false, loop = true;
    float volume = 1.0f;
    float bpm = 0;                    // > 0: beat grid for transitions and synced stingers
    int beatsPerBar = 4;
    float offset = 0;                 // seconds before the first beat
    Quantize transition = Quantize::Now;  // switching away from this playlist waits for the next beat / bar
};

// Result of placing a source relative to the listener. Pure function shared by both threads.
struct Spatial {
    float gain = 1;      // distance (and rear) attenuation, 0..1
    float pan = 0;       // -1 left .. 1 right
    float t = 0;         // 0 at min distance .. 1 at max distance
    float cutoff = 0;    // low-pass Hz (air absorption, rear); 0 = open
    float send = 0;      // reverb send 0..1
    float distance = 0;  // world units
    // binaural (Environment::binaural): interaural time difference in seconds (> 0: source on the right, the left
    // ear hears it later) and an extra low-pass per ear (head shadow on the far ear); 0 = none
    float itd = 0;
    float cutoffL = 0, cutoffR = 0;
};
Spatial spatialize(const ListenerPose& l, const Environment& env, const DistanceDef& d, float x, float y, float z);
float distanceGain(const DistanceDef& d, float distance, float hearing);
float farWeight(float t, float from);   // 0 = all near variant, 1 = all far variant

} // namespace nemi::audio

// Audio-thread side of the engine: voices, music streams, buses, 3D spatialization, distance
// effects (air absorption, reverb send, near/far crossfade), binaural cues and Doppler. The main thread only pushes
// orders; render() does them and mixes. The mixer is engine/fledge/sound_mixer.fdg; this class holds the clips, feeds,
// decoders and the queue between the threads.
//
// GPU-TWIN: exempt — real-time control: at most a few dozen voices per ~5 ms block, each with running filter, fade
// and resampling state on the audio thread; a GPU round trip is longer than the audio period. Bulk offline audio
// (generated music) is rendered by gen/NoteRender.h, which has a GPU twin.
#pragma once
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "Audio.h"
#include "AudioFeed.h"
#include "engine/fledge/generated/nemi_fdg.h"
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
MixEar earRow(const ListenerPose& l);
MixAir airRow(const Environment& e);
float distanceGain(const DistanceDef& d, float distance, float hearing);
float farWeight(float t, float from);   // 0 = all near variant, 1 = all far variant

// The queue between the threads, and what the orders point to. All that the mixer keeps is an object of engine/fledge/sound_mixer.fdg.
class Mixer {
public:
    Mixer();
    ~Mixer();
    void configure(int sampleRate, int maxVoices, bool reverb);
    // Main thread: `fill` writes the rest of the order. The result is its number; `owner` stays alive as long as the mixer needs its memory.
    template <class Fill> uint64_t push(SoundOrder what, Fill fill, std::shared_ptr<const void> owner = {}) {
        const int64_t number = ++pushed_;
        const int64_t source = int64_t(reinterpret_cast<intptr_t>(owner.get()));
        if (owner) keep(number, std::move(owner));
        std::lock_guard<std::mutex> lock(mutex_);
        MixOrder& o = pending_.emplace_back();
        o.number = number;
        o.source = source;
        o.what = what;
        fill(o);
        return uint64_t(number);
    }
    // `fill` writes the place, the bus, the limits; one of clip and feed is null.
    template <class Fill> uint64_t play(std::shared_ptr<const Clip> clip, std::shared_ptr<PcmFeed> feed, Fill fill) {
        const Clip* c = clip.get();
        const PcmFeed* f = feed.get();
        std::shared_ptr<const void> owner = std::move(feed);
        if (c) owner = std::move(clip);
        return push(SoundOrder_PLAY, [&](MixOrder& o) {
            samples(o, c, f);
            fill(o.play);
        }, std::move(owner));
    }
    uint64_t music(std::shared_ptr<const Playlist> list, float fade);
    uint64_t field(std::shared_ptr<const SoundField> field);
    // Main thread, now and then: lets go of what no voice needs any more.
    void release();
    // Main thread: the voices after the last render and the last order it did.
    void status(std::vector<MixSeen>& out, uint64_t& applied) const;
    void render(float* out, int frames);      // audio thread
    int activeVoices() const { return active_.load(std::memory_order_relaxed); }
    int sampleRate() const { return rate_; }

private:
    struct Kept { int64_t number; std::shared_ptr<const void> owner; };
    struct Stream { const Playlist* list = nullptr; std::vector<std::unique_ptr<StreamDecoder>> layers; };
    static int64_t ask(void* self, SoundAsk what, int64_t x, int64_t y, void* p);
    void call(SoundOp op, int64_t x, int64_t y, void* p);
    static void samples(MixOrder& o, const Clip* clip, const PcmFeed* feed);
    void keep(int64_t number, std::shared_ptr<const void> owner);
    void publish();                           // under statusMutex_

    std::mutex mutex_;
    std::vector<MixOrder> pending_, work_;
    int64_t pushed_ = 0;                      // main thread, with the rest of this line
    std::vector<Kept> kept_;
    std::vector<std::string> names_;          // of playlists
    std::vector<int64_t> stillUsed_;
    size_t releaseAt_ = 64;
    mutable std::mutex statusMutex_;
    std::vector<MixSeen> status_;
    std::vector<int64_t> used_;
    int64_t statusApplied_ = 0;
    int rate_ = 48000;
    std::atomic<int> active_{0};
    Stream streams_[2];
    // the object, and the lists that it told of
    void* memory_ = nullptr;
    fl_fn_SoundOp_long_long_ptr__long object_{};
    fl_arr_MixNow now_{};
    fl_arr_MixSeen seen_{};
    fl_arr_long uses_{};
};

} // namespace nemi::audio

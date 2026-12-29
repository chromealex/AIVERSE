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
#include <mutex>
#include "AudioMixer.h"
#include "engine/fledge/generated/nemi_fdg.h"

namespace nemi::audio {

MixEar earRow(const ListenerPose& l);
MixAir airRow(const Environment& e);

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

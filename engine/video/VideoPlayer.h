// REEL video player (docs/video.md, stage V2): one playing clip with a decode-ahead queue, the media clock and
// frame selection. Renderer- and audio-agnostic: the current picture is a CPU VideoFrame; VideoTexture.h uploads
// it, VideoAudio.h turns the clip's sound into a mixer clip whose voice time drives the clock (audio master).
//
// Threading: by default a worker thread decodes ahead (Options::threaded). With threaded = false the calling
// thread decodes inside update() exactly as far as needed, so headless servers and tests are deterministic.
// All public methods are called from one owner thread. Which picture is decoded and shown is Fledge: engine/fledge/video_player.fdg.
#pragma once
#include "VideoClock.h"
#include "VideoFrameReader.h"
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

namespace nemi::video {

class VideoPlayer {
public:
    struct Options {
        int decodeAhead = 6;      // pictures queued ahead of the clock
        bool threaded = true;
        bool loop = false;
        int32_t ratePermille = 1000;
    };
    struct Stats {
        uint64_t decoded = 0, shown = 0, dropped = 0;
        uint32_t loops = 0;
    };

    VideoPlayer();
    VideoPlayer(const VideoPlayer&) = delete;
    VideoPlayer& operator=(const VideoPlayer&) = delete;
    ~VideoPlayer();

    bool open(const std::string& path, const Options& o, std::string* error = nullptr);
    bool open(std::unique_ptr<ByteSource> source, const Options& o, std::string* error = nullptr);
    void close();
    bool isOpen() const { return open_; }

    void play() { clock_.play(); }
    void pause() { clock_.pause(); }
    void seek(int64_t us);
    void setRate(int32_t permille) { clock_.setRate(permille); }
    void setLoop(bool on);

    // Once per presented frame. heardUs >= 0: audio master (clip time of the sound heard, counted across loops,
    // see MediaClock::syncToAudio); heardUs < 0: game-time master advanced by dtUs. Returns true when a new picture
    // became current (upload it).
    bool update(int64_t dtUs, int64_t heardUs = -1);

    const VideoFrame* current() const { return seen_.shown ? &current_ : nullptr; }
    uint64_t currentSerial() const { return uint64_t(seen_.serial); }
    const MediaClock& clock() const { return clock_; }
    int width() const { return width_; }
    int height() const { return height_; }
    int rotation() const { return rotation_; }
    int64_t durationUs() const { return durationUs_; }
    bool hasAudio() const { return hasAudio_; }
    Stats stats() const;
    const std::string& error() const { return error_; }
    // Opens a second reader on the same file for the sound (VideoAudio.h); false without a decodable audio track.
    bool readAllAudio(AudioBlock& out) const;

private:
    struct Object;
    void worker();
    int64_t decode(int64_t wish, std::unique_lock<std::mutex>* lock);   // what PlayerOp GOT says; mutex_ is held, but not while decoding

    std::string path_;
    std::vector<uint8_t> memoryCopy_;
    VideoFrameReader reader_;
    Options opt_{};
    MediaClock clock_;
    int width_ = 0, height_ = 0, rotation_ = 0;
    int64_t durationUs_ = 0;
    bool hasAudio_ = false, open_ = false;

    // PlayerSeen of the rules.
    struct Seen {
        int64_t serial = 0, dropped = 0, decoded = 0;
        bool shown = false;
    } seen_;
    mutable std::mutex mutex_;   // the object and the queue
    std::mutex readerMutex_;     // reader_ (decode and seek), always taken after mutex_ is released or held
    std::condition_variable cv_;
    std::unique_ptr<Object> object_;
    std::thread thread_;
    bool stop_ = false;
    std::deque<VideoFrame> queue_;
    VideoFrame current_;
    std::string error_;
};

} // namespace nemi::video

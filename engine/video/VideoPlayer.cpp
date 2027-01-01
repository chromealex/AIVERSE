// REEL video player. See VideoPlayer.h. The rules are Fledge (engine/fledge/video_player.fdg); here are the file, the decoder, its thread and
// the pictures.
#include "VideoPlayer.h"

#include <algorithm>
#include <chrono>
#include <vector>
#include "engine/fledge/HeldObject.h"

namespace nemi::video {

struct VideoPlayer::Object : fledge::HeldObject<fl_fn_PlayerOp_long_long__long> {
    using HeldObject::HeldObject;
};

VideoPlayer::VideoPlayer() = default;
VideoPlayer::~VideoPlayer() { close(); }

bool VideoPlayer::open(const std::string& path, const Options& o, std::string* error) {
    close();
    path_ = path;
    auto f = std::make_unique<FileSource>();
    if (!f->open(path)) { error_ = "cannot open video file"; if (error) *error = error_; return false; }
    return open(std::move(f), o, error);
}

bool VideoPlayer::open(std::unique_ptr<ByteSource> source, const Options& o, std::string* error) {
    if (open_) close();
    if (path_.empty() && source) {   // memory source: keep a copy so the sound can be read independently
        memoryCopy_.resize(size_t(source->size()));
        if (!memoryCopy_.empty() && !source->read(0, memoryCopy_.data(), memoryCopy_.size())) { error_ = "read error"; if (error) *error = error_; return false; }
        source = std::make_unique<MemorySource>(memoryCopy_);
    }
    if (!reader_.open(std::move(source), &error_)) { if (error) *error = error_; path_.clear(); return false; }
    if (!reader_.videoTrack()) { error_ = "the file has no video track"; if (error) *error = error_; path_.clear(); return false; }
    opt_ = o;
    width_ = reader_.width(); height_ = reader_.height(); rotation_ = reader_.videoTrack()->rotation;
    durationUs_ = reader_.durationUs();
    hasAudio_ = reader_.audioTrack() != nullptr;
    clock_ = MediaClock{};
    clock_.setDuration(durationUs_);
    clock_.setLoop(o.loop);
    clock_.setRate(o.ratePermille);
    stop_ = false;
    queue_.clear();
    seen_ = {};
    static_assert(sizeof(MediaClock::Time) == sizeof(MediaTime) && sizeof(Seen) == sizeof(PlayerSeen));
    object_ = std::make_unique<Object>(8192, [&] {
        return nemi_fdg_video_player(fledge::sameLayout<fl_arr_MediaTime>(clock_.t_), fledge::sameLayout<fl_arr_PlayerSeen>(seen_), o.decodeAhead);
    });
    open_ = true;
    if (opt_.threaded) thread_ = std::thread([this] { worker(); });
    return true;
}

void VideoPlayer::close() {
    if (thread_.joinable()) {
        { std::lock_guard<std::mutex> l(mutex_); stop_ = true; }
        cv_.notify_all();
        thread_.join();
    }
    open_ = false;
    queue_.clear();
    seen_.shown = false;
    object_.reset();
    reader_ = VideoFrameReader{};
    memoryCopy_.clear();
    path_.clear();
}

// One picture for the queue. A thread lets go of `lock` while it decodes: a jump in between makes the picture worthless.
int64_t VideoPlayer::decode(int64_t wish, std::unique_lock<std::mutex>* lock) {
    if (lock) lock->unlock();
    VideoFrame f;
    enum Came : int64_t { End, Later, Picture, Again } came = Picture;   // PlayerCame of the rules
    {
        std::lock_guard<std::mutex> r(readerMutex_);
        if (!reader_.next(f)) {
            came = reader_.waiting() ? Later : End;   // the decoder of a browser gives its pictures in a later frame
            if (came == End && wish > 0 && reader_.error().empty()) {
                reader_.seek(0);
                if (reader_.next(f)) came = Again;
            }
        }
    }
    if (lock) lock->lock();
    const int64_t told = object_->call(PlayerOp_GOT, came, f.ptsUs);
    if (told > 0) queue_.push_back(std::move(f));
    return told;
}

void VideoPlayer::worker() {
    std::unique_lock<std::mutex> l(mutex_);
    while (!stop_) {
        const int64_t wish = object_->call(PlayerOp_WANT, 0, 0);
        if (wish < 0) cv_.wait(l);
        else if (decode(wish, &l) < 0) cv_.wait_for(l, std::chrono::milliseconds(2));
    }
}

void VideoPlayer::seek(int64_t us) {
    if (!open_) return;
    {
        std::lock_guard<std::mutex> l(mutex_);
        const int64_t from = object_->call(PlayerOp_JUMP, us, 0);
        queue_.clear();
        std::lock_guard<std::mutex> r(readerMutex_);
        reader_.seek(from);
    }
    cv_.notify_all();
}

void VideoPlayer::setLoop(bool on) {
    if (!open_) return clock_.setLoop(on);
    std::lock_guard<std::mutex> l(mutex_);
    object_->call(PlayerOp_LOOP, on, 0);
    cv_.notify_all();
}

bool VideoPlayer::update(int64_t dtUs, int64_t heardUs) {
    if (!open_) return false;
    int64_t late;
    {
        std::lock_guard<std::mutex> l(mutex_);
        object_->call(PlayerOp_STEP, dtUs, heardUs);
        if (!opt_.threaded) {
            const auto more = [&] {
                const int64_t wish = object_->call(PlayerOp_WANT_DUE, 0, 0);
                return wish >= 0 && decode(wish, nullptr) > 0;
            };
            while (more()) {}
            if (!seen_.shown && queue_.empty()) more();
        }
        late = object_->call(PlayerOp_SHOW, 0, 0);
        if (late >= 0) {
            queue_.erase(queue_.begin(), queue_.begin() + late);
            current_ = std::move(queue_.front());
            queue_.pop_front();
        }
    }
    cv_.notify_all();
    return late >= 0;
}

VideoPlayer::Stats VideoPlayer::stats() const {
    std::lock_guard<std::mutex> l(mutex_);
    return {uint64_t(seen_.decoded), uint64_t(seen_.serial), uint64_t(seen_.dropped), clock_.loops()};
}

bool VideoPlayer::readAllAudio(AudioBlock& out) const {
    if (!hasAudio_) return false;
    VideoFrameReader r;
    const bool opened = path_.empty() ? r.open(std::make_unique<MemorySource>(memoryCopy_)) : r.open(path_);
    if (!opened) return false;
    out = AudioBlock{};
    AudioBlock b;
    // The mixer consumes PCM from sample zero and ignores timestamps. Apply the
    // track edit once, even if a decoder clamps negative input timestamps to zero.
    const Track* track = r.audioTrack();
    if (!track) return false;
    uint64_t skip = 0;
    while (r.nextAudio(b)) {
        if (!b.channels || !b.sampleRate) return false;
        if (!out.sampleRate) {
            out.sampleRate = b.sampleRate;
            out.channels = b.channels;
            const int64_t before = nemi_fdg_video_sound_before(track->presentationOffset, b.sampleRate, track->timescale);
            if (before < 0) return false;
            skip = uint64_t(before);
            if (track->presentationOffset <= 0) out.ptsUs = b.ptsUs;
        }
        if (b.channels != out.channels || b.sampleRate != out.sampleRate) return false;
        const size_t trim = size_t(std::min<uint64_t>(skip, b.frames()));
        skip -= trim;
        out.samples.insert(out.samples.end(), b.samples.begin() + ptrdiff_t(trim * b.channels), b.samples.end());
    }
    return !out.samples.empty();
}

} // namespace nemi::video

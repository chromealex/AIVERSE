// REEL clip recording. See ClipRecorder.h. The rules are Fledge (engine/fledge/clip.fdg, clip_recorder.fdg): the size, which pictures are
// taken, the times in the file, what happens when an encoder refuses, what an instant replay keeps and how it becomes a file. Here are the
// encoders, the file, the bytes of the samples and the threads.
// No GPU twin here: queueing, timing, encoder calls and muxing, under the exemption video.clip_recorder
// (ClipRecorder.h); the per-pixel steps are rgbaHalve / rgbaToNv12 (VideoColor.h, twins in GpuVideoColor.h).
#include "ClipRecorder.h"

#include "engine/fledge/HeldObject.h"

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <mutex>
#include <thread>

namespace nemi::video {
using namespace fledge::detail;

void clipSize(int w, int h, int maxW, int maxH, int& outW, int& outH, int& halvings) {
    const ClipSize s = nemi_fdg_clip_size(w, h, maxW, maxH);
    outW = s.width; outH = s.height; halvings = s.halvings;
}

namespace {

constexpr uint32_t kVideoTimescale = 90000;

constexpr int64_t kNever = INT64_MIN;

bool isMp4Codec(Codec c) { return c == Codec::H264 || c == Codec::Hevc || c == Codec::Aac; }

std::string withExtension(const std::string& path, const char* ext) {
    std::filesystem::path p(path);
    p.replace_extension(ext);
    return p.string();
}

void makeFolder(const std::string& path) {
    std::error_code ec;
    const auto parent = std::filesystem::path(path).parent_path();
    if (!parent.empty()) std::filesystem::create_directories(parent, ec);
}

bool beginFile(FileSink& file, MovieWriter& writer, const std::string& path, bool mp4) {
    writer = MovieWriter{};
    return file.open(path) && writer.begin(file, mp4 ? MovieWriter::Brand::Mp4 : MovieWriter::Brand::QuickTime);
}

using Recorder = fledge::HeldObject<fl_fn_ClipOp_long_long_long_long__long>;

} // namespace

struct ClipRecorder::Impl {
    struct Job {
        bool picture = false;
        std::string savePath;   // instant replay: write the memory to this file
        VideoFrame frame;
        std::vector<float> sound;
    };

    ClipConfig cfg;
    // shared between the caller and the worker (mu)
    mutable std::mutex mu;
    std::condition_variable cv;
    std::deque<Job> jobs;
    size_t queuedPictures = 0;
    bool stopRequested = false;
    ClipStatus status;
    ClipPace pace{kNever, kNever, 0, 0, false};   // lost_end: end of the last dropped picture (recording clock), the clip lasts until then
    std::thread worker;

    // worker only
    std::unique_ptr<VideoEncoder> venc;
    std::unique_ptr<AudioEncoder> aenc;
    FileSink file, replayFile;
    MovieWriter writer, replayWriter;
    uint32_t videoTrack = 0, audioTrack = 0;
    bool replay = false, done = false;
    int width = 0, height = 0;                  // of the clip, once its encoder has begun
    VideoFrame frame;                           // the picture at hand
    std::span<const float> heard;               // the sound at hand
    std::vector<float> heardRow, keptSound;     // keptSound: from before the first picture
    std::vector<EncodedSample> newPictures, newSounds;   // from the encoders
    size_t nextPicture = 0, nextSound = 0;
    std::deque<EncodedSample> pictures, sounds; // they wait for the file or for a replay
    ClipPiece piece{};
    ClipFacts facts{};
    ReplayStatus saving, replayResult;          // replayResult: (mu)
    std::unique_ptr<Recorder> rules;

    void open() {
        rules = std::make_unique<Recorder>(16384, [&] {
            const auto asked = [](void* self, ClipAsk what, int64_t x, int64_t y, int64_t z, int64_t w) {
                const InMemory outside(nullptr);
                return static_cast<Impl*>(self)->ask(what, x, y, z, w);
            };
            return nemi_fdg_clip_recorder({asked, this}, fledge::sameLayout<fl_arr_ClipPiece>(piece), fledge::sameLayout<fl_arr_ClipFacts>(facts), cfg.fps,
                                          cfg.maxWidth, cfg.maxHeight, int32_t(cfg.sampleRate), cfg.channels, replay ? cfg.replaySeconds : 0.0, aenc != nullptr);
        });
    }
    int64_t tell(ClipOp op, int64_t x = 0, int64_t y = 0, int64_t z = 0, int64_t w = 0) {
        const int64_t r = rules->call(op, x, y, z, w);
        std::lock_guard<std::mutex> l(mu);
        status.width = facts.width; status.height = facts.height;
        status.frames = uint64_t(facts.frames);
        status.bytes = uint64_t(facts.bytes);
        status.durationUs = facts.lasting;
        return r;
    }

    void fail(int64_t fault, int64_t w, int64_t h) {
        const auto name = [](const auto& encoder) { return std::string(encoder->backend()); };
        std::string why;
        switch (fault) {   // ClipFault
        case 0: why = "mux: " + writer.error(); break;
        case 1: why = "cannot create the clip file"; break;
        case 2: why = "picture too small to record"; break;
        case 3: why = "video encoder " + name(venc) + " refused " + std::to_string(w) + "x" + std::to_string(h); break;
        case 4: why = "video encoder " + name(venc) + " failed"; break;
        case 5: why = "RGBA -> NV12"; break;
        case 6: why = "video encoder finish"; break;
        case 7: why = "audio encoder " + name(aenc) + " failed"; break;
        case 8: why = "audio encoder builtin failed"; break;
        case 9: why = "audio encoder finish"; break;
        case 10: why = "no pictures were recorded"; break;
        default: why = "file write error"; break;
        }
        std::lock_guard<std::mutex> l(mu);
        status.ok = false;
        if (status.error.empty()) status.error = std::move(why);
    }

    // ---------------------------------------------------------------- the encoders
    VideoEncoderConfig pictureConfig(int64_t w, int64_t h) const {
        VideoEncoderConfig c;
        c.width = int(w); c.height = int(h); c.fpsNum = cfg.fps; c.fpsDen = 1;
        c.bitrateKbps = cfg.bitrateKbps; c.keyframeInterval = cfg.fps * (replay ? 1 : 2);   // a replay is cut at sync pictures
        c.quality = cfg.quality;
        return c;
    }
    bool plainPictures(int64_t w, int64_t h) {
        if (venc->backend() == "builtin") return false;
        auto mjpeg = createVideoEncoder(Codec::Mjpeg);
        if (!mjpeg || !mjpeg->begin(pictureConfig(w, h))) return false;
        std::fprintf(stderr, "[clip] %s refused the pictures: recording with the built-in codec\n", std::string(venc->backend()).c_str());
        venc = std::move(mjpeg);
        std::lock_guard<std::mutex> l(mu);
        status.videoBackend = "builtin";
        status.videoCodec = Codec::Mjpeg;
        return true;
    }
    bool plainSound() {   // the clip becomes .mov: MP4 has no PCM
        if (aenc->backend() == "builtin") return false;
        auto pcm = createAudioEncoder(Codec::PcmS16LE);
        if (!pcm || !pcm->begin(cfg.sampleRate, cfg.channels)) return false;
        std::fprintf(stderr, "[clip] %s audio encoder failed: recording the sound as PCM\n", std::string(aenc->backend()).c_str());
        aenc = std::move(pcm);
        newSounds.clear();
        nextSound = 0;
        std::lock_guard<std::mutex> l(mu);
        status.audioBackend = "builtin";
        status.audioCodec = Codec::PcmS16LE;
        return true;
    }
    void halve() {
        std::vector<uint32_t> half;
        rgbaHalve(frame.rgba, frame.width, frame.height, half);
        frame.rgba.swap(half);
        frame.width = (frame.width + 1) / 2; frame.height = (frame.height + 1) / 2;
    }
    void resize(int w, int h, bool nearest) {
        std::vector<uint32_t> out(size_t(w) * size_t(h));
        if (nearest) rgbaNearest(frame.rgba, frame.width, frame.height, out, w, h);
        else for (int y = 0; y < h; ++y) std::memcpy(out.data() + size_t(y) * size_t(w), frame.rgba.data() + size_t(y) * size_t(frame.width), size_t(w) * 4);
        frame.rgba.swap(out);
        frame.width = w; frame.height = h;
    }
    int64_t encodePicture(int64_t us, int64_t lasting) {
        if (venc->inputLayout() == PixelLayout::Nv12 && frame.layout == PixelLayout::Rgba8) {
            YuvImage y;
            y.colorSpace = {YuvMatrix::Bt709, YuvRange::Limited};
            if (!rgbaToNv12(frame.rgba, frame.width, frame.height, y)) return -1;
            frame.yuv = std::move(y);
            frame.rgba.clear();
            frame.layout = PixelLayout::Nv12;
        }
        frame.ptsUs = us;
        frame.durationUs = lasting;
        return venc->encode(frame, newPictures);
    }
    int64_t keptBecomesHeard(int64_t skip) {
        heardRow.clear();
        if (size_t(skip) < keptSound.size()) heardRow.assign(keptSound.begin() + ptrdiff_t(skip), keptSound.end());
        keptSound = {};
        heard = heardRow;
        return int64_t(heard.size());
    }
    // The next sample of an encoder goes behind the waiting ones.
    bool next(std::vector<EncodedSample>& from, size_t& at, std::deque<EncodedSample>& to, bool empty) {
        while (!empty && at < from.size() && from[at].data.empty()) ++at;
        if (at == from.size()) { from.clear(); at = 0; return false; }
        to.push_back(std::move(from[at++]));
        const EncodedSample& s = to.back();
        piece = {s.dtsUs, s.ptsUs, s.durationUs, int64_t(s.data.size()), s.sync};
        return true;
    }
    static int64_t drop(std::deque<EncodedSample>& from, int64_t n) {
        int64_t bytes = 0;
        for (; n > 0; --n) { bytes += int64_t(from.front().data.size()); from.pop_front(); }
        return bytes;
    }

    // ---------------------------------------------------------------- the file
    bool mp4() const { return isMp4Codec(venc->codec()) && (!aenc || isMp4Codec(aenc->codec())); }
    bool codecsKnown() const {
        const Codec c = venc->codec();
        if ((c == Codec::H264 || c == Codec::Hevc) && venc->codecConfig().empty()) return false;
        return !aenc || aenc->codec() != Codec::Aac || !aenc->codecConfig().empty();
    }
    uint32_t addPictures(MovieWriter& w) const {
        MovieWriter::VideoTrackDesc d;
        d.codec = venc->codec(); d.width = uint16_t(width); d.height = uint16_t(height); d.timescale = kVideoTimescale;
        d.codecConfig = venc->codecConfig();
        return w.addVideoTrack(d);
    }
    uint32_t addSounds(MovieWriter& w, uint32_t priming) const {
        MovieWriter::AudioTrackDesc d;
        d.codec = aenc->codec(); d.sampleRate = cfg.sampleRate; d.channels = cfg.channels;
        d.codecConfig = aenc->codecConfig();
        d.primingFrames = priming;
        return w.addAudioTrack(d);
    }
    // Only the header has been written: the file starts over with another extension and brand.
    bool reopen() {
        const std::string next = withExtension(cfg.path, ".mov");
        file.close();
        std::error_code ec;
        std::filesystem::remove(status.path, ec);
        if (!beginFile(file, writer, next, false)) return false;
        std::lock_guard<std::mutex> l(mu);
        status.path = next;
        return true;
    }
    static bool write(MovieWriter& w, uint32_t track, std::deque<EncodedSample>& from, int64_t dts, int64_t lasting, int64_t shift) {
        const EncodedSample s = std::move(from.front());
        from.pop_front();
        return w.writeSample(track, s.data, dts, uint32_t(lasting), s.sync, int32_t(shift));
    }

    // ---------------------------------------------------------------- a replay
    bool saved(std::string error) {
        if (!error.empty()) { saving.ok = false; saving.error = std::move(error); }
        replayFile.close();
        std::lock_guard<std::mutex> l(mu);
        saving.saved = replayResult.saved + 1;
        replayResult = std::move(saving);
        return false;
    }
    bool saveBegin() {
        const bool m = mp4();
        saving.path = withExtension(saving.path, m ? ".mp4" : ".mov");
        makeFolder(saving.path);
        if (!beginFile(replayFile, replayWriter, saving.path, m)) return saved("cannot create the replay file");
        videoTrack = addPictures(replayWriter);
        return videoTrack || saved("mux: " + replayWriter.error());
    }
    bool saveTrack(int64_t priming) {
        audioTrack = addSounds(replayWriter, aenc->codec() == Codec::Aac ? uint32_t(priming) : 0);
        return audioTrack || saved("mux: " + replayWriter.error());
    }
    bool savePicture(int64_t i, int64_t dts, int64_t lasting, int64_t shift) {
        const EncodedSample& s = pictures[size_t(i)];
        return replayWriter.writeSample(videoTrack, s.data, dts, uint32_t(lasting), s.sync, int32_t(shift)) || saved("mux: " + replayWriter.error());
    }
    bool saveSound(int64_t i, int64_t dts, int64_t lasting, int64_t from) {
        const EncodedSample& s = sounds[size_t(i)];
        std::span<const uint8_t> data(s.data);
        const size_t frameBytes = size_t(cfg.channels) * 2;
        if (from >= 0) data = data.subspan(size_t(from) * frameBytes, size_t(lasting) * frameBytes);
        return replayWriter.writeSample(audioTrack, data, dts, uint32_t(lasting), from >= 0 || s.sync) || saved("mux: " + replayWriter.error());
    }
    bool saveEnd(int64_t frames, int64_t lasting) {
        saving.frames = uint64_t(frames);
        saving.durationUs = lasting;
        if (!replayWriter.finish()) return saved("mux: " + replayWriter.error());
        saving.bytes = replayFile.position();
        if (!replayFile.close()) return saved("file write error");
        std::fprintf(stderr, "[clip] replay saved: %llu pictures, %.2f s\n", (unsigned long long)saving.frames, double(lasting) / 1e6);
        saved({});
        return true;
    }

    int64_t ask(ClipAsk what, int64_t x, int64_t y, int64_t z, int64_t w) {
        switch (what) {
        case ClipAsk_START_PICTURES: width = int(x); height = int(y); return venc->begin(pictureConfig(x, y));
        case ClipAsk_PLAIN_PICTURES: if (!plainPictures(x, y)) return 0; width = int(x); height = int(y); return 1;
        case ClipAsk_PLAIN_SOUND: return plainSound();
        case ClipAsk_REOPEN: return reopen();
        case ClipAsk_TO_RGBA: frame.makeRgba(); return frame.layout == PixelLayout::Rgba8;
        case ClipAsk_HALVE: halve(); return 1;
        case ClipAsk_CROP: resize(int(x), int(y), false); return 1;
        case ClipAsk_NEAREST: resize(int(x), int(y), true); return 1;
        case ClipAsk_ENCODE_PICTURE: return encodePicture(x, y);
        case ClipAsk_COLLECT_PICTURES: venc->collect(newPictures); return 1;
        case ClipAsk_END_PICTURES: return venc->finish(newPictures);
        case ClipAsk_KEEP_SOUND: keptSound.insert(keptSound.end(), heard.begin(), heard.end()); return 1;
        case ClipAsk_KEPT_SOUND: return keptBecomesHeard(x);
        case ClipAsk_ENCODE_SOUND: return aenc->encode(heard.first(size_t(x)), newSounds);
        case ClipAsk_ENCODE_SILENCE: return aenc->encode(std::vector<float>(size_t(x) * cfg.channels, 0.f), newSounds);
        case ClipAsk_SILENCE: heardRow.assign(size_t(x) * cfg.channels, 0.f); heard = heardRow; return int64_t(heard.size());
        case ClipAsk_COLLECT_SOUND: aenc->collect(newSounds); return 1;
        case ClipAsk_END_SOUND: return aenc->finish(newSounds);
        case ClipAsk_NEXT_PICTURE: return next(newPictures, nextPicture, pictures, true);
        case ClipAsk_NEXT_SOUND: return next(newSounds, nextSound, sounds, false);
        case ClipAsk_BUSY: return venc->inFlight() || (aenc && aenc->inFlight());
        case ClipAsk_SOUND_KIND: return isPcm(aenc->codec()) ? 1 : aenc->codec() == Codec::Aac ? 2 : 0;
        case ClipAsk_SOUND_HEAD: return aenc->primingFrames();
        case ClipAsk_CODECS_KNOWN: return codecsKnown();
        case ClipAsk_ADD_TRACKS:
            videoTrack = addPictures(writer);
            if (videoTrack && aenc) audioTrack = addSounds(writer, aenc->primingFrames());
            return videoTrack && (!aenc || audioTrack);
        case ClipAsk_WRITE_PICTURE: return write(writer, videoTrack, pictures, x, y, z);
        case ClipAsk_WRITE_SOUND: return write(writer, audioTrack, sounds, x, y, 0);
        case ClipAsk_DROP_PICTURES: return drop(pictures, x);
        case ClipAsk_DROP_SOUNDS: return drop(sounds, x);
        case ClipAsk_PLACE: return int64_t(file.position());
        case ClipAsk_END_FILE: return writer.finish();
        case ClipAsk_CLOSE_FILE: return file.close();
        case ClipAsk_REMOVE_FILE: { std::error_code ec; return std::filesystem::remove(status.path, ec); }
        case ClipAsk_SAVE_BEGIN: return saveBegin();
        case ClipAsk_SAVE_TRACK: return saveTrack(x);
        case ClipAsk_SAVE_PICTURE: return savePicture(x, y, z, w);
        case ClipAsk_SAVE_SOUND: return saveSound(x, y, z, w);
        case ClipAsk_SAVE_END: return saveEnd(x, y);
        case ClipAsk_SAVE_FAIL:
            if (x != 12) return saved("invalid replay audio edit");
            saving.path.clear();
            return saved("nothing recorded yet");
        case ClipAsk_FAIL: fail(x, y, z); return 0;
        }
        return 0;
    }

    // True when everything is written (asynchronous encoders may need several calls).
    bool finishStep() {
        if (done) return true;
        int64_t lost;
        { std::lock_guard<std::mutex> l(mu); lost = pace.lost_end; }
        done = tell(ClipOp_FINISH, lost) != 0;
        if (!done) return false;
        std::lock_guard<std::mutex> l(mu);
        status.recording = false;
        status.finished = true;
        return true;
    }

    // Runs queued jobs; when stop was requested and the queue is empty, finishes. True when done.
    bool step(bool wait) {
        for (;;) {
            Job job;
            {
                std::unique_lock<std::mutex> l(mu);
                if (wait) cv.wait(l, [&] { return !jobs.empty() || stopRequested; });
                if (jobs.empty()) {
                    if (!stopRequested) return false;
                    l.unlock();
                    if (finishStep()) return true;
                    if (!wait) return false;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    continue;
                }
                job = std::move(jobs.front());
                jobs.pop_front();
                if (job.picture) --queuedPictures;
            }
            if (!job.savePath.empty()) {
                saving = {};
                saving.path = job.savePath;
                tell(ClipOp_SAVE);
            } else if (job.picture) {
                frame = std::move(job.frame);
                tell(ClipOp_SEE, frame.width, frame.height, frame.ptsUs, frame.layout == PixelLayout::Rgba8);
            } else {
                heard = job.sound;
                tell(ClipOp_HEAR, int64_t(heard.size()));
            }
        }
    }
};

ClipRecorder::ClipRecorder() = default;
ClipRecorder::~ClipRecorder() { stop(); }

bool ClipRecorder::start(const ClipConfig& config, std::string* error) {
    stop();
    auto m = std::make_shared<Impl>();
    m->cfg = config;
    m->cfg.fps = std::clamp(m->cfg.fps, 1, 240);
    m->cfg.channels = std::clamp<uint16_t>(m->cfg.channels, 1, 8);
    if (!m->cfg.sampleRate) m->cfg.sampleRate = 48000;
    auto bad = [&](std::string why) { if (error) *error = std::move(why); return false; };
    if (m->cfg.path.empty() && m->cfg.replaySeconds <= 0) return bad("no output path");
    std::string why;
    m->venc = createVideoEncoder(m->cfg.video, &why);
    if (!m->venc) return bad("no video encoder: " + why);
    if (m->cfg.sound) {
        // An MP4-friendly video codec asks for AAC first; PCM (built-in) otherwise.
        m->aenc = createAudioEncoder(m->cfg.audio, &why);
        if (!m->aenc) return bad("no audio encoder: " + why);
        bool begun = m->aenc->begin(m->cfg.sampleRate, m->cfg.channels);
        if (!begun && m->aenc->backend() != "builtin" && m->cfg.audio == Codec::Unknown) {   // "best available": PCM then
            std::fprintf(stderr, "[clip] %s refused the sound: recording it as PCM\n", std::string(m->aenc->backend()).c_str());
            m->aenc = createAudioEncoder(Codec::PcmS16LE, &why);
            if (!m->aenc) return bad("no audio encoder: " + why);
            begun = m->aenc->begin(m->cfg.sampleRate, m->cfg.channels);
        }
        if (!begun)
            return bad(std::string("audio encoder ") + std::string(m->aenc->backend()) + " refused " +
                       std::to_string(m->cfg.sampleRate) + " Hz x" + std::to_string(m->cfg.channels));
    }
    if (m->venc->backend() == "builtin") {   // software Motion-JPEG on one thread: keep it real time
        m->cfg.maxWidth = std::min(m->cfg.maxWidth, 1280);
        m->cfg.maxHeight = std::min(m->cfg.maxHeight, 720);
    }
    m->replay = m->cfg.replaySeconds > 0;
    if (!m->replay) {   // instant replay writes only on saveReplay()
        m->status.path = withExtension(m->cfg.path, m->mp4() ? ".mp4" : ".mov");
        makeFolder(m->status.path);
        if (!beginFile(m->file, m->writer, m->status.path, m->mp4()))
            return bad(m->writer.error().empty() ? "cannot create the clip file" : "mux: " + m->writer.error());
    }
    m->status.recording = true;
    m->status.videoBackend = std::string(m->venc->backend());
    m->status.videoCodec = m->venc->codec();
    if (m->aenc) { m->status.audioBackend = std::string(m->aenc->backend()); m->status.audioCodec = m->aenc->codec(); }
    m->open();
    impl_ = m;
#if !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
    if (m->cfg.threaded) m->worker = std::thread([m] { m->step(true); });
#else
    m->cfg.threaded = false;
#endif
    return true;
}

bool ClipRecorder::recording() const {
    if (!impl_) return false;
    std::lock_guard<std::mutex> l(impl_->mu);
    return impl_->status.recording && !impl_->stopRequested;
}

bool ClipRecorder::frameDue(int64_t timeUs) const {
    if (!recording()) return false;
    std::lock_guard<std::mutex> l(impl_->mu);
    return nemi_fdg_clip_due(impl_->pace, timeUs, impl_->cfg.fps, impl_->cfg.maxSeconds);
}

bool ClipRecorder::pushFrame(int width, int height, std::vector<uint8_t> rgba, int64_t timeUs) {
    if (width <= 0 || height <= 0 || rgba.size() != size_t(width) * size_t(height) * 4) return false;
    VideoFrame f;
    f.width = width; f.height = height; f.ptsUs = timeUs; f.layout = PixelLayout::Rgba8;
    f.rgba.resize(size_t(width) * size_t(height));
    std::memcpy(f.rgba.data(), rgba.data(), rgba.size());   // little-endian R,G,B,A words
    return pushFrame(std::move(f));
}

bool ClipRecorder::pushFrame(VideoFrame frame) {
    if (!impl_) return false;
    Impl& m = *impl_;
    {
        std::lock_guard<std::mutex> l(m.mu);
        if (!m.status.recording || m.stopRequested) return false;
        const bool room = m.queuedPictures < std::max<size_t>(1, m.cfg.maxQueuedFrames) && m.status.ok;
        m.pace = nemi_fdg_clip_offer(m.pace, frame.ptsUs, m.cfg.fps, m.cfg.maxSeconds, room);
        m.status.missed = uint64_t(m.pace.missed);
        m.status.dropped = uint64_t(m.pace.lost);
        if (!m.pace.taken) return false;
        Impl::Job j;
        j.picture = true;
        j.frame = std::move(frame);
        m.jobs.push_back(std::move(j));
        ++m.queuedPictures;
    }
    m.cv.notify_one();
    return true;
}

void ClipRecorder::pushSound(std::span<const float> interleaved) {
    if (!impl_ || interleaved.empty()) return;
    Impl& m = *impl_;
    {
        std::lock_guard<std::mutex> l(m.mu);
        if (!m.status.recording || m.stopRequested || !m.cfg.sound) return;
        if (!m.jobs.empty() && !m.jobs.back().picture && m.jobs.back().savePath.empty()) {
            m.jobs.back().sound.insert(m.jobs.back().sound.end(), interleaved.begin(), interleaved.end());
        } else {
            Impl::Job j;
            j.sound.assign(interleaved.begin(), interleaved.end());
            m.jobs.push_back(std::move(j));
        }
    }
    m.cv.notify_one();
}

void ClipRecorder::pump() {
    if (!impl_ || impl_->cfg.threaded) return;
    if (!impl_->done) impl_->step(false);
}

bool ClipRecorder::stop(ClipStatus* result) {
    if (!impl_) { if (result) *result = {}; return false; }
    Impl& m = *impl_;
    {
        std::lock_guard<std::mutex> l(m.mu);
        m.stopRequested = true;
    }
    m.cv.notify_one();
    if (m.cfg.threaded) {
        if (m.worker.joinable()) m.worker.join();
    } else {
        m.step(false);
    }
    const ClipStatus s = status();
    if (result) *result = s;
    return s.ok && (s.finished || !m.cfg.threaded);
}

bool ClipRecorder::finished() const {
    if (!impl_) return true;
    std::lock_guard<std::mutex> l(impl_->mu);
    return impl_->status.finished;
}

bool ClipRecorder::saveReplay(const std::string& path) {
    if (!impl_ || path.empty()) return false;
    Impl& m = *impl_;
    {
        std::lock_guard<std::mutex> l(m.mu);
        if (m.cfg.replaySeconds <= 0 || !m.status.recording || m.stopRequested) return false;
        Impl::Job j;
        j.savePath = path;
        m.jobs.push_back(std::move(j));
    }
    m.cv.notify_one();
    return true;
}

ReplayStatus ClipRecorder::replayStatus() const {
    if (!impl_) return {};
    std::lock_guard<std::mutex> l(impl_->mu);
    return impl_->replayResult;
}

ClipStatus ClipRecorder::status() const {
    if (!impl_) return {};
    std::lock_guard<std::mutex> l(impl_->mu);
    ClipStatus s = impl_->status;
    if (impl_->stopRequested) s.recording = false;
    return s;
}

} // namespace nemi::video

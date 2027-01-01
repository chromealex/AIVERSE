// The code of engine/video/Mp4.h is Fledge (movie_file.fdg), but for its sources and sinks.
#include "engine/fledge/Call.h"
#include "engine/video/Mp4.h"
#include <algorithm>
#include <memory>
#include <utility>

namespace nemi::video {
using namespace nemi::fledge::detail;

namespace {
constexpr uint64_t kMaxMoovBytes = 256ull << 20;

template <class T> Items one(T& x) { return {&x, 1, sizeof(T)}; }
template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }

int64_t scaled(int64_t a, int64_t by, int64_t of) {
    const ThreadMemory memory;
    return nemi_fdg_movie_scaled(a, by, of);
}

std::string four(uint32_t name) {
    const ThreadMemory memory;
    return text(nemi_fdg_movie_four(name));
}

constexpr uint32_t name(const char (&s)[5]) {
    return uint32_t(uint8_t(s[0])) << 24 | uint32_t(uint8_t(s[1])) << 16 | uint32_t(uint8_t(s[2])) << 8 | uint32_t(uint8_t(s[3]));
}

constexpr size_t kHead = 116;   // HEAD: of the opening and of the contents, at most
} // namespace

int64_t Track::toMicroseconds(int64_t t) const { return scaled(t, 1000000, timescale); }
int64_t Track::fromMicroseconds(int64_t us) const { return scaled(us, timescale, 1000000); }
int64_t Movie::durationMicroseconds() const { return scaled(int64_t(duration), 1000000, timescale); }

size_t Track::syncSampleAtOrBefore(int64_t us) const {
    const int64_t time = fromMicroseconds(us) + presentationOffset;
    const ThreadMemory memory;
    return size_t(nemi_fdg_movie_key_before(all(samples), time));
}

const Track* Movie::firstTrack(TrackKind kind) const {
    for (const auto& t : tracks)
        if (t.kind == kind) return &t;
    return nullptr;
}

std::optional<Movie> readMovie(ByteSource& src, std::string* error) {
    const auto fail = [&](std::string why) -> std::optional<Movie> {
        if (error) *error = std::move(why);
        return std::nullopt;
    };
    Movie movie;
    std::vector<uint8_t> moov;
    bool fragmented = false;
    const uint64_t total = src.size();
    for (uint64_t pos = 0; pos + 8 <= total;) {
        uint8_t head[16];
        const uint64_t left = total - pos;
        const size_t n = size_t(std::min<uint64_t>(left, sizeof head));
        if (!src.read(pos, head, n)) return fail("read error at box header");
        int64_t part[3] = {};
        int wrong = 0;
        {
            const ThreadMemory memory;
            wrong = nemi_fdg_movie_part(items(std::span(head, n)), int64_t(left), items(std::span(part)));
        }
        const auto type = uint32_t(part[0]);
        if (wrong == 1) return fail("truncated large box header");
        if (wrong) return fail("box " + four(type) + " runs past the end of the file");
        const uint64_t inside = pos + uint64_t(part[1]), size = uint64_t(part[2] - part[1]);
        if (type == name("ftyp") && size >= 4) {
            movie.majorBrand.resize(4);
            if (!src.read(inside, movie.majorBrand.data(), 4)) movie.majorBrand.clear();
            movie.quicktime = movie.majorBrand == "qt  ";
        } else if (type == name("moov")) {
            if (size > kMaxMoovBytes) return fail("moov box is too large");
            moov.resize(size_t(size));
            if (!src.read(inside, moov.data(), moov.size())) return fail("cannot read moov");
        } else if (type == name("moof")) {
            fragmented = true;
        }
        pos += uint64_t(part[2]);
    }
    if (moov.empty()) return fail(total < 8 ? "file too small" : "no moov box (not an MP4/MOV file or not finished)");
    if (fragmented) return fail("fragmented MP4 (moof) is not supported yet");

    const ThreadMemory memory;
    MovieHead head{};
    std::vector<MovieTrack> tracks(size_t(nemi_fdg_movie_most_tracks(all(moov))));
    nemi_fdg_movie_read(all(moov), int64_t(total), one(head), all(tracks));
    const auto refused = [&] { return fail(text(nemi_fdg_movie_refusal(all(moov), int64_t(total)))); };
    if (!head.good) return refused();
    movie.timescale = head.timescale;
    movie.duration = uint64_t(head.duration);
    static_assert(sizeof(Sample) == sizeof(MovieSample));
    movie.tracks.resize(size_t(head.tracks));
    for (int i = 0; i < head.tracks; ++i) {
        auto& samples = movie.tracks[size_t(i)].samples;
        samples.resize(size_t(tracks[size_t(i)].samples));
        const int count = nemi_fdg_movie_samples(all(moov), int64_t(total), i, all(samples));
        if (count < 0) return refused();
        samples.resize(size_t(count));
    }
    for (int i = 0; i < head.tracks; ++i) {
        const auto& from = tracks[size_t(i)];
        Track& t = movie.tracks[size_t(i)];
        t.id = from.id;
        t.kind = TrackKind(from.kind);
        t.codec = Codec(from.codec);
        if (from.four) t.fourcc = text(nemi_fdg_movie_four(from.four));
        t.timescale = from.timescale;
        t.duration = uint64_t(from.duration);
        t.presentationOffset = from.shift;
        t.width = from.width;
        t.height = from.height;
        t.rotation = from.turned;
        t.sampleRate = from.rate;
        t.channels = from.channels;
        t.bitsPerSample = from.bits;
        t.codecConfig.assign(moov.begin() + from.config, moov.begin() + from.config + from.config_size);
    }
    return movie;
}

bool readSample(ByteSource& src, const Sample& s, std::vector<uint8_t>& out) {
    const uint64_t total = src.size();
    if (s.offset > total || s.size > total - s.offset) {   // never allocate past the source
        out.clear();
        return false;
    }
    out.resize(s.size);
    return src.read(s.offset, out.data(), s.size);
}

bool MovieWriter::fail(std::string why) {
    error_ = std::move(why);
    return false;
}

bool MovieWriter::begin(ByteSink& sink, Brand brand) {
    *this = MovieWriter{};
    sink_ = &sink;
    brand_ = brand;
    uint8_t head[kHead];
    const auto size = nemi_fdg_movie_opening(brand == Brand::QuickTime, items(std::span(head)));
    mdatStart_ = sink.position() + uint64_t(size) - 16;   // its 64-bit size is patched in finish()
    if (!sink.write(head, size_t(size))) return fail("write error");
    started_ = true;
    return true;
}

uint32_t MovieWriter::add(Info info, const std::vector<uint8_t>& config) {
    if (!started_ || finished_) return fail("writer not started");
    {
        const ThreadMemory memory;
        const auto why = text(nemi_fdg_movie_track_refused(one(info), int32_t(std::min(config.size(), kMost))));
        if (!why.empty()) return fail(why);
    }
    for (const auto& t : tracks_)
        if (!t.samples.empty()) return fail("add tracks before samples");
    Out t;
    t.info = info;
    t.config = config;
    tracks_.push_back(std::move(t));
    return uint32_t(tracks_.size());
}

uint32_t MovieWriter::addVideoTrack(const VideoTrackDesc& d) {
    Info t;
    t.kind = TrackKind::Video;
    t.codec = d.codec;
    t.timescale = d.timescale;
    t.width = d.width;
    t.height = d.height;
    t.rotation = d.rotation;
    return add(t, d.codecConfig);
}

uint32_t MovieWriter::addAudioTrack(const AudioTrackDesc& d) {
    Info t;
    t.kind = TrackKind::Audio;
    t.codec = d.codec;
    t.timescale = t.sampleRate = d.sampleRate;
    t.channels = d.channels;
    t.start = d.primingFrames;
    return add(t, d.codecConfig);
}

bool MovieWriter::writeSample(uint32_t track, std::span<const uint8_t> data, int64_t dts, uint32_t duration, bool sync, int32_t ctsOffset) {
    if (!started_ || finished_) return fail("writer not started");
    if (track == 0 || track > tracks_.size()) return fail("unknown track");
    if (data.empty() || data.size() > 0xffffffffu) return fail("empty or oversized sample");
    Out& t = tracks_[track - 1];
    const bool pcm = isPcm(t.info.codec);
    if (const int why = nemi_fdg_movie_sample_refused(pcm ? t.info.channels * 2 : 0, t.info.next, t.samples.empty(), int64_t(data.size()), dts, duration)) {
        const ThreadMemory memory;
        return fail(text(nemi_fdg_movie_sample_refusal(why)));
    }
    if (pcm) duration = uint32_t(data.size() / (size_t(t.info.channels) * 2));
    else if (dts > t.info.next) t.samples.back().duration += uint32_t(dts - t.info.next);   // a gap lengthens the previous sample
    const uint64_t at = sink_->position();
    if (!sink_->write(data.data(), data.size())) return fail("write error");
    t.samples.push_back({at, uint32_t(data.size()), duration, pcm ? 0 : ctsOffset, sync});
    if (!pcm) {
        if (ctsOffset) t.info.anyCts = true;
        if (!sync) t.info.allSync = false;
    }
    t.info.next = dts + duration;
    return true;
}

bool MovieWriter::finish() {
    if (!started_ || finished_) return fail("writer not started");
    if (tracks_.empty()) return fail("no tracks");
    const uint64_t mdatSize = sink_->position() - mdatStart_;
    uint8_t size[8];
    for (int i = 0; i < 8; ++i) size[i] = uint8_t(mdatSize >> (56 - 8 * i));
    if (!sink_->patch(mdatStart_ + 8, size, 8)) return fail("cannot patch mdat size");
    const ThreadMemory memory;
    int64_t time = 0;
    size_t room = kHead, written = 0;
    for (const auto& t : tracks_)
        room += size_t(nemi_fdg_movie_track_room(int32_t(t.config.size()), int32_t(t.samples.size())));
    const auto boxes = std::make_unique_for_overwrite<uint8_t[]>(room);   // the head, then the tracks
    for (size_t i = 0; i < tracks_.size(); ++i) {
        auto& t = tracks_[i];
        time = std::max(time, nemi_fdg_movie_shown(one(t.info), all(t.samples)));
        const std::span rest(boxes.get() + kHead + written, std::min(room - kHead - written, kMost));
        written += size_t(nemi_fdg_movie_track(one(t.info), int32_t(i + 1), all(t.config), all(t.samples),
                                              brand_ == Brand::QuickTime, forceCo64_, items(rest)));
    }
    nemi_fdg_movie_contents(int64_t(written), int32_t(tracks_.size()), time, items(std::span(boxes.get(), kHead)));
    if (!sink_->write(boxes.get(), kHead + written)) return fail("write error");
    finished_ = true;
    return true;
}

} // namespace nemi::video

// REEL platform backend for Android (docs/video.md, stage V3): H.264 / HEVC / AAC through the NDK AMediaCodec (libmediandk, API 21+), in
// Fledge (engine/system/fledge/codecs_android.fdg). Compiled when NEMI_VIDEO_ANDROID is defined (CMake).
//
// Video: parameter sets go in csd-0 / csd-1 as Annex B (H.264: SPS in csd-0, PPS in csd-1; HEVC: VPS+SPS+PPS in csd-0), samples are
// rewritten from MP4 length prefixes to start codes. The codec has latency: frames come out several samples later, and VideoFrameReader
// keeps feeding until it has enough; flush() sends end of stream and drains the rest.
//
// Audio: "audio/mp4a-latm" with the AudioSpecificConfig in csd-0, 16-bit PCM output turned into float.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "../CodecConfig.h"
#include "../VideoCodecPlatform.h"
#include "../SystemCodec.h"
#include "engine/fledge/Call.h"

namespace nemi::video {
namespace {

class AndroidVideoDecoder final : public VideoDecoder {
    auto frames(std::vector<VideoFrame>& out) {
        return [this, &out](Planes p, int stride, int half, int w, int h, int, int, int64_t time) {
            out.push_back(p.v ? i420Frame(w, h, cs_, p.y, size_t(stride), p.u, size_t(half), p.v, size_t(half), time)
                              : nv12Frame(w, h, cs_, p.y, size_t(stride), p.u, size_t(stride), time));
        };
    }

public:
    bool open(const Track& t) {
        const bool hevc = t.codec == Codec::Hevc;
        if (!(hevc ? parseHvcC(t.codecConfig, ps_) : parseAvcC(t.codecConfig, ps_)) || ps_.empty()) return false;
        SpsInfo sps;
        if (hevc ? parseHevcSps(ps_.sps[0], sps) : parseH264Sps(ps_.sps[0], sps)) cs_ = colorSpaceFor(sps);
        const auto first = hevc ? annexBParameterSets(ps_) : annexB(ps_.sps), second = annexB(ps_.pps);
        const native::Memory memory;
        return nemi_system_fdg_media_open_pictures(codec_.row(), hevc, t.width, t.height, bytes(first.data()), int(first.size()), bytes(second.data()), int(second.size()));
    }

    std::string_view backend() const override { return "mediacodec"; }

    bool decode(std::span<const uint8_t> sample, int64_t ptsUs, int64_t, std::vector<VideoFrame>& out) override {
        annexB_.clear();
        if (!appendAnnexB(sample, ps_.nalLengthSize, annexB_)) return false;
        const native::Memory memory;
        auto take = frames(out);
        return nemi_system_fdg_media_put(codec_.row(), annexB_.data(), int(annexB_.size()), ptsUs, taker(take));
    }

    void flush(std::vector<VideoFrame>& out) override {
        const native::Memory memory;
        auto take = frames(out);
        nemi_system_fdg_media_finish(codec_.row(), taker(take));
    }

    void reset() override { codec_.reset(); }

private:
    AndroidCodec codec_;
    ParameterSets ps_;
    YuvColorSpace cs_{};
    std::vector<uint8_t> annexB_;
};

class AndroidAudioDecoder final : public AudioDecoder {
public:
    bool open(const Track& t) {
        AacConfig aac;
        if (!parseAudioSpecificConfig(t.codecConfig, aac)) return false;
        const int channels = aac.channels > 0 ? aac.channels : t.channels;
        if (!aac.sampleRate || !channels) return false;
        const native::Memory memory;
        return nemi_system_fdg_media_open_sound(codec_.row(), aac.sampleRate, channels, bytes(t.codecConfig.data()), int(t.codecConfig.size()));
    }

    std::string_view backend() const override { return "mediacodec"; }

    bool decode(std::span<const uint8_t> sample, int64_t ptsUs, std::vector<AudioBlock>& out) override {
        const native::Memory memory;
        auto take = [&out](Planes p, int rate, int channels, int, int, int size, int, int64_t time) {
            AudioBlock b;
            b.ptsUs = time;
            b.sampleRate = uint32_t(rate);
            b.channels = uint16_t(channels);
            b.samples.resize(size_t(size) / 2 / b.channels * b.channels);
            const fledge::detail::SmallMemory sound;
            nemi_fdg_media_samples({const_cast<uint8_t*>(p.y), size}, 1, fledge::detail::view(b.samples));
            out.push_back(std::move(b));
        };
        return nemi_system_fdg_media_put(codec_.row(), bytes(sample.data()), int(sample.size()), ptsUs, taker(take));
    }

    void reset() override { codec_.reset(); }

private:
    AndroidCodec codec_;
};

} // namespace

std::unique_ptr<VideoDecoder> androidVideoDecoder(const Track& track) {
    if (track.codec != Codec::H264 && track.codec != Codec::Hevc) return nullptr;
    auto d = std::make_unique<AndroidVideoDecoder>();
    if (!d->open(track)) return nullptr;
    return d;
}

std::unique_ptr<AudioDecoder> androidAudioDecoder(const Track& track) {
    if (track.codec != Codec::Aac) return nullptr;
    auto d = std::make_unique<AndroidAudioDecoder>();
    if (!d->open(track)) return nullptr;
    return d;
}

} // namespace nemi::video

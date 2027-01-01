// REEL platform backend for Windows (docs/video.md, stage V3): H.264 / HEVC / AAC through the transforms of Media Foundation, in Fledge
// (engine/video/windows/fledge/codecs.fdg). Compiled when NEMI_VIDEO_WINDOWS is defined; CMake option NEMI_VIDEO_MEDIA_FOUNDATION, OFF
// until the backend has passed its device check.
//
// Video: samples go in as Annex B with the parameter sets in front of each keyframe; output is NV12.
// Audio: AAC raw payload in, float32 out.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "../CodecConfig.h"
#include "../VideoCodecPlatform.h"
#include "SystemCodec.h"

namespace nemi::video {
namespace {

class WindowsVideoDecoder final : public VideoDecoder {
public:
    bool open(const Track& t) {
        hevc_ = t.codec == Codec::Hevc;
        if (!(hevc_ ? parseHvcC(t.codecConfig, ps_) : parseAvcC(t.codecConfig, ps_)) || ps_.empty()) return false;
        SpsInfo sps;
        if (hevc_ ? parseHevcSps(ps_.sps[0], sps) : parseH264Sps(ps_.sps[0], sps)) cs_ = colorSpaceFor(sps);
        const CodecMemory memory;
        return nemi_codecs_fdg_open_pictures(codec_.state, hevc_, int(t.width), int(t.height));
    }

    std::string_view backend() const override { return "mediafoundation"; }

    bool decode(std::span<const uint8_t> sample, int64_t ptsUs, int64_t durationUs, std::vector<VideoFrame>& out) override {
        annexB_.clear();
        const bool key = isKeyframeSample(sample, ps_.nalLengthSize, hevc_);
        if (!appendAnnexB(sample, ps_.nalLengthSize, annexB_, key ? &ps_ : nullptr)) return false;
        const CodecMemory memory;
        return SystemCodec::feed([&] { return nemi_codecs_fdg_put(codec_.state, annexB_.data(), int(annexB_.size()), ptsUs, durationUs, key); },
                                 [&] { return drain(out); });
    }

    void flush(std::vector<VideoFrame>& out) override {
        const CodecMemory memory;
        codec_.flush();
        drain(out);
    }

    void reset() override { codec_.reset(true); }

private:
    struct Taker {
        WindowsVideoDecoder* of;
        std::vector<VideoFrame>* out;
    };
    bool drain(std::vector<VideoFrame>& out) {
        Taker taker{this, &out};
        return nemi_codecs_fdg_pictures(codec_.state, {[](void* to, void* y, void* uv, int32_t stride, int32_t w, int32_t h, int32_t range, int64_t time, int64_t length) {
            const Taker& t = *static_cast<Taker*>(to);
            if (range >= 0) t.of->cs_.range = range ? YuvRange::Full : YuvRange::Limited;
            t.out->push_back(nv12Frame(w, h, t.of->cs_, static_cast<const uint8_t*>(y), size_t(stride), static_cast<const uint8_t*>(uv), size_t(stride), time));
            t.out->back().durationUs = length;
        }, &taker});
    }

    SystemCodec codec_;
    bool hevc_ = false;
    ParameterSets ps_;
    YuvColorSpace cs_{};
    std::vector<uint8_t> annexB_;
};

class WindowsAudioDecoder final : public AudioDecoder {
public:
    bool open(const Track& t) {
        AacConfig aac;
        if (!parseAudioSpecificConfig(t.codecConfig, aac)) return false;
        const int channels = aac.channels > 0 ? aac.channels : t.channels;
        if (!aac.sampleRate || !channels) return false;
        // HEAACWAVEINFO after WAVEFORMATEX: payload type, profile/level (0xFE = unspecified), struct type, reserved.
        std::vector<uint8_t> user = {0, 0, 0xfe, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        user.insert(user.end(), t.codecConfig.begin(), t.codecConfig.end());
        const CodecMemory memory;
        return nemi_codecs_fdg_open_sound(codec_.state, aac.sampleRate, channels, user.data(), int(user.size()));
    }

    std::string_view backend() const override { return "mediafoundation"; }

    bool decode(std::span<const uint8_t> sample, int64_t ptsUs, std::vector<AudioBlock>& out) override {
        const CodecMemory memory;
        if (nemi_codecs_fdg_put(codec_.state, const_cast<uint8_t*>(sample.data()), int(sample.size()), ptsUs, -1, false) != 1) return false;
        return nemi_codecs_fdg_sound(codec_.state, ptsUs, {[](void* to, void* data, int32_t bytes, int32_t rate, int32_t channels, int64_t time) {
            AudioBlock b;
            b.ptsUs = time;
            b.sampleRate = uint32_t(rate);
            b.channels = uint16_t(channels);
            const float* from = static_cast<const float*>(data);
            b.samples.assign(from, from + size_t(bytes) / sizeof(float) / b.channels * b.channels);
            if (!b.samples.empty()) static_cast<std::vector<AudioBlock>*>(to)->push_back(std::move(b));
        }, &out});
    }

    void reset() override { codec_.reset(false); }

private:
    SystemCodec codec_;
};

} // namespace

std::unique_ptr<VideoDecoder> windowsVideoDecoder(const Track& track) {
    if (track.codec != Codec::H264 && track.codec != Codec::Hevc) return nullptr;
    auto d = std::make_unique<WindowsVideoDecoder>();
    if (!d->open(track)) return nullptr;
    return d;
}

std::unique_ptr<AudioDecoder> windowsAudioDecoder(const Track& track) {
    if (track.codec != Codec::Aac) return nullptr;
    auto d = std::make_unique<WindowsAudioDecoder>();
    if (!d->open(track)) return nullptr;
    return d;
}

} // namespace nemi::video

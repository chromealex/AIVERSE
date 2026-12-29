// REEL platform encoders for Windows (docs/video.md, stage V4): H.264 and AAC through the encoder transforms of Media Foundation, in
// Fledge (engine/video/windows/fledge/codecs.fdg). Compiled with the Windows decoder when NEMI_VIDEO_WINDOWS is defined (CMake option
// NEMI_VIDEO_MEDIA_FOUNDATION, OFF until the device check).
//
// Video: NV12 in, H.264 High profile out as Annex B. SPS/PPS come from the encoder at once or in the first keyframe and become the avcC
// (makeAvcC); every sample is rewritten to 4-byte length prefixes (lengthPrefixedFromAnnexB).
// Audio: 16-bit PCM in (the only input the AAC encoder takes), raw AAC-LC access units out.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "../CodecConfig.h"
#include "../VideoCodecPlatform.h"
#include "SystemCodec.h"
#include "engine/fledge/Call.h"

namespace nemi::video {
namespace {

class WindowsVideoEncoder final : public VideoEncoder {
public:
    std::string_view backend() const override { return "mediafoundation"; }
    Codec codec() const override { return Codec::H264; }
    PixelLayout inputLayout() const override { return PixelLayout::Nv12; }

    bool begin(const VideoEncoderConfig& c) override {
        c_ = c;
        const CodecMemory memory;
        return nemi_codecs_fdg_start_pictures(codec_.state, c.width, c.height, c.fpsNum, c.fpsDen, c.bitrateKbps, c.keyframeInterval, {[](void* to, void* data, int32_t size) {
            lengthPrefixedFromAnnexB({static_cast<const uint8_t*>(data), size_t(size)}, static_cast<ParameterSets*>(to));
        }, &ps_});
    }

    std::vector<uint8_t> codecConfig() const override { return ps_.empty() ? std::vector<uint8_t>{} : makeAvcC(ps_); }

    bool encode(const VideoFrame& frame, std::vector<EncodedSample>& out) override {
        if (frame.layout != PixelLayout::Nv12) {
            VideoFrame copy = frame;
            if (copy.layout != PixelLayout::Rgba8 && !copy.makeRgba()) return false;
            YuvImage y;
            y.colorSpace = {YuvMatrix::Bt709, YuvRange::Limited};
            if (!rgbaToNv12(copy.rgba, copy.width, copy.height, y)) return false;
            copy.yuv = std::move(y);
            copy.layout = PixelLayout::Nv12;
            return encode(copy, out);
        }
        if (frame.width != c_.width || frame.height != c_.height) return false;
        const int64_t length = 1000000LL * std::max(1, c_.fpsDen) / std::max(1, c_.fpsNum);
        const YuvImage& p = frame.yuv;
        const CodecMemory memory;
        return SystemCodec::feed([&] {
            return nemi_codecs_fdg_put_picture(codec_.state, const_cast<uint8_t*>(p.y.data()), const_cast<uint8_t*>(p.u.data()), p.strideY, p.strideC, c_.width, c_.height, frame.ptsUs, length);
        }, [&] { return pull(out); });
    }

    bool finish(std::vector<EncodedSample>& out) override {
        const CodecMemory memory;
        codec_.flush();
        return pull(out);
    }

private:
    struct Taker {
        ParameterSets* ps;
        std::vector<EncodedSample>* out;
    };
    bool pull(std::vector<EncodedSample>& out) {
        Taker taker{&ps_, &out};
        return nemi_codecs_fdg_encoded(codec_.state, {[](void* to, void* data, int32_t size, int64_t time, int64_t decoding, int64_t length, bool alone) {
            const Taker& t = *static_cast<Taker*>(to);
            EncodedSample e;
            e.data = lengthPrefixedFromAnnexB({static_cast<const uint8_t*>(data), size_t(size)}, t.ps->empty() ? t.ps : nullptr);
            if (e.data.empty()) return;
            e.ptsUs = time;
            e.dtsUs = decoding;
            e.durationUs = length;
            e.sync = alone;
            t.out->push_back(std::move(e));
        }, &taker});
    }

    SystemCodec codec_;
    VideoEncoderConfig c_{};
    ParameterSets ps_;
};

class WindowsAudioEncoder final : public AudioEncoder {
public:
    std::string_view backend() const override { return "mediafoundation"; }
    Codec codec() const override { return Codec::Aac; }

    bool begin(uint32_t rate, uint16_t ch) override {
        rate_ = rate; channels_ = ch;
        const CodecMemory memory;
        return nemi_codecs_fdg_start_sound(codec_.state, int(rate), ch);
    }

    std::vector<uint8_t> codecConfig() const override { return makeAudioSpecificConfig(2, int(rate_), int(channels_)); }

    bool encode(std::span<const float> in, std::vector<EncodedSample>& out) override {
        if (!channels_ || in.size() % channels_) return false;
        if (in.empty()) return true;
        const CodecMemory memory;
        pcm_.resize(in.size());
        {
            const fledge::detail::SmallMemory sound;
            nemi_fdg_media_shorts(fledge::detail::view(in), {pcm_.data(), int64_t(pcm_.size())});
        }
        const int64_t time = int64_t(framesIn_) * 1000000 / int64_t(rate_);
        const int64_t length = int64_t(in.size() / channels_) * 1000000 / int64_t(rate_);
        framesIn_ += in.size() / channels_;
        return SystemCodec::feed([&] { return nemi_codecs_fdg_put(codec_.state, pcm_.data(), int(pcm_.size() * 2), time, length, false); },
                                 [&] { return pull(out); });
    }

    bool finish(std::vector<EncodedSample>& out) override {
        const CodecMemory memory;
        codec_.flush();
        return pull(out);
    }

private:
    struct Taker {
        int64_t length;
        std::vector<EncodedSample>* out;
    };
    bool pull(std::vector<EncodedSample>& out) {
        Taker taker{1024LL * 1000000 / int64_t(rate_), &out};
        return nemi_codecs_fdg_encoded(codec_.state, {[](void* to, void* data, int32_t size, int64_t time, int64_t, int64_t, bool) {
            const Taker& t = *static_cast<Taker*>(to);
            const uint8_t* from = static_cast<const uint8_t*>(data);
            EncodedSample e;
            e.data.assign(from, from + size);
            e.ptsUs = e.dtsUs = time;
            e.durationUs = t.length;
            t.out->push_back(std::move(e));
        }, &taker});
    }

    SystemCodec codec_;
    uint32_t rate_ = 0;
    uint16_t channels_ = 0;
    std::vector<int16_t> pcm_;
    uint64_t framesIn_ = 0;
};

} // namespace

std::unique_ptr<VideoEncoder> windowsVideoEncoder(Codec c) {
    if (c != Codec::H264 && c != Codec::Unknown) return nullptr;
    return std::make_unique<WindowsVideoEncoder>();
}

std::unique_ptr<AudioEncoder> windowsAudioEncoder(Codec c) {
    if (c != Codec::Aac && c != Codec::Unknown) return nullptr;
    return std::make_unique<WindowsAudioEncoder>();
}

} // namespace nemi::video

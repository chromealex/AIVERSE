// REEL platform encoders for Android (docs/video.md, stage V4): H.264 and AAC through the NDK AMediaCodec (libmediandk, API 21+), in Fledge
// (engine/system/fledge/codecs_android.fdg). Compiled when NEMI_VIDEO_ANDROID is defined (CMake).
//
// Video: "video/avc" from NV12, BT.709 limited range, no B-frames requested. The encoder sends SPS/PPS once as configuration (Annex B);
// they become the avcC (makeAvcC). Access units come as Annex B and are rewritten to 4-byte length prefixes (lengthPrefixedFromAnnexB).
// The codec has latency: encode() drains what is ready, finish() sends end of stream and drains.
//
// Audio: "audio/mp4a-latm" AAC-LC with 16-bit PCM input. Its configuration is the AudioSpecificConfig (makeAudioSpecificConfig until it
// arrives). Every access unit is 1024 frames.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "../CodecConfig.h"
#include "../VideoCodecPlatform.h"
#include "../SystemCodec.h"
#include "engine/fledge/Call.h"

namespace nemi::video {
namespace {

class AndroidVideoEncoder final : public VideoEncoder {
    auto samples(std::vector<EncodedSample>& out) {
        return [this, &out](Planes p, int, int, int, int, int size, int flags, int64_t time) {
            const std::span data(p.y, size_t(size));
            if (flags & kConfiguration) {
                ParameterSets ps;
                lengthPrefixedFromAnnexB(data, &ps);
                if (!ps.empty()) ps_ = std::move(ps);
                return;
            }
            EncodedSample s;
            s.data = lengthPrefixedFromAnnexB(data, ps_.empty() ? &ps_ : nullptr);
            if (s.data.empty()) return;
            s.ptsUs = s.dtsUs = time;   // no B-frames requested: decode order is presentation order
            s.durationUs = 1000000LL * std::max(1, c_.fpsDen) / std::max(1, c_.fpsNum);
            s.sync = flags & kWholePicture;
            out.push_back(std::move(s));
        };
    }

public:
    std::string_view backend() const override { return "mediacodec"; }
    Codec codec() const override { return Codec::H264; }
    PixelLayout inputLayout() const override { return PixelLayout::Nv12; }

    bool begin(const VideoEncoderConfig& c) override {
        c_ = c;
        const native::Memory memory;
        return nemi_system_fdg_media_start_pictures(codec_.row(), c.width, c.height, c.fpsNum, c.fpsDen, c.bitrateKbps, c.keyframeInterval);
    }

    std::vector<uint8_t> codecConfig() const override { return ps_.empty() ? std::vector<uint8_t>{} : makeAvcC(ps_); }

    bool encode(const VideoFrame& frame, std::vector<EncodedSample>& out) override {
        if (frame.width != c_.width || frame.height != c_.height) return false;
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
        const YuvImage& p = frame.yuv;
        const native::Memory memory;
        auto take = samples(out);
        return nemi_system_fdg_media_put_picture(codec_.row(), bytes(p.y.data()), bytes(p.u.data()), p.strideY, p.strideC, c_.width, c_.height, frame.ptsUs, taker(take));
    }

    bool finish(std::vector<EncodedSample>& out) override {
        const native::Memory memory;
        auto take = samples(out);
        return nemi_system_fdg_media_end(codec_.row(), false, taker(take));
    }

private:
    AndroidCodec codec_;
    VideoEncoderConfig c_{};
    ParameterSets ps_;
};

class AndroidAudioEncoder final : public AudioEncoder {
    auto samples(std::vector<EncodedSample>& out) {
        return [this, &out](Planes p, int, int, int, int, int size, int flags, int64_t time) {
            if (flags & kConfiguration) { asc_.assign(p.y, p.y + size); return; }
            EncodedSample s;
            s.data.assign(p.y, p.y + size);
            s.ptsUs = s.dtsUs = time;
            s.durationUs = 1024 * 1000000LL / int64_t(rate_);
            out.push_back(std::move(s));
        };
    }

public:
    std::string_view backend() const override { return "mediacodec"; }
    Codec codec() const override { return Codec::Aac; }

    bool begin(uint32_t rate, uint16_t ch) override {
        rate_ = rate; channels_ = ch;
        const native::Memory memory;
        const int silence = nemi_system_fdg_media_start_sound(codec_.row(), int(rate), ch);
        priming_ = uint32_t(std::max(silence, 0));
        return silence >= 0;
    }

    uint32_t primingFrames() const override { return priming_; }

    std::vector<uint8_t> codecConfig() const override {
        return asc_.empty() ? makeAudioSpecificConfig(2, int(rate_), int(channels_)) : asc_;
    }

    bool encode(std::span<const float> in, std::vector<EncodedSample>& out) override {
        if (!channels_ || in.size() % channels_) return false;
        const size_t before = pcm_.size();
        pcm_.resize(before + in.size());
        {
            const fledge::detail::SmallMemory sound;
            nemi_fdg_media_shorts(fledge::detail::view(in), {pcm_.data() + before, int64_t(in.size())});
        }
        const native::Memory memory;
        auto take = samples(out);
        size_t at = 0;
        while (pcm_.size() - at >= size_t(1024) * channels_) {
            const int taken = nemi_system_fdg_media_put_sound(codec_.row(), pcm_.data() + at, int(pcm_.size() - at), time(), false, taker(take));
            if (taken <= 0) return false;
            at += size_t(taken);
            framesIn_ += uint64_t(taken) / channels_;
        }
        pcm_.erase(pcm_.begin(), pcm_.begin() + ptrdiff_t(at));
        return nemi_system_fdg_media_results(codec_.row(), taker(take));
    }

    bool finish(std::vector<EncodedSample>& out) override {
        const native::Memory memory;
        auto take = samples(out);
        if (nemi_system_fdg_media_put_sound(codec_.row(), pcm_.data(), int(pcm_.size()), time(), true, taker(take)) < 0) return false;
        pcm_.clear();
        return nemi_system_fdg_media_end(codec_.row(), true, taker(take));
    }

private:
    int64_t time() const { return int64_t(framesIn_) * 1000000 / int64_t(rate_ ? rate_ : 1); }
    AndroidCodec codec_;
    uint32_t rate_ = 0, priming_ = 0;
    uint16_t channels_ = 0;
    std::vector<int16_t> pcm_;
    uint64_t framesIn_ = 0;
    std::vector<uint8_t> asc_;
};

} // namespace

std::unique_ptr<VideoEncoder> androidVideoEncoder(Codec c) {
    if (c != Codec::H264 && c != Codec::Unknown) return nullptr;
    return std::make_unique<AndroidVideoEncoder>();
}

std::unique_ptr<AudioEncoder> androidAudioEncoder(Codec c) {
    if (c != Codec::Aac && c != Codec::Unknown) return nullptr;
    return std::make_unique<AndroidAudioEncoder>();
}

} // namespace nemi::video

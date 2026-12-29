// REEL platform encoders for macOS / iOS (docs/video.md, stage V4): H.264 through a VTCompressionSession and AAC through an AudioConverter, in
// Fledge (engine/system/fledge/codecs_apple.fdg). Compiled when NEMI_VIDEO_APPLE is defined (CMake).
//
// Video: NV12 (video range, BT.709 tags), real-time mode, High profile, no frame reordering (decode order = presentation order). VideoToolbox
// gives the samples on a thread of its own; collect() takes them, inFlight() counts pictures not yet returned, finish() waits for all. SPS/PPS
// come with the first sample and become the avcC (makeAvcC); samples are already length-prefixed (4 bytes).
//
// Audio: float32 interleaved in, AAC-LC out, one 1024-frame packet per call. AudioSpecificConfig from makeAudioSpecificConfig.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "engine/video/CodecConfig.h"
#include "engine/video/SystemCodec.h"
#include "engine/video/VideoCodecPlatform.h"

namespace nemi::video {
namespace {

class AppleVideoEncoder final : public VideoEncoder {
public:
    std::string_view backend() const override { return "videotoolbox"; }
    Codec codec() const override { return Codec::H264; }
    PixelLayout inputLayout() const override { return PixelLayout::Nv12; }

    bool begin(const VideoEncoderConfig& c) override {
        c_ = c;
        ps_ = {};
        const native::Memory memory;
        return nemi_system_fdg_apple_start_pictures(codec_.row(), c.width, c.height, c.fpsNum, c.fpsDen, c.bitrateKbps, c.keyframeInterval);
    }

    std::vector<uint8_t> codecConfig() const override { return ps_.empty() ? std::vector<uint8_t>{} : makeAvcC(ps_); }

    bool encode(const VideoFrame& frame, std::vector<EncodedSample>& out) override {
        if (!take(out)) return false;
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
        const native::Memory memory;
        return nemi_system_fdg_apple_put_picture(codec_.row(), bytes(frame.yuv.y.data()), bytes(frame.yuv.u.data()), int(frame.yuv.strideY), int(frame.yuv.strideC), frame.ptsUs);
    }

    size_t inFlight() const override {
        const native::Memory memory;
        return size_t(nemi_system_fdg_apple_waiting(const_cast<AppleCodec&>(codec_).row()));
    }

    void collect(std::vector<EncodedSample>& out) override { take(out); }

    bool finish(std::vector<EncodedSample>& out) override {
        const native::Memory memory;
        nemi_system_fdg_apple_end(codec_.row());
        return take(out);
    }

private:
    bool take(std::vector<EncodedSample>& out) {
        ParameterSets sets;
        auto each = [&](Planes p, int later, int lasts, int prefix, int, int size, int flags, int64_t time) {
            if (flags & kConfiguration) {
                Nal nal(p.y, p.y + size);
                sets.nalLengthSize = prefix;
                (h264NalType(nal) == 7 ? sets.sps : sets.pps).push_back(std::move(nal));
                return;
            }
            if (ps_.empty() && !sets.empty()) ps_ = std::move(sets), codec_.cells[8] = 1;   // the next samples come without them
            sets = {};
            EncodedSample s;
            s.sync = flags & kWholePicture;
            s.ptsUs = time;
            s.dtsUs = time + later;
            s.durationUs = lasts;
            if (ps_.nalLengthSize == 4) s.data.assign(p.y, p.y + size);
            else {   // VideoToolbox writes 4; makeAvcC declares 4: rewrite anything else
                std::vector<std::span<const uint8_t>> nals;
                if (!splitLengthPrefixed({p.y, size_t(size)}, ps_.nalLengthSize, nals)) return;
                for (const auto n : nals) {
                    const uint32_t len = uint32_t(n.size());
                    s.data.insert(s.data.end(), {uint8_t(len >> 24), uint8_t(len >> 16), uint8_t(len >> 8), uint8_t(len)});
                    s.data.insert(s.data.end(), n.begin(), n.end());
                }
            }
            out.push_back(std::move(s));
        };
        const native::Memory memory;
        return nemi_system_fdg_apple_results(codec_.row(), taker(each));
    }

    AppleCodec codec_;
    VideoEncoderConfig c_{};
    ParameterSets ps_;
};

class AppleAudioEncoder final : public AudioEncoder {
public:
    std::string_view backend() const override { return "audiotoolbox"; }
    Codec codec() const override { return Codec::Aac; }

    bool begin(uint32_t rate, uint16_t ch) override {
        rate_ = rate; channels_ = ch;
        const native::Memory memory;
        const int silence = nemi_system_fdg_apple_start_sound(codec_.row(), int(rate), ch);
        open_ = silence >= 0;
        if (open_) priming_ = uint32_t(silence);
        return open_;
    }

    std::vector<uint8_t> codecConfig() const override { return makeAudioSpecificConfig(2, int(rate_), int(channels_)); }
    uint32_t primingFrames() const override { return priming_; }

    bool encode(std::span<const float> in, std::vector<EncodedSample>& out) override {
        if (!open_ || !channels_ || in.size() % channels_) return false;
        pending_.insert(pending_.end(), in.begin(), in.end());
        return drain(out, false);
    }

    bool finish(std::vector<EncodedSample>& out) override {
        if (!open_) return false;
        // Pad the last partial packet with silence so it is encoded, then flush what the converter holds.
        const size_t part = (pending_.size() / channels_) % 1024;
        if (part) pending_.resize(pending_.size() + (1024 - part) * channels_, 0.f);
        return drain(out, true);
    }

private:
    bool drain(std::vector<EncodedSample>& out, bool endOfStream) {
        const native::Memory memory;
        const int read = nemi_system_fdg_apple_encode_sound(codec_.row(), pending_.data(), int(pending_.size()), endOfStream,
            {[](void* to, void* data, int32_t size, int64_t time, int64_t lasts) {
                EncodedSample s;
                s.data.assign(static_cast<const uint8_t*>(data), static_cast<const uint8_t*>(data) + size);
                s.ptsUs = s.dtsUs = time;
                s.durationUs = lasts;
                static_cast<std::vector<EncodedSample>*>(to)->push_back(std::move(s));
            }, &out});
        // The converter may still read what it got, until the next call: `given_` keeps that.
        given_.swap(pending_);
        pending_.assign(given_.begin() + (read < 0 ? -1 - read : read), given_.end());
        return read >= 0;
    }

    AppleCodec codec_;
    bool open_ = false;
    uint32_t rate_ = 0;
    uint16_t channels_ = 0;
    uint32_t priming_ = 0;
    std::vector<float> pending_, given_;
};

} // namespace

std::unique_ptr<VideoEncoder> appleVideoEncoder(Codec c) {
    if (c != Codec::H264 && c != Codec::Unknown) return nullptr;
    return std::make_unique<AppleVideoEncoder>();
}

std::unique_ptr<AudioEncoder> appleAudioEncoder(Codec c) {
    if (c != Codec::Aac && c != Codec::Unknown) return nullptr;
    return std::make_unique<AppleAudioEncoder>();
}

} // namespace nemi::video

// REEL platform backend for macOS / iOS (docs/video.md, stage V3): H.264 / HEVC through VideoToolbox and AAC through AudioToolbox, in Fledge
// (engine/system/fledge/codecs_apple.fdg). Compiled when NEMI_VIDEO_APPLE is defined (CMake).
//
// Video: samples go in their MP4 (length-prefixed) form and come back as NV12 (VideoToolbox converts 10-bit streams). Frames come in decode
// order; VideoPlayer orders them by pts. A session that iOS ended is made again, and the decoder waits for the next sync sample.
//
// Audio: the AudioSpecificConfig goes as an esds magic cookie, output float32 interleaved.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "engine/video/CodecConfig.h"
#include "engine/video/SystemCodec.h"
#include "engine/video/VideoCodecPlatform.h"

namespace nemi::video {
namespace {

class AppleVideoDecoder final : public VideoDecoder {
    auto frames(std::vector<VideoFrame>& out) {
        return [this, &out](Planes p, int stride, int below, int w, int h, int lasts, int flags, int64_t time) {
            YuvColorSpace cs = cs_;
            cs.range = flags & 1 ? YuvRange::Full : YuvRange::Limited;
            out.push_back((flags & 2 ? p010Frame(w, h, cs, p.y, size_t(stride), p.u, size_t(below), time) : nv12Frame(w, h, cs, p.y, size_t(stride), p.u, size_t(below), time)));
            if (flags & 4) out.back().durationUs = lasts;
        };
    }

public:
    bool open(const Track& t) {
        hevc_ = t.codec == Codec::Hevc;
        if (!(hevc_ ? parseHvcC(t.codecConfig, ps_) : parseAvcC(t.codecConfig, ps_)) || ps_.empty()) return false;
        SpsInfo sps;
        if (hevc_ ? parseHevcSps(ps_.sps[0], sps) : parseH264Sps(ps_.sps[0], sps)) cs_ = colorSpaceFor(sps);
        std::vector<uint8_t> all;
        std::vector<int64_t> sizes;
        const auto add = [&](const std::vector<Nal>& v) {
            for (const auto& n : v) all.insert(all.end(), n.begin(), n.end()), sizes.push_back(int64_t(n.size()));
        };
        if (hevc_) add(ps_.vps);
        add(ps_.sps);
        add(ps_.pps);
        const native::Memory memory;
        return nemi_system_fdg_apple_open_pictures(codec_.row(), hevc_, cs_.range == YuvRange::Full, all.data(), {sizes.data(), int64_t(sizes.size())}, ps_.nalLengthSize);
    }

    std::string_view backend() const override { return "videotoolbox"; }

    bool decode(std::span<const uint8_t> sample, int64_t ptsUs, int64_t durationUs, std::vector<VideoFrame>& out) override {
        const bool alone = codec_.cells[5] && isKeyframeSample(sample, ps_.nalLengthSize, hevc_);   // asked only while the decoder waits for one
        const native::Memory memory;
        auto take = frames(out);
        return nemi_system_fdg_apple_put(codec_.row(), bytes(sample.data()), int(sample.size()), alone, ptsUs, durationUs, taker(take));
    }

    void flush(std::vector<VideoFrame>& out) override {
        const native::Memory memory;
        auto take = frames(out);
        nemi_system_fdg_apple_finish(codec_.row(), taker(take));
    }

    void reset() override { codec_.reset(); }

private:
    AppleCodec codec_;
    bool hevc_ = false;
    ParameterSets ps_;
    YuvColorSpace cs_{};
};

class AppleAudioDecoder final : public AudioDecoder {
public:
    bool open(const Track& t) {
        AacConfig aac;
        if (!parseAudioSpecificConfig(t.codecConfig, aac)) return false;
        const auto cookie = esdsDescriptor(t.codecConfig);
        const native::Memory memory;
        return nemi_system_fdg_apple_open_sound(codec_.row(), bytes(cookie.data()), int(cookie.size()), aac.sampleRate, aac.channels, t.channels);
    }

    std::string_view backend() const override { return "audiotoolbox"; }

    bool decode(std::span<const uint8_t> sample, int64_t ptsUs, std::vector<AudioBlock>& out) override {
        AudioBlock block;
        block.ptsUs = ptsUs;
        block.sampleRate = uint32_t(codec_.cells[13]);
        block.channels = uint16_t(codec_.cells[14]);
        const native::Memory memory;
        if (!nemi_system_fdg_apple_put_sound(codec_.row(), bytes(sample.data()), int(sample.size()),
                {[](void* to, void* data, int32_t n) {
                    const auto* from = static_cast<const float*>(data);
                    auto& all = static_cast<AudioBlock*>(to)->samples;
                    all.insert(all.end(), from, from + n);
                }, &block})) return false;
        if (!block.samples.empty()) out.push_back(std::move(block));
        return true;
    }

    void reset() override { codec_.reset(); }

private:
    AppleCodec codec_;
};

} // namespace

std::unique_ptr<VideoDecoder> appleVideoDecoder(const Track& track) {
    if (track.codec != Codec::H264 && track.codec != Codec::Hevc) return nullptr;
    auto d = std::make_unique<AppleVideoDecoder>();
    if (!d->open(track)) return nullptr;
    return d;
}

std::unique_ptr<AudioDecoder> appleAudioDecoder(const Track& track) {
    if (track.codec != Codec::Aac) return nullptr;
    auto d = std::make_unique<AppleAudioDecoder>();
    if (!d->open(track)) return nullptr;
    return d;
}

} // namespace nemi::video

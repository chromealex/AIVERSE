// REEL platform backend for the web (docs/video.md, stage V3): H.264 / HEVC through the browser's WebCodecs
// VideoDecoder. Asynchronous (VideoDecoder::inFlight / collect): decode() queues an EncodedVideoChunk in its MP4
// form (the avcC / hvcC goes in as the decoder description) and returns at once; the browser finishes pictures
// between frames and collect() reads each one as RGBA. How: engine/platform/web/fledge/web/codecs.fdg. The colour conversion is the
// browser's (not bit-exact with VideoColor.h; tolerance only). Secure contexts only. AAC stays with the built-in
// path (web clips use PCM sound; AAC sound on the web is a later step).
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "../CodecConfig.h"
#include "../VideoCodecPlatform.h"

#include "Codecs.h"

namespace nemi::video {
namespace {

class WebVideoDecoder final : public VideoDecoder {
public:
    bool open(const Track& t) {
        hevc_ = t.codec == Codec::Hevc;
        if (!(hevc_ ? parseHvcC(t.codecConfig, ps_) : parseAvcC(t.codecConfig, ps_)) || ps_.empty()) return false;
        const std::string codec = codecString(t.codec, t.codecConfig);
        if (codec.empty()) return false;
        codec_.take(nemi_web_fdg_decoder(web::codecEars(), {codec.data(), int64_t(codec.size())}, const_cast<uint8_t*>(t.codecConfig.data()),
                                         int32_t(t.codecConfig.size()), t.width, t.height));
        return codec_.get() != nullptr;
    }

    std::string_view backend() const override { return "webcodecs"; }

    bool decode(std::span<const uint8_t> sample, int64_t ptsUs, int64_t durationUs, std::vector<VideoFrame>& out) override {
        collect(out);
        return nemi_web_fdg_decode(codec_.get(), const_cast<uint8_t*>(sample.data()), int32_t(sample.size()), double(ptsUs), double(durationUs),
                                   isKeyframeSample(sample, ps_.nalLengthSize, hevc_));
    }
    void flush(std::vector<VideoFrame>& out) override {
        collect(out);
        nemi_web_fdg_codec_flush(web::codecEars(), codec_.get());
    }
    void reset() override { nemi_web_fdg_codec_reset(codec_.get()); }
    size_t inFlight() const override { return codec_.waiting(); }

    void collect(std::vector<VideoFrame>& out) override {
        nemi::web::breathe();
        for (WebPicture p; (p = nemi_web_fdg_picture(codec_.get())).width > 0;) {
            VideoFrame f;
            f.width = p.width;
            f.height = p.height;
            f.layout = PixelLayout::Rgba8;
            f.rgba.resize(size_t(f.width) * size_t(f.height));
            f.ptsUs = int64_t(p.time);
            f.durationUs = int64_t(p.length);
            nemi_web_fdg_picture_take(codec_.get(), f.rgba.data(), f.width, f.height);
            out.push_back(std::move(f));
        }
    }

private:
    web::Codec codec_{true};
    bool hevc_ = false;
    ParameterSets ps_;
};

} // namespace

std::unique_ptr<VideoDecoder> webVideoDecoder(const Track& track) {
    if (track.codec != Codec::H264 && track.codec != Codec::Hevc) return nullptr;
    auto d = std::make_unique<WebVideoDecoder>();
    if (!d->open(track)) return nullptr;
    return d;
}

} // namespace nemi::video

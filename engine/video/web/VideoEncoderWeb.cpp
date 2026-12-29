// REEL platform encoders for the web (docs/video.md, stage V4b): H.264 through the browser's WebCodecs VideoEncoder
// and AAC through AudioEncoder. Both are asynchronous (VideoEncoder / AudioEncoder ::inFlight / collect): encode()
// queues the picture or the sound and returns at once; finished chunks are collected between frames. Pictures go in
// as RGBA (the browser converts to YUV, BT.709 limited for H.264); chunks come out in their MP4 form (length-prefixed
// NAL units, the avcC from the first key chunk; raw AAC frames with the AudioSpecificConfig). Realtime latency mode,
// no frame reordering, so decode time = presentation time. Secure contexts only.
// How: engine/platform/web/fledge/web/codecs.fdg.
//
// No GPU twin: system codec I/O, under the exemption video.platform_codecs (VideoCodecPlatform.h).
#include "../CodecConfig.h"
#include "../VideoCodecPlatform.h"

#include "Codecs.h"

namespace nemi::video {
namespace {

// What the browser can encode, asked once when the program starts (its answer takes a while). No answer yet: the encoder is tried, and a
// refusal falls back to the built-in codec in ClipRecorder.
bool canEncode(bool sound) {
    static void* const answers[2] = {nemi_web_fdg_codec_ask(web::codecEars(), false), nemi_web_fdg_codec_ask(web::codecEars(), true)};
    return nemi_web_fdg_codec_can(answers[sound]) != 0;
}
[[maybe_unused]] const bool kAsked = canEncode(false);

std::vector<uint8_t> record(const web::Codec& codec) {
    std::vector<uint8_t> bytes(codec.get() ? size_t(nemi_web_fdg_codec_config(codec.get(), nullptr)) : 0);
    if (!bytes.empty()) nemi_web_fdg_codec_config(codec.get(), bytes.data());
    return bytes;
}
void collectChunks(const web::Codec& codec, std::vector<EncodedSample>& out) {
    nemi::web::breathe();
    if (!codec.get()) return;
    for (WebChunk c; (c = nemi_web_fdg_chunk(codec.get())).size > 0;) {
        EncodedSample s;
        s.data.resize(size_t(c.size));
        s.ptsUs = s.dtsUs = int64_t(c.time);
        s.durationUs = int64_t(c.length);
        s.sync = c.key;
        nemi_web_fdg_chunk_take(codec.get(), s.data.data());
        out.push_back(std::move(s));
    }
}
bool flush(const web::Codec& codec) {
    if (codec.broken()) return false;
    nemi_web_fdg_codec_flush(web::codecEars(), codec.get());
    return true;
}

class WebVideoEncoder final : public VideoEncoder {
public:
    std::string_view backend() const override { return "webcodecs"; }
    Codec codec() const override { return Codec::H264; }
    bool begin(const VideoEncoderConfig& c) override {
        c_ = c;
        codec_.take(nullptr);
        codec_.take(nemi_web_fdg_encoder(web::codecEars(), c.width, c.height, c.fpsNum, c.fpsDen, c.bitrateKbps, c.keyframeInterval));
        return codec_.get() != nullptr;
    }
    std::vector<uint8_t> codecConfig() const override { return record(codec_); }
    bool encode(const VideoFrame& in, std::vector<EncodedSample>& out) override {
        collect(out);
        VideoFrame f = in;
        if (!codec_.get() || !f.makeRgba() || f.width != c_.width || f.height != c_.height) return false;
        return nemi_web_fdg_encode(codec_.get(), f.rgba.data(), f.width, f.height, double(in.ptsUs), double(in.durationUs));
    }
    bool finish(std::vector<EncodedSample>& out) override {
        collect(out);
        return flush(codec_);
    }
    size_t inFlight() const override { return codec_.waiting(); }
    void collect(std::vector<EncodedSample>& out) override { collectChunks(codec_, out); }

private:
    web::Codec codec_{false};
    VideoEncoderConfig c_{};
};

class WebAudioEncoder final : public AudioEncoder {
public:
    std::string_view backend() const override { return "webcodecs"; }
    Codec codec() const override { return Codec::Aac; }
    bool begin(uint32_t rate, uint16_t ch) override {
        rate_ = rate; channels_ = ch;
        codec_.take(nullptr);
        codec_.take(nemi_web_fdg_sound_encoder(web::codecEars(), int32_t(rate), int32_t(ch)));
        return codec_.get() != nullptr;
    }
    // Known before the first output: AAC-LC at this rate and channel count (the browser's own replaces it).
    std::vector<uint8_t> codecConfig() const override {
        std::vector<uint8_t> cfg = record(codec_);
        return cfg.empty() ? makeAudioSpecificConfig(2, int(rate_), int(channels_)) : cfg;
    }
    bool encode(std::span<const float> in, std::vector<EncodedSample>& out) override {
        collect(out);
        if (!channels_ || in.size() % channels_ || codec_.broken()) return false;
        if (in.empty()) return true;
        return nemi_web_fdg_encode_sound(codec_.get(), const_cast<float*>(in.data()), int32_t(in.size() / channels_));
    }
    bool finish(std::vector<EncodedSample>& out) override {
        collect(out);
        return flush(codec_);
    }
    size_t inFlight() const override { return codec_.waiting(); }
    void collect(std::vector<EncodedSample>& out) override { collectChunks(codec_, out); }

private:
    web::Codec codec_{false};
    uint32_t rate_ = 0;
    uint16_t channels_ = 0;
};

} // namespace

std::unique_ptr<VideoEncoder> webVideoEncoder(Codec c) {
    if (c != Codec::H264 && c != Codec::Unknown) return nullptr;
    return canEncode(false) ? std::make_unique<WebVideoEncoder>() : nullptr;
}

std::unique_ptr<AudioEncoder> webAudioEncoder(Codec c) {
    if (c != Codec::Aac && c != Codec::Unknown) return nullptr;
    return canEncode(true) ? std::make_unique<WebAudioEncoder>() : nullptr;
}

} // namespace nemi::video

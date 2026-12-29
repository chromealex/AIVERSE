// Encoders, decoder and camera of the browser, with codecs that the page plays (run.mjs): commands in, lines of text out. The lines in
// wanted.txt are those of the JavaScript that was inside the C++ before.
#include "engine/video/CameraCapture.h"
#include "engine/video/VideoCodec.h"
#include "engine/video/VideoCodecPlatform.h"

#include <emscripten/emscripten.h>

#include <cstdio>
#include <sstream>

namespace nemi::video {
std::vector<CameraDevice> webCameraList();
std::unique_ptr<CameraStream> webCameraOpen(std::string_view localId, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error);
namespace {
std::unique_ptr<VideoEncoder> pictures;
std::unique_ptr<AudioEncoder> sound;
std::unique_ptr<VideoDecoder> movie;
VideoEncoderConfig size;

uint32_t sum(const void* data, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(data)[i]) * 16777619u;
    return h;
}
CameraFrameSink sink;
std::unique_ptr<CameraStream> camera;

void show(const std::vector<uint8_t>& config) {
    std::printf("record");
    for (uint8_t b : config) std::printf(" %02x", b);
    std::printf("\n");
}
void show(const std::vector<EncodedSample>& out) {
    for (const auto& s : out)
        std::printf("chunk %zu bytes %08x at %lld %lld for %lld%s\n", s.data.size(), sum(s.data.data(), s.data.size()), (long long)s.ptsUs,
                    (long long)s.dtsUs, (long long)s.durationUs, s.sync ? " whole" : "");
}
void show(const std::vector<VideoFrame>& out) {
    for (const auto& f : out)
        std::printf("picture %dx%d %08x at %lld for %lld\n", f.width, f.height, sum(f.rgba.data(), f.rgba.size() * 4), (long long)f.ptsUs,
                    (long long)f.durationUs);
}
} // namespace

// Pictures of the camera go here instead of into CameraCapture.
void CameraFrameSink::push(VideoFrame&& f) { std::printf("camera picture %dx%d %08x\n", f.width, f.height, sum(f.rgba.data(), f.rgba.size() * 4)); }
void CameraFrameSink::fail(std::string why) { std::printf("camera fails: %s\n", why.c_str()); }

extern "C" EMSCRIPTEN_KEEPALIVE void videoTest(const char* line) {
    std::istringstream in(line);
    std::string what;
    in >> what;
    std::vector<EncodedSample> chunks;
    std::vector<VideoFrame> frames;
    if (what == "pictures") {
        in >> size.width >> size.height >> size.fpsNum >> size.fpsDen >> size.bitrateKbps >> size.keyframeInterval;
        if (!pictures) pictures = webVideoEncoder(Codec::H264);
        std::printf("pictures %s\n", !pictures ? "none" : pictures->begin(size) ? "open" : "refused");
    } else if (what == "picture") {
        VideoFrame f;
        int w = 0, h = 0;
        in >> f.ptsUs >> f.durationUs >> w >> h;
        f.width = w ? w : size.width;
        f.height = h ? h : size.height;
        f.layout = PixelLayout::Rgba8;
        for (int i = 0; i < f.width * f.height; ++i) f.rgba.push_back(0xff000000u | uint32_t(i * 2654435761u + uint32_t(f.ptsUs)) >> 8);
        std::printf("taken %d\n", pictures->encode(f, chunks));
        show(chunks);
    } else if (what == "sound") {
        uint32_t rate = 0;
        uint16_t channels = 0;
        in >> rate >> channels;
        if (!sound) sound = webAudioEncoder(Codec::Aac);
        std::printf("sound %s\n", !sound ? "none" : sound->begin(rate, channels) ? "open" : "refused");
    } else if (what == "samples") {
        int n = 0;
        in >> n;
        std::vector<float> pcm(size_t(n), 0.f);
        for (int i = 0; i < n; ++i) pcm[size_t(i)] = float(i % 200) / 200 - 0.5f;
        std::printf("taken %d\n", sound->encode(pcm, chunks));
        show(chunks);
    } else if (what == "movie") {
        Track t;
        int trouble = 0;
        in >> t.width >> t.height >> trouble;
        t.codec = Codec::H264;
        t.codecConfig = {1, 0x64, 0, 0x1f, 0xff, 0xe1, 0, 4, 0x67, 0x64, 0, 0x1f, 1, 0, 2, 0x68, 0xee};
        if (trouble) t.codecConfig.clear();
        movie = webVideoDecoder(t);
        std::printf("movie %s\n", movie ? "open" : "none");
    } else if (what == "sample") {
        int kind = 0, n = 0;
        int64_t at = 0, length = 0;
        in >> kind >> n >> at >> length;
        std::vector<uint8_t> data{0, 0, 0, uint8_t(n + 1), uint8_t(kind)};
        for (int i = 0; i < n; ++i) data.push_back(uint8_t(i * 7 + at));
        std::printf("taken %d\n", movie->decode(data, at, length, frames));
        show(frames);
    } else if (what == "reset") {
        movie->reset();
    } else if (what == "flush") {
        movie->flush(frames);
        show(frames);
    } else if (what == "finish") {
        if (pictures) std::printf("pictures finish %d\n", pictures->finish(chunks));
        show(chunks);
        chunks.clear();
        if (sound) std::printf("sound finish %d\n", sound->finish(chunks));
        show(chunks);
    } else if (what == "state") {
        if (pictures) {
            std::printf("pictures wait %zu\n", pictures->inFlight());
            pictures->collect(chunks);
            show(chunks);
            show(pictures->codecConfig());
            chunks.clear();
        }
        if (sound) {
            std::printf("sound waits %zu\n", sound->inFlight());
            sound->collect(chunks);
            show(chunks);
            show(sound->codecConfig());
        }
        if (movie) {
            std::printf("movie waits %zu\n", movie->inFlight());
            movie->collect(frames);
            show(frames);
        }
    } else if (what == "drop") {
        pictures.reset();
        sound.reset();
        movie.reset();
    } else if (what == "camera") {
        CameraConfig c;
        std::string device;
        in >> c.width >> c.height >> c.fps >> device;
        std::string error;
        camera = webCameraOpen(device, c, sink, &error);
        std::printf("camera %s\n", camera ? "asked" : error.c_str());
    } else if (what == "look") {
        camera->poll();
        std::printf("camera %dx%d %d\n", camera->width(), camera->height(), camera->fps());
    } else if (what == "cameras") {
        for (const auto& d : webCameraList()) std::printf("camera '%s' '%s' %d %zu\n", d.id.c_str(), d.name.c_str(), int(d.facing), d.modes.size());
    } else if (what == "away") {
        camera.reset();
    }
    std::fflush(stdout);
}

} // namespace nemi::video

int main() { std::printf("ready\n"); }

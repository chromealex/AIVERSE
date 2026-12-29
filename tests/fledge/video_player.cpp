// A video that plays (engine/video/VideoPlayer.h, engine/fledge/video_player.fdg): random clips, jumps, loops, rates and sounds give the sum
// that the C++ of before gave.
#include <cstdio>
#include <memory>
#include <random>
#include <vector>
#include "engine/video/Mp4.h"
#include "engine/video/VideoCodec.h"
#include "engine/video/VideoPlayer.h"

using namespace nemi::video;

namespace {
std::mt19937_64 numbers;
uint64_t sum = 1469598103934665603ull;

int below(int n) { return int(numbers() % uint64_t(n)); }
void add(int64_t x) { sum = (sum ^ uint64_t(x)) * 1099511628211ull; }

std::vector<uint8_t> clip(int pictures, int fps, bool sound, uint32_t priming) {
    MemorySink sink;
    MovieWriter movie;
    movie.begin(sink, MovieWriter::Brand::QuickTime);
    const auto video = createVideoEncoder(Codec::Mjpeg);
    const auto audio = createAudioEncoder(Codec::PcmS16LE);
    VideoEncoderConfig size;
    size.width = size.height = 16;
    size.fpsNum = fps;
    video->begin(size);
    audio->begin(48000, 2);
    const uint32_t seen = movie.addVideoTrack({Codec::Mjpeg, 16, 16, uint32_t(fps), {}});
    MovieWriter::AudioTrackDesc track{Codec::PcmS16LE, 48000, 2, {}};
    track.primingFrames = priming;
    const uint32_t heard = sound ? movie.addAudioTrack(track) : 0;
    for (int i = 0; i < pictures; ++i) {
        VideoFrame f;
        f.width = f.height = 16;
        f.rgba.assign(256, 0xff000000u);
        std::vector<EncodedSample> out;
        video->encode(f, out);
        movie.writeSample(seen, out[0].data, i, 1, true);
        if (!sound) continue;
        out.clear();
        audio->encode(std::vector<float>(size_t(48000 / fps) * 2, 0.25f), out);
        movie.writeSample(heard, out[0].data, int64_t(i) * (48000 / fps), 0, true);
    }
    movie.finish();
    return sink.bytes;
}

void change(VideoPlayer& p, int what, const std::vector<uint8_t>& bytes, int64_t length, int64_t& heard) {
    if (what == 0) {
        VideoPlayer::Options o;
        o.threaded = false;
        o.decodeAhead = below(12) - 1;
        o.loop = below(2) != 0;
        o.ratePermille = below(4) ? 1000 : below(20000) - 1000;
        add(p.open(std::make_unique<MemorySource>(bytes), o));
        if (below(3)) p.play();
    } else if (what < 4) {
        heard = int64_t(numbers() % uint64_t(2 * length)) - length / 2;
        p.seek(heard);
    } else if (what < 7) p.play();
    else if (what < 9) p.pause();
    else if (what < 11) p.setLoop(below(2) != 0);
    else if (what == 11) p.setRate(below(5000) - 500);
    else if (what == 12) {
        AudioBlock b;
        add(p.readAllAudio(b));
        add(int64_t(b.samples.size()));
        add(b.ptsUs);
    } else if (what == 13 && !below(4)) p.close();
}
} // namespace

int main() {
    for (int round = 0; round < 200; ++round) {
        numbers.seed(uint64_t(round));
        const int pictures = 1 + below(40), fps = 5 + below(40);
        const bool sound = below(2) != 0;
        const auto bytes = clip(pictures, fps, sound, below(2) ? uint32_t(below(3000)) : 0);
        const int64_t length = int64_t(pictures) * 1000000 / fps;
        VideoPlayer p;
        int64_t heard = 0;
        for (int step = 0; step < 300; ++step) {
            change(p, step ? below(60) : 0, bytes, length, heard);
            const int64_t us = below(20) ? 16000 : below(900000);
            heard += us;
            add(p.update(us, below(5) ? -1 : heard));
            const auto s = p.stats();
            const auto& c = p.clock();
            for (const int64_t x : {int64_t(p.currentSerial()), int64_t(s.decoded), int64_t(s.shown), int64_t(s.dropped), int64_t(s.loops), c.position()}) add(x);
            for (const bool x : {c.playing(), c.ended(), c.looping(), p.isOpen()}) add(x);
            add(p.current() ? p.current()->ptsUs : -1);
        }
    }
    std::printf("video that plays: %016llx\n", static_cast<unsigned long long>(sum));
    return sum != 0xe057826eba47bbb5ull;
}

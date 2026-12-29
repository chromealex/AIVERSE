// Movies and the records of their codecs (engine/video/fledge/MovieFile.cpp, VideoCodecConfig.cpp). The digest is that of the C++ that the
// Fledge code took the place of.
#include "engine/video/CodecConfig.h"
#include "engine/video/Mp4.h"
#include <cstdio>
#include <cstring>
#include <string>
using namespace nemi::video;
using Bytes = std::vector<uint8_t>;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state >> 20u) % n;
}
static uint32_t hash = 2166136261u;
static void add(uint64_t x) { hash = (hash ^ uint32_t(x ^ x >> 32u)) * 16777619u; }
static void add(std::span<const uint8_t> bytes) {
    add(bytes.size());
    for (const auto b : bytes) add(b);
}
static void add(const std::string& s) { add(std::span(reinterpret_cast<const uint8_t*>(s.data()), s.size())); }

static Bytes noise(uint32_t size) {
    Bytes out(size);
    for (auto& b : out) b = uint8_t(below(256));
    return out;
}

static void addMovie(const Bytes& file) {
    MemorySource source(file);
    std::string error;
    const auto movie = readMovie(source, &error);
    add(error);
    if (!movie) return;
    add(movie->majorBrand);
    add(movie->timescale);
    add(movie->duration);
    for (const auto& t : movie->tracks) {
        for (const uint64_t x : {uint64_t(t.id), uint64_t(t.kind), uint64_t(t.codec), uint64_t(t.timescale), t.duration, uint64_t(t.presentationOffset),
                                 uint64_t(t.width), uint64_t(t.height), uint64_t(t.rotation), uint64_t(t.sampleRate), uint64_t(t.channels), uint64_t(t.bitsPerSample)})
            add(x);
        add(t.fourcc);
        add(std::span(t.codecConfig));
        for (const auto& s : t.samples)
            for (const uint64_t x : {s.offset, uint64_t(s.size), uint64_t(s.duration), uint64_t(s.dts), uint64_t(s.pts), uint64_t(s.sync)}) add(x);
        add(t.syncSampleAtOrBefore(below(3000000)));
    }
}

static Bytes movie() {
    MemorySink sink;
    MovieWriter writer;
    writer.begin(sink, below(2) ? MovieWriter::Brand::Mp4 : MovieWriter::Brand::QuickTime);
    writer.forceLargeOffsets(below(4) == 0);
    MovieWriter::VideoTrackDesc picture;
    const Codec codecs[] = {Codec::H264, Codec::Hevc, Codec::Mjpeg};
    picture.codec = codecs[below(3)];
    picture.width = uint16_t(1 + below(4000));
    picture.height = uint16_t(below(4000));
    picture.timescale = 1 + below(90000);
    picture.rotation = int(90 * below(4));
    picture.codecConfig = noise(below(40));
    const uint32_t video = writer.addVideoTrack(picture);
    add(video);
    MovieWriter::AudioTrackDesc sound;
    const bool plain = below(2) != 0;
    sound.codec = plain ? Codec::PcmS16LE : Codec::Aac;
    sound.sampleRate = 8000 + below(60000);
    sound.channels = uint16_t(1 + below(2));
    sound.primingFrames = below(2) * below(3000);
    sound.codecConfig = noise(2 + below(4));
    const uint32_t audio = writer.addAudioTrack(sound);
    add(audio);
    int64_t videoTime = 0, audioTime = 0;
    for (uint32_t i = below(60); i > 0; --i) {
        if (video && below(2)) {
            videoTime += below(8) ? 0 : int64_t(below(3000)) - 200;
            const uint32_t duration = 1 + below(3000);
            const Bytes data = noise(below(60));
            const bool key = below(4) == 0;
            const int32_t shift = below(3) ? 0 : int32_t(below(2000)) - 500;
            const bool good = writer.writeSample(video, data, videoTime, duration, key, shift);
            if (good) videoTime += duration;
            else add(writer.error());
        } else if (audio) {
            const uint32_t frames = plain ? 1 + below(20) : 1024;
            const Bytes data = noise(plain ? frames * 2 * sound.channels : 1 + below(50));
            add(writer.writeSample(audio, data, audioTime, frames, true));
            audioTime += frames;
        }
    }
    add(writer.finish());
    add(writer.error());
    return sink.bytes;
}

static void movies() {
    const char* const names[] = {"stsd", "stts", "ctts", "stss", "stsz", "stsc", "stco", "co64", "tkhd", "elst", "mdia", "hdlr", "trak", "free", "esds", "soun"};
    for (int i = 0; i < 1500; ++i) {
        const Bytes file = movie();
        add(std::span(file));
        addMovie(file);
        for (int damaged = 0; damaged < 5; ++damaged) {
            Bytes bad = file;
            const size_t at = bad.size() - 1 - below(uint32_t(bad.size() < 900 ? bad.size() : 900));
            if (damaged < 3) bad[at] = uint8_t(below(2) ? below(8) : below(256));
            else if (damaged == 3) bad.resize(at);
            else if (at + 4 < bad.size()) std::memcpy(&bad[at], names[below(16)], 4);
            addMovie(bad);
        }
    }
}

static void records() {
    const Bytes known[] = {{0x67, 0x64, 0x00, 0x1f, 0xac, 0xd9, 0x40, 0x50, 0x05, 0xbb, 0x01, 0x10, 0x00, 0x00, 0x03, 0x00, 0x10, 0x00, 0x00, 0x03, 0x03, 0xc0, 0xf1, 0x83, 0x19, 0x60},
                           {0x67, 0x42, 0xc0, 0x1e, 0xd9, 0x00, 0xa0, 0x47, 0xfe, 0x88}};
    for (int i = 0; i < 6000; ++i) {
        Bytes set = known[below(2)];
        for (uint32_t k = below(4); k > 0; --k) set[below(uint32_t(set.size()))] ^= uint8_t(1u << below(8));
        SpsInfo info;
        if (parseH264Sps(set, info) && info.bitDepth <= 14) {
            for (const int x : {int(info.width), int(info.height), int(info.codedWidth), int(info.codedHeight), int(info.bitDepth), int(info.fullRange), int(info.matrix)}) add(uint64_t(x));
        }
        ParameterSets sets;
        sets.sps.push_back(set);
        for (uint32_t k = below(3); k > 0; --k) sets.pps.push_back(noise(1 + below(9)));
        Bytes record = makeAvcC(sets);
        add(std::span(record));
        ParameterSets back;
        if (parseAvcC(record, back)) {
            add(uint64_t(back.nalLengthSize));
            for (const auto& p : back.pps) add(std::span(p));
        }
        Bytes stream;
        for (uint32_t k = below(5); k > 0; --k) {
            stream.insert(stream.end(), below(2), 0);
            stream.insert(stream.end(), {0, 0, 1, uint8_t(below(2) ? 0x65 : 0x67 + below(2))});
            const Bytes unit = noise(below(12));
            stream.insert(stream.end(), unit.begin(), unit.end());
        }
        const Bytes sample = lengthPrefixedFromAnnexB(stream, &back);
        add(std::span(sample));
        add(back.sps.size() * 8 + back.pps.size());
        Bytes again;
        add(appendAnnexB(sample, 4, again, below(2) ? &back : nullptr));
        add(std::span(again));
    }
}

int main() {
    movies();
    records();
    std::printf("files of video: digest %08x\n", hash);
    return hash != 0xb6f0dec1u;
}

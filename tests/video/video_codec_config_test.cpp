// REEL stage V3: codec configuration helpers (CodecConfig.h) - avcC/hvcC, Annex B, SPS, AAC config.
// Unit checks run without arguments. CLI for the ffmpeg cross-check (tests/video/video_codec_interop.py):
//   --probe <file>            prints one JSON line: codec, track size, SPS size/profile/level/bit depth/range
//   --annexb <file> <out>     writes the video track as an Annex B stream (parameter sets before keyframes)
#include "engine/video/CodecConfig.h"
#include "engine/video/Mp4.h"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>

using namespace aiverse::video;

namespace {
int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

// x264, 64x48 (no crop), profile High, level 1.0: the avcC of ffmpeg -f lavfi -i testsrc2=size=64x48 -c:v libx264
// (with the High-profile tail: chroma format, bit depths, no SPS extensions).
const std::vector<uint8_t> kAvcC = {
    0x01, 0x64, 0x00, 0x0a, 0xff, 0xe1, 0x00, 0x18, 0x67, 0x64, 0x00, 0x0a, 0xac, 0xd9, 0x44, 0x7b, 0x01, 0x10,
    0x00, 0x00, 0x03, 0x00, 0x10, 0x00, 0x00, 0x03, 0x01, 0x40, 0xf1, 0x22, 0x59, 0x60, 0x01, 0x00, 0x06, 0x68,
    0xeb, 0xe3, 0xcb, 0x22, 0xc0, 0xfd, 0xf8, 0xf8, 0x00};

void testUnits() {
    // Emulation prevention.
    const std::vector<uint8_t> esc = {0x00, 0x00, 0x03, 0x01, 0x00, 0x00, 0x03, 0x00, 0x03};
    CHECK((unescapeRbsp(esc) == std::vector<uint8_t>{0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x03}));
    // avcC + SPS.
    ParameterSets ps;
    std::string err;
    CHECK(parseAvcC(kAvcC, ps, &err));
    CHECK(ps.nalLengthSize == 4 && ps.sps.size() == 1 && ps.pps.size() == 1 && ps.vps.empty());
    SpsInfo sps;
    CHECK(parseH264Sps(ps.sps[0], sps));
    CHECK(sps.width == 64 && sps.height == 48 && sps.profile == 100 && sps.level == 10 && sps.chromaFormat == 1 && sps.bitDepth == 8);
    // Truncated / malformed configurations fail without reading past the end.
    for (size_t cut = 0; cut < kAvcC.size(); ++cut) {
        ParameterSets p;
        (void)parseAvcC(std::span<const uint8_t>(kAvcC.data(), cut), p);
        SpsInfo s;
        if (!ps.sps.empty()) (void)parseH264Sps(std::span<const uint8_t>(ps.sps[0].data(), std::min(cut, ps.sps[0].size())), s);
    }
    std::vector<uint8_t> bad = kAvcC;
    bad[7] = 0xff;   // SPS length past the end
    CHECK(!parseAvcC(bad, ps));
    // Length-prefixed <-> Annex B.
    const std::vector<uint8_t> sample = {0, 0, 0, 3, 0x65, 0xaa, 0xbb, 0, 0, 0, 2, 0x41, 0xcc};
    std::vector<uint8_t> out;
    CHECK(appendAnnexB(sample, 4, out));
    CHECK((out == std::vector<uint8_t>{0, 0, 0, 1, 0x65, 0xaa, 0xbb, 0, 0, 0, 1, 0x41, 0xcc}));
    const auto nals = splitAnnexB(out);
    CHECK(nals.size() == 2 && nals[0].size() == 3 && nals[1].size() == 2 && nals[1][0] == 0x41);
    CHECK(isKeyframeSample(sample, 4, false));
    const std::vector<uint8_t> pframe = {0, 0, 0, 2, 0x41, 0xcc};
    CHECK(!isKeyframeSample(pframe, 4, false));
    const std::vector<uint8_t> truncated = {0, 0, 0, 9, 0x65};
    std::vector<uint8_t> junk;
    CHECK(!appendAnnexB(truncated, 4, junk));
    // 3-byte start codes and trailing zeros.
    const std::vector<uint8_t> mixed = {0, 0, 1, 0x67, 0x10, 0, 0, 0, 0, 1, 0x68, 0x20, 0, 0, 1, 0x65};
    const auto m = splitAnnexB(mixed);
    CHECK(m.size() == 3 && m[0].size() == 2 && m[1].size() == 2 && m[2].size() == 1);
    // Colour space choice.
    SpsInfo hd; hd.height = 1080;
    CHECK(colorSpaceFor(hd).matrix == YuvMatrix::Bt709 && colorSpaceFor(hd).range == YuvRange::Limited);
    SpsInfo sd; sd.height = 480;
    CHECK(colorSpaceFor(sd).matrix == YuvMatrix::Bt601);
    SpsInfo full; full.height = 480; full.matrix = 1; full.fullRange = true;
    CHECK(colorSpaceFor(full).matrix == YuvMatrix::Bt709 && colorSpaceFor(full).range == YuvRange::Full);
    // AAC AudioSpecificConfig.
    AacConfig aac;
    CHECK(parseAudioSpecificConfig(std::vector<uint8_t>{0x11, 0x90}, aac) && aac.objectType == 2 && aac.sampleRate == 48000 && aac.channels == 2);
    CHECK(makeAudioSpecificConfig(2, 44100, 1) == (std::vector<uint8_t>{0x12, 0x08}));
    CHECK(parseAudioSpecificConfig(makeAudioSpecificConfig(2, 22050, 2), aac) && aac.sampleRate == 22050 && aac.channels == 2);
    // HE-AAC v1 (explicit SBR): object 5, 24 kHz core, 48 kHz output, then AAC-LC.
    CHECK(parseAudioSpecificConfig(std::vector<uint8_t>{0x2b, 0x11, 0x88, 0x00}, aac) && aac.sampleRate == 48000 && aac.objectType == 2);
    CHECK(!parseAudioSpecificConfig(std::vector<uint8_t>{0x11}, aac));
}

const Track* videoTrack(const Movie& m) {
    for (const auto& t : m.tracks) if (t.kind == TrackKind::Video) return &t;
    return nullptr;
}

int cli(int argc, char** argv) {
    const std::string mode = argv[1];
    FileSource src;
    if (!src.open(argv[2])) { std::fprintf(stderr, "cannot open\n"); return 2; }
    std::string err;
    auto movie = readMovie(src, &err);
    if (!movie) { std::fprintf(stderr, "%s\n", err.c_str()); return 2; }
    const Track* t = videoTrack(*movie);
    if (!t) { std::fprintf(stderr, "no video track\n"); return 2; }
    const bool hevc = t->codec == Codec::Hevc;
    ParameterSets ps;
    if (!(hevc ? parseHvcC(t->codecConfig, ps, &err) : parseAvcC(t->codecConfig, ps, &err))) { std::fprintf(stderr, "%s\n", err.c_str()); return 2; }
    if (mode == "--probe") {
        SpsInfo s;
        const bool ok = hevc ? parseHevcSps(ps.sps[0], s) : parseH264Sps(ps.sps[0], s);
        int keys = 0, keyMatches = 0;
        std::vector<uint8_t> data;
        for (const auto& smp : t->samples) {
            if (!readSample(src, smp, data)) return 2;
            const bool k = isKeyframeSample(data, ps.nalLengthSize, hevc);
            keys += k;
            keyMatches += k == smp.sync;
        }
        std::printf("{\"codec\":\"%s\",\"track\":[%d,%d],\"sps_ok\":%s,\"sps\":[%d,%d],\"coded\":[%d,%d],\"profile\":%d,"
                    "\"level\":%d,\"bit_depth\":%d,\"full_range\":%s,\"matrix\":%d,\"nal_length\":%d,\"samples\":%zu,"
                    "\"keyframes\":%d,\"sync_agrees\":%d}\n",
                    std::string(codecName(t->codec)).c_str(), t->width, t->height, ok ? "true" : "false", s.width, s.height,
                    s.codedWidth, s.codedHeight, s.profile, s.level, s.bitDepth, s.fullRange ? "true" : "false", s.matrix,
                    ps.nalLengthSize, t->samples.size(), keys, keyMatches);
        return ok ? 0 : 1;
    }
    if (mode == "--annexb" && argc > 3) {
        std::vector<uint8_t> out, data;
        for (const auto& smp : t->samples) {
            if (!readSample(src, smp, data)) return 2;
            const bool key = isKeyframeSample(data, ps.nalLengthSize, hevc);
            if (!appendAnnexB(data, ps.nalLengthSize, out, key ? &ps : nullptr)) return 1;
        }
        std::ofstream f(argv[3], std::ios::binary);
        f.write(reinterpret_cast<const char*>(out.data()), std::streamsize(out.size()));
        return f ? 0 : 2;
    }
    return 2;
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 2) return cli(argc, argv);
    testUnits();
    if (failures) { std::printf("REEL codec config: %d check(s) FAILED\n", failures); return 1; }
    std::printf("REEL codec config: PASS\n");
    return 0;
}

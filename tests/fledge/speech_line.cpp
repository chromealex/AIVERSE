// Lines of speech (engine/fledge/speech_line.fdg): the part "speech" of audio.json, the names of recorded lines, and plans brought to the
// times of recordings give for random files the digest of the C++ that the Fledge code took the place of.
#include "engine/audio/SpeechPlayer.h"
#include "engine/data/Json.h"
#include <cstdio>
#include <initializer_list>
#include <string>
using namespace nemi;
using namespace nemi::audio;
using S = std::string;

static uint64_t seed;
static uint64_t R(uint64_t n) {
    uint64_t z = (seed += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return (z ^ (z >> 31)) % n;
}
static uint64_t digest = 1469598103934665603ull;
static void put(const S& s) { for (unsigned char c : s) digest = (digest ^ c) * 1099511628211ull; }
static void put(double x) { char b[40]; std::snprintf(b, sizeof b, "%.3f;", x); put(b[0] == '-' && S(b) == "-0.000;" ? S("0.000;") : S(b)); }

// The keys of a voice with values that fit, are out of range or of another kind.
static S voice() {
    static const struct { const char* key; std::initializer_list<const char*> values; } kFields[] = {
        {"preset", {"\"male\"", "\"child\"", "\"robot\"", "\"giant\"", "\"whisper\"", "\"dragon\""}}, {"pitch", {"98", "220.5", "5", "\"x\""}}, {"pitchRange", {"0.5", "2", "9"}},
        {"formantScale", {"1.25", "0.75", "3"}}, {"rate", {"0.95", "2", "0"}}, {"breathiness", {"0.5", "1", "-1"}}, {"roughness", {"0", "0.125", "2"}}, {"tilt", {"1.5", "0.5", "9"}},
        {"volume", {"0.25", "1", "7"}}, {"whisper", {"true", "false", "1"}}, {"robot", {"true", "false"}}, {"seed", {"7", "4000000000", "-1", "5000000001"}}, {"vary", {"true", "false", "null"}},
        {"sound", {"\"beep\"", "\"nope\"", "\"\"", "3"}}, {"lang", {"\"ru\"", "\"en\"", "\"auto\"", "\"fr\""}}, {"baked", {"\"speech/irina\"", "\"a//\"", "\"/\""}},
        {"neural", {"\"voices/a.onnx\"", "\"x\"", "\"\""}}, {"speaker", {"4", "-3", "9999999"}}, {"style", {"\"b.bin\"", "null"}}, {"colour", {"1"}}};
    S s;
    for (const auto& f : kFields) {
        if (R(f.key[0] == 'c' ? 60 : 4)) continue;
        const size_t at = R(R(12) ? 2 : f.values.size());
        s += S(s.empty() ? "{\"" : ",\"") + f.key + "\":" + f.values.begin()[at < f.values.size() ? at : 0];
    }
    return s.empty() ? "{}" : s + "}";
}
static S bank() {
    static const char* const kSounds[] = {"\"speech\"", "\"beep\"", "\"nope\"", "1"};
    static const char* const kCaches[] = {"4", "-3", "99999", "\"x\""};
    S s = "{\"voices\":{";
    const uint64_t n = R(4);
    for (uint64_t i = 0; i < n; ++i) { s += i ? ",\"v" : "\"v"; s += std::to_string(i); s += "\":"; s += R(40) ? voice() : S("[]"); }
    s += "}";
    if (!R(3)) { s += ",\"sound\":"; s += kSounds[R(4)]; }
    if (!R(3)) { s += ",\"cache\":"; s += kCaches[R(4)]; }
    if (!R(9)) s += ",\"zz\":0";
    s += "}";
    static const char* const kOdd[] = {"null", "[]", "3", "{\"voices\":[]}"};
    return R(30) ? s : S(kOdd[R(4)]);
}

int main() {
    AudioEngine a;
    AudioConfig c;
    c.openDevice = false;
    c.sampleRate = 8000;
    a.init(c);
    S error;
    a.loadBank(Json::parse(R"({"sounds":{"speech":{"synth":{"wave":"sine","freq":440,"duration":0.1}},"beep":{"synth":{"wave":"sine","freq":440,"duration":0.1}}}})"), nullptr, &error);
    int good = 0;
    for (int round = 0; round < 3000; ++round) {
        seed = uint64_t(round) * 104729;
        SpeechPlayer sp(a);
        error.clear();
        good += sp.load(Json::parse("{\"speech\":" + bank() + "}"), &error);
        put(error);
        for (const S& w : sp.warnings()) put(w);
        if (!error.empty()) continue;
        for (const S& n : sp.voiceNames()) {
            const SpeechVoiceDef& d = *sp.voice(n);
            const speech::Voice& v = d.voice;
            for (const S& s : {d.name, d.sound, d.baked, d.neural, d.style}) put(s);
            for (float x : {v.pitch, v.pitchRange, v.formantScale, v.rate, v.breathiness, v.roughness, v.tilt, v.volume}) put(double(x));
            for (double x : {double(v.whisper), double(v.robot), double(v.seed), double(int(d.lang)), double(d.vary), double(d.speaker)}) put(x);
        }
    }
    static const char* const kWords[] = {"hello", " ", "\t", "\n ", "мир", "?", "a", "  ", "stop.", "\r\n"};
    for (int round = 0; round < 2000; ++round) {
        S text;
        for (uint64_t i = R(8); i > 0; --i) text += kWords[R(10)];
        put(bakedLineKey(text));
    }
    // recordings: pieces of a square wave and quiet ones of any length
    for (int round = 0; round < 1500; ++round) {
        speech::Utterance u;
        std::vector<speech::VisemeKey> keys;
        float at = 0;
        for (uint64_t i = R(12); i > 0; --i) {
            speech::Phone p;
            p.start = at;
            p.duration = float(1 + R(30)) / 64;
            p.ph = R(3) ? speech::Ph::A : speech::Ph::Sil;
            at += p.duration;
            u.phones.push_back(p);
            speech::VisemeKey k;
            k.time = p.start;
            keys.push_back(k);
        }
        u.seconds = at + (R(2) ? 0.f : 0.25f);
        u.words.resize(1);
        u.words[0].end = at;
        Clip clip;
        clip.channels = 1 + int(R(2));
        clip.sampleRate = R(9) ? 8000 : 90;
        // no two quiet pieces of one length: which of them is a pause was open
        for (uint64_t i = 0, n = R(9); i < n; ++i) {
            const size_t frames = size_t(80 * (1 + i + 9 * R(6)));
            clip.pcm.insert(clip.pcm.end(), frames * size_t(clip.channels), int16_t(i % 2 ? 0 : R(20) ? 9000 : -32768));
        }
        if (R(2)) clip.pcm.insert(clip.pcm.end(), size_t(clip.channels) * R(700), int16_t(100));
        alignToClip(u, keys, clip);
        put(double(u.seconds));
        for (const auto& p : u.phones) { put(double(p.start)); put(double(p.duration)); }
        for (const auto& k : keys) put(double(k.time));
        put(double(u.words[0].start));
        put(double(u.words[0].end));
    }
    constexpr uint64_t kDigest = 0x9cefe86d41bb5e7a;
    std::printf("%d of 3000 files are good, digest %#llx\n", good, static_cast<unsigned long long>(digest));
    return digest == kDigest ? 0 : 1;
}

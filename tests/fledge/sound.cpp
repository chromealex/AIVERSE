// Generated sounds and the microphone (engine/audio/fledge/Sound.cpp, SoundWords.cpp, VoiceSound.cpp). The digests are those of the C++ that the Fledge code took
// the place of. They cover what does not call sin, pow or exp, whose last bits belong to the C library of the platform; for the rest
// the loudness is recorded.
#include "engine/audio/Synth.h"
#include "engine/audio/gen/MusicCompose.h"
#include "engine/audio/gen/NoteRender.h"
#include "engine/audio/gen/SoundDescribe.h"
#include "engine/voice/VoiceDsp.h"
#include <cmath>
#include <cstdio>
#include <span>
#include <string>
using namespace nemi::audio;
using namespace nemi::audio::gen;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static float between(float a, float b) { return a + (b - a) * (float(next() >> 40u) / 16777216.f); }

static uint32_t hash = 2166136261u;
template <class T> static void add(const T& list) {
    for (const auto x : list) hash = (hash ^ uint32_t(int32_t(x))) * 16777619u;
    hash = (hash ^ uint32_t(list.size())) * 16777619u;
}

static int failed = 0;
template <class T> static void loudness(const char* what, const T& list, double wanted) {
    double e = 0;
    for (const auto x : list) e += double(x) * double(x);
    e = std::sqrt(e / double(list.size()));
    const bool good = std::fabs(e - wanted) <= wanted * 1e-4;
    std::printf("%s: loudness %.8g%s\n", what, e, good ? "" : " FAILED");
    failed += !good;
}

// Sounds and music of random words: names, words that count, and when each note of each stem sounds.
static void words() {
    const char* list[] = {"ВЗРЫВ", "laser", "campfire", "тяжёлый", "retro", "distant", "metal", "banana", "coin", "gun", "битва", "waltz", "minor", "120", "bpm",
                          "16", "тактов", "ambient", "lofi", "epic", "happy", "sad", "menu", "оркестр", "tense", "calm", "a_b", "Ёж"};
    const char* scales[] = {"", "dorian", "none", "harmonic"};
    const auto put = [](const std::string& t) { add(std::vector<uint8_t>(t.begin(), t.end())); };
    hash = 2166136261u;
    state = 1;
    for (int round = 0; round < 3000; ++round) {
        SoundRequest q;
        for (uint64_t i = next() % 6; i > 0; --i) {
            q.text += list[next() % std::size(list)];
            q.text += next() % 3 ? " " : ", ";
        }
        q.seed = uint32_t(next() >> 32u);
        const auto e = describeEffect(q.text, q.seed, int(next() % 3));
        put(e.archetype);
        for (const auto& w : e.matched) put(w);
        for (const auto& w : e.ignored) put(w);
        for (const auto& l : e.layers) add(std::vector{int(l.wave), l.crush});
        q.bpm = next() % 3 ? 0.f : float(next() % 260);
        q.beatsPerBar = int(next() % 9);
        q.scale = scales[next() % 4];
        q.key = next() % 2 ? "" : "F#";
        const auto p = planMusic(q);
        put(p.summary);
        for (const auto& w : p.matched) put(w);
        const auto m = composeMusic(p, q.seed, 32000);
        for (const auto& s : m.stems) {
            put(s.name);
            for (const auto& n : s.score.notes) add(std::vector{n.start, n.gate, n.instrument, n.seed, s.score.frames});
        }
    }
    for (const auto& name : effectArchetypes()) put(name);
    std::printf("words: digest %08x\n", hash);
    failed += hash != 0x67c76ca6u;
}

int main() {
    for (int round = 0; round < 400; ++round) {
        Score s;
        s.frames = uint32_t(1 + next() % 60000);
        s.sampleRate = int(8000 + next() % 40000);
        s.instruments.resize(1 + next() % 4);
        for (auto& one : s.instruments) one.release = between(-0.1f, 0.5f);
        s.notes.resize(next() % 40);
        for (auto& n : s.notes) {
            n.start = uint32_t(next() % 70000);
            n.gate = next() % 9 ? uint32_t(next() % 9000) : 0xffffff00u;
            n.instrument = uint32_t(next() % s.instruments.size());
            n.freq = between(0.f, 20000.f);
            add(std::vector{phaseIncrement(n.freq, s.sampleRate)});
        }
        add(noteSpans(s));
        const auto blocks = bucketNotes(s);
        add(blocks.offsets);
        add(blocks.notes);
        std::vector<float> samples(next() % 3000 * 2);
        for (float& x : samples) x = next() % 9 ? between(-1.2f, 1.2f) : float(int(next() % 9) - 4) * 0.5f / 32767.f;
        add(toPcm16(foldLoop(samples, uint32_t(1 + next() % 2000)), 0.f));
        const auto pcm = toPcm16(samples, next() % 2 ? between(0.f, 1.f) : 0.f);
        add(pcm);
        const auto file = encodeWav(pcm, 1 + int(next() % 2), s.sampleRate);
        add(std::vector<uint8_t>(file.begin(), file.end()));
    }
    std::vector<SynthLayer> flat(2);  // nothing here needs the C library
    flat[0] = {.freqStart = 300, .freqEnd = 300, .duration = 0.3f, .release = 0, .volume = 0.5f, .wave = Wave::Saw};
    flat[1] = {.freqStart = 4000, .freqEnd = 4000, .duration = 0.2f, .release = 0, .volume = 0.3f, .crush = 6, .delay = 0.15f, .wave = Wave::Noise};
    add(renderSynth(flat, 44100, 7));
    std::printf("sound: digest %08x\n", hash);
    failed += hash != 0xb047ea98u;
    failed += !foldLoop({1.f, 1.f}, 0).empty();

    auto layers = flat;
    layers[0] = {.freqStart = 880, .freqEnd = 220, .duration = 0.3f, .duty = 0.3f, .vibratoRate = 12, .vibratoDepth = 0.03f, .lowpass = 3000, .wave = Wave::Square};
    layers.push_back({.freqStart = 90, .freqEnd = 32, .duration = 0.4f, .release = 0.3f, .wave = Wave::Sine});
    layers.push_back({.freqStart = 500, .freqEnd = 700, .delay = 0.1f, .wave = Wave::Triangle});
    loudness("effect", renderSynth(layers, 44100, 3), 20262.429);

    Score s;
    s.frames = 32000;
    s.instruments.resize(3);
    s.instruments[0].harmonics = 9;
    s.instruments[1] = {.noise = 0.7f, .decay = 0.2f, .sustain = 0, .pitchDrop = 3, .volume = 0.8f};
    s.instruments[2] = {.harmonics = 5, .oddOnly = 1, .rolloff = 1.6f, .vibratoRate = 6, .vibratoDepth = 0.01f};
    for (uint32_t i = 0; i < 12; ++i)
        s.notes.push_back({i * 2500, 3000, i % 3, i + 1, 110.f * float(1 + i % 5), 0.8f, float(int(i % 5) - 2) * 0.4f});
    loudness("notes", renderScore(s), 0.2641305);

    nemi::voice::CaptureChain chain;
    std::vector<float> sent;
    int speech = 0;
    for (int f = 0; f < 200; ++f) {
        std::vector<float> frame(960);
        for (int i = 0; i < 960; ++i) {
            const double t = double(f * 960 + i) / 48000.;
            const bool talks = f > 80 && f % 60 < 35;
            frame[size_t(i)] = between(-0.01f, 0.01f) + (talks ? 0.2f * float(std::sin(t * 1500.) * std::sin(t * 25.)) : 0.f);
        }
        speech += chain.process(frame);
        sent.insert(sent.end(), frame.begin(), frame.end());
    }
    std::printf("microphone: %d of 200 frames with speech, gain %.6g dB\n", speech, double(chain.gainDb()));
    loudness("microphone", sent, 0.07841588);
    failed += speech != 90;
    words();
    return failed ? 1 : 0;
}

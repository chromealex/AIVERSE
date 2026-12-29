// Speech from text (engine/audio/fledge/Speech.cpp) against results of the C++ that the Fledge code took the place of. Letters and sounds are
// compared to the last one; times and samples go through the mathematics of the C library, so they have a tolerance.
#include "engine/audio/speech/Speech.h"
#include <cmath>
#include <cstdio>
#include <iterator>
#include <string>
#include <vector>
using namespace nemi::audio::speech;

static int failed = 0;
static uint32_t hash = 2166136261u;
static void add(const std::string& s) {
    for (const char c : s) hash = (hash ^ uint8_t(c)) * 16777619u;
    hash = (hash ^ 0xFFu) * 16777619u;
}
static void near(const char* what, float got, float want) {
    if (std::abs(got - want) <= 1e-3f * std::abs(want)) return;
    ++failed;
    std::printf("FAIL %s: %.8g, wanted %.8g\n", what, double(got), double(want));
}

static const char* const kLines[] = {
    "Привет! Как дела? Сегодня 21 градус, а завтра *очень* холодно.",
    "Hello, traveler: the queen's bridge is 1042 miles away... Isn't it?",
    "Смотри, [pause 300] это Fledge 6.0 — нов+ый язык! [rate 1.5]Быстро [pitch 0.8]и низко.",
    "It’s a make-believe world; 1000000 roses, 2 boxes, 12 watches. Unhappy? Cheese!",
    "Здравствуйте, учиться нужно много: ёлка, щука, объезд, вокзал, сделать, жизнь, шесть.",
    "[unknown 5] 999999999999 [rate] + ++ '- \xD0\xF0\x9F\x98\x80 конец",
};

static float loudness(const std::vector<float>& pcm) {
    double e = 0;
    for (const float x : pcm) e += double(x) * double(x);
    return pcm.empty() ? 0 : float(std::sqrt(e / double(pcm.size())));
}

constexpr uint32_t kLetters = 0xe0fc80b7u;
struct Row { const char* voice; float seconds, loud, pitch, breath, weight; };
constexpr Row kRows[] = {
    {"male", 6.4439144f, 0.077503458f, 123.54762f, 622, 13.230393f},
    {"female", 6.0650773f, 0.072288059f, 226.14314f, 584, 11.912252f},
    {"child", 4.9761424f, 0.068793111f, 278.72513f, 398.5f, 18.551514f},
    {"elder", 7.9461155f, 0.074462064f, 112.18488f, 784.5f, 18.987886f},
    {"robot", 7.1513681f, 0.069706343f, 104.08475f, 98, 15.786865f},
    {"whisper", 7.8861957f, 0.060964167f, 121.74075f, 0, 22.447727f},
};

static Row heard(size_t i) {
    Voice v;
    if (!voicePreset(kRows[i].voice, v)) ++failed;
    v = varied(v, uint32_t(i + 7));
    const SpeechAudio a = synthesize(kLines[i], v);
    const ControlTrack t = controls(a.utterance, v);
    double pitch = 0, breath = 0, weight = 0;
    for (const float x : t.f0b) pitch += double(x);
    for (const float x : t.noiseMod) breath += double(x);
    for (int k = 0; k < 40; ++k) weight += double(sampleVisemes(a.visemes, .05f * float(k))[2]);
    return {kRows[i].voice, a.utterance.seconds, loudness(a.pcm), float(pitch / double(t.frames())), float(breath), float(weight)};
}

static uint32_t letters() {
    for (const char* line : kLines)
        for (const Lang lang : {Lang::Auto, Lang::Ru, Lang::En}) {
            SpeakOptions o;
            o.lang = lang;
            const Utterance u = plan(line, {}, o);
            for (const Phone& p : u.phones) add(std::string(phonemeName(p.ph)) + (p.stressed ? "'" : "") + (p.soft ? "j" : "") + std::to_string(p.word));
            for (const Word& w : u.words) add(w.text + std::to_string(w.byteBegin) + "-" + std::to_string(w.byteEnd) + (w.lang == Lang::Ru ? "r" : "e"));
            for (const IpaToken& x : ipaTokens(u, line)) add(x.symbol + std::to_string(x.phone));
            add(transcribe(line, lang));
        }
    for (uint64_t n = 0; n < 2000000000000u; n = n * 7 / 3 + 1) add(numberToWords(n, Lang::Ru) + numberToWords(n, Lang::En));
    return hash;
}

int main() {
    if (letters() != kLetters) { ++failed; std::printf("FAIL letters: %08x, wanted %08x\n", hash, kLetters); }
    for (size_t i = 0; i < std::size(kRows); ++i) {
        const Row got = heard(i), &want = kRows[i];
        near("seconds", got.seconds, want.seconds);
        near("loudness", got.loud, want.loud);
        near("pitch", got.pitch, want.pitch);
        near("breath", got.breath, want.breath);
        near("mouth", got.weight, want.weight);
    }
    const std::vector<float> odd{NAN, INFINITY, .5f / 32767, 1.5f / 32767, -2.5f / 32767, -3, 3};
    const std::vector<int16_t> clip{0, 0, 0, 2, -2, -32767, 32767};
    if (toPcm16(odd) != clip) { ++failed; std::puts("FAIL: samples to 16 bits"); }
    if (!plan("", {}).words.empty() || !ipaTokens({}, "").empty() || sampleVisemes({}, 1)[0] != 1) { ++failed; std::puts("FAIL: an empty line"); }
    std::puts(failed != 0 ? "speech: FAILED" : "speech: OK");
    return failed != 0;
}

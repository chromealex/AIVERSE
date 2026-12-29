// The code of engine/audio/speech/Speech.h is Fledge (speech_words.fdg, speech_plan.fdg, speech_ipa.fdg, speech_voice.fdg).
#include "engine/fledge/Call.h"
#include "engine/audio/speech/Speech.h"
#include <algorithm>
#include <cstddef>

namespace nemi::audio::speech {
using namespace nemi::fledge::detail;

namespace {
static_assert(sizeof(Phone) == sizeof(SpeechPhone) && offsetof(Phone, word) == offsetof(SpeechPhone, word) && offsetof(Phone, ph) == offsetof(SpeechPhone, sound) &&
              offsetof(Phone, soft) == offsetof(SpeechPhone, soft));
static_assert(sizeof(VisemeKey) == sizeof(SpeechMouth) && offsetof(VisemeKey, viseme) == offsetof(SpeechMouth, shape));

template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }

SpeechVoice given(const Voice& v) {
    return {v.pitch, v.pitchRange, v.formantScale, v.rate, v.breathiness, v.roughness, v.tilt, v.volume, v.seed, v.whisper, v.robot};
}
Voice taken(const SpeechVoice& v) {
    Voice out;
    out.pitch = v.pitch; out.pitchRange = v.range; out.formantScale = v.formant; out.rate = v.rate; out.breathiness = v.breath; out.roughness = v.rough;
    out.tilt = v.tilt; out.volume = v.volume; out.whisper = v.whisper; out.robot = v.robot; out.seed = v.seed;
    return out;
}
SpeechTable tableOf(const ControlTrack& t) {
    return {int64_t(t.samples), int32_t(t.frames()), t.sampleRate, t.frameSamples, t.harmonics, t.taps, t.seed};
}
const std::vector<std::string>& soundNames() {
    static const std::vector<std::string> names = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_speech_sound_names());
    }();
    return names;
}
} // namespace

const char* phonemeName(Ph p) { return int(p) < kPhonemes ? soundNames()[size_t(p)].c_str() : "?"; }
bool isVowel(Ph p) { return p >= Ph::A && p <= Ph::Aw; }

Viseme phonemeViseme(Ph p) {
    const ThreadMemory memory;
    return Viseme(nemi_fdg_speech_shape(int(p)));
}

std::string numberToWords(uint64_t n, Lang lang) {
    const ThreadMemory memory;
    return text(nemi_fdg_speech_number(int64_t(std::min<uint64_t>(n, INT64_MAX)), lang == Lang::Ru));
}

std::string transcribe(std::string_view word, Lang lang) {
    const ThreadMemory memory;
    return text(nemi_fdg_speech_transcribe(nemi::fledge::detail::given(word), int(lang)));
}

Utterance plan(std::string_view line, const Voice& v, const SpeakOptions& o) {
    Utterance u;
    std::vector<SpeechWord> words(line.size() * 2 + 2);   // a digit is two words at most
    std::vector<uint8_t> letters(line.size() * 32 + 32);
    SpeechMade made{};
    const ThreadMemory memory;
    u.phones = copiedAs<Phone>(nemi_fdg_speech_plan(nemi::fledge::detail::given(line), v.rate, int(o.lang), all(words), all(letters), Items{&made, 1, sizeof made}));
    u.seconds = made.seconds;
    size_t from = 0;
    for (int i = 0; i < made.words; ++i) {
        const SpeechWord& w = words[size_t(i)];
        u.words.push_back({std::string(letters.begin() + ptrdiff_t(from), letters.begin() + w.letters), uint32_t(w.from), uint32_t(w.to), w.start, w.end,
                           w.russian ? Lang::Ru : Lang::En});
        from = size_t(w.letters);
    }
    return u;
}

std::vector<IpaToken> ipaTokens(const Utterance& u, std::string_view line) {
    std::vector<SpeechWord> words;
    for (const Word& w : u.words) words.push_back({w.start, w.end, int32_t(w.byteBegin), int32_t(w.byteEnd), 0, w.lang == Lang::Ru});
    std::vector<int32_t> owner(u.phones.size() * 6 + line.size() + 8);   // a sound is five letters at most, and a space
    const ThreadMemory memory;
    const std::string letters = text(nemi_fdg_speech_ipa(all(u.phones), all(words), nemi::fledge::detail::given(line), all(owner)));
    std::vector<IpaToken> out;
    for (const char c : letters) {
        if ((uint8_t(c) & 0xC0u) != 0x80) out.push_back({{}, owner[out.size()]});
        out.back().symbol += c;
    }
    return out;
}

std::string ipaString(std::span<const IpaToken> tokens) {
    std::string s;
    for (const IpaToken& t : tokens) s += t.symbol;
    return s;
}

bool voicePreset(std::string_view name, Voice& v) {
    if (std::ranges::find(voicePresetNames(), name) == voicePresetNames().end()) return false;
    const ThreadMemory memory;
    v = taken(nemi_fdg_speech_preset(nemi::fledge::detail::given(name), given(v)));
    return true;
}

std::span<const std::string_view> voicePresetNames() {
    static const std::vector<std::string> names = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_speech_presets());
    }();
    static const std::vector<std::string_view> views(names.begin(), names.end());
    return views;
}

Voice varied(const Voice& v, uint32_t characterSeed) {
    const ThreadMemory memory;
    return taken(nemi_fdg_speech_varied(given(v), characterSeed));
}

std::string validate(const Voice& v) {
    const ThreadMemory memory;
    return text(nemi_fdg_speech_wrong(given(v)));
}

ControlTrack controls(const Utterance& u, const Voice& v, const SpeakOptions& o) {
    const ThreadMemory memory;
    const SpeechTable table = nemi_fdg_speech_table(u.seconds, v.seed, o.sampleRate, o.frameSamples, o.maxHarmonics, o.noiseTaps);
    ControlTrack t;
    t.sampleRate = table.rate; t.frameSamples = table.frame; t.harmonics = table.harmonics; t.taps = table.taps; t.seed = table.seed;
    t.samples = size_t(table.samples);
    const auto frames = size_t(table.frames);
    for (auto* row : {&t.phase0, &t.f0a, &t.f0b, &t.noiseMod}) row->assign(frames, 0);
    t.harm.assign(frames * size_t(t.harmonics), 0);
    t.noise.assign(frames * size_t(t.taps), 0);
    nemi_fdg_speech_frames(all(u.phones), given(v), table, all(t.phase0), all(t.f0a), all(t.f0b), all(t.harm), all(t.noise), all(t.noiseMod));
    return t;
}

void render(const ControlTrack& t, std::span<float> out, size_t begin) {
    const ThreadMemory memory;
    nemi_fdg_speech_render(tableOf(t), all(t.phase0), all(t.f0a), all(t.f0b), all(t.harm), all(t.noise), all(t.noiseMod), int64_t(begin), items(out));
}

float renderSample(const ControlTrack& t, size_t i) {
    float out = 0;
    render(t, {&out, 1}, i);
    return out;
}

std::vector<VisemeKey> visemeKeys(const Utterance& u) {
    const ThreadMemory memory;
    return copiedAs<VisemeKey>(nemi_fdg_speech_mouth(all(u.phones), u.seconds));
}

std::array<float, kVisemes> sampleVisemes(std::span<const VisemeKey> keys, float time) {
    std::array<float, kVisemes> w{};
    const ThreadMemory memory;
    nemi_fdg_speech_mouth_at(items(keys), time, items(std::span(w)));
    return w;
}

SpeechAudio synthesize(std::string_view line, const Voice& v, const SpeakOptions& o) {
    SpeechAudio a;
    a.utterance = plan(line, v, o);
    const auto track = controls(a.utterance, v, o);
    a.sampleRate = track.sampleRate;
    a.pcm.resize(track.samples);
    render(track, a.pcm);
    a.visemes = visemeKeys(a.utterance);
    return a;
}

std::vector<int16_t> toPcm16(std::span<const float> pcm) {
    const ThreadMemory memory;
    return copiedAs<int16_t>(nemi_fdg_speech_clip(items(pcm)));
}

} // namespace nemi::audio::speech

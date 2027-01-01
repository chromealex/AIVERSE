#include "SpeechPlayer.h"
#include "../data/Json.h"
#include "engine/fledge/HeldObject.h"
#include "engine/fledge/ReflectBytes.h"

#include <algorithm>
#include <optional>

namespace nemi::audio {
namespace fc = fledge::detail;
namespace {

// The part "speech" of audio.json as engine/fledge/speech_line.fdg read it, part by part in the order of its structs.
struct Reading : fledge::ReflectReader {
    bool flag() { return number<uint8_t>() != 0; }
    SpeechVoiceDef voice() {
        SpeechVoiceDef d;
        d.name = word();
        speech::Voice& v = d.voice;
        for (float* f : {&v.pitch, &v.pitchRange, &v.formantScale, &v.rate, &v.breathiness, &v.roughness, &v.tilt, &v.volume}) number(*f);
        number(v.seed);
        v.whisper = flag();
        v.robot = flag();
        d.lang = speech::Lang(number<int32_t>());
        d.vary = flag();
        for (std::string* s : {&d.sound, &d.baked, &d.neural}) *s = word();
        d.speaker = number<int32_t>();
        d.style = word();
        return d;
    }
};

// A character without a seed has the one of its id.
uint32_t seedOf(const SpeakOrder& o) { return o.seed ? o.seed : uint32_t(o.speaker ^ (o.speaker >> 32)); }

NeuralLineRequest neuralRequest(const SpeechVoiceDef& def, const speech::Voice& v, std::string_view text) {
    return {def.neural, std::string(text), v, def.lang, def.speaker, def.style};
}

std::shared_ptr<const SpeechLine> lineOf(speech::SpeechAudio&& audio, std::string_view text) {
    auto clip = std::make_shared<Clip>();
    clip->pcm = speech::toPcm16(audio.pcm);
    clip->channels = 1;
    clip->sampleRate = audio.sampleRate;
    clip->rms = measureRms(*clip);
    auto ln = std::make_shared<SpeechLine>();
    ln->clip = std::move(clip);
    ln->utterance = std::move(audio.utterance);
    ln->visemes = std::move(audio.visemes);
    ln->text = std::string(text);
    return ln;
}

std::shared_ptr<const SpeechLine> formantLine(const speech::Voice& voice, speech::Lang lang, std::string_view text) {
    speech::SpeakOptions o;
    o.lang = lang;
    o.sampleRate = 22050;
    return lineOf(speech::synthesize(text, voice, o), text);
}

// Things that the desk knows by number, from 1 on.
template <class T> struct Numbered {
    std::vector<std::optional<T>> list;
    std::vector<int64_t> free;
    int64_t add(T x) {
        if (free.empty()) { list.push_back(std::move(x)); return int64_t(list.size()); }
        const int64_t n = free.back();
        free.pop_back();
        list[size_t(n - 1)] = std::move(x);
        return n;
    }
    T& operator[](int64_t n) { return *list[size_t(n - 1)]; }
    void drop(int64_t n) { list[size_t(n - 1)].reset(); free.push_back(n); }
};

} // namespace

struct SpeechPlayer::Desk {
    struct Rendered { uint64_t ticket; LineKey key; std::string text; };
    struct Caption { VoiceId voice; uint64_t speaker; std::string label; };
    SpeechPlayer& player;
    int32_t facts[4] = {};   // CACHED, HITS, MISSES and RENDERING in speech_desk.fdg
    Numbered<SpeakOrder> orders;
    Numbered<std::shared_ptr<const SpeechLine>> lines;
    std::vector<Rendered> tickets; // lines in the making
    Rendered taken(uint64_t ticket) {
        const auto at = std::find_if(tickets.begin(), tickets.end(), [&](const Rendered& r) { return r.ticket == ticket; });
        Rendered out = std::move(*at);
        tickets.erase(at);
        return out;
    }
    std::vector<Caption> captions;
    float fade = 0, x = 0, y = 0, z = 0;
    fledge::HeldObject<fl_fn_DeskOp_long_long__long> object;

    explicit Desk(SpeechPlayer& p) : player(p), object(4096, [&] {
        const auto ask = [](void* self, DeskAsk what, int64_t a, int64_t b) {
            const fc::InMemory outside(nullptr);
            return static_cast<Desk*>(self)->ask(what, a, b);
        };
        return nemi_fdg_speech_desk({ask, this}, 64, facts);
    }) {}

    LineKey keyOf(const SpeakOrder& o) const { return player.lineKey(o.voice, o.text, seedOf(o)); }
    int64_t ask(DeskAsk what, int64_t a, int64_t b);
};

int64_t SpeechPlayer::Desk::ask(DeskAsk what, int64_t a, int64_t b) {
    AudioEngine& engine = player.engine_;
    switch (what) {
    case DeskAsk_KEY: return int64_t(keyOf(orders[a]).key);
    case DeskAsk_RANK: return orders[a].priority;
    case DeskAsk_SLOW: {
        const auto* def = player.voice(orders[a].voice);
        return def && !def->neural.empty() && player.neural_ && !player.warnedNeural_.count(def->name);
    }
    case DeskAsk_SUBMIT: {
        LineKey k = keyOf(orders[a]);
        const uint64_t ticket = player.neural_->submit(neuralRequest(k.def, k.voice, orders[a].text));
        if (!ticket) player.warnNeural(k.def, "refused by the backend");
        else tickets.push_back({ticket, std::move(k), orders[a].text});
        return int64_t(ticket);
    }
    case DeskAsk_DONE: {
        if (!player.neural_) { taken(uint64_t(a)); return -1; }
        speech::SpeechAudio audio;
        std::string err;
        if (!player.neural_->take(uint64_t(a), audio, err)) return 0;
        const Rendered said = taken(uint64_t(a));
        if (err.empty() && !audio.pcm.empty()) return lines.add(lineOf(std::move(audio), said.text));
        player.warnNeural(said.key.def, err.empty() ? "empty audio" : err);
        return lines.add(formantLine(said.key.voice, said.key.def.lang, said.text));
    }
    case DeskAsk_MAKE: return lines.add(player.makeLine(keyOf(orders[a]), orders[a].text));
    case DeskAsk_PLAY: {
        const auto& line = lines[b];
        if (!engine.running() || !line->clip || line->clip->pcm.empty()) return kNoVoice;
        const SoundId sound = engine.find(player.soundOf(player.voice(orders[a].voice)));
        if (sound == kNoSound) return kNoVoice;
        PlayParams p = orders[a].params;
        p.clip = line->clip;
        p.variant = -1;
        return engine.play(sound, p);
    }
    case DeskAsk_PLAYING: return engine.voiceState(VoiceId(a)).playing;
    case DeskAsk_STOP: engine.stop(VoiceId(a), b ? fade : 0.08f); break;
    case DeskAsk_MOVE_VOICE: engine.setVoicePosition(VoiceId(a), x, y, z); break;
    case DeskAsk_MOVE_ORDER: orders[a].params.x = x; orders[a].params.y = y; orders[a].params.z = z; break;
    case DeskAsk_FREE_ORDER: orders.drop(a); break;
    case DeskAsk_FREE_LINE: lines.drop(a); break;
    case DeskAsk_CAPTION: captions.push_back({VoiceId(a), orders[b].speaker, orders[b].label}); break;
    }
    return 0;
}

SpeechPlayer::SpeechPlayer(AudioEngine& engine) : engine_(engine) { desk_ = std::make_unique<Desk>(*this); }
SpeechPlayer::~SpeechPlayer() = default;
size_t SpeechPlayer::cached() const { return size_t(desk_->facts[0]); }
size_t SpeechPlayer::cacheHits() const { return size_t(desk_->facts[1]); }
size_t SpeechPlayer::cacheMisses() const { return size_t(desk_->facts[2]); }
size_t SpeechPlayer::rendering() const { return size_t(desk_->facts[3]); }

std::string bakedLineKey(std::string_view text) {
    const fc::ThreadMemory memory;
    return fc::text(nemi_fdg_speech_line_key(fc::given(text)));
}

void alignToClip(speech::Utterance& u, std::vector<speech::VisemeKey>& keys, const Clip& clip) {
    if (!clip.frames() || clip.sampleRate <= 0) return;
    std::vector<float> times;
    for (const auto& ph : u.phones) { times.push_back(ph.start); times.push_back(ph.start + ph.duration); }
    for (const auto& w : u.words) { times.push_back(w.start); times.push_back(w.end); }
    for (const auto& key : keys) times.push_back(key.time);
    {
        const fc::ThreadMemory memory;
        nemi_fdg_speech_align(fc::items(std::span(clip.pcm)), clip.channels, clip.sampleRate, fc::items(std::span(u.phones)), u.seconds, fc::items(std::span(times)));
    }
    const float* t = times.data();
    for (auto& ph : u.phones) { ph.start = *t++; ph.duration = *t++ - ph.start; }
    for (auto& w : u.words) { w.start = *t++; w.end = *t++; }
    for (auto& key : keys) key.time = *t++;
    u.seconds = clip.seconds();
}

std::shared_ptr<SpeechLine> SpeechPlayer::bakedLine(const SpeechVoiceDef& def, const speech::Voice& v, std::string_view text) {
    if (def.baked.empty() || !reader_) return nullptr;
    std::string bytes, err;
    const std::string path = def.baked + "/" + bakedLineKey(text) + ".wav";
    if (!reader_(path, bytes)) {
        if (warnedBaked_.insert(def.name).second)
            warnings_.push_back("speech voice '" + def.name + "': no baked line " + path + " (synthesized instead; run tools/speech/bake_lines.py)");
        return nullptr;
    }
    auto clip = std::make_shared<Clip>();
    if (!decodeClip(bytes, *clip, err)) { warnings_.push_back("speech: " + path + ": " + err); return nullptr; }
    clip->rms = measureRms(*clip);
    speech::SpeakOptions o;
    o.lang = def.lang;
    auto ln = std::make_shared<SpeechLine>();
    ln->utterance = speech::plan(text, v, o);
    ln->visemes = speech::visemeKeys(ln->utterance);
    alignToClip(ln->utterance, ln->visemes, *clip);
    ln->clip = std::move(clip);
    ln->text = std::string(text);
    ++bakedHits_;
    return ln;
}

std::string parseSpeechVoice(const Json& j, SpeechVoiceDef& out) {
    const std::string text = "{\"voices\":{\"v\":" + j.dump(-1) + "}}";
    const fc::ThreadMemory memory;
    const auto bytes = nemi_fdg_speech_bank(fc::given(text));
    if (bytes.len == 0) return "a number is not a plain decimal or a text is not UTF-8";
    Reading r{{bytes.ptr, size_t(bytes.len)}};
    if (const std::string fault = r.word(); !fault.empty()) return fault.substr(std::string_view("voice 'v': ").size());
    for (size_t n = r.count(); n > 0; --n) r.word();
    r.word();
    r.number<int32_t>();
    if (r.count() == 1) out = r.voice();
    return {};
}

bool SpeechPlayer::load(const Json& bank, std::string* error) {
    clear();
    const Json& s = bank["speech"];
    if (s.isNull()) return true;
    auto fail = [&](const std::string& m) { if (error) *error = "audio: speech: " + m; return false; };
    const std::string text = s.dump(-1);
    const fc::ThreadMemory memory;
    const auto bytes = nemi_fdg_speech_bank(fc::given(text));
    if (bytes.len == 0) return fail("a number is not a plain decimal or a text is not UTF-8");
    Reading r{{bytes.ptr, size_t(bytes.len)}};
    const std::string fault = r.word();
    for (size_t i = 0, n = r.count(); i < n; ++i) warnings_.push_back(r.word());
    sound_ = r.word();
    desk_->object.call(DeskOp_CLEAR, int64_t(r.number<int32_t>()), int64_t(0));
    if (engine_.find(sound_) == kNoSound) warnings_.push_back("speech: unknown sound '" + sound_ + "'");
    for (size_t i = 0, n = r.count(); i < n; ++i) {
        SpeechVoiceDef d = r.voice();
        if (!d.sound.empty() && engine_.find(d.sound) == kNoSound) warnings_.push_back("speech voice '" + d.name + "': unknown sound '" + d.sound + "'");
        defineVoice(std::move(d));
    }
    return fault.empty() || fail(fault);
}

void SpeechPlayer::clear() {
    desk_->object.call(DeskOp_CLEAR, int64_t(64), int64_t(0));
    desk_->tickets.clear();
    voices_.clear();
    sound_ = "speech";
    warnings_.clear();
    warnedBaked_.clear();
    warnedNeural_.clear();
}

bool SpeechPlayer::usesNeural() const {
    return std::any_of(voices_.begin(), voices_.end(), [](const auto& v) { return !v.second.neural.empty(); });
}

void SpeechPlayer::defineVoice(SpeechVoiceDef def) {
    std::string n = def.name;
    voices_[n] = std::move(def);
}
const SpeechVoiceDef* SpeechPlayer::voice(std::string_view name) const {
    auto it = voices_.find(name);
    return it == voices_.end() ? nullptr : &it->second;
}
std::vector<std::string> SpeechPlayer::voiceNames() const {
    std::vector<std::string> out;
    for (auto& [n, unused] : voices_) out.push_back(n);
    return out;
}

SpeechPlayer::LineKey SpeechPlayer::lineKey(std::string_view voiceName, std::string_view text, uint32_t characterSeed) const {
    LineKey k;
    if (const auto* d = voice(voiceName)) k.def = *d;
    const speech::Voice& v = k.def.voice;
    const fc::SmallMemory memory;
    const SpokenKey made = nemi_fdg_speech_spoken({v.pitch, v.pitchRange, v.formantScale, v.rate, v.breathiness, v.roughness, v.tilt, v.volume, v.seed, v.whisper, v.robot}, int(k.def.lang), k.def.vary, characterSeed,
                                                  fc::given(k.def.neural), k.def.speaker, fc::given(k.def.style), fc::given(text));
    k.key = uint64_t(made.key);
    k.voice = v;   // a character changes only these
    k.voice.pitch = made.voice.pitch;
    k.voice.formantScale = made.voice.formant;
    k.voice.rate = made.voice.rate;
    k.voice.seed = made.voice.seed;
    return k;
}

std::shared_ptr<const SpeechLine> SpeechPlayer::makeLine(const LineKey& k, std::string_view text) {
    if (!k.def.neural.empty() && neural_ && !warnedNeural_.count(k.def.name)) {
        speech::SpeechAudio audio;
        std::string err;
        if (neural_->render(neuralRequest(k.def, k.voice, text), audio, err))
            return audio.pcm.empty() ? formantLine(k.voice, k.def.lang, text) : lineOf(std::move(audio), text);
        warnNeural(k.def, err);
    } else if (!k.def.neural.empty() && !neural_) {
        warnNeural(k.def, "no neural backend in this build");
    }
    if (auto baked = bakedLine(k.def, k.voice, text)) return baked;
    return formantLine(k.voice, k.def.lang, text);
}

void SpeechPlayer::warnNeural(const SpeechVoiceDef& def, const std::string& why) {
    if (warnedNeural_.insert(def.name).second)
        warnings_.push_back("speech voice '" + def.name + "': neural voice " + def.neural + ": " + why + " (formant synthesis instead)");
}

namespace {
SpeakOrder orderOf(std::string_view voice, std::string_view text, uint32_t seed) {
    SpeakOrder o;
    o.voice = voice;
    o.text = text;
    o.seed = seed;
    return o;
}
} // namespace

std::shared_ptr<const SpeechLine> SpeechPlayer::line(std::string_view voiceName, std::string_view text, uint32_t characterSeed) {
    const int64_t order = desk_->orders.add(orderOf(voiceName, text, characterSeed));
    const auto out = desk_->lines[desk_->object.call(DeskOp_LINE, order, int64_t(0))];
    desk_->orders.drop(order);
    return out;
}

bool SpeechPlayer::prepare(std::string_view voiceName, std::string_view text, uint32_t characterSeed) {
    if (text.empty()) return true;
    const int64_t order = desk_->orders.add(orderOf(voiceName, text, characterSeed));
    const bool now = desk_->object.call(DeskOp_PREPARE, order, int64_t(0)) != 0;
    desk_->orders.drop(order);
    return now;
}

VoiceId SpeechPlayer::say(std::string_view voiceName, std::string_view text, const PlayParams& p, uint32_t characterSeed) {
    if (text.empty() || !engine_.running() || engine_.find(soundOf(voice(voiceName))) == kNoSound) return kNoVoice;
    SpeakOrder o = orderOf(voiceName, text, characterSeed);
    o.params = p;
    return VoiceId(desk_->object.call(DeskOp_SAY, desk_->orders.add(std::move(o)), int64_t(0)));
}

SpeechState SpeechPlayer::state(VoiceId v) const {
    SpeechState s;
    s.visemes[0] = 1;
    const int64_t said = desk_->object.call(DeskOp_SAID, int64_t(v), int64_t(0));
    if (!said) return s;
    s.line = desk_->lines[said];
    const VoiceState vs = engine_.voiceState(v);
    if ((s.playing = vs.playing)) {
        s.time = vs.time;
        s.visemes = speech::sampleVisemes(s.line->visemes, s.time);
    }
    const auto& words = s.line->utterance.words;
    const auto now = std::find_if(words.begin(), words.end(), [&](const auto& w) { return s.time >= w.start && s.time < w.end; });
    if (now != words.end()) s.word = int(now - words.begin());
    return s;
}

void SpeechPlayer::update() { desk_->object.call(DeskOp_UPDATE, int64_t(0), int64_t(0)); }

VoiceId SpeechPlayer::speak(SpeakOrder o) {
    if (o.text.empty()) return kNoVoice;
    if (o.speaker == 0) return say(o.voice, o.text, o.params, o.seed);
    const uint64_t speaker = o.speaker;
    const DeskOp op = o.interrupt ? DeskOp_URGENT : DeskOp_SPEAK;
    return VoiceId(desk_->object.call(op, desk_->orders.add(std::move(o)), int64_t(speaker)));
}

VoiceId SpeechPlayer::speakerVoice(uint64_t speaker) const { return VoiceId(desk_->object.call(DeskOp_VOICE, int64_t(speaker), int64_t(0))); }
size_t SpeechPlayer::queued(uint64_t speaker) const { return size_t(desk_->object.call(DeskOp_QUEUED, int64_t(speaker), int64_t(0))); }
void SpeechPlayer::moveSpeaker(uint64_t speaker, float x, float y, float z) {
    desk_->x = x; desk_->y = y; desk_->z = z;
    desk_->object.call(DeskOp_MOVE, int64_t(speaker), int64_t(0));
}
void SpeechPlayer::silence(uint64_t speaker, float fade) {
    desk_->fade = fade;
    desk_->object.call(DeskOp_SILENCE, int64_t(speaker), int64_t(0));
}
std::vector<SpeechCaption> SpeechPlayer::captions() const {
    desk_->captions.clear();
    desk_->object.call(DeskOp_CAPTIONS, int64_t(0), int64_t(0));
    std::vector<SpeechCaption> out;
    for (const auto& who : desk_->captions) {
        const SpeechState st = state(who.voice);
        if (!st.line || !st.playing) continue;
        SpeechCaption c;
        c.speaker = who.speaker; c.voice = who.voice; c.label = who.label; c.text = st.line->text;
        c.word = st.word; c.time = st.time; c.seconds = st.line->seconds();
        if (st.word >= 0) { c.wordBegin = st.line->utterance.words[size_t(st.word)].byteBegin; c.wordEnd = st.line->utterance.words[size_t(st.word)].byteEnd; }
        out.push_back(std::move(c));
    }
    return out;
}

} // namespace nemi::audio

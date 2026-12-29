// Main-thread side: bank loading, cooldowns, volumes, the audio device.
#include "MiniaudioConfig.h"
#include "engine/core/HashPrimitives.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <map>
#include "../data/Json.h"
#include "AudioFeed.h"
#include "AudioMixer.h"
#include "Synth.h"
#include "contact/ContactSound.h"
#include "gen/ProceduralSound.h"

namespace nemi::audio {

namespace fc = fledge::detail;

namespace {

template <class List> auto row(List& list) { return fc::items(std::span(list)); }

constexpr const char* kBusNames[] = {"sfx", "ui", "voice", "music", "ambient"};
constexpr int kSynthRate = 44100;

uint32_t nameSeed(const std::string& s) {
    return fnv1a32(s);
}

bool writeWav(const std::string& path, const std::vector<float>& stereo, int rate) {
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    std::vector<int16_t> pcm(stereo.size());
    nemi_fdg_sound_whole(row(stereo), 0, row(pcm));
    const std::string bytes = gen::encodeWav(pcm, 2, rate);
    const bool written = std::fwrite(bytes.data(), 1, bytes.size(), f) == bytes.size();
    return std::fclose(f) == 0 && written;
}

MixDistance distanceRow(const DistanceDef& d) { return {d.minDistance, d.maxDistance, d.rolloff, d.air, d.reverb, int32_t(d.model)}; }

MixEar earRow(const ListenerPose& l) {
    const auto spot = [](const float (&p)[3]) { return SoundSpot{p[0], p[1], p[2]}; };
    return {spot(l.pos), spot(l.forward), spot(l.up), l.hearing};
}

// What engine/fledge/sound_choice.fdg has to know about a sound.
ChoiceSound choiceRow(const SoundDef& d) {
    int32_t g[kMaxSoundGroups] = {-1, -1, -1, -1};
    std::copy_n(d.groups.begin(), std::min(d.groups.size(), std::size(g)), g);
    return {d.cooldown, d.chance, d.pitchMin, d.pitchMax, d.far, int32_t(d.clips.size()), g[0], g[1], g[2], g[3], distanceRow(d.distance), d.loop, d.spatial};
}

// audio.json as engine/fledge/sound_bank.fdg read it, part by part in the order of its structs.
struct Reading : fledge::ReflectReader {
    using ReflectReader::number;
    void word(std::string& to) { to = ReflectReader::word(); }
    float real() { return number<float>(); }
    int32_t whole() { return number<int32_t>(); }
    bool flag() { return number<uint8_t>() != 0; }
    std::vector<std::string> words() {
        std::vector<std::string> list(count());
        for (auto& s : list) word(s);
        return list;
    }
    void distance(DistanceDef& d) {
        for (float* f : {&d.minDistance, &d.maxDistance, &d.rolloff, &d.air, &d.reverb}) number(*f);
        d.model = Rolloff(whole());
    }
    void air(Environment& e) {
        for (float* f : {&e.airCutoff, &e.rear, &e.speedOfSound, &e.reverbSize, &e.reverbDamping, &e.reverbWet, &e.reverbNear, &e.reverbFar, &e.doppler}) number(*f);
        e.reverb = flag();
        e.binaural = flag();
    }
    SoundGroupDef group() {
        SoundGroupDef g;
        word(g.name);
        g.max = whole();
        g.cooldown = real();
        g.steal = Steal(whole());
        g.bus = Bus(whole());
        g.wholeBus = flag();
        return g;
    }
};

enum class Source : int32_t { File, Files, Synth, Made, Contact };

struct SoundRead {
    SoundDef def;
    std::vector<std::string> notes, files;
    Source source;

    explicit SoundRead(Reading& r) {
        r.word(def.name);
        notes = r.words();
        for (float* f : {&def.volume, &def.pitchMin, &def.pitchMax}) r.number(*f);
        def.bus = Bus(r.whole());
        def.maxInstances = r.whole();
        def.steal = Steal(r.whole());
        def.groups.resize(r.count());
        for (int& g : def.groups) g = r.whole();
        r.number(def.cooldown);
        r.number(def.chance);
        def.priority = r.whole();
        r.distance(def.distance);
        def.far = r.whole();
        r.number(def.farFrom);
        r.number(def.duckMusic);
        def.sync = uint8_t(r.whole());
        source = Source(r.whole());
        files = r.words();
        def.loop = r.flag();
        def.spatial = r.flag();
    }
};
} // namespace

float measureRms(const Clip& c) { return nemi_fdg_sound_loudness(row(c.pcm)); }

const char* busName(Bus b) { return size_t(b) < size_t(Bus::Count) ? kBusNames[size_t(b)] : "?"; }

namespace {
constexpr const char* kStealNames[] = {"oldest", "farthest", "quietest", "none"};
}
const char* stealName(Steal s) { return kStealNames[size_t(s)]; }
bool stealFromName(std::string_view name, Steal& out) {
    for (size_t i = 0; i < 4; ++i)
        if (name == kStealNames[i]) { out = Steal(i); return true; }
    return false;
}

bool busFromName(std::string_view name, Bus& out) {
    for (size_t i = 0; i < size_t(Bus::Count); ++i)
        if (name == kBusNames[i]) { out = Bus(i); return true; }
    return false;
}

struct AudioEngine::Impl {
    AudioConfig cfg;
    Mixer mixer;
    std::vector<float> capture;   // audio thread only, written out after the device stops
    std::shared_ptr<PcmFeed> tap;          // outputTap(): created once, never replaced while the device runs
    std::atomic<PcmFeed*> tapOn{nullptr};  // what the audio thread writes to (null = off)
    ma_context ctx{};
    ma_device dev{};
    bool ctxOk = false, devOk = false, running = false, initialized = false;
    std::string devError;

    std::vector<SoundDef> sounds;
    std::map<std::string, SoundId, std::less<>> byName;
    std::map<std::string, std::shared_ptr<const Playlist>, std::less<>> music;
    std::vector<std::string> warnings;
    std::vector<double> lastPlay;
    std::vector<SoundGroupDef> groups;
    std::map<std::string, int, std::less<>> groupByName;
    std::vector<double> lastGroupPlay;
    std::vector<int32_t> lastVariant;
    // the rows of engine/fledge/sound_choice.fdg
    std::vector<ChoiceSound> choices;
    std::vector<float> groupCooldowns;
    std::string currentMusic, pendingMusic;
    float intensity = 0;
    float pendingFade = 0;

    float bankGain[size_t(Bus::Count)] = {1, 1, 1, 1, 1};
    float bankMaster = 1;
    float user[size_t(Bus::Count)] = {1, 1, 1, 1, 1};
    bool busOn[size_t(Bus::Count)] = {true, true, true, true, true};
    float userMaster = 1;
    bool scripted = false;
    float musicGain = 1;
    // voice handles: starts still queued for the mixer (id -> command sequence, start time)
    struct PendingStart { uint64_t seq; float at; };
    std::map<VoiceId, PendingStart> pendingStarts;
    mutable std::vector<VoiceStatus> status;
    bool muted = false, paused = false;
    ListenerPose listener;
    Environment env;
    double time = 0;
    VoiceId nextId = 1;
    uint32_t rng[1] = {0x6C8E9CF5u};

    // Commands reach the mixer only while something renders it; otherwise they would pile up.
    bool mixing() const { return initialized && (devOk ? !paused : !cfg.openDevice); }

    ChoiceSpot spot(float x, float y, float z) const {
        if (!field) return {x, y, z, 0, 0, false};
        const SoundPath way = field->path({x, y, z}, {listener.pos[0], listener.pos[1], listener.pos[2]});
        return {x, y, z, way.distance, way.gain, true};
    }

    void sendGains() {
        if (!mixing()) return;
        MixCmd c;
        c.kind = MixCmd::SetGains;
        for (size_t i = 0; i < size_t(Bus::Count); ++i) c.gains[i] = busOn[i] ? bankGain[i] * user[i] : 0.0f;
        c.master = muted ? 0.0f : bankMaster * userMaster;
        mixer.push(std::move(c));
    }
    void sendGroups() {
        if (!mixing()) return;
        MixCmd c;
        c.kind = MixCmd::SetGroups;
        c.groupDefs = std::make_shared<const std::vector<SoundGroupDef>>(groups);
        mixer.push(std::move(c));
    }
    int headphones = -1;   // user override of env.binaural (-1 = bank)
    void sendEnv() {
        if (!mixing()) return;
        MixCmd c;
        c.kind = MixCmd::SetEnv;
        c.env = env;
        if (headphones >= 0) c.env.binaural = headphones == 1;
        mixer.push(std::move(c));
    }
    std::shared_ptr<const SoundField> field, fieldBefore;   // the old one is freed here, not on the audio thread
    void sendField() {
        if (!mixing()) return;
        MixCmd c;
        c.kind = MixCmd::SetField;
        c.field = field;
        mixer.push(std::move(c));
    }
    void sendListener() {
        if (!mixing()) return;
        MixCmd c;
        c.kind = MixCmd::SetListener;
        c.listener = listener;
        mixer.push(std::move(c));
    }
    void startMusic(const std::string& name, float fade) {
        auto it = music.find(name);
        if (it == music.end() || !mixing()) return;
        MixCmd c;
        c.kind = MixCmd::Music;
        c.playlist = it->second;
        c.fade = fade;
        mixer.push(std::move(c));
    }
};

// Whole stereo periods only (a partial write would swap the channels for the reader); a full ring drops the period.
static void tapWrite(PcmFeed* tap, const float* buf, int frames) {
    const size_t n = size_t(frames) * 2;
    if (tap && tap->capacity() - tap->available() >= n) tap->write(buf, n);
}

static void deviceCallback(ma_device* dev, void* out, const void*, ma_uint32 frames) {
    auto& m = *static_cast<AudioEngine::Impl*>(dev->pUserData);
    float* buf = static_cast<float*>(out);
    m.mixer.render(buf, int(frames));
    tapWrite(m.tapOn.load(std::memory_order_acquire), buf, frames);
    if (!m.cfg.capturePath.empty() && m.capture.size() < size_t(m.mixer.sampleRate()) * 2 * 600) // 10 minutes max
        m.capture.insert(m.capture.end(), buf, buf + size_t(frames) * 2);
}

AudioEngine::AudioEngine() : impl_(std::make_unique<Impl>()) {}
AudioEngine::~AudioEngine() { shutdown(); }

void AudioEngine::init(const AudioConfig& cfg) {
    shutdown();
    Impl& m = *impl_;
    m.cfg = cfg;
    m.devError.clear();
    int rate = cfg.sampleRate > 0 ? cfg.sampleRate : 48000;
    if (cfg.openDevice) {
        ma_context_config cc = ma_context_config_init();
        // iOS: respect the silent switch and let the player's own music keep playing
        cc.coreaudio.sessionCategory = ma_ios_session_category_ambient;
        cc.coreaudio.sessionCategoryOptions = ma_ios_session_category_option_mix_with_others;
        const ma_backend nullBackend[] = {ma_backend_null};
        if (ma_context_init(cfg.nullBackend ? nullBackend : nullptr, cfg.nullBackend ? 1 : 0, &cc, &m.ctx) == MA_SUCCESS) {
            m.ctxOk = true;
            ma_device_config dc = ma_device_config_init(ma_device_type_playback);
            dc.playback.format = ma_format_f32;
            dc.playback.channels = 2;
            dc.sampleRate = ma_uint32(std::max(0, cfg.sampleRate));
            int periodMs = std::max(0, cfg.periodMs);
#if defined(__EMSCRIPTEN__)
            // Web: miniaudio fills a ScriptProcessorNode on the page's main thread. Its default (~33 ms -> 2048 frames,
            // 43 ms at 48 kHz) underruns on every frame or load step longer than that, which on phones is most of the
            // map start and many battle frames: the sound stutters or a buffer repeats. kWebPeriodMs rounds up to
            // 4096 frames (85 ms at 48 kHz) and tolerates such frames at the cost of that much output latency.
            constexpr int kWebPeriodMs = 60;
            if (periodMs == 0) periodMs = kWebPeriodMs;
#endif
            dc.periodSizeInMilliseconds = ma_uint32(periodMs);
            dc.dataCallback = deviceCallback;
            dc.pUserData = &m;
            dc.noClip = MA_TRUE;  // the mixer limits
            if (ma_device_init(&m.ctx, &dc, &m.dev) == MA_SUCCESS) {
                m.devOk = true;
                rate = int(m.dev.sampleRate);
            } else {
                m.devError = "no audio output device";
            }
        } else {
            m.devError = "audio backend unavailable";
        }
    }
    m.mixer.configure(rate, cfg.maxVoices, cfg.reverb);
    m.initialized = true;
    if (m.devOk) {
        if (ma_device_start(&m.dev) == MA_SUCCESS) m.running = true;
        else m.devError = "cannot start audio device";
    }
    if (!m.devError.empty()) std::fprintf(stderr, "audio: %s, running silently\n", m.devError.c_str());
    m.sendGains();
    m.sendListener();
    m.sendEnv();
    m.sendGroups();
}

void AudioEngine::shutdown() {
    Impl& m = *impl_;
    if (m.devOk) ma_device_uninit(&m.dev);   // stops the callback before the mixer goes away
    if (m.ctxOk) ma_context_uninit(&m.ctx);
    if (!m.cfg.capturePath.empty() && !m.capture.empty()) {
        if (writeWav(m.cfg.capturePath, m.capture, m.mixer.sampleRate()))
            std::fprintf(stderr, "audio: captured %.1f s to %s\n", double(m.capture.size() / 2) / m.mixer.sampleRate(), m.cfg.capturePath.c_str());
        m.capture.clear();
    }
    m.devOk = m.ctxOk = m.running = false;
    m.initialized = false;
    m.currentMusic.clear();
}

bool AudioEngine::deviceOpen() const { return impl_->devOk; }
bool AudioEngine::running() const { return impl_->mixing(); }
const std::string& AudioEngine::deviceError() const { return impl_->devError; }
int AudioEngine::sampleRate() const { return impl_->mixer.sampleRate(); }

// ------------------------------------------------------------------ bank

void AudioEngine::clearBank() {
    Impl& m = *impl_;
    m.sounds.clear();
    m.byName.clear();
    m.music.clear();
    m.warnings.clear();
    m.lastPlay.clear();
    m.lastVariant.clear();
    m.groups.clear();
    m.groupByName.clear();
    m.lastGroupPlay.clear();
    m.choices.clear();
    m.groupCooldowns.clear();
    m.sendGroups();
    std::fill(std::begin(m.bankGain), std::end(m.bankGain), 1.0f);
    m.bankMaster = 1;
    m.env = Environment{};
    m.sendGains();
    m.sendEnv();
}

namespace {
// One "music" entry that was read, with its files or its generated layers. Warnings are appended; false with `error`.
bool loadMusicEntry(Reading& r, const Json& j, const FileReader& read, std::shared_ptr<Playlist>& out,
                    std::vector<std::string>& warnings, std::string& error) {
    out = std::make_shared<Playlist>();
    Playlist& pl = *out;
    r.word(pl.name);
    const std::string who = "music '" + pl.name + "'";
    for (auto& note : r.words()) warnings.push_back(std::move(note));
    std::vector<MusicTrack> tracks;
    for (size_t i = 0, n = r.count(); i < n; ++i) {
        MusicTrack t;
        std::string file, note, bytes;
        r.word(file);
        r.word(note);
        for (float* f : {&t.loopStart, &t.loopEnd, &t.intensity}) r.number(*f);
        if (!note.empty()) warnings.push_back(std::move(note));
        if (file.empty() || !read || !read(file, bytes)) { warnings.push_back(who + ": file not found '" + file + "'"); continue; }
        t.bytes = std::make_shared<const std::string>(std::move(bytes));
        tracks.push_back(std::move(t));
    }
    r.number(pl.volume);
    r.number(pl.bpm);
    pl.beatsPerBar = r.whole();
    r.number(pl.offset);
    pl.transition = Quantize(r.whole());
    r.number(pl.layerLoopStart);
    r.number(pl.layerLoopEnd);
    pl.shuffle = r.flag();
    pl.loop = r.flag();
    (r.flag() ? pl.layers : pl.tracks) = std::move(tracks);
    if (!r.flag()) return true;
    // sound generation: adaptive stems with their beat grid (gen/ProceduralSound.h)
    std::string why;
    const gen::SoundResult res = gen::generateForBank(j["generate"], gen::SoundKind::Music, pl.name, why);
    if (!res.ok) { error = who + ": " + why; return false; }
    for (const auto& st : res.stems) {
        MusicTrack t;
        t.intensity = st.intensity;
        t.bytes = std::make_shared<const std::string>(gen::encodeWav(st.clip->pcm, st.clip->channels, st.clip->sampleRate));
        pl.layers.push_back(std::move(t));
    }
    if (!j.has("bpm")) pl.bpm = res.bpm;
    if (!j.has("beatsPerBar")) pl.beatsPerBar = res.beatsPerBar;
    if (!j.has("transition")) pl.transition = Quantize::Bar;
    pl.layerLoopStart = 0;
    pl.layerLoopEnd = res.loopSeconds;
    return true;
}
} // namespace

bool AudioEngine::loadBank(const Json& bank, const FileReader& read, std::string* error) {
    auto fail = [&](const std::string& msg) { if (error) *error = "audio: " + msg; return false; };
    std::vector<uint8_t> bytes;
    {
        const std::string text = bank.dump(-1);
        const fc::ThreadMemory memory;
        const auto got = nemi_fdg_sound_bank(fc::given(text));
        bytes.assign(got.ptr, got.ptr + got.len);
    }
    if (bytes.empty()) return fail("a number is not a plain decimal or a text is not UTF-8");
    Reading r{{bytes.data(), bytes.size()}};
    const std::string fault = r.ReflectReader::word();
    std::vector<std::string> warnings = r.words();
    float gains[size_t(Bus::Count)] = {1, 1, 1, 1, 1}, master = 1;
    if (r.count() == std::size(gains)) for (float& g : gains) r.number(g);
    r.number(master);
    Environment env;
    r.air(env);
    r.distance(env.defaults);
    std::vector<SoundGroupDef> groups(r.count());
    for (auto& g : groups) g = r.group();

    std::map<std::string, std::shared_ptr<const Clip>> cache; // a file used by several sounds decodes once
    auto loadClip = [&](const std::string& who, const std::string& path) -> std::shared_ptr<const Clip> {
        if (auto it = cache.find(path); it != cache.end()) return it->second;
        std::string file, why;
        std::shared_ptr<const Clip> res;
        if (!read || !read(path, file)) warnings.push_back(who + ": file not found '" + path + "'");
        else {
            auto clip = std::make_shared<Clip>();
            if (decodeClip(file, *clip, why)) { clip->rms = measureRms(*clip); res = clip; }
            else warnings.push_back(who + ": cannot decode '" + path + "': " + why);
        }
        cache[path] = res;
        return res;
    };

    std::vector<SoundDef> sounds(r.count());
    std::map<std::string, SoundId, std::less<>> byName;
    const Json& sources = bank["sounds"];
    for (size_t i = 0; i < sounds.size(); ++i) {
        SoundRead one(r);
        SoundDef& d = one.def;
        const std::string who = "sound '" + d.name + "'";
        for (auto& note : one.notes) warnings.push_back(std::move(note));
        const Json& j = sources[d.name];
        std::string why;
        if (one.source == Source::Made) {   // sound generation (gen/ProceduralSound.h): takes are the variations
            const gen::SoundKind kind = d.bus == Bus::Ambient || d.loop ? gen::SoundKind::Ambient : gen::SoundKind::Effect;
            const gen::SoundResult res = gen::generateForBank(j["generate"], kind, d.name, why);
            if (!res.ok) return fail(who + ": " + why);
            for (const auto& st : res.stems) d.clips.push_back(st.clip);
        } else if (one.source == Source::Contact) {   // two bodies that hit or rub (contact/ContactSound.h): one variation per speed
            try {
                for (const auto& sound : contact::contactFromJson(j["contact"], "contact", kSynthRate)) {
                    float loud = 1;
                    d.clips.push_back(contact::toClip(sound, &loud));
                }
            } catch (const std::exception& e) { return fail(who + ": " + e.what()); }
        } else if (one.source == Source::Synth) {
            std::vector<SynthLayer> layers;
            if (!parseSynth(j["synth"], layers, why)) return fail(who + ": " + why);
            auto clip = std::make_shared<Clip>();
            clip->channels = 1;
            clip->sampleRate = kSynthRate;
            clip->pcm = renderSynth(layers, kSynthRate, nameSeed(d.name));
            clip->rms = measureRms(*clip);
            d.clips.push_back(clip);
        } else for (const auto& file : one.files) if (auto c = loadClip(who, file)) d.clips.push_back(c);
        byName[d.name] = SoundId(i);
        sounds[i] = std::move(d);
    }
    for (auto& link : r.words()) warnings.push_back(std::move(link));

    std::map<std::string, std::shared_ptr<const Playlist>, std::less<>> music;
    for (size_t i = 0, n = r.count(); i < n; ++i) {
        std::shared_ptr<Playlist> pl;
        std::string why;
        Reading name = r;   // the entry begins with it
        if (!loadMusicEntry(r, bank["music"][name.ReflectReader::word()], read, pl, warnings, why)) return fail(why);
        music[pl->name] = pl;
    }
    if (!fault.empty()) return fail(fault);

    Impl& m = *impl_;
    m.scripted = r.flag();
    m.sounds = std::move(sounds);
    m.byName = std::move(byName);
    m.music = std::move(music);
    m.warnings = std::move(warnings);
    m.lastPlay.assign(m.sounds.size(), -1e9);
    m.groups = std::move(groups);
    m.groupByName.clear();
    m.groupCooldowns.clear();
    for (size_t i = 0; i < m.groups.size(); ++i) {
        m.groupByName[m.groups[i].name] = int(i);
        m.groupCooldowns.push_back(m.groups[i].cooldown);
    }
    m.choices.clear();
    for (const auto& d : m.sounds) m.choices.push_back(choiceRow(d));
    m.lastGroupPlay.assign(m.groups.size(), -1e9);
    m.sendGroups();
    m.lastVariant.assign(m.sounds.size(), -1);
    std::copy(std::begin(gains), std::end(gains), std::begin(m.bankGain));
    m.bankMaster = master;
    m.env = env;
    m.sendGains();
    m.sendEnv();
    for (auto& w : m.warnings) std::fprintf(stderr, "audio: %s\n", w.c_str());
    return true;
}

SoundId AudioEngine::find(std::string_view name) const {
    auto it = impl_->byName.find(name);
    return it == impl_->byName.end() ? kNoSound : it->second;
}

const SoundDef* AudioEngine::sound(SoundId id) const {
    return id >= 0 && size_t(id) < impl_->sounds.size() ? &impl_->sounds[size_t(id)] : nullptr;
}

size_t AudioEngine::soundCount() const { return impl_->sounds.size(); }

bool AudioEngine::replaceSoundClips(SoundId id, ClipList clips, ClipList* previous) {
    if (id < 0 || size_t(id) >= impl_->sounds.size() || clips.empty()) return false;
    for (const auto& c : clips) if (!c || c->pcm.empty() || c->channels < 1 || c->channels > 2 || c->sampleRate <= 0) return false;
    auto& d = impl_->sounds[size_t(id)];
    if (previous) *previous = d.clips;
    d.clips = std::move(clips);
    impl_->choices[size_t(id)] = choiceRow(d);
    if (size_t(id) < impl_->lastVariant.size()) impl_->lastVariant[size_t(id)] = -1;
    return true;
}
int AudioEngine::findGroup(std::string_view name) const {
    auto it = impl_->groupByName.find(name);
    return it == impl_->groupByName.end() ? -1 : it->second;
}
const SoundGroupDef* AudioEngine::group(int i) const { return i >= 0 && size_t(i) < impl_->groups.size() ? &impl_->groups[size_t(i)] : nullptr; }
size_t AudioEngine::groupCount() const { return impl_->groups.size(); }
const std::vector<std::string>& AudioEngine::warnings() const { return impl_->warnings; }
bool AudioEngine::hasMusic(std::string_view name) const { return impl_->music.count(name) > 0; }

// ------------------------------------------------------------------ playback

VoiceId AudioEngine::playClip(std::shared_ptr<const Clip> clip, const PlayParams& p, Bus bus, const DistanceDef& distance) {
    Impl& m = *impl_;
    if (!clip || clip->frames() == 0 || !m.mixing()) return kNoVoice;
    const VoiceId vid = m.nextId++;
    if (m.nextId == kNoVoice) m.nextId = 1;
    MixCmd c;
    c.kind = MixCmd::Play;
    c.id = vid;
    c.sound = kNoSound;
    c.clip = std::move(clip);
    c.volume = p.volume;
    c.soundVolume = 1.0f;
    c.pan = p.pan;
    c.startAt = std::max(0.0f, p.startAt);
    c.pitch = p.pitch;
    c.bus = bus;
    c.loop = p.loop > 0;
    c.spatial = p.positional;
    c.x = p.x; c.y = p.y; c.z = p.z;
    c.distance = distance;
    c.pairDistance = distance;
    c.steal = Steal::None;
    c.priority = 100;   // never stolen by effects
    const uint64_t seq = m.mixer.push(std::move(c));
    m.pendingStarts[vid] = {seq, std::max(0.0f, p.startAt)};
    return vid;
}

VoiceId AudioEngine::play(SoundId id, const PlayParams& p) {
    Impl& m = *impl_;
    const SoundDef* d = sound(id);
    const bool own = p.clip && !p.clip->pcm.empty() && p.clip->channels >= 1 && p.clip->channels <= 2 && p.clip->sampleRate > 0;
    if (!d || (d->clips.empty() && !own) || !m.mixing()) return kNoVoice;
    const bool placed = d->spatial && p.positional;
    // the way around the walls takes longer than everything else here
    if (placed && m.field && !nemi_fdg_sound_ready(row(m.choices), row(m.groupCooldowns), row(m.lastPlay), row(m.lastGroupPlay), id, m.time)) return kNoVoice;
    const ChoiceAsk ask{m.time, placed ? m.spot(p.x, p.y, p.z) : ChoiceSpot{}, m.env.speedOfSound, p.pitch, id, std::max(-1, p.variant), m.mixer.sampleRate(), p.positional, own};
    const ChoiceMade made = nemi_fdg_sound_choose(row(m.choices), row(m.groupCooldowns), row(m.lastPlay), row(m.lastGroupPlay), row(m.lastVariant), row(m.rng), earRow(m.listener), ask);
    if (!made.plays) return kNoVoice;
    const VoiceId vid = m.nextId++;
    if (m.nextId == kNoVoice) m.nextId = 1;

    auto pushVoice = [&](SoundId sid, MixCmd::Role role, int variant, float pitch) {
        const SoundDef& s = *sound(sid);
        MixCmd c;
        c.kind = MixCmd::Play;
        c.id = vid;   // both halves of a near/far pair answer to the same voice id
        c.sound = sid;
        c.clip = own && sid == id ? p.clip : s.clips[size_t(variant)];
        c.volume = s.volume * p.volume;
        c.soundVolume = s.volume;
        c.pan = p.pan;
        c.startAt = std::max(0.0f, p.startAt);
        c.pitch = pitch;
        c.bus = s.bus;
        c.priority = role == MixCmd::Far ? d->priority : s.priority;
        c.maxInstances = s.maxInstances;
        c.steal = s.steal;
        for (size_t gi = 0; gi < s.groups.size() && gi < size_t(kMaxSoundGroups); ++gi) c.groups[gi] = int8_t(s.groups[gi]);
        c.loop = p.loop < 0 ? s.loop : p.loop != 0;
        c.spatial = made.spatial;
        c.x = p.x; c.y = p.y; c.z = p.z;
        c.distance = s.distance;
        c.role = role;
        c.pairDistance = d->distance;
        c.pairFrom = d->farFrom;
        c.delayFrames = uint32_t(made.delay);   // speed of sound: far explosions arrive late
        c.duck = s.duckMusic;
        c.sync = Quantize(s.sync);
        const uint64_t seq = m.mixer.push(std::move(c));
        if (role != MixCmd::Far) m.pendingStarts[vid] = {seq, std::max(0.0f, p.startAt)};
    };
    pushVoice(id, made.paired ? MixCmd::Near : MixCmd::Single, made.variant, made.pitch);
    if (made.far_variant >= 0) pushVoice(d->far, MixCmd::Far, made.far_variant, made.far_pitch);
    return vid;
}

VoiceId AudioEngine::playFeed(std::shared_ptr<PcmFeed> feed, Bus bus, const PlayParams& p, const DistanceDef* distance,
                              int priority, float duckMusic) {
    Impl& m = *impl_;
    if (!feed || !m.mixing()) return kNoVoice;
    const VoiceId vid = m.nextId++;
    if (m.nextId == kNoVoice) m.nextId = 1;
    MixCmd c;
    c.kind = MixCmd::Play;
    c.id = vid;
    c.feed = std::move(feed);
    c.volume = p.volume;
    c.pan = p.pan;
    c.bus = bus;
    c.priority = priority;
    c.spatial = p.positional;
    c.x = p.x; c.y = p.y; c.z = p.z;
    c.distance = distance ? *distance : m.env.defaults;
    c.duck = duckMusic;
    c.fade = 0.01f;
    m.mixer.push(std::move(c));
    return vid;
}

void AudioEngine::stop(VoiceId v, float fade) {
    if (v == kNoVoice || !impl_->mixing()) return;
    MixCmd c;
    c.kind = MixCmd::Stop;
    c.id = v;
    c.fade = fade;
    impl_->mixer.push(std::move(c));
}

void AudioEngine::stopAll(float fade, uint32_t busMask) {
    if (!impl_->mixing()) return;
    MixCmd c;
    c.kind = MixCmd::StopAll;
    c.fade = fade;
    c.busMask = busMask;
    impl_->mixer.push(std::move(c));
}

void AudioEngine::setVoice(VoiceId v, const VoiceParams& p) {
    if (v == kNoVoice || !impl_->mixing()) return;
    MixCmd c;
    c.kind = MixCmd::SetVoice;
    c.id = v;
    if (std::isfinite(p.volume)) { c.setMask |= 1; c.volume = p.volume; }
    if (std::isfinite(p.pan)) { c.setMask |= 2; c.pan = p.pan; }
    if (std::isfinite(p.pitch) && p.pitch > 0) { c.setMask |= 4; c.pitch = p.pitch; }
    if (c.setMask) impl_->mixer.push(std::move(c));
}

void AudioEngine::pauseVoice(VoiceId v, bool paused) {
    if (v == kNoVoice || !impl_->mixing()) return;
    MixCmd c;
    c.kind = MixCmd::PauseVoice;
    c.id = v;
    c.paused = paused;
    impl_->mixer.push(std::move(c));
}

void AudioEngine::seekVoice(VoiceId v, float seconds) {
    if (v == kNoVoice || !impl_->mixing() || !std::isfinite(seconds)) return;
    MixCmd c;
    c.kind = MixCmd::SeekVoice;
    c.id = v;
    c.startAt = std::max(0.0f, seconds);
    impl_->mixer.push(std::move(c));
}

VoiceState AudioEngine::voiceState(VoiceId v) const {
    const Impl& m = *impl_;
    VoiceState st;
    if (v == kNoVoice || !m.initialized) return st;
    uint64_t applied = 0;
    m.mixer.status(m.status, applied);
    for (auto& s : m.status) if (s.id == v) { st.playing = true; st.paused = s.paused; st.time = s.time; return st; }
    auto it = m.pendingStarts.find(v);
    if (it != m.pendingStarts.end() && it->second.seq > applied) { st.playing = true; st.time = it->second.at; }
    return st;
}

float AudioEngine::clipSeconds(SoundId id, int variant) const {
    const SoundDef* d = sound(id);
    if (!d || variant < 0 || size_t(variant) >= d->clips.size() || !d->clips[size_t(variant)]) return 0;
    return d->clips[size_t(variant)]->seconds();
}

bool AudioEngine::scripted() const { return impl_->scripted; }

void AudioEngine::setVoicePosition(VoiceId v, float x, float y, float z) {
    if (v == kNoVoice || !impl_->mixing()) return;
    MixCmd c;
    c.kind = MixCmd::SetPos;
    c.id = v;
    c.x = x; c.y = y; c.z = z;
    impl_->mixer.push(std::move(c));
}

void AudioEngine::setListener(const ListenerPose& pose) {
    ListenerPose& l = impl_->listener;
    if (std::equal(pose.pos, pose.pos + 3, l.pos) && std::equal(pose.forward, pose.forward + 3, l.forward) &&
        std::equal(pose.up, pose.up + 3, l.up) && pose.hearing == l.hearing) return;
    l = pose;
    impl_->sendListener();
}

void AudioEngine::setListener(float x, float z, float yaw, float radius) {
    ListenerPose pose;
    pose.pos[0] = x; pose.pos[1] = 0; pose.pos[2] = z;
    pose.forward[0] = -std::sin(yaw); pose.forward[1] = 0; pose.forward[2] = -std::cos(yaw);
    pose.hearing = radius / std::max(0.01f, impl_->env.defaults.minDistance);
    setListener(pose);
}

void AudioEngine::setSoundField(std::shared_ptr<const SoundField> field) {
    Impl& m = *impl_;
    if (field == m.field) return;
    m.fieldBefore = std::move(m.field);
    m.field = std::move(field);
    m.sendField();
}
const std::shared_ptr<const SoundField>& AudioEngine::soundField() const { return impl_->field; }

const ListenerPose& AudioEngine::listener() const { return impl_->listener; }
const Environment& AudioEngine::environment() const { return impl_->env; }

float AudioEngine::audibility(SoundId id, float x, float y, float z) const {
    const Impl& m = *impl_;
    return nemi_fdg_sound_audible(row(m.choices), earRow(m.listener), distanceRow(m.env.defaults), id, m.spot(x, y, z));
}

// ------------------------------------------------------------------ music

AudioEngine::MusicHandle AudioEngine::buildMusic(std::string_view name, const Json& def, const FileReader& read, std::string* error) const {
    std::vector<uint8_t> bytes;
    {
        const std::string text = def.dump(-1);
        const fc::ThreadMemory memory;
        const auto got = nemi_fdg_sound_bank_music(fc::given(name), fc::given(text));
        bytes.assign(got.ptr, got.ptr + got.len);
    }
    Reading r{{bytes.data(), bytes.size()}};
    std::shared_ptr<Playlist> pl;
    std::vector<std::string> warnings;
    std::string why = bytes.empty() ? "a number is not a plain decimal or a text is not UTF-8" : r.ReflectReader::word();
    if (!why.empty() || !loadMusicEntry(r, def, read, pl, warnings, why)) { if (error) *error = "audio: " + why; return nullptr; }
    if (pl->tracks.empty() && pl->layers.empty()) { if (error) *error = "audio: music '" + std::string(name) + "' has nothing to play"; return nullptr; }
    if (error && !warnings.empty()) *error = warnings.front();
    return pl;
}

AudioEngine::MusicHandle AudioEngine::musicPlaylist(std::string_view name) const {
    auto it = impl_->music.find(name);
    return it == impl_->music.end() ? nullptr : it->second;
}

bool AudioEngine::replaceMusic(std::string_view name, MusicHandle playlist, float fade) {
    Impl& m = *impl_;
    auto it = m.music.find(name);
    if (it == m.music.end() || !playlist || playlist->name != name) return false;
    it->second = std::move(playlist);
    if (m.currentMusic == name) {
        if (m.mixing()) m.startMusic(m.currentMusic, fade);
        else { m.pendingMusic = m.currentMusic; m.pendingFade = fade; }
    }
    return true;
}

bool AudioEngine::playMusic(std::string_view name, float fade) {
    Impl& m = *impl_;
    auto it = m.music.find(name);
    if (it == m.music.end()) return false;
    if (m.currentMusic == name) return true;
    m.currentMusic = std::string(name);
    if (m.mixing()) m.startMusic(m.currentMusic, fade);
    else { m.pendingMusic = m.currentMusic; m.pendingFade = fade; }
    return true;
}

void AudioEngine::stopMusic(float fade) {
    Impl& m = *impl_;
    m.currentMusic.clear();
    m.pendingMusic.clear();
    if (!m.mixing()) return;
    MixCmd c;
    c.kind = MixCmd::StopMusic;
    c.fade = fade;
    m.mixer.push(std::move(c));
}

const std::string& AudioEngine::currentMusic() const { return impl_->currentMusic; }

bool AudioEngine::musicHasLayers(std::string_view name) const {
    auto it = impl_->music.find(name);
    return it != impl_->music.end() && !it->second->layers.empty();
}

void AudioEngine::setMusicIntensity(float v) {
    Impl& m = *impl_;
    m.intensity = std::clamp(v, 0.0f, 1.0f);
    if (!m.mixing()) return;
    MixCmd c;
    c.kind = MixCmd::SetIntensity;
    c.intensity = m.intensity;
    m.mixer.push(std::move(c));
}

float AudioEngine::musicIntensity() const { return impl_->intensity; }

void AudioEngine::setMusicGain(float v) {
    Impl& m = *impl_;
    v = std::isfinite(v) ? std::clamp(v, 0.0f, 4.0f) : 1.0f;
    if (v == m.musicGain) return;
    m.musicGain = v;
    if (!m.mixing()) return;
    MixCmd c;
    c.kind = MixCmd::MusicGain;
    c.volume = v;
    m.mixer.push(std::move(c));
}
float AudioEngine::musicGain() const { return impl_->musicGain; }

// ------------------------------------------------------------------ volumes, pause

void AudioEngine::setMasterVolume(float v) { impl_->userMaster = std::clamp(v, 0.0f, 1.0f); impl_->sendGains(); }
float AudioEngine::masterVolume() const { return impl_->userMaster; }
void AudioEngine::setVolume(Bus b, float v) {
    if (size_t(b) >= size_t(Bus::Count)) return;
    impl_->user[size_t(b)] = std::clamp(v, 0.0f, 1.0f);
    impl_->sendGains();
}
float AudioEngine::volume(Bus b) const { return size_t(b) < size_t(Bus::Count) ? impl_->user[size_t(b)] : 0.0f; }
void AudioEngine::setBusEnabled(Bus b, bool on) {
    if (size_t(b) >= size_t(Bus::Count)) return;
    impl_->busOn[size_t(b)] = on;
    impl_->sendGains();
}
bool AudioEngine::busEnabled(Bus b) const { return size_t(b) < size_t(Bus::Count) && impl_->busOn[size_t(b)]; }
void AudioEngine::setMuted(bool on) { impl_->muted = on; impl_->sendGains(); }
bool AudioEngine::muted() const { return impl_->muted; }
bool AudioEngine::paused() const { return impl_->paused; }

void AudioEngine::setPaused(bool p) {
    Impl& m = *impl_;
    if (m.paused == p) return;
    m.paused = p;
    if (!m.devOk) return;
    if (p) {
        if (m.running) ma_device_stop(&m.dev);
        m.running = false;
    } else {
        m.running = ma_device_start(&m.dev) == MA_SUCCESS;
        // state changed while nothing was mixing: resend it
        m.sendGains();
        m.sendListener();
        m.sendEnv();
        m.sendGroups();
        if (!m.pendingMusic.empty()) { m.startMusic(m.pendingMusic, m.pendingFade); m.pendingMusic.clear(); }
        setMusicIntensity(m.intensity);
        const float g = m.musicGain;
        m.musicGain = -1;
        setMusicGain(g);
    }
}

void AudioEngine::setHeadphones(int mode) {
    impl_->headphones = mode < 0 ? -1 : mode > 0 ? 1 : 0;
    impl_->sendEnv();
}

int AudioEngine::headphones() const { return impl_->headphones; }

std::string AudioEngine::saveSettings() const {
    const Impl& m = *impl_;
    uint8_t silent[size_t(Bus::Count)];
    for (size_t i = 0; i < std::size(silent); ++i) silent[i] = !m.busOn[i];
    const fc::ThreadMemory memory;
    return fc::text(nemi_fdg_sound_settings({m.userMaster, m.headphones, m.muted}, row(m.user), row(silent)));
}

void AudioEngine::loadSettings(const std::string& text) {
    Impl& m = *impl_;
    uint8_t silent[size_t(Bus::Count)];
    for (size_t i = 0; i < std::size(silent); ++i) silent[i] = !m.busOn[i];
    ChoiceMix mix[1] = {{m.userMaster, m.headphones, m.muted}};
    {
        const fc::ThreadMemory memory;
        nemi_fdg_sound_settings_read(fc::given(text), row(mix), row(m.user), row(silent));
    }
    for (size_t i = 0; i < std::size(silent); ++i) m.busOn[i] = silent[i] == 0;
    m.userMaster = mix[0].master;
    m.headphones = mix[0].headphones;
    m.muted = mix[0].muted;
    m.sendGains();
    m.sendEnv();
}

void AudioEngine::update(double dt) {
    Impl& m = *impl_;
    m.time += std::max(0.0, dt);
    if (!m.pendingMusic.empty() && m.mixing()) { m.startMusic(m.pendingMusic, m.pendingFade); m.pendingMusic.clear(); }
    if (!m.pendingStarts.empty()) { // starts the mixer has applied are reported by its status
        uint64_t applied = 0;
        m.mixer.status(m.status, applied);
        for (auto it = m.pendingStarts.begin(); it != m.pendingStarts.end();)
            it = it->second.seq <= applied || m.pendingStarts.size() > 4096 ? m.pendingStarts.erase(it) : std::next(it);
    }
}

void AudioEngine::render(float* out, int frames) {
    if (impl_->devOk || frames <= 0) return;
    impl_->mixer.render(out, frames);
    tapWrite(impl_->tapOn.load(std::memory_order_acquire), out, frames);
}

std::shared_ptr<PcmFeed> AudioEngine::outputTap() {
    if (!impl_->tap) {
        const int rate = impl_->mixer.sampleRate() > 0 ? impl_->mixer.sampleRate() : 48000;
        impl_->tap = std::make_shared<PcmFeed>(rate, size_t(rate) * 2);
    }
    return impl_->tap;
}
void AudioEngine::setOutputTapEnabled(bool on) {
    PcmFeed* f = on ? outputTap().get() : nullptr;
    impl_->tapOn.store(f, std::memory_order_release);
}
bool AudioEngine::outputTapEnabled() const { return impl_->tapOn.load(std::memory_order_acquire) != nullptr; }

int AudioEngine::activeVoices() const { return impl_->mixer.activeVoices(); }

} // namespace nemi::audio

#include "AudioMixer.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace nemi::audio {
namespace fc = fledge::detail;

namespace {
constexpr int kBlock = 256;             // frames mixed at once
constexpr int kExtraSlots = 16;         // room for voices that fade out after they lost their place

MixDistance distanceRow(const DistanceDef& d) { return {d.minDistance, d.maxDistance, d.rolloff, d.air, d.reverb, int32_t(d.model)}; }
SoundSpot spot(const float (&p)[3]) { return {p[0], p[1], p[2]}; }
MixEar earRow(const ListenerPose& l) { return {spot(l.pos), spot(l.forward), spot(l.up), l.hearing}; }
MixAir airRow(const Environment& e) {
    return {e.airCutoff, e.rear, e.speedOfSound, e.reverbSize, e.reverbDamping, e.reverbWet, e.reverbNear, e.reverbFar, e.doppler, e.reverb, e.binaural};
}
template <class T> fc::Items list(const std::vector<T>& v) { return fc::items(std::span<const T>(v)); }
template <class T> fc::Items one(T& v) { return fc::items(std::span<T>(&v, 1)); }
fc::Items some(float* p, size_t n) { return fc::items(std::span<float>(p, n)); }
} // namespace

float distanceGain(const DistanceDef& d, float distance, float hearing) { return nemi_fdg_mix_gain(distanceRow(d), distance, hearing); }
float farWeight(float t, float from) { return nemi_fdg_mix_far(t, from); }
Spatial spatialize(const ListenerPose& l, const Environment& env, const DistanceDef& d, float x, float y, float z) {
    const MixPlaced p = nemi_fdg_mix_place(earRow(l), airRow(env), distanceRow(d), {x, y, z});
    return {p.gain, p.pan, p.t, p.cutoff, p.send, p.distance, p.late, p.left, p.right};
}

struct Mixer::Rows {
    struct Source { std::shared_ptr<const Clip> clip; std::shared_ptr<PcmFeed> feed; };
    struct Stream {
        std::shared_ptr<const Playlist> list;
        std::vector<int32_t> order;
        std::vector<MixTrack> tracks;                       // of the playlist, its layers after them
        std::vector<std::unique_ptr<StreamDecoder>> decoders;   // of the track that plays, one for each row of layers
        std::vector<MixLayer> layers;
        std::vector<float> decoded;
    };
    MixState state{};
    float gains[size_t(Bus::Count)] = {1, 1, 1, 1, 1};
    std::vector<MixVoice> voices;
    std::vector<Source> sources;                            // of the voices
    std::vector<MixGroup> groups;
    MixMusic music[2]{};
    Stream streams[2];
    std::unique_ptr<MixCmd> waiting;                        // a playlist that waits for the beat
    std::shared_ptr<const SoundField> field;
    float feedback = .84f, damping = .2f;
    MixEcho lines[12]{};
    std::vector<float> echoes, send = std::vector<float>(size_t(kBlock)), track = std::vector<float>(size_t(kBlock) * 2);

    fc::Items musicRows() { return fc::items(std::span<MixMusic>(music)); }
    fc::Items gainRows() { return fc::items(std::span<float>(gains)); }
};

Mixer::Mixer() : rows_(std::make_unique<Rows>()) {}
Mixer::~Mixer() = default;

void Mixer::configure(int sampleRate, int maxVoices, bool reverb) {
    std::lock_guard<std::mutex> lock(mutex_);
    rate_ = sampleRate > 0 ? sampleRate : 48000;
    Rows& r = *rows_;
    const MixState old = r.state;
    MixState& s = r.state;
    if (!old.rate) {                                        // the first time
        s.random = 0x2545F491u;
        s.master = s.master_now = s.music = s.music_now = s.limit = 1;
        s.ear = earRow({});
    }
    s.rate = rate_;
    s.voices = std::max(1, maxVoices);
    s.echo = reverb;
    s.waiting = false;
    s.now = 0;
    r.voices.assign(size_t(s.voices + kExtraSlots), MixVoice{});
    r.sources.assign(r.voices.size(), {});
    pending_.reserve(256);
    work_.reserve(256);
    {
        std::lock_guard<std::mutex> status(statusMutex_);
        status_.reserve(r.voices.size());
    }
    r.waiting.reset();
    const Environment env;
    s.air = airRow(env);
    if (reverb) {
        r.echoes.assign(size_t(nemi_fdg_mix_echo_lines(rate_, fc::items(std::span<MixEcho>(r.lines)))), 0.f);
        r.feedback = nemi_fdg_mix_echo_size(env.reverbSize);
        r.damping = nemi_fdg_mix_echo_damping(env.reverbDamping);
    }
    for (auto& m : r.music) m = {};
    for (auto& m : r.streams) m = {};
}

uint64_t Mixer::push(MixCmd&& c) {
    std::lock_guard<std::mutex> lock(mutex_);
    c.seq = ++pushed_;
    pending_.push_back(std::move(c));
    return c.seq;
}

void Mixer::status(std::vector<VoiceStatus>& out, uint64_t& applied) const {
    std::lock_guard<std::mutex> lock(statusMutex_);
    out = status_;
    applied = statusApplied_;
}

void Mixer::startVoice(MixCmd& c) {
    if (!c.feed && !c.clip) return;
    Rows& r = *rows_;
    MixPlay p{};
    p.frames = c.feed ? 0 : int64_t(c.clip->frames());
    p.rate = c.feed ? c.feed->sampleRate() : c.clip->sampleRate;
    p.rms = c.feed ? 0 : c.clip->rms;
    p.stereo = !c.feed && c.clip->channels == 2;
    p.fed = bool(c.feed);
    p.delay = c.delayFrames;
    p.id = c.id;
    p.sound = c.sound;
    p.bus = int(c.bus);
    p.priority = c.priority;
    p.most = c.maxInstances;
    p.steal = int(c.steal);
    p.g0 = c.groups[0], p.g1 = c.groups[1], p.g2 = c.groups[2], p.g3 = c.groups[3];
    p.role = int(c.role);
    p.sync = int(c.sync);
    p.x = c.x, p.y = c.y, p.z = c.z;
    p.volume = c.volume;
    p.pitch = c.pitch;
    p.fade = c.fade;
    p.pair_from = c.pairFrom;
    p.duck = c.duck;
    p.own = c.soundVolume;
    p.pan = c.pan;
    p.start = c.startAt;
    p.distance = distanceRow(c.distance);
    p.pair = distanceRow(c.pairDistance);
    p.loop = c.loop;
    p.spatial = c.spatial;
    const int at = nemi_fdg_mix_play(one(r.state), r.gainRows(), list(r.voices), list(r.groups), r.musicRows(), p);
    if (at >= 0) r.sources[size_t(at)] = {c.feed ? nullptr : std::move(c.clip), std::move(c.feed)};
}

void Mixer::setEnvironment(const Environment& e) {
    Rows& r = *rows_;
    if (r.state.echo && (e.reverbSize != r.state.air.size || e.reverbDamping != r.state.air.damping)) {   // rare (a bank loads): a new tail
        nemi_fdg_mix_echo_lines(rate_, fc::items(std::span<MixEcho>(r.lines)));
        std::fill(r.echoes.begin(), r.echoes.end(), 0.f);
        r.feedback = nemi_fdg_mix_echo_size(e.reverbSize);
        r.damping = nemi_fdg_mix_echo_damping(e.reverbDamping);
    }
    r.state.air = airRow(e);
}

void Mixer::setField(std::shared_ptr<const SoundField> field) {
    Rows& r = *rows_;
    r.field = std::move(field);
    nemi_fdg_mix_level(one(r.state), list(r.voices), bool(r.field), r.field ? r.field->room().enclosed : 0.f);
    if (!r.state.echo) return;
    r.feedback = r.state.room > 0 ? nemi_fdg_mix_echo_seconds(r.field->room().seconds) : nemi_fdg_mix_echo_size(r.state.air.size);
    r.damping = nemi_fdg_mix_echo_damping(r.state.air.damping);
}

void Mixer::apply(MixCmd& c) {
    Rows& r = *rows_;
    switch (c.kind) {
    case MixCmd::Play: startVoice(c); break;
    case MixCmd::Stop: nemi_fdg_mix_stop(one(r.state), list(r.voices), c.id, c.fade); break;
    case MixCmd::StopAll: nemi_fdg_mix_stop_all(one(r.state), list(r.voices), c.busMask, c.fade); break;
    case MixCmd::SetVoice: nemi_fdg_mix_change(one(r.state), list(r.voices), c.id, c.setMask, c.volume, c.pan, c.pitch); break;
    case MixCmd::PauseVoice: nemi_fdg_mix_pause(list(r.voices), c.id, c.paused); break;
    case MixCmd::SeekVoice: nemi_fdg_mix_seek(list(r.voices), c.id, c.startAt); break;
    case MixCmd::SetPos: nemi_fdg_mix_move(list(r.voices), c.id, c.x, c.y, c.z); break;
    case MixCmd::MusicGain: r.state.music = std::clamp(c.volume, 0.0f, 4.0f); break;
    case MixCmd::SetListener: r.state.ear = earRow(c.listener); break;
    case MixCmd::SetEnv: setEnvironment(c.env); break;
    case MixCmd::SetGains:
        std::copy(std::begin(c.gains), std::end(c.gains), std::begin(r.gains));
        r.state.master = c.master;
        break;
    case MixCmd::Music: {
        const auto& cur = r.streams[r.state.now].list;
        const bool same = cur && c.playlist && cur->name == c.playlist->name;
        const bool now = nemi_fdg_mix_music_switch(one(r.state), r.musicRows(), same);
        r.waiting.reset();
        if (now) startMusic(c);
        else if (r.state.waiting) r.waiting = std::make_unique<MixCmd>(std::move(c));
        break;
    }
    case MixCmd::SetIntensity: r.state.intensity_to = std::clamp(c.intensity, 0.0f, 1.0f); break;
    case MixCmd::SetField: setField(std::move(c.field)); break;
    case MixCmd::SetGroups:
        r.groups.clear();
        if (c.groupDefs) for (const auto& g : *c.groupDefs) r.groups.push_back({g.max, int32_t(g.steal)});
        break;
    case MixCmd::StopMusic:
        r.waiting.reset();
        nemi_fdg_mix_music_stop(one(r.state), r.musicRows(), c.fade);
        break;
    }
}

void Mixer::startMusic(MixCmd& c) {
    Rows& r = *rows_;
    const auto& old = r.streams[1 - r.state.now].list;
    const int m = nemi_fdg_mix_music_start(one(r.state), r.musicRows(), c.fade, old && c.playlist && old->name == c.playlist->name);
    if (m < 0) return;
    Rows::Stream& s = r.streams[m];
    s.decoders.clear();
    s.list = std::move(c.playlist);
    if (!s.list || (s.list->tracks.empty() && s.list->layers.empty())) return;
    const Playlist& p = *s.list;
    s.order.resize(p.tracks.size());
    s.tracks.clear();
    for (const auto* rows : {&p.tracks, &p.layers}) for (const auto& t : *rows) s.tracks.push_back({t.loopStart, t.loopEnd});
    MixMusic& row = r.music[m];
    row.volume = p.volume;
    row.bpm = p.bpm;
    row.offset = p.offset;
    row.stems_from = p.layerLoopStart;
    row.stems_to = p.layerLoopEnd;
    row.beats = p.beatsPerBar;
    row.transition = int(p.transition);
    row.tracks = int(p.tracks.size());
    row.stems = int(p.layers.size());
    row.shuffle = p.shuffle;
    row.loop = p.loop;
    nemi_fdg_mix_music_opens(one(r.state), r.musicRows(), m, list(s.order));
    turnMusic(m, nullptr, 0);
}

// Does with the decoders of a stream what mixer.fdg asks for, until the block (or the start) is done.
void Mixer::turnMusic(int m, float* buf, int n) {
    Rows& r = *rows_;
    Rows::Stream& s = r.streams[m];
    MixMusic& row = r.music[m];
    int answer = 0;
    for (;;) {
        const int ask = nemi_fdg_mix_music_turn(one(r.state), r.gainRows(), r.musicRows(), m, list(s.order), list(s.tracks), list(s.layers), list(s.decoded), list(r.track), some(buf, size_t(n) * 2), n, answer);
        if (ask == 0) break;
        if (ask == 1) {
            for (size_t l = 0; l < s.decoders.size(); ++l) s.layers[l].got = s.decoders[l]->read(&s.decoded[l * size_t(kBlock) * 2], row.want);
        } else if (ask == 2) {
            answer = 1;
            for (auto& d : s.decoders) if (!d->seek(row.to)) { answer = 0; break; }
        } else {
            s.decoders.clear();
            s.layers.clear();
            const Playlist& p = *s.list;
            for (int i = row.from; i < row.from + row.count; ++i) {
                const MusicTrack& t = size_t(i) < p.tracks.size() ? p.tracks[size_t(i)] : p.layers[size_t(i) - p.tracks.size()];
                auto d = std::make_unique<StreamDecoder>();
                if (!t.bytes || !d->open(t.bytes, rate_)) continue;
                s.decoders.push_back(std::move(d));
                s.layers.push_back({t.intensity, 0, 0});
            }
            s.decoded.resize(s.layers.size() * size_t(kBlock) * 2);
            answer = int(s.layers.size());
        }
    }
    if (!row.active) s.decoders.clear();
}

void Mixer::mixVoice(size_t i, float* buf, int n) {
    Rows& r = *rows_;
    Rows::Source& from = r.sources[i];
    static const std::vector<int16_t> none;
    const auto& pcm = from.clip ? from.clip->pcm : none;
    const PcmFeed::Waiting ring = from.feed ? from.feed->waiting() : PcmFeed::Waiting{};
    const SoundField* f = r.field.get();
    static const std::vector<float> noLengths;
    static const std::vector<int32_t> noCorners;
    static const std::vector<uint8_t> noCells;
    SoundGrid grid{};
    if (f) {
        const auto& s = f->space_;
        grid = {s.corner_[0], s.corner_[1], s.corner_[2], s.cell_, s.n_[0], s.n_[1], s.n_[2]};
    }
    nemi_fdg_mix_voice(one(r.state), r.gainRows(), list(r.voices), int(i), list(pcm), fc::items(ring.samples), int64_t(ring.head), int(ring.count), some(buf, size_t(n) * 2), some(r.send.data(), size_t(n)), n,
                       grid, list(f ? f->space_.cells_ : noCells), list(f ? f->length_ : noLengths), list(f ? f->bend_ : noCorners), list(f ? f->first_ : noCorners), f ? f->root_ : -1);
    if (from.feed) from.feed->took(size_t(r.voices[i].taken), size_t(r.voices[i].missed));
    if (!r.voices[i].active) from = {};
}

void Mixer::render(float* out, int frames) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        work_.swap(pending_);
    }
    uint64_t applied = applied_;
    for (auto& c : work_) { apply(c); applied = std::max(applied, c.seq); }
    work_.clear();
    applied_ = applied;

    Rows& r = *rows_;
    for (int written = 0; written < frames;) {
        const int n = std::min(kBlock, frames - written);
        float* buf = out + size_t(written) * 2;
        std::memset(buf, 0, sizeof(float) * size_t(n) * 2);
        std::fill(r.send.begin(), r.send.begin() + n, 0.0f);
        if (nemi_fdg_mix_begin(one(r.state), n) && r.waiting) {
            startMusic(*r.waiting);
            r.waiting.reset();
        }
        nemi_fdg_mix_duck(one(r.state), list(r.voices), n);
        for (size_t i = 0; i < r.voices.size(); ++i) if (r.voices[i].active) mixVoice(i, buf, n);
        if (r.state.echo && (r.state.air.reverb || r.field))
            nemi_fdg_mix_echo(fc::items(std::span<MixEcho>(r.lines)), list(r.echoes), list(r.send), some(buf, size_t(n) * 2), n, r.feedback, r.damping, (r.state.air.reverb ? r.state.air.wet : .5f) * r.state.master_now);
        for (const int m : {r.state.now, 1 - r.state.now}) if (r.music[m].active) {
            nemi_fdg_mix_music_block(r.musicRows(), m);
            turnMusic(m, buf, n);
        }
        nemi_fdg_mix_limit(one(r.state), some(buf, size_t(n) * 2), n);
        written += n;
    }
    int count = 0;
    for (const auto& v : r.voices) count += v.active;
    active_.store(count, std::memory_order_relaxed);
    {   // what the main thread sees of the voices (voice handles); try_lock: never block the audio thread
        std::unique_lock<std::mutex> lock(statusMutex_, std::try_to_lock);
        if (lock.owns_lock()) {
            status_.clear();
            for (const auto& v : r.voices)
                if (v.active && !v.stopping && v.role != MixCmd::Far) status_.push_back({v.id, v.fed ? 0.0f : float(v.pos / double(v.rate)), v.paused});
            statusApplied_ = applied_;
        }
    }
}

} // namespace nemi::audio

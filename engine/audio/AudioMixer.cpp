#include "AudioMixer.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::audio {
namespace fc = fledge::detail;

namespace {
MixDistance distanceRow(const DistanceDef& d) { return {d.minDistance, d.maxDistance, d.rolloff, d.air, d.reverb, int32_t(d.model)}; }
SoundSpot spot(const float (&p)[3]) { return {p[0], p[1], p[2]}; }

int64_t address(const void* p) { return int64_t(reinterpret_cast<intptr_t>(p)); }
template <class T> T* at(int64_t address) { return reinterpret_cast<T*>(intptr_t(address)); }
template <class List, class T> List over(int64_t from, int64_t n) { return {at<T>(from), n}; }
} // namespace

MixEar earRow(const ListenerPose& l) { return {spot(l.pos), spot(l.forward), spot(l.up), l.hearing}; }
MixAir airRow(const Environment& e) {
    return {e.airCutoff, e.rear, e.speedOfSound, e.reverbSize, e.reverbDamping, e.reverbWet, e.reverbNear, e.reverbFar, e.doppler, e.reverb, e.binaural};
}

float distanceGain(const DistanceDef& d, float distance, float hearing) { return nemi_fdg_mix_gain(distanceRow(d), distance, hearing); }
float farWeight(float t, float from) { return nemi_fdg_mix_far(t, from); }
Spatial spatialize(const ListenerPose& l, const Environment& env, const DistanceDef& d, float x, float y, float z) {
    const MixPlaced p = nemi_fdg_mix_place(earRow(l), airRow(env), distanceRow(d), {x, y, z});
    return {p.gain, p.pan, p.t, p.cutoff, p.send, p.distance, p.late, p.left, p.right};
}

Mixer::Mixer() : memory_(nemi_fdg_memory_new(65536)) {
    const fc::InMemory here(memory_);
    object_ = nemi_fdg_mixer(
        airRow({}),
        {[](void* self, int64_t i) { return static_cast<Mixer*>(self)->work_[size_t(i)]; }, this},
        {[](void*, int64_t from, int64_t n) { return over<fl_arr_i16, int16_t>(from, n); }, this},
        {[](void*, int64_t from, int64_t n) { return over<fl_arr_f32, float>(from, n); }, this},
        {[](void*, int64_t from, int64_t n) { return over<fl_arr_int, int32_t>(from, n); }, this},
        {[](void*, int64_t from, int64_t n) { return over<fl_arr_u8, uint8_t>(from, n); }, this},
        {[](void*, int64_t field) {
            const auto& f = *at<const SoundField>(field);
            const SoundSpace& s = f.space_;
            return MixField{.cells = address(s.cells_.data()), .length = address(f.length_.data()), .bend = address(f.bend_.data()), .first = address(f.first_.data()),
                            .count = int64_t(s.cells_.size()), .seconds = f.room_.seconds, .enclosed = f.room_.enclosed, .root = f.root_,
                            .grid = {s.corner_[0], s.corner_[1], s.corner_[2], s.cell_, s.n_[0], s.n_[1], s.n_[2]}};
        }, this},
        {[](void*, int64_t list, int32_t i) {
            const auto& p = *at<const Playlist>(list);
            const MusicTrack& t = size_t(i) < p.tracks.size() ? p.tracks[size_t(i)] : p.layers[size_t(i) - p.tracks.size()];
            return MixTrackInfo{t.loopStart, t.loopEnd, t.intensity};
        }, this},
        {[](void*, int64_t feed) { const auto w = at<PcmFeed>(feed)->waiting(); return Waiting{int64_t(w.head), int64_t(w.count)}; }, this},
        {ask, this},
        {[](void* self, fl_arr_MixNow now, fl_arr_MixSeen seen, fl_arr_long uses) {
            auto& m = *static_cast<Mixer*>(self);
            m.now_ = now, m.seen_ = seen, m.uses_ = uses;
        }, this});
}
Mixer::~Mixer() { nemi_fdg_memory_free(static_cast<fl_memory*>(memory_)); }

void Mixer::call(SoundOp op, int64_t x, int64_t y, void* p) {
    const fc::InMemory here(memory_);
    object_.fn(object_.ctx, op, x, y, p);
}

int64_t Mixer::ask(void* self, SoundAsk what, int64_t x, int64_t y, void* p) {
    auto& m = *static_cast<Mixer*>(self);
    if (what == SoundAsk_TOOK) {
        at<PcmFeed>(x)->took(size_t(y >> 32), size_t(y & 0xffffffff));
        return 0;
    }
    if (what == SoundAsk_LIST) {
        m.streams_[x].layers.clear();
        m.streams_[x].list = at<const Playlist>(y);
        return 0;
    }
    if (what == SoundAsk_OPEN) {
        Stream& s = m.streams_[x];
        const Playlist& p = *s.list;
        const auto& bytes = (size_t(y) < p.tracks.size() ? p.tracks[size_t(y)] : p.layers[size_t(y) - p.tracks.size()]).bytes;
        auto d = std::make_unique<StreamDecoder>();
        if (!bytes || !d->open(bytes, m.rate_)) return 0;
        s.layers.push_back(std::move(d));
        return 1;
    }
    StreamDecoder& d = *m.streams_[x >> 6].layers[size_t(x & 63)];
    return what == SoundAsk_READ ? d.read(static_cast<float*>(p), int(y)) : d.seek(y);
}

void Mixer::configure(int sampleRate, int maxVoices, bool reverb) {
    std::lock_guard<std::mutex> lock(mutex_);
    rate_ = sampleRate > 0 ? sampleRate : 48000;
    pending_.reserve(256);
    work_.reserve(256);
    call(SoundOp_SETUP, rate_, int64_t(std::max(1, maxVoices)) * 2 + reverb, nullptr);
    std::lock_guard<std::mutex> status(statusMutex_);
    status_.reserve(size_t(seen_.len));
    used_.reserve(size_t(uses_.len));
    publish();
}

void Mixer::keep(int64_t number, std::shared_ptr<const void> owner) {
    if (!kept_.empty() && kept_.back().owner == owner) {
        kept_.back().number = number;
        return;
    }
    if (kept_.size() >= releaseAt_) {
        release();
        releaseAt_ = std::max<size_t>(64, kept_.size() * 2);
    }
    kept_.push_back({number, std::move(owner)});
}

void Mixer::samples(MixOrder& o, const Clip* c, const PcmFeed* f) {
    if (c) {
        o.samples = address(c->pcm.data()), o.count = int64_t(c->pcm.size());
        o.play.frames = int64_t(c->frames());
        o.play.rate = c->sampleRate;
        o.play.rms = c->rms;
        o.play.stereo = c->channels == 2;
    } else if (f) {
        const auto ring = f->waiting().samples;
        o.samples = address(ring.data()), o.count = int64_t(ring.size());
        o.play.rate = f->sampleRate();
        o.play.fed = true;
    }
}

uint64_t Mixer::music(std::shared_ptr<const Playlist> list, float fade) {
    MixList row{};
    if (list) {
        const Playlist& p = *list;
        const size_t name = size_t(std::ranges::find(names_, p.name) - names_.begin());
        if (name == names_.size()) names_.push_back(p.name);
        row = {p.volume, p.bpm, p.offset, p.layerLoopStart, p.layerLoopEnd, p.beatsPerBar, int32_t(p.transition), int32_t(p.tracks.size()),
               int32_t(std::min<size_t>(p.layers.size(), 64)), int32_t(name), p.shuffle, p.loop};
    }
    return push(SoundOrder_MUSIC, [&](MixOrder& o) { o.list = row, o.play.fade = fade; }, std::move(list));
}

uint64_t Mixer::field(std::shared_ptr<const SoundField> field) { return push(SoundOrder_FIELD, [](MixOrder&) {}, std::move(field)); }

void Mixer::release() {
    if (kept_.empty()) return;
    int64_t applied;
    {
        std::lock_guard<std::mutex> lock(statusMutex_);
        stillUsed_ = used_;
        applied = statusApplied_;
    }
    std::erase_if(kept_, [&](const Kept& k) { return k.number <= applied && std::ranges::find(stillUsed_, address(k.owner.get())) == stillUsed_.end(); });
}

void Mixer::status(std::vector<MixSeen>& out, uint64_t& applied) const {
    std::lock_guard<std::mutex> lock(statusMutex_);
    out = status_;
    applied = uint64_t(statusApplied_);
}

void Mixer::publish() {
    status_.assign(seen_.ptr, seen_.ptr + now_.ptr->seen);
    used_.assign(uses_.ptr, uses_.ptr + now_.ptr->used);
    statusApplied_ = now_.ptr->applied;
}

void Mixer::render(float* out, int frames) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        work_.swap(pending_);
    }
    if (!work_.empty()) call(SoundOp_ORDERS, int64_t(work_.size()), 0, nullptr);
    work_.clear();
    call(SoundOp_RENDER, std::max(0, frames), 0, out);
    active_.store(now_.ptr->active, std::memory_order_relaxed);
    // what the main thread sees of the voices; never blocks the audio thread
    std::unique_lock<std::mutex> lock(statusMutex_, std::try_to_lock);
    if (lock.owns_lock()) publish();
}

} // namespace nemi::audio

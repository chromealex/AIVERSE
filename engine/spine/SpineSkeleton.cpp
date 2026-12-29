#include "SpineSkeleton.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::spine {

using namespace fledge::detail;

struct Rows {
    std::vector<RigBone> bones;
    std::vector<RigSlot> slots;
    std::vector<RigIk> iks;
    std::vector<RigFollow> follows;
    std::vector<RigPath> paths;
    std::vector<int32_t> steps;
    std::vector<RigSkin> skins;
    std::vector<RigPart> parts;
    std::vector<RigMotion> motions;
    std::vector<RigLine> lines;
    std::vector<RigKey> keys;
    std::vector<float> numbers;
    std::vector<int32_t> lists;
    size_t moved = 0;   // points that tracks can move
};

namespace {

static_assert(sizeof(Bone) == sizeof(SpineBone) && offsetof(Bone, a) == offsetof(SpineBone, a) && offsetof(Bone, active) == offsetof(SpineBone, active));
static_assert(sizeof(Slot) == sizeof(SpineSlot) && offsetof(Slot, moved) == offsetof(SpineSlot, moved));
static_assert(sizeof(DrawVertex) == sizeof(SpineCorner) && sizeof(DrawBatch) == sizeof(SpineRun) && offsetof(DrawBatch, baseVertex) == offsetof(SpineRun, base));
static_assert(sizeof(AnimationState::Track) == sizeof(SpineTrack) && offsetof(AnimationState::Track, time) == offsetof(SpineTrack, time));
static_assert(sizeof(AnimationState::Next) == sizeof(SpineNext) && sizeof(AnimationState::Mix) == sizeof(SpineMix));

// Rows of spine_rig.fdg that only this file reads.
struct RigEvent { int32_t name, text, audio, whole; float value, volume, balance; };
struct RigPage { int32_t name, width, height, premultiplied, smooth; };

// The binary form of `reflect`: numbers of 4 bytes, a count before texts and lists.
struct Reading {
    const uint8_t* at;
    template <class T> void list(std::vector<T>& out) {
        out.resize(size_t(one<int32_t>()));
        if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), at, out.size() * sizeof(T));
        at += out.size() * sizeof(T);
    }
    template <class T> T one() {
        T x;
        std::memcpy(&x, at, sizeof(T));
        at += sizeof(T);
        return x;
    }
    std::string text() {
        const auto size = size_t(one<int32_t>());
        at += size;
        return {reinterpret_cast<const char*>(at) - size, size};
    }
    std::vector<std::string> texts() {
        const auto count = size_t(one<int32_t>());
        std::vector<std::string> out(count);
        for (std::string& t : out) t = text();
        return out;
    }
};

template <class T> Items row(const std::vector<T>& list) { return items(std::span<const T>(list)); }

template <class F, class... More> auto withRig(F f, const Rows& r, More... more) {
    return f(row(r.bones), row(r.slots), row(r.iks), row(r.follows), row(r.paths), row(r.steps), row(r.skins), row(r.parts), row(r.motions),
             row(r.lines), row(r.keys), row(r.numbers), row(r.lists), more...);
}
template <class Row, class T> Items as(const std::vector<T>& list) { return {const_cast<T*>(list.data()), list.size(), sizeof(Row)}; }
template <class F, class... More> auto withPose(F f, const Skeleton& s, More... more) {
    return withRig(f, *s.data->rows, as<SpineBone>(s.bones), as<SpineSlot>(s.slots), row(s.moved), row(s.drawOrder), row(s.limbs),
                   Items{const_cast<float*>(&s.root.x), sizeof(s.root) / 4, 4}, s.skin, more...);
}
enum PoseTask { ChooseBones, FirstBones, FirstSlots, PutSkin };
enum StepParts { GoOn = 1, Apply = 2, World = 4, Draw = 8 };
enum TrackTask { Set, Add, FadeOut, Clear };

int place(const std::vector<std::string>& names, const std::string& name) {
    const auto at = std::find(names.begin(), names.end(), name);
    return at == names.end() ? -1 : int(at - names.begin());
}
void pose(Skeleton& s, PoseTask task) {
    const SmallMemory memory;
    withPose(nemi_fdg_spine_pose, s, int32_t(task));
}
fl_arr_SpineTrack trackRows(const AnimationState* of) {
    if (!of) return {};
    return {reinterpret_cast<SpineTrack*>(const_cast<AnimationState::Track*>(of->tracks.data())), int64_t(of->tracks.size())};
}
// What happened in the tracks lives until the call after next of this thread.
fl_arr_SpineEvent step(const Skeleton& s, const AnimationState* t, float seconds, int parts, DrawList* out) {
    static const std::vector<AnimationState::Next> noNexts;
    static const std::vector<AnimationState::Mix> noMixes;
    const auto call = [&](int asked, int32_t* sizes) {
        return withPose(nemi_fdg_spine_step, s, trackRows(t), as<SpineNext>(t ? t->queue : noNexts), as<SpineMix>(t ? t->mixes : noMixes),
                        t ? t->defaultMix : 0.f, seconds, int32_t(asked), out ? as<SpineCorner>(out->vertices) : Items{nullptr, 0, sizeof(SpineCorner)},
                        out ? row(out->indices) : Items{nullptr, 0, 2}, out ? as<SpineRun>(out->batches) : Items{nullptr, 0, sizeof(SpineRun)}, fl_arr_int{sizes, 3});
    };
    int32_t sizes[3] = {};
    if (!out) return call(parts, sizes);
    out->vertices.resize(out->vertices.capacity());
    out->indices.resize(out->indices.capacity());
    out->batches.resize(out->batches.capacity());
    const auto fits = [&] {
        const bool all = size_t(sizes[0]) <= out->vertices.size() && size_t(sizes[1]) <= out->indices.size() && size_t(sizes[2]) <= out->batches.size();
        out->vertices.resize(size_t(sizes[0]));
        out->indices.resize(size_t(sizes[1]));
        out->batches.resize(size_t(sizes[2]));
        return all;
    };
    const auto told = call(parts, sizes);
    if (!fits()) {
        call(Draw, sizes);
        fits();
    }
    return told;
}
void tell(const TrackListener& listener, std::shared_ptr<const SkeletonData> data, fl_arr_SpineEvent told) {
    if (!listener || !told.len) return;
    // The listener may call again, which gives this memory back.
    const std::vector<SpineEvent> events(told.ptr, told.ptr + told.len);
    for (const SpineEvent& e : events)
        listener({TrackEvent::Type(e.kind), e.track, data->animations[size_t(e.motion)], e.key < 0 ? nullptr : &data->marks[size_t(e.key)]});
}
void forget(std::vector<AnimationState::Next>& queue) {
    if (!queue.empty()) std::erase_if(queue, [](const auto& n) { return n.track < 0; });
}

} // namespace

std::shared_ptr<SkeletonData> readSkeleton(const std::string& json, const std::string& atlas, float scale) {
    const ThreadMemory memory;
    fl_arr_u8 bytes{};
    if (nemi_fdg_spine_read(given(json), given(atlas), scale, &bytes)) throw std::runtime_error(nemi_fdg_error());
    auto rows = std::make_shared<Rows>();
    auto d = std::make_shared<SkeletonData>();
    Rows& r = *rows;
    std::vector<RigEvent> events;
    std::vector<RigPage> pages;
    Reading from{bytes.ptr};
    from.list(r.bones); from.list(r.slots); from.list(r.iks); from.list(r.follows); from.list(r.paths); from.list(r.steps); from.list(r.skins);
    from.list(r.parts); from.list(r.motions); from.list(r.lines); from.list(r.keys); from.list(r.numbers); from.list(r.lists); from.list(events);
    from.list(pages);
    std::vector<int32_t> boneNames, slotNames;
    from.list(boneNames);
    from.list(slotNames);
    const std::vector<std::string> names = from.texts();
    d->warnings = from.texts();
    from.text();   // the version of the editor
    const float x = from.one<float>(), y = from.one<float>(), width = from.one<float>(), height = from.one<float>();
    const float frame[4] = {x, y, x + width, y + height};
    std::copy(frame, frame + 4, d->frame);
    r.moved = size_t(from.one<int32_t>());
    for (int32_t id : boneNames) d->bones.push_back(names[size_t(id)]);
    for (int32_t id : slotNames) d->slots.push_back(names[size_t(id)]);
    for (const RigSkin& s : r.skins) d->skins.push_back(names[size_t(s.name)]);
    for (const RigMotion& m : r.motions) d->animations.push_back(names[size_t(m.name)]);
    for (const RigPage& p : pages) d->pages.push_back({names[size_t(p.name)], p.width, p.height, p.premultiplied != 0, p.smooth != 0});
    for (const RigKey& k : r.keys) d->marks.push_back({names[size_t(events[size_t(k.event)].name)], names[size_t(k.text)], k.whole, k.value});
    d->rows = std::move(rows);
    return d;
}

Skeleton::Skeleton(std::shared_ptr<const SkeletonData> of) : data(std::move(of)) {
    const Rows& r = *data->rows;
    bones.resize(r.bones.size());
    slots.resize(r.slots.size());
    drawOrder.resize(r.slots.size());
    limbs.resize(5 * r.iks.size() + 6 * r.follows.size() + 5 * r.paths.size());
    moved.resize(r.moved);
    pose(*this, ChooseBones);
    setBonesToSetupPose();
    setSlotsToSetupPose();
}

bool Skeleton::setSkin(const std::string& name) {
    const int found = place(data->skins, name);
    if (found < 0) return false;
    skin = found;
    pose(*this, PutSkin);
    return true;
}

void Skeleton::setBonesToSetupPose() { pose(*this, FirstBones); }
void Skeleton::setSlotsToSetupPose() { pose(*this, FirstSlots); }
void Skeleton::updateWorldTransform() {
    const SmallMemory memory;
    step(*this, nullptr, 0, World, nullptr);
}
void Skeleton::buildDrawList(DrawList& out) const {
    const SmallMemory memory;
    step(*this, nullptr, 0, Draw, &out);
}

std::vector<float> Skeleton::worldVertices(int slot) const {
    const SmallMemory memory;
    if (slot < 0 || size_t(slot) >= slots.size()) return {};
    return copiedAs<float>(withPose(nemi_fdg_spine_corners, *this, int32_t(slot), fl_arr_f32{}));
}

std::array<float, 4> Skeleton::bounds() const {
    const SmallMemory memory;
    const auto found = withPose(nemi_fdg_spine_corners, *this, int32_t(-1), view(std::span<const float>(data->frame)));
    return {found.ptr[0], found.ptr[1], found.ptr[2], found.ptr[3]};
}

int Skeleton::findBone(const std::string& name) const { return place(data->bones, name); }
int Skeleton::findSlot(const std::string& name) const { return place(data->slots, name); }

void AnimationState::run(int task, int track, int motion, bool loop, float seconds, const TrackListener& listener) {
    const SmallMemory memory;
    const Rows& r = *data->rows;
    const auto told = nemi_fdg_spine_play(row(r.motions), row(r.keys), trackRows(this),
                                          as<SpineNext>(queue), as<SpineMix>(mixes), defaultMix, task, track, motion, loop, seconds);
    forget(queue);
    tell(listener, data, told);
}

void AnimationState::setMix(const std::string& from, const std::string& to, float seconds) {
    const int a = place(data->animations, from), b = place(data->animations, to);
    if (a < 0 || b < 0) return;
    std::erase_if(mixes, [&](const Mix& m) { return m.from == a && m.to == b; });
    mixes.push_back({a, b, seconds});
}

bool AnimationState::setAnimation(int track, const std::string& name, bool loop, const TrackListener& listener) {
    const int motion = place(data->animations, name);
    if (motion < 0 || track < 0 || track > 15) return false;
    if (size_t(track) >= tracks.size()) tracks.resize(size_t(track) + 1);
    run(Set, track, motion, loop, 0, listener);
    return true;
}

bool AnimationState::addAnimation(int track, const std::string& name, bool loop, float delay) {
    const int motion = place(data->animations, name);
    if (motion < 0 || track < 0 || track > 15) return false;
    if (size_t(track) >= tracks.size()) tracks.resize(size_t(track) + 1);
    if (tracks[size_t(track)].motion == -2) run(Add, track, motion, loop, 0, {});
    else queue.push_back({track, motion, loop, delay});
    return true;
}

void AnimationState::setEmptyAnimation(int track, float mix, const TrackListener& listener) {
    if (has(track)) run(FadeOut, track, -1, false, mix, listener);
}

void AnimationState::clearTrack(int track) {
    if (has(track)) run(Clear, track, -1, false, 0, {});
}

void AnimationState::clearTracks() {
    tracks.clear();
    queue.clear();
}

std::string AnimationState::current(int track) const {
    const int motion = has(track) ? tracks[size_t(track)].motion : -1;
    return motion < 0 ? std::string() : data->animations[size_t(motion)];
}

float AnimationState::trackTime(int track) const { return has(track) ? tracks[size_t(track)].time : 0; }

bool AnimationState::finished(int track) const {
    if (!has(track)) return true;
    return nemi_fdg_spine_finished(row(data->rows->motions), trackRows(this),
                                   as<SpineNext>(queue), track);
}

void AnimationState::apply(Skeleton& sk) const {
    const SmallMemory memory;
    step(sk, this, 0, Apply, nullptr);
}

void AnimationState::go(Skeleton& sk, DrawList* out, float dt, int parts, const TrackListener& listener) {
    const SmallMemory memory;
    const auto told = step(sk, this, dt * timeScale, parts, out);
    forget(queue);
    tell(listener, data, told);
}
void AnimationState::update(float dt, const TrackListener& listener) {
    Skeleton none;
    none.data = data;
    go(none, nullptr, dt, GoOn, listener);
}
void AnimationState::play(Skeleton& sk, DrawList& out, float dt, const TrackListener& listener) { go(sk, &out, dt, GoOn | Apply | World | Draw, listener); }

void fitMatrix(const float bounds[4], int width, int height, float pad, bool flipY, float out[16]) {
    nemi_fdg_spine_fit(view(std::span<const float>(bounds, 4)), width, height, pad, flipY, view(std::span<const float>(out, 16)));
}

} // namespace nemi::spine

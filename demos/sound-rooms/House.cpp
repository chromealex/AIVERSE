#include "House.h"
#include "demos/shared/fledge/generated/nemi_demos_fdg.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>

namespace nemi::roomsdemo {
namespace {
// Rows of numbers for a call into Fledge.
template<class T> fl_arr_f32 row(const std::vector<T>& list) {
    return {reinterpret_cast<float*>(const_cast<T*>(list.data())), int64_t(list.size() * sizeof(T) / sizeof(float))};
}
template<class T> std::vector<T> kept(const fl_arr_f32& made) {
    const auto* first = reinterpret_cast<const T*>(made.ptr);
    return {first, first + size_t(made.len) * sizeof(float) / sizeof(T)};
}
template<class Who> fl_arr_f32 numbers(Who& who) { return {&who.x, int64_t(sizeof(Who) / sizeof(float))}; }
std::string text(const fl_str& s) { return {s.ptr, size_t(s.len)}; }
}

House::House(audio::AudioEngine& audio) : audio_(audio) {
    std::string error;
    if (!audio_.loadBank(Json::parse(text(nemi_demos_house_bank())), {}, &error)) throw std::runtime_error(error);
    doors_ = kept<Door>(nemi_demos_house_doors());
    walls_ = kept<Wall>(nemi_demos_house_walls(row(doors_)));
    places_ = kept<float>(nemi_demos_house_places());
    beats_.assign(places_.size() / 3, 0);
    straight(false);
    finish();
}
House::~House() { if (water_ != audio::kNoVoice) audio_.stop(water_); }

SoundPoint House::at(int i) const { return {places_[size_t(i) * 3], places_[size_t(i) * 3 + 1], places_[size_t(i) * 3 + 2]}; }
std::vector<Source> House::sources() const {
    std::vector<Source> out;
    for (size_t i = 0; i < beats_.size(); ++i) out.push_back({at(int(i)), beats_[i]});
    return out;
}
void House::paint() {
    std::vector<std::string> materials;
    std::istringstream names(text(nemi_demos_house_materials()));
    for (std::string name; names >> name;) materials.push_back(name);
    auto& s = travel_->space();
    s.clear();
    const auto n = s.size();
    const fl_arr_f32 made = nemi_demos_house_blocks(row(walls_), row(doors_), material_, s.corner()[0], s.corner()[2], s.cell() * float(n[0]), s.cell() * float(n[2]));
    for (const float* b = made.ptr; b < made.ptr + made.len; b += 7) s.box({b[0], b[1], b[2]}, {b[3], b[4], b[5]}, 0, materials.at(size_t(b[6])));
}
void House::listen() {
    audio_.setListener(audio::ListenerPose{{who_.x, kEar, who_.z}, {std::sin(who_.yaw), 0, std::cos(who_.yaw)}, {0, 1, 0}, 1});
}
void House::finish() {
    listen();
    if (travel_) { travel_->finish(); field_ = audio_.soundField(); }
}
void House::straight(bool on) {
    straight_ = on;
    travel_.reset(); field_.reset();
    if (on) return;
    travel_ = std::make_unique<audio::SoundPropagation>(audio_, audio::SoundSpaceConfig{{-7, -.25f, -6}, .25f, {76, 14, 48}, 40, 4000});
    paint();
    finish();
}
void House::door(int i) {
    if (i < 0 || size_t(i) >= doors_.size()) return;
    doors_[size_t(i)].open = 1 - doors_[size_t(i)].open;
    if (travel_) paint();
}
void House::walls(int m) {
    material_ = std::clamp(m, 0, 3);
    if (travel_) paint();
}
int House::doorAt(SoundPoint from, SoundPoint d) const { return nemi_demos_house_door_at(row(doors_), from[0], from[1], from[2], d[0], d[1], d[2]); }
void House::walkTo(float x, float z) { nemi_demos_house_walk(numbers(who_), x, z); }

audio::SoundPath House::path(int i) const {
    if (field_) return field_->path(at(i), ear());
    audio::SoundPath p;
    p.from = at(i);
    p.distance = std::hypot(p.from[0] - who_.x, p.from[1] - kEar, p.from[2] - who_.z);
    return p;
}
void House::ring(int source, const char* sound, float volume, float pitch) {
    const SoundPoint from = at(source);
    audio::PlayParams p;
    p.volume = volume; p.pitch = pitch; p.positional = true;
    p.x = from[0]; p.y = from[1]; p.z = from[2];
    const auto voice = audio_.play(sound, p);
    if (source == 2) water_ = voice;
    beats_[size_t(source)] = 1;
}
void House::update(double seconds) {
    const float dt = float(seconds);
    if (walking()) {
        const auto way = field_ ? field_->way({who_.goalX, kEar, who_.goalZ}) : std::vector<SoundPoint>{};
        nemi_demos_house_step(numbers(who_), dt, row(walls_), row(doors_), row(places_), row(way));
    }
    nemi_demos_house_swing(row(doors_), row(beats_), dt);
    listen();
    if (travel_ && travel_->update()) field_ = audio_.soundField();
    const DemosRings now = nemi_demos_house_rings({clock_.data(), int64_t(clock_.size())}, seconds);
    if (now.note > 0) ring(0, "note", .7f, now.note);
    if (now.blow) ring(1, "anvil", .9f);
    if (water_ == audio::kNoVoice) ring(2, "water", .8f);
    beats_[2] = std::max(beats_[2], .5f);
}

} // namespace nemi::roomsdemo

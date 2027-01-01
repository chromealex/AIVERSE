// The C++ side of engine/fledge/sea_floor.fdg and sea_look.fdg.
#include "engine/render/NereidSeaFloor.h"
#include "engine/fledge/Held.h"
#include <chrono>
#include <exception>

namespace nemi::render::nereidsea {
using fledge::detail::Held;
using fledge::detail::items;
using fledge::detail::SmallMemory;

struct SeaFloor::State {
    using Function = decltype(nemi_fdg_sea_floor({}, {}, {}, false, false));
    std::function<double(Vec, double)> heights;
    std::function<double(Vec)> ice;
    std::exception_ptr wrong;                           // what the host threw must not go through the frames of Fledge
    Held<Function> held;

    State(std::function<double(Vec, double)> h, std::function<double(Vec)> i)
        : heights(std::move(h)), ice(std::move(i)), held([this](const std::string&) { return open(); }) {}

    template <class Ask> double safe(const Ask& ask) {
        if (wrong) return 0;
        try {
            return ask();
        } catch (...) {
            wrong = std::current_exception();
            return 0;
        }
    }
    Function open() {
        return nemi_fdg_sea_floor({[](void* self, double x, double y, double z, double step) {
                                       auto& s = *static_cast<State*>(self);
                                       return s.safe([&] { return s.heights(Vec{x, y, z}, step); });
                                   }, this},
                                  {[](void* self, double x, double y, double z) {
                                       auto& s = *static_cast<State*>(self);
                                       return s.safe([&] { return s.ice(Vec{x, y, z}); });
                                   }, this},
                                  {[](void*) { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }, nullptr},
                                  bool(heights), bool(ice));
    }
    double run(FloorDo what, std::span<double> x = {}, std::span<float> out = {}, int k = 0) const {
        return held.ask(what, fl_arr_f64{x.data(), int64_t(x.size())}, fl_arr_f32{out.data(), int64_t(out.size())}, k);
    }
};

SeaFloor::SeaFloor(std::function<double(Vec, double)> heights, std::function<double(Vec)> ice)
    : state_(std::make_unique<State>(std::move(heights), std::move(ice))) {}
SeaFloor::~SeaFloor() = default;

unsigned SeaFloor::survey(const Lie& lie, Vec eye, double high, bool instant) {
    double x[] = {lie.up.x, lie.up.y, lie.up.z, lie.east.x, lie.east.y, lie.east.z, lie.north.x, lie.north.y, lie.north.z,
                  lie.radius + lie.level, lie.radius, lie.level, dot(eye, lie.east), dot(eye, lie.north), high};
    const unsigned fresh = unsigned(state_->run(FloorDo_SURVEY, x, {}, (lie.flat ? 1 : 0) | (instant ? 2 : 0)));
    if (state_->wrong) std::rethrow_exception(std::exchange(state_->wrong, nullptr));
    return fresh;
}
void SeaFloor::forget() { state_->run(FloorDo_FORGET); }
bool SeaFloor::dry() const { return state_->run(FloorDo_IS_DRY) != 0; }
void SeaFloor::rows(int level, std::span<float> out) const { state_->run(FloorDo_ROWS, {}, out, level); }
double SeaFloor::height(double east, double north) const {
    double x[] = {east, north};
    return state_->run(FloorDo_HEIGHT, x);
}
double SeaFloor::open(double east, double north) const {
    double x[] = {east, north};
    return state_->run(FloorDo_OPEN, x);
}
double SeaFloor::unsure() const { return state_->run(FloorDo_UNSURE); }

SeaGrid SeaLook::fill(const std::array<Vec, 7>& ways, const float (&wide)[4], const float (&color)[3], float* lens, float* beds) const {
    ::SeaView v{};
    v.near = zNear; v.far = zFar; v.metre = unit; v.reach = reach; v.high = high; v.wave = wave; v.aside = aside; v.bed = bed; v.sea = sea;
    v.clarity = clarity; v.thin = thin; v.sight = sight; v.unsure = unsure; v.width = width; v.tall = height;
    v.is_phone = phone; v.is_flat = flat; v.is_down = rowsDown; v.has_heights = heights; v.is_under = under; v.is_windy = windy;
    double more[8] = {};
    const SmallMemory memory;
    static_assert(sizeof(ways) == 21 * sizeof(double));
    nemi_fdg_sea_look(v, {const_cast<double*>(&ways[0].x), 21}, {const_cast<float*>(wide), 4}, {const_cast<float*>(color), 3}, {lens, 80}, {beds, 24}, {more, 8});
    return {int(more[2]), int(more[3]), more[4], more[5], more[6], more[7]};
}

} // namespace nemi::render::nereidsea

#pragma once
// For calls into the Fledge code of the demo (fledge/): texts, rows of numbers that lie in C++ structs, and the random numbers.
// What a call gives stays until the call after the next one.
#include "demos/anatomy-fps-spas/fledge/generated/nemi_anatomy_fdg.h"
#include "engine/core/Random.h"
#include "engine/render/Model.h"
#include "engine/render/Renderer3D.h"
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace nemi::demo::anatomy_fps::called {

inline fl_str given(std::string_view text) {
    return {text.data(), int64_t(text.size())};
}

inline std::string text(const fl_str& from) {
    return std::string(from.ptr, size_t(from.len));
}

inline std::vector<std::string> lines(const fl_str& from) {
    std::vector<std::string> out;
    std::istringstream in(text(from));
    for (std::string line; std::getline(in, line);) out.push_back(line);
    return out;
}

// One of the names of a list of fledge/screen.fdg.
inline std::string nameOf(std::string_view list, int at) {
    const std::vector<std::string> all = lines(nemi_anatomy_words(given(list)));
    return at >= 0 && size_t(at) < all.size() ? all[size_t(at)] : std::string();
}

// Structs of floats as one row.
template<class T> constexpr int kNumbers = int(sizeof(T) / sizeof(float));
// No call changes a constant one.
template<class T> fl_arr_f32 row(T* first, size_t count, int numbers = kNumbers<T>) {
    static_assert(std::is_standard_layout_v<T> && alignof(T) == alignof(float));
    return {reinterpret_cast<float*>(const_cast<std::remove_const_t<T>*>(first)), int64_t(count) * numbers};
}
template<class T> fl_arr_f32 rows(std::vector<T>& list) {
    return row(list.data(), list.size());
}

// Lists of whole numbers and of bytes. No call changes them unless its comment in Fledge says so.
template<class T> fl_arr_int whole(const std::vector<T>& list) {
    static_assert(sizeof(T) == sizeof(int32_t) && std::is_integral_v<T>);
    return {reinterpret_cast<int32_t*>(const_cast<T*>(list.data())), int64_t(list.size())};
}
// Structs that look the same in Fledge.
template<class List, class T> List same(const std::vector<T>& list) {
    static_assert(std::is_standard_layout_v<T> && sizeof(T) == sizeof(*List{}.ptr));
    return {reinterpret_cast<decltype(List{}.ptr)>(const_cast<T*>(list.data())), int64_t(list.size())};
}
inline fl_arr_u8 bytes(const std::vector<uint8_t>& list) {
    return {const_cast<uint8_t*>(list.data()), int64_t(list.size())};
}
inline fl_arr_AnatomyCorner corners(const std::vector<render::ModelVertex>& list) {
    return same<fl_arr_AnatomyCorner>(list);
}
// Corners as rows of 15 numbers, and their colours in the same memory: the 13th of each 15.
inline fl_arr_f32 numbers(const std::vector<render::ModelVertex>& list) {
    return row(const_cast<render::ModelVertex*>(list.data()), list.size());
}
inline fl_arr_int colours(std::vector<render::ModelVertex>& list) {
    return {reinterpret_cast<int32_t*>(list.data()), numbers(list).len};
}

inline render::float3 vec(const float* from) {
    return {from[0], from[1], from[2]};
}

// A vector of the anatomy library, which counts in exact fractions.
template<class Vector> render::float3 floats(const Vector& v) {
    return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())};
}

// What a hit did, by the report of the anatomy library. `who`: 0 a person, 1 a machine, 2 a spider.
template<class Support> AnatomyHurt hurt(int who, const Support& support) {
    const render::float3 from = floats(support.lastImpactDirection);
    return nemi_anatomy_after(who, int(support.limpFactorMilli), float(support.balanceShiftMilli.x.toDouble()), from.x, from.y, from.z,
                              int(support.lastImpactImpulseMilli));
}

// The stream of `rng` for one call, which moves it on.
class Dice {
public:
    explicit Dice(Random& rng) : rng_(rng), state_{int64_t(rng.state()), int64_t(rng.inc())} {}
    ~Dice() { rng_.restore(uint64_t(state_[0]), uint64_t(state_[1])); }
    Dice(const Dice&) = delete;
    operator fl_arr_long() { return {state_, 2}; }

private:
    Random& rng_;
    int64_t state_[2];
};

// Lines of a call, six numbers each.
inline void drawLines(render::Renderer3D& renderer, const render::mat4& world, const fl_arr_f32& made, uint32_t colour) {
    for (const float* row = made.ptr; row < made.ptr + made.len; row += 6) {
        renderer.line(world.transformPoint(vec(row)), world.transformPoint(vec(row + 3)), colour);
    }
}
// Around a box; x, y and z are its half sides.
inline void drawBox(render::Renderer3D& renderer, const render::mat4& world, render::float3 middle, render::float3 x, render::float3 y,
                    render::float3 z, uint32_t colour) {
    render::float3 at[] = {middle, x, y, z};
    drawLines(renderer, world, nemi_anatomy_box(row(at, 4)), colour);
}

// The first of the names "a|b|c" that the model has, or -1.
inline int findNode(const render::Model& model, std::string_view names) {
    while (!names.empty()) {
        const size_t end = names.find('|');
        const int found = model.findNode(std::string(names.substr(0, end)));
        if (found >= 0) return found;
        names = end == names.npos ? std::string_view() : names.substr(end + 1);
    }
    return -1;
}

} // namespace nemi::demo::anatomy_fps::called

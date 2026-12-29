#pragma once
// For calls into the Fledge code of the demo (fledge/): texts, rows of numbers that lie in C++ structs, and the random numbers.
// What a call gives stays until the call after the next one.
#include "demos/anatomy-fps-spas/fledge/generated/nemi_anatomy_fdg.h"
#include "engine/core/Random.h"
#include "engine/render/Model.h"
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

// Structs of floats as one row.
template<class T> constexpr int kNumbers = int(sizeof(T) / sizeof(float));
template<class T> fl_arr_f32 row(T* first, size_t count, int numbers = kNumbers<T>) {
    static_assert(std::is_standard_layout_v<T> && alignof(T) == alignof(float));
    return {reinterpret_cast<float*>(first), int64_t(count) * numbers};
}
template<class T> fl_arr_f32 rows(std::vector<T>& list) {
    return row(list.data(), list.size());
}

inline render::float3 vec(const float* from) {
    return {from[0], from[1], from[2]};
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

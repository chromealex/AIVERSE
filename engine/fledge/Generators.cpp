#include "Generators.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
std::string text(const fl_str& s) { return s.ptr ? std::string(s.ptr, size_t(s.len)) : std::string(); }
} // namespace

std::string generatorKinds() {
    const ThreadMemory memory;
    return text(nemi_fdg_generators());
}

GeneratorSettings generatorSettings(int kind, uint64_t seed, bool vary, std::span<const float> given) {
    const ThreadMemory memory;
    fl_arr_f32 made{};
    if (nemi_fdg_generator_settings(kind, seed, vary, view(given), &made)) return {{}, nemi_fdg_error()};
    return {{made.ptr, made.ptr + made.len}, {}};
}

uint64_t generatorVariant(uint64_t seed, int number) {
    const ThreadMemory memory;
    return nemi_fdg_generator_variant(seed, number);
}

std::string generateModel(int kind, uint64_t seed, std::span<const float> settings, std::span<const FlatPoint> way) {
    static_assert(sizeof(FlatPoint) == sizeof(Flat));
    const ThreadMemory memory;
    return text(nemi_fdg_generate(kind, seed, view(settings), {reinterpret_cast<Flat*>(const_cast<FlatPoint*>(way.data())), int64_t(way.size())}));
}

} // namespace nemi::fledge

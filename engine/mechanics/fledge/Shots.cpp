// The C++ side of shots.fdg.
#include "engine/mechanics/fledge/Shots.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {

using namespace detail;

#define BOTH(name) pick<S>(nemi_fdg_shots_##name, nemi_fdg_shots_##name##_float)
#define PLACE(p) value(p[0]), value(p[1]), value(p[2])

} // namespace

template <class S> bool soundShotMaterial(int64_t id, std::span<const S, 4> numbers) { return BOTH(sound_material)(id, items(numbers)); }
template <class S> bool soundShotMaterials(LifeWords ids, std::span<const S> numbers) { return BOTH(sound_materials)(items(ids), items(numbers)); }
template <class S> bool soundShot(std::span<const S, 3> laws, int64_t most) { return BOTH(sound_shot)(items(laws), most); }
template <class S> int32_t shotThrough(LifeWords ids, std::span<const S> numbers, std::span<const S, 3> laws, int64_t most, LifeWords of, std::span<const S> layers, std::span<S, 3> shot, std::span<S> out, std::span<int32_t> told) {
    return BOTH(through)(items(ids), items(numbers), items(laws), most, items(of), items(layers), items(shot), items(out), items(told));
}

template <class S> bool soundBlast(std::span<const S, 5> laws, int64_t most) { return BOTH(sound_blast)(items(laws), most); }
template <class S> S blastFelt(std::span<const S, 5> laws, S distance) {
    const auto felt = BOTH(felt)(items(laws), value(distance));
    S out;
    static_assert(sizeof(out) == sizeof(felt));
    std::memcpy(static_cast<void*>(&out), &felt, sizeof(out));
    return out;
}
template <class S> int32_t blastHits(std::span<const S, 5> laws, int64_t most, std::span<const S, 3> at, LifeWords targets, BlastSeen<S> seen, void* world, std::span<int64_t> hits) {
    const SmallMemory memory;
    struct Asked {
        BlastSeen<S> seen;
        void* world;
    } asked{seen, world};
    const auto run = [&](auto call, auto number) {
        using Number = decltype(number);
        return call(items(laws), most, PLACE(at), items(targets), items(targets),
                    {[](void* p, int32_t i) {
                         const Asked& a = *static_cast<Asked*>(p);
                         const S part = a.seen(a.world, i);
                         Number given;
                         static_assert(sizeof(given) == sizeof(part));
                         std::memcpy(&given, &part, sizeof(given));
                         return given;
                     },
                     &asked},
                    items(hits), items(hits));
    };
    if constexpr (std::is_same_v<S, Fixed>) return run(nemi_fdg_shots_blast, decltype(nemi_fdg_shots_felt({}, {})){});
    else return run(nemi_fdg_shots_blast_float, decltype(nemi_fdg_shots_felt_float({}, {})){});
}

template <class S> void throwOf(std::span<const S, 3> way, S gravity, S u, std::span<S, 5> out) { BOTH(launch)(PLACE(way), value(gravity), value(u), items(out)); }
template <class S> int32_t throwsTo(std::span<const S, 3> way, S speed, S gravity, std::span<S, 10> out) { return BOTH(solve)(PLACE(way), value(speed), value(gravity), items(out)); }
template <class S> bool soundLead(int64_t tries, S enough) { return BOTH(sound_aim)(tries, value(enough)); }
template <class S> int32_t leadTo(int64_t tries, S enough, bool high, std::span<const S, 9> places, S speed, S gravity, std::span<S, 8> out) {
    return BOTH(lead)(tries, value(enough), high, items(places), value(speed), value(gravity), items(out));
}

#define FOR(S) \
    static_assert(sizeof(S) == sizeof(int64_t)); \
    template bool soundShotMaterial<S>(int64_t, std::span<const S, 4>); \
    template bool soundShotMaterials<S>(LifeWords, std::span<const S>); \
    template bool soundShot<S>(std::span<const S, 3>, int64_t); \
    template int32_t shotThrough<S>(LifeWords, std::span<const S>, std::span<const S, 3>, int64_t, LifeWords, std::span<const S>, std::span<S, 3>, std::span<S>, std::span<int32_t>); \
    template bool soundBlast<S>(std::span<const S, 5>, int64_t); \
    template S blastFelt<S>(std::span<const S, 5>, S); \
    template int32_t blastHits<S>(std::span<const S, 5>, int64_t, std::span<const S, 3>, LifeWords, BlastSeen<S>, void*, std::span<int64_t>); \
    template void throwOf<S>(std::span<const S, 3>, S, S, std::span<S, 5>); \
    template int32_t throwsTo<S>(std::span<const S, 3>, S, S, std::span<S, 10>); \
    template bool soundLead<S>(int64_t, S); \
    template int32_t leadTo<S>(int64_t, S, bool, std::span<const S, 9>, S, S, std::span<S, 8>);
FOR(Fixed)
FOR(FloatReal)
#undef FOR

} // namespace nemi::fledge

// The C++ side of duels.fdg.
#include "engine/mechanics/fledge/Duels.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/RandomCall.h"

namespace nemi::fledge {
namespace {

using namespace detail;

#define BOTH(name) pick<S>(nemi_fdg_duels_##name, nemi_fdg_duels_##name##_float)
#define PLACE(p) value(p[0]), value(p[1]), value(p[2])
#define TWICE(words) items(words), items(words) // as whole numbers and as those of the simulation, which are as wide

} // namespace

template <class S> bool soundSkill(int64_t reacts, int64_t decides, int64_t misreads, S beside) { return BOTH(sound_skill)(reacts, decides, misreads, value(beside)); }
template <class S> bool soundSeenBlow(std::span<const int64_t, 5> words) { return BOTH(sound_blow)(TWICE(words)); }
template <class S> bool soundSeen(LifeWords seen) { return BOTH(sound_seen)(TWICE(seen)); }
template <class S> bool soundOneSeen(LifeWords seen) { return BOTH(sound_one)(TWICE(seen)); }
template <class S> int32_t duelTarget(std::span<const S, 3> from, int64_t me, int64_t team, LifeWords seen, int64_t prefer) { return BOTH(target)(PLACE(from), me, team, TWICE(seen), prefer); }

template <class S> bool soundBlade(std::span<const int64_t, kBladeWords> words, std::span<const S, kBladeNumbers> numbers) { return BOTH(sound_blade)(items(words), items(numbers)); }
bool soundBladeMemory(std::span<const int64_t, 11> memory) { return nemi_fdg_duels_sound_memory(items(memory)); }
template <class S> int32_t stepBlade(std::span<int64_t, kBladeWords> words, std::span<S, kBladeNumbers> numbers, const BlowRows& blows, bool known, LifeWords met, LifeWords seen, uint32_t tick, Random& rng) {
    const SmallMemory memory;
    Stream dice(rng);
    return BOTH(blade)(items(words), items(numbers), items(LifeWords(blows)), known, items(met), TWICE(seen), tick, Items(dice));
}

template <class S> bool soundGun(std::span<const int64_t, kGunWords> words, std::span<const S, kGunNumbers> numbers) { return BOTH(sound_gun)(items(words), items(numbers)); }
template <class S> bool soundGunMemory(std::span<const int64_t, 9> memory, std::span<const S, 2> beside) { return BOTH(sound_gun_memory)(items(memory), items(beside)); }
template <class S> bool soundShooter(int64_t id, int64_t team, int64_t health, std::span<const S, 10> numbers) { return BOTH(sound_shooter)(id, team, health, items(numbers)); }
template <class S> bool soundCovers(LifeWords covers) { return BOTH(sound_covers)(TWICE(covers)); }
template <class S> int32_t bestCover(int64_t costs, std::span<const S, 3> from, LifeWords covers) { return BOTH(cover)(costs, PLACE(from), TWICE(covers)); }
template <class S> int32_t stepGun(std::span<int64_t, kGunWords> words, std::span<S, kGunNumbers> numbers, FeedLaws laws, std::span<const uint32_t, 8> state, LifeWords seen, LifeWords covers, uint32_t tick, Random& rng) {
    const SmallMemory memory;
    Stream dice(rng);
    return BOTH(gun)(items(words), items(numbers), items(laws), items(state), TWICE(seen), TWICE(covers), tick, Items(dice));
}

#define FOR(S) \
    static_assert(sizeof(S) == sizeof(int64_t)); \
    template bool soundSkill<S>(int64_t, int64_t, int64_t, S); \
    template bool soundSeenBlow<S>(std::span<const int64_t, 5>); \
    template bool soundSeen<S>(LifeWords); \
    template bool soundOneSeen<S>(LifeWords); \
    template int32_t duelTarget<S>(std::span<const S, 3>, int64_t, int64_t, LifeWords, int64_t); \
    template bool soundBlade<S>(std::span<const int64_t, kBladeWords>, std::span<const S, kBladeNumbers>); \
    template int32_t stepBlade<S>(std::span<int64_t, kBladeWords>, std::span<S, kBladeNumbers>, const BlowRows&, bool, LifeWords, LifeWords, uint32_t, Random&); \
    template bool soundGun<S>(std::span<const int64_t, kGunWords>, std::span<const S, kGunNumbers>); \
    template bool soundGunMemory<S>(std::span<const int64_t, 9>, std::span<const S, 2>); \
    template bool soundShooter<S>(int64_t, int64_t, int64_t, std::span<const S, 10>); \
    template bool soundCovers<S>(LifeWords); \
    template int32_t bestCover<S>(int64_t, std::span<const S, 3>, LifeWords); \
    template int32_t stepGun<S>(std::span<int64_t, kGunWords>, std::span<S, kGunNumbers>, FeedLaws, std::span<const uint32_t, 8>, LifeWords, LifeWords, uint32_t, Random&);
FOR(Fixed)
FOR(FloatReal)
#undef FOR

} // namespace nemi::fledge

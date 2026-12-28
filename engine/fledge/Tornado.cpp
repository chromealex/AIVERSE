#include "Tornado.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using detail::Items;
using detail::ThreadMemory;
using detail::items;
using detail::pick;
using detail::value;

namespace {
template <class V, size_t N> Items flat(std::span<V, N> list) { return {const_cast<std::remove_const_t<V>*>(list.data()), list.size() * 3, sizeof(V) / 3}; }
template <class T> Items one(T& v) { return {&v, 1, sizeof(T)}; }
template <class T, size_t N> Items all(const T (&list)[N]) { return {const_cast<T*>(list), N, sizeof(T)}; }
} // namespace
#define CALL(name) const ThreadMemory memory; return pick<S>(nemi_fdg_tornado_##name, nemi_fdg_tornado_##name##_float)
#define CALL_S(name, ...) const ThreadMemory memory; return std::bit_cast<S>(pick<S>(nemi_fdg_tornado_##name, nemi_fdg_tornado_##name##_float)(__VA_ARGS__))
#define RULE(type) template <class S> type TornadoRules<S>

RULE(S)::envelope(uint64_t age, uint32_t lasts, uint32_t ramp) { CALL_S(envelope, int64_t(age), int64_t(lasts), int64_t(ramp), value(S{})); }
RULE(void)::probes(const Lists& l, std::span<BasicVec3<S>, 5> out) { CALL(probes)(items(l.storm), flat(out)); }
RULE(void)::blow(const Lists& l, std::span<const S, 5> deep, S envelope) {
    CALL(blow)(items(l.storm), items(l.track), items(l.nature), items(l.ticks), items(l.marks), items(deep), value(envelope));
}
RULE(typename TornadoRules<S>::Box)::window(const Lists& l, S radius, Grid grid) {
    Box box{};
    [&] { CALL(window)(items(l.storm), value(radius), items(grid), all(box.at)); }();
    return box;
}
RULE(void)::circle(const Lists& l, S radius, int32_t side, const Box& box, std::span<uint8_t> live) {
    CALL(circle)(items(l.storm), value(radius), side, all(box.at), items(live));
}
RULE(uint32_t)::fire(const Lists& l, int32_t side, const Box& box, std::span<S> cells, Live live) {
    CALL(fire)(items(l.storm), items(l.track), items(l.nature), items(l.marks), items(l.natureDice), side, all(box.at), items(cells), items(live));
}
RULE(size_t)::room(const Lists& l, int32_t side) { CALL(room)(items(l.storm), side); }
RULE(uint32_t)::scour(const Lists& l, GroundLists<S>& ground, Grid grid, const Box& box, Numbers water, Live live) {
    CALL(scour)(items(l.storm), items(l.track), items(l.nature), items(l.marks), ground.side, items(ground.at), items(ground.deep), all(ground.counts),
                items(grid), all(box.at), items(water), items(live));
}
RULE(size_t)::embers(const Lists& l, const NewPieces& p, std::span<S> list, Words words) {
    CALL(embers)(items(l.storm), items(l.track), items(l.nature), items(l.natureDice), int64_t(p.most), int64_t(p.lasts), int64_t(p.owner), int64_t(p.age),
                 one(*p.next), items(list), items(words), p.many, p.mine);
}
RULE(size_t)::debris(const Lists& l, const NewPieces& p, std::span<S> list, Words words) {
    CALL(debris)(items(l.storm), items(l.track), items(l.dice), int64_t(p.most), int64_t(p.lasts), int64_t(p.owner), int64_t(p.age), one(*p.next),
                 items(list), items(words), p.many, p.mine);
}
RULE(void)::raise(std::span<S> list, int32_t step, size_t from, Numbers ground, S up) { CALL(raise)(items(list), step, int32_t(from), items(ground), value(up)); }
RULE(void)::launch(std::span<S> list, int32_t step, size_t from, Places wind, S up) { CALL(launch)(items(list), step, int32_t(from), flat(wind), value(up)); }
RULE(void)::fly(std::span<S> list, Words words, Places wind, Places pull, S seconds) { CALL(fly)(items(list), items(words), flat(wind), flat(pull), value(seconds)); }
RULE(void)::flyEmbers(std::span<S> list, Places wind, Places pull, S seconds) { CALL(fly_embers)(items(list), flat(wind), flat(pull), value(seconds)); }
RULE(size_t)::settle(std::span<S> list, Words words, Places wind, Numbers ground) { CALL(settle)(items(list), items(words), flat(wind), items(ground)); }
RULE(size_t)::glow(std::span<S> list, Words words, Numbers ground) { CALL(glow)(items(list), items(words), items(ground)); }
RULE(bool)::catches(const Lists& owner, std::span<S, 4> cell, S deep) { CALL(catches)(items(owner.nature), items(owner.natureDice), items(cell), value(deep)); }
RULE(S)::harmFar(const Lists& l, bool heat) { CALL_S(harm_far, items(l.storm), items(l.track), items(heat ? l.nature : std::span<S>())); }
RULE(void)::harm(const Lists& l, bool heat, Places places, std::span<S> out) {
    CALL(harm)(items(l.storm), items(l.track), items(heat ? l.nature : std::span<S>()), flat(places), items(out));
}
RULE(void)::move(const Lists& l, int32_t mode, bool loops, uint32_t& next, Places way, Grid grid) {
    CALL(move)(items(l.storm), items(l.track), items(l.dice), mode, loops, one(next), flat(way), items(grid));
}
RULE(void)::lift(std::span<S> things, Words words, Places places, Places wind) { CALL(lift)(items(things), items(words), flat(places), flat(wind)); }
RULE(void)::carry(std::span<S> things, std::span<BasicVec3<S>> places, Places wind, Places pull, S seconds) {
    CALL(carry)(items(things), flat(places), flat(wind), flat(pull), value(seconds));
}
RULE(uint32_t)::drop(std::span<S> things, Words words, std::span<BasicVec3<S>> places, Numbers ground) {
    CALL(drop)(items(things), items(words), flat(places), items(ground));
}

int32_t findGround(std::span<const int32_t> at, int32_t x, int32_t z) {
    const ThreadMemory memory;
    return nemi_fdg_tornado_ground({const_cast<int32_t*>(at.data()), int64_t(at.size())}, x, z);
}

template struct TornadoRules<Fixed>;
template struct TornadoRules<FloatReal>;
} // namespace nemi::fledge

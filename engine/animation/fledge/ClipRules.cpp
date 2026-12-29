#include "engine/animation/fledge/ClipRules.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::fledge {
using namespace detail;

namespace {
static_assert(sizeof(RouteStep) == sizeof(::RouteStep) && offsetof(RouteStep, loop) == offsetof(::RouteStep, loop));
static_assert(sizeof(RouteNow) == sizeof(::RouteNow) && offsetof(RouteNow, time) == offsetof(::RouteNow, time));
static_assert(sizeof(RoutePiece) == sizeof(::RoutePiece) && offsetof(RoutePiece, step) == offsetof(::RoutePiece, step));
static_assert(sizeof(Walker) == sizeof(::Walker) && offsetof(Walker, yaw) == offsetof(::Walker, yaw));

template <class From, class To> struct Rows {
    GivenTexts names;
    std::vector<To> values;
    explicit Rows(const std::map<std::string, From>& from) {
        for (const auto& [name, value] : from) names.list.push_back(detail::given(name)), values.push_back(To(value));
    }
};
}

float clipPhase(float seconds, float whole) { return nemi_fdg_clip_phase(seconds, whole); }

int animationPreference(std::string_view name) {
    const ThreadMemory memory;
    int32_t out = 0;
    if (nemi_fdg_clip_preference(detail::given(name), &out)) throw std::invalid_argument(nemi_fdg_error());
    return out;
}
bool animatesOnCard(int preference, bool now, size_t seen, size_t enter, size_t leave, bool possible) {
    return nemi_fdg_clip_on_card(preference, now, int64_t(seen), int64_t(enter), int64_t(leave), possible);
}
int64_t animationWork(std::span<const int> kinds, std::span<const int64_t> inner, size_t bones) {
    const SmallMemory memory;
    return nemi_fdg_clip_work(items(kinds), items(inner), int64_t(bones));
}
int64_t scaledWork(uint32_t cost, float times) { return nemi_fdg_clip_scaled(cost, times); }

MarkChanges markChanges(const std::map<std::string, uint64_t>& before, const std::map<std::string, uint64_t>& now, const std::map<std::string, bool>& flagsBefore,
                        const std::map<std::string, bool>& flags) {
    const ThreadMemory memory;
    Rows<uint64_t, int64_t> a(before), b(now);
    Rows<bool, uint8_t> c(flagsBefore), d(flags);
    MarkChanges out{std::vector<uint8_t>(now.size()), std::vector<uint8_t>(flags.size())};
    nemi_fdg_clip_changes(a.names, items(std::span(a.values)), b.names, items(std::span(b.values)), c.names, items(std::span(c.values)), d.names, items(std::span(d.values)),
                          items(std::span(out.grown)), items(std::span(out.turned)));
    return out;
}

std::vector<RoutePiece> goRoute(std::span<const RouteStep> steps, RouteNow& now, float seconds) {
    const ThreadMemory memory;
    return copiedAs<RoutePiece>(nemi_fdg_clip_route(items(steps), items(std::span(&now, 1)), seconds));
}
Walker walked(const Walker& walker, const RootSpot& moved) {
    const SmallMemory memory;
    return value(nemi_fdg_clip_walked(value(walker), value(moved)));
}

bool motorStepsPossible(const Real* steps, size_t count) {
    return pick<Real>(nemi_fdg_motor_possible, nemi_fdg_motor_possible_float)(items(std::span(steps, count * 4)));
}
Vec3 motorWish(Vec3 step, Real yaw) { return value(pick<Real>(nemi_fdg_motor_wish, nemi_fdg_motor_wish_float)(value(step), value(yaw))); }
bool motorFair(Vec3 moved, Vec3 wished) { return pick<Real>(nemi_fdg_motor_fair, nemi_fdg_motor_fair_float)(value(moved), value(wished)); }

} // namespace nemi::fledge

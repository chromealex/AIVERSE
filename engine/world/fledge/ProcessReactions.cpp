#include "engine/world/ProcessReactions.h"
#include "engine/core/Staged.h"
#include "engine/fledge/InPlace.h"
#include <bit>

namespace nemi {
using namespace fledge::detail;
using fledge::inPlace;
using fledge::owners;
using fledge::rows;
using fledge::slots;
#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)
namespace {
template <class T> Items held(Pool<T>* pool) { return items(pool->values()); }
template <class T> Items all(std::vector<T>& v) { return items(std::span(v)); }
} // namespace

namespace society {
static_assert(sizeof(NpcTrigger) == sizeof(::SocietyTrigger) && offsetof(NpcTrigger, mode) == offsetof(::SocietyTrigger, mode) &&
              offsetof(NpcTrigger, fired) == offsetof(::SocietyTrigger, fired) && offsetof(NpcTrigger, transition) == offsetof(::SocietyTrigger, turns));

bool valid(const NpcTrigger& t) { return nemi_fdg_society_sound_trigger(std::bit_cast<::SocietyTrigger>(t)); }
bool evaluate(TriggerMode mode, Mask knowledge, Mask topics) { return nemi_fdg_society_knows(int32_t(mode), knowledge, topics); }
bool updateNpcTriggers(World& world, std::uint32_t tick) {
    const auto* triggers = world.readColumn<NpcTrigger>();
    const auto* people = world.readColumn<Person>();
    if (triggers && triggers->size() > kMaxTriggers) return false;
    const auto may = nemi_fdg_society_may_react(rows(triggers), slots(people), owners(people), rows(people), tick);
    if (may != fledge::Changed) return may != fledge::Refused;
    auto* next = world.writeColumn<NpcTrigger>();
    next->prepareParallelWrite();
    nemi_fdg_society_react(held(next), slots(people), owners(people), rows(people), tick);
    return true;
}
} // namespace society

namespace aether {
static_assert(sizeof(FireCoupling) == sizeof(::GasFire) && offsetof(FireCoupling, processedClimateTick) == offsetof(::GasFire, tick) &&
              offsetof(FireCoupling, enabled) == offsetof(::GasFire, on));
static_assert(sizeof(physis::HazardCell) == 4 * sizeof(Real) && offsetof(physis::HazardCell, fire) == sizeof(Real));

bool applyPhysisFire(World& world) {
    const auto* climate = std::as_const(world).resourceConst<physis::State>();
    if (!climate) return false;
    const auto* fires = world.readColumn<FireCoupling>();
    if (!fires || !fires->size()) return true;
    const auto* cells = world.readColumn<GasCell>();
    const auto* dangers = world.readColumn<physis::HazardCell>();
    const auto numbers = [](const Pool<physis::HazardCell>* pool) {
        return items(pool ? std::span(reinterpret_cast<const Real*>(pool->values().data()), pool->size() * 4) : std::span<const Real>());
    };
    std::vector<std::int32_t> who(fires->size()), where(fires->size());
    const auto many = CALL(aether_burning)(owners(fires), rows(fires), slots(cells), owners(cells), rows(cells), slots(dangers), owners(dangers), numbers(dangers),
                                           climate->tick, all(who), all(where));
    if (many < 0) return false;
    if (!many) return true;
    who.resize(std::size_t(many));
    where.resize(std::size_t(many));
    auto* nextFires = world.writeColumn<FireCoupling>();
    auto* nextCells = world.writeColumn<GasCell>();
    CALL(aether_burn)(owners(nextFires), held(nextFires), held(nextCells), slots(dangers), owners(dangers), numbers(dangers), climate->tick, all(who), all(where));
    world.columnTouched<FireCoupling>(who);
    world.columnTouched<GasCell>(where);
    return true;
}

namespace stratification_detail {
bool leans(const Ways& ways, std::span<const std::optional<Sample>> samples, const StratificationSettings& settings, std::vector<Mass>& lean) {
    const std::size_t n = samples.size();
    std::vector<std::int32_t> body(n, -1);
    std::vector<Real> stands(7 * n);
    std::vector<std::uint8_t> warm(n);
    for (std::size_t i = 0; i < n; ++i) {
        if (!samples[i]) continue;
        const Sample& s = *samples[i];
        const Real row[7] = {s.position.x, s.position.y, s.position.z, s.gravity.x, s.gravity.y, s.gravity.z, s.temperature.value_or(Real{})};
        std::copy_n(row, 7, stands.begin() + std::ptrdiff_t(7 * i));
        body[i] = s.body;
        warm[i] = s.temperature.has_value();
    }
    const std::int64_t rules[5] = {settings.buoyancyPermille[0], settings.buoyancyPermille[1], settings.buoyancyPermille[2], settings.thermalPerDegree,
                                   settings.referenceCelsius};
    lean.resize(ways.from.size() * 3);
    return CALL(aether_leans)(items(ways.from), items(ways.to), items(ways.cap), fledge::entities(ways.cells), all(body), all(stands), all(warm), items(std::span(rules)),
                              all(lean));
}
Mass effectiveHead(size_t kind, const Sample& a, const Sample& b, Mass from, Mass to, bool forward, const StratificationSettings& settings) {
    // Two cells and the way between them; only their order counts.
    const Entity cells[2] = {{forward ? 0u : 1u, 1}, {forward ? 1u : 0u, 1}};
    const std::int32_t start[1] = {0}, end[1] = {1};
    const Mass open[1] = {1};
    std::optional<Sample> ends[2] = {a, b};
    ends[1]->body = ends[0]->body;
    std::vector<Mass> lean;
    (void)leans({cells, start, end, open}, ends, settings, lean);
    return nemi_fdg_aether_drives(from, to, lean[kind]);
}
} // namespace stratification_detail
} // namespace aether

namespace lib::worldprocess {
bool validLocalGravity(Vec3 v) { return CALL(pull_sound)(items(inPlace<const Real, 3>(v))); }
std::optional<GravityAxis> granularGravityAxis(Vec3 v, Real deadZone) {
    const auto axis = CALL(pull_falls)(items(inPlace<const Real, 3>(v)), value(deadZone));
    if (axis < 0) return {};
    return GravityAxis(axis);
}
std::optional<std::array<std::int64_t, 3>> localPush(Vec3 v, Real scale) {
    std::array<std::int64_t, 3> out;
    if (!CALL(pull_push)(items(inPlace<const Real, 3>(v)), value(scale), items(std::span(out)))) return {};
    return out;
}
} // namespace lib::worldprocess
} // namespace nemi

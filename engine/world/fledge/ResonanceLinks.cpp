// The C++ side of resonance.fdg: a pulse through the joints of a building.
#include "engine/world/ResonanceLinks.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::lib::mechanics::resonance {

using namespace nemi::fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

std::optional<std::vector<Arrival>> propagate(const World& world, Entity source, Drive drive, Real retention, uint32_t hopLimit) {
    using namespace fracture;
    if (!valid(drive, Resonator{}, {}) || !(retention >= 0_fx && retention <= 1_fx) || hopLimit > kMaxMembers || world.countExisting<Member>() > kMaxMembers ||
        world.countExisting<Bond>() > kMaxBonds)
        return {};
    std::vector<uint64_t> members; // in rising order
    world.eachExistingConst<Member>([&](Entity e, const Member& m) {
        if (world.alive(e) && !m.broken && !m.detached) members.push_back(e.packed());
    });
    std::sort(members.begin(), members.end());
    const auto row = [&](Entity e) {
        const auto at = std::lower_bound(members.begin(), members.end(), e.packed());
        return at != members.end() && *at == e.packed() ? int32_t(at - members.begin()) : -1;
    };
    const int32_t root = row(source);
    if (root < 0) return {};
    std::vector<PulseLink> links;
    world.eachExistingConst<Bond>([&](Entity e, const Bond& b) {
        if (!world.alive(e) || !validBond(b)) return;
        const int32_t first = row(b.first), second = row(b.second);
        if (first >= 0 && second >= 0) links.push_back({.strength = b.strength, .harm = b.damage, .a = first, .b = second});
    });
    std::vector<Real> energy(members.size());
    const ThreadMemory memory;
    const auto seen = CALL(tone_pulse)(int32_t(members.size()), items(std::span(links)), root, int32_t(hopLimit), value(drive.intensity), value(retention),
                                       items(std::span(energy)));
    std::vector<Arrival> out;
    out.reserve(std::size_t(seen.len));
    for (std::int64_t i = 0; i < seen.len; ++i)
        out.push_back({Entity::fromPacked(members[std::size_t(seen.ptr[i].member)]), {drive.frequencyHz, energy[std::size_t(i)]}, uint32_t(seen.ptr[i].hops)});
    return out;
}

} // namespace nemi::lib::mechanics::resonance

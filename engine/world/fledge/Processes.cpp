// The C++ side of processes.fdg and of the processes of the world: imprint, evolve, society, crowd, morph, aether, circuit, echo, granular (.fdg).
#include "engine/core/Staged.h"
#include "engine/world/AetherEcs.h"
#include "engine/world/CircuitEcs.h"
#include "engine/world/CrowdEcs.h"
#include "engine/world/EchoEcs.h"
#include "engine/world/EvolveEcs.h"
#include "engine/world/GranularEcs.h"
#include "engine/world/ImprintEcs.h"
#include "engine/world/MorphEcs.h"
#include "engine/world/SocietyEcs.h"
#include "engine/world/WorldProcesses.h"

#define NEMI_SAME(Cpp, Fdg, a, b, c, d)                                                                                       \
    static_assert(sizeof(Cpp) == sizeof(Fdg) && offsetof(Cpp, a) == offsetof(Fdg, b) && offsetof(Cpp, c) == offsetof(Fdg, d))

namespace nemi {
using namespace fledge::detail;
using fledge::owners;
using fledge::rows;
using fledge::slots;
using fledge::staged;
namespace {
template <class T> Items all(std::vector<T>& v) { return items(std::span(v)); }
template <class T> Items all(const std::vector<T>& v) { return items(std::span(v)); }
} // namespace

namespace imprint {
NEMI_SAME(Cell, ::ImprintCell, residueFade, residue_fade, sampledTick, tick);
NEMI_SAME(Link, ::ImprintLink, transfer, transfer, enabled, on);
NEMI_SAME(Deposit, ::ImprintDeposit, footprint, footprint, enabled, on);
bool advance(World& world, std::uint32_t tick) {
    const auto* links = world.readColumn<Link>();
    const auto* deposits = world.readColumn<Deposit>();
    return staged<Cell>(world, [&](auto slot, auto owner, Items cells) {
        return nemi_fdg_imprint_advance(slot, owner, cells, owners(links), rows(links), owners(deposits), rows(deposits), tick);
    });
}
} // namespace imprint

namespace evolve {
NEMI_SAME(Region, ::EvolveRegion, pollution, pollution, sampledTick, tick);
NEMI_SAME(Pressure, ::EvolvePressure, regression, regression, enabled, on);
bool advance(World& world, std::uint32_t tick) {
    const auto* pressures = world.readColumn<Pressure>();
    return staged<Region>(world, [&](auto slot, auto owner, Items regions) {
        return nemi_fdg_evolve_advance(slot, owner, regions, owners(pressures), rows(pressures), tick);
    });
}
} // namespace evolve

namespace society {
NEMI_SAME(Person, ::SocietyPerson, acceptance, acceptance, sampledTick, tick);
NEMI_SAME(Contact, ::SocietyContact, trust, trust, enabled, on);
NEMI_SAME(Message, ::SocietyMessage, topics, topics, enabled, on);
NEMI_SAME(DisclosureScope, ::SocietyScope, shareTopics, shares, receiveTopics, takes);
bool advance(World& world, std::uint32_t tick) {
    const auto* contacts = world.readColumn<Contact>();
    const auto* messages = world.readColumn<Message>();
    const auto* scopes = world.readColumn<DisclosureScope>();
    return staged<Person>(world, [&](auto slot, auto owner, Items people) {
        return nemi_fdg_society_advance(slot, owner, people, owners(contacts), rows(contacts), owners(messages), rows(messages), slots(scopes),
                                        owners(scopes), rows(scopes), tick);
    });
}
} // namespace society

namespace crowd {
NEMI_SAME(Agent, ::CrowdAgent, allocated, allocated, sampledTick, tick);
NEMI_SAME(Slot, ::CrowdSlot, z, z, enabled, on);
NEMI_SAME(Preference, ::CrowdWish, options, first, enabled, on);
bool advance(World& world, std::uint32_t tick) {
    const auto* places = world.readColumn<Slot>();
    const auto* wishes = world.readColumn<Preference>();
    return staged<Agent>(world, [&](auto slot, auto owner, Items agents) {
        return nemi_fdg_crowd_advance(slot, owner, agents, slots(places), owners(places), rows(places), owners(wishes), rows(wishes), tick);
    });
}
} // namespace crowd

namespace morph {
NEMI_SAME(Node, ::MorphNode, anchored, anchored, sampledTick, tick);
NEMI_SAME(Spring, ::MorphSpring, stiffness, stiffness, enabled, on);
NEMI_SAME(Force, ::MorphForce, z, z, enabled, on);
NEMI_SAME(Impact, ::MorphImpact, applyTick, tick, pending, waits);
bool advanceWithLoad(World& world, std::uint32_t tick, const LoadOf& load) {
    const auto* nodes = world.readColumn<Node>();
    const auto* springs = world.readColumn<Spring>();
    const auto* forces = world.readColumn<Force>();
    const auto* impacts = world.readColumn<Impact>();
    const auto many = [](const auto* pool) { return pool ? int32_t(pool->size()) : 0; };
    const auto turn = nemi_fdg_morph_ready(rows(nodes), many(springs), many(forces), many(impacts), tick);
    if (turn != fledge::Changed) return turn != fledge::Refused;
    std::vector<I> loads;
    if (load) {
        loads.resize(3 * nodes->size());
        const World& read = world;
        for (std::size_t i = 0; i < nodes->size(); ++i) {
            const Node& n = nodes->dataAt(i);
            if (!n.enabled || n.anchored) continue;
            const auto extra = load(read, nodes->entityAt(i), n);
            if (!extra) return false;
            std::copy(extra->begin(), extra->end(), loads.begin() + std::ptrdiff_t(3 * i));
        }
    }
    auto next = fledge::copied(nodes);
    auto pushes = fledge::copied(impacts);
    {
        const ThreadMemory memory;
        if (!nemi_fdg_morph_advance(slots(nodes), owners(nodes), all(next), owners(springs), rows(springs), owners(forces), rows(forces),
                                    owners(impacts), all(pushes), all(loads), tick))
            return false;
    }
    fledge::commit(world, next);
    fledge::commit(world, pushes);
    return true;
}
} // namespace morph

namespace aether {
NEMI_SAME(GasCell, ::GasCell, sampledTick, tick, enabled, on);
NEMI_SAME(GasDuct, ::GasDuct, maximumPerTick, most, enabled, on);
NEMI_SAME(GasFlux, ::GasFlux, oxygen, oxygen, enabled, on);
bool advanceWithLean(World& world, std::uint32_t tick, const LeanOf& lean) {
    const auto* cells = world.readColumn<GasCell>();
    const auto* ducts = world.readColumn<GasDuct>();
    const auto* fluxes = world.readColumn<GasFlux>();
    const std::size_t room = ducts && ducts->size() <= kMaxDucts ? 2 * ducts->size() : 0;
    std::vector<std::int32_t> from(room), to(room);
    std::vector<Mass> cap(room), leans;
    std::int32_t many[1]{};
    {
        const ThreadMemory memory;
        const auto turn = nemi_fdg_aether_ready(slots(cells), owners(cells), rows(cells), owners(ducts), rows(ducts), fluxes ? int32_t(fluxes->size()) : 0,
                                                all(from), all(to), all(cap), items(std::span(many)), tick);
        if (turn != fledge::Changed) return turn != fledge::Refused;
    }
    from.resize(std::size_t(many[0]));
    to.resize(std::size_t(many[0]));
    cap.resize(std::size_t(many[0]));
    if (lean && !lean(world, {cells->owners(), from, to, cap}, leans)) return false;
    auto next = fledge::copied(cells);
    {
        const ThreadMemory memory;
        if (!nemi_fdg_aether_advance(slots(cells), owners(cells), all(next), owners(fluxes), rows(fluxes), all(from), all(to), all(cap), all(leans), tick))
            return false;
    }
    fledge::commit(world, next);
    return true;
}
bool advance(World& world, std::uint32_t tick) { return advanceWithLean(world, tick, {}); }
} // namespace aether

namespace circuit {
NEMI_SAME(Node, ::CircuitNode, drive, drive, sampledTick, tick);
NEMI_SAME(Wire, ::CircuitWire, to, target, enabled, on);
NEMI_SAME(Gate, ::CircuitGate, operation, op, enabled, on);
bool advance(World& world, std::uint32_t tick, PowerCache& cache, lib::PowerAllocationActivity* activity) {
    const auto* wires = world.readColumn<Wire>();
    const auto* gates = world.readColumn<Gate>();
    const auto* nodes = world.readColumn<Node>();
    const std::size_t n = nodes && nodes->size() <= kMaxNodes ? nodes->size() : 0;
    const std::size_t ways = wires && wires->size() <= kMaxWires ? 2 * wires->size() : 0;
    std::int32_t topology[3]{}, counts[4]{};
    lib::PowerNet net;
    // A step that is refused before it looks at the net must not forget the last one.
    PowerCache fresh;
    const bool other = cache.memberIds.size() != n;
    if (other) fresh.memberIds.assign(n, -1);
    PowerCache& use = other ? fresh : cache;
    const bool good = staged<Node>(world, [&](auto slot, auto owner, Items next) {
        use.rows.prepare(n);
        use.rows.parts.prepare(n, ways);
        net.prepare(n, ways);
        auto& last = use.rows.last;
        auto& parts = use.rows.parts;
        return nemi_fdg_circuit_advance(slot, owner, next, rows(wires), owners(wires), rows(gates), owners(gates), all(use.memberIds), all(parts.edges),
                                        all(parts.labels), items(std::span(parts.count)), all(net.gives), all(net.takes), all(net.works), all(net.first),
                                        all(net.to), all(net.powered), all(last.gives), all(last.takes), all(last.works), all(last.first), all(last.to),
                                        all(last.powered), all(use.rows.labels), items(std::span(use.rows.known)), tick, items(std::span(topology)),
                                        items(std::span(counts)));
    });
    if (!counts[0]) return good; // nobody looked at the net
    use.rows.last = std::move(net);
    if (other) cache = std::move(fresh);
    if (good && activity)
        *activity = {std::size_t(topology[2]), std::size_t(counts[1]), std::size_t(counts[2]), std::size_t(topology[0]), std::size_t(counts[3])};
    return good;
}
} // namespace circuit

namespace echo {
NEMI_SAME(AcousticPortal, ::EchoPortal, loss, loss, enabled, on);
NEMI_SAME(AcousticEmitter, ::EchoEmitter, intensity, loudness, enabled, on);
NEMI_SAME(AcousticReceiver, ::EchoReceiver, threshold, threshold, enabled, on);
NEMI_SAME(AcousticHearing, ::EchoHearing, sampledTick, tick, valid, valid);
static_assert(sizeof(AcousticZone) == sizeof(::EchoZone));
bool propagate(World& world, std::uint32_t tick) {
    auto* hearings = world.prepareExistingWrite<AcousticHearing>();
    if (!hearings) return true;
    const auto* zones = world.readColumn<AcousticZone>();
    const auto* portals = world.readColumn<AcousticPortal>();
    const auto* emitters = world.readColumn<AcousticEmitter>();
    const auto* receivers = world.readColumn<AcousticReceiver>();
    const ThreadMemory memory;
    return nemi_fdg_echo_propagate(slots(zones), owners(zones), rows(zones), owners(portals), rows(portals), owners(emitters), rows(emitters),
                                   slots(receivers), owners(receivers), rows(receivers), owners(hearings), items(hearings->values()), tick);
}
} // namespace echo

namespace granular {
NEMI_SAME(Source, ::GranularSource, delta, delta, enabled, on);
namespace {
struct Grains {
    std::vector<::GranularField> fields;
    std::vector<I> mass;
    std::vector<std::uint8_t> solid;
    void add(const Field& f) {
        ::GranularField row{};
        const std::size_t cells = std::size_t(f.width) * f.height;
        row.capacity = f.capacity;
        row.first = std::int32_t(mass.size());
        row.width = f.width;
        row.height = f.height;
        row.tick = f.sampledTick;
        row.on = f.enabled;
        row.whole = f.width <= kMaxDimension && f.height <= kMaxDimension && f.mass.size() == cells && f.solid.size() == cells;
        fields.push_back(row);
        if (!row.whole) return;
        mass.insert(mass.end(), f.mass.begin(), f.mass.end());
        solid.insert(solid.end(), f.solid.begin(), f.solid.end());
    }
    void take(std::size_t i, Field& f, std::uint32_t tick) const {
        const auto first = mass.begin() + fields[i].first;
        std::copy(first, first + std::ptrdiff_t(f.mass.size()), f.mass.begin());
        f.sampledTick = tick;
    }
    void settle(std::size_t i, std::uint32_t tick, Way way, SettlementActivity* activity = nullptr) {
        std::int64_t work[6]{};
        if (way != Way::None)
            nemi_fdg_granular_settle(all(fields), std::int32_t(i), all(mass), all(solid), std::int32_t(way), tick, items(std::span(work)));
        if (activity)
            *activity = {std::size_t(work[0]), std::size_t(work[1]), std::size_t(work[2]), std::size_t(work[3]), std::size_t(work[4]), work[5]};
    }
};
} // namespace
bool valid(const Field& f) {
    Grains g;
    g.add(f);
    return nemi_fdg_granular_sound(all(g.fields), all(g.mass), all(g.solid));
}
bool settle(Field& f, std::uint32_t tick, SettlementActivity* activity, Way way) {
    const ThreadMemory memory;
    Grains g;
    g.add(f);
    if (!nemi_fdg_granular_sound(all(g.fields), all(g.mass), all(g.solid))) return false;
    g.settle(0, tick, way, activity);
    g.take(0, f, tick);
    return true;
}
bool advance(World& world, std::uint32_t tick, const WayOf& way) {
    const auto* fields = world.readColumn<Field>();
    const auto* sources = world.readColumn<Source>();
    const std::size_t n = fields ? fields->size() : 0;
    if (n > kMaxFields) return false;
    Grains g;
    for (std::size_t i = 0; i < n; ++i) g.add(fields->dataAt(i));
    {
        const ThreadMemory memory;
        const auto turn = nemi_fdg_granular_ready(slots(fields), owners(fields), all(g.fields), owners(sources), rows(sources), all(g.mass), all(g.solid), tick);
        if (turn != fledge::Changed) return turn != fledge::Refused;
    }
    std::vector<Entity> own;
    for (std::size_t i = 0; i < n; ++i) {
        own.push_back(fields->entityAt(i));
        if (!g.fields[i].on) continue;
        const auto to = way ? way(world, own[i]) : std::optional(Way::Down);
        if (!to) return false;
        g.settle(i, tick, *to);
    }
    if (!world.prepareExistingWrite<Field>()) return false;
    for (std::size_t i = 0; i < n; ++i) g.take(i, world.get<Field>(own[i]), tick);
    return true;
}
} // namespace granular

namespace lib::worldprocess {
namespace {
struct Ends {
    std::vector<std::int32_t> from, to;
    std::vector<I> cap;
    // A place that is no int is one that does not exist.
    static std::int32_t place(std::size_t v) { return v > std::size_t(INT32_MAX) ? -1 : std::int32_t(v); }
    void add(std::size_t a, std::size_t b, I c) {
        from.push_back(place(a));
        to.push_back(place(b));
        cap.push_back(c);
    }
};
std::vector<bool> bits(const std::vector<std::uint8_t>& v) { return {v.begin(), v.end()}; }
} // namespace

std::vector<bool> supported(std::size_t n, const std::vector<bool>& anchor, const std::vector<Edge>& bonds) {
    if (anchor.size() != n) return {};
    Ends e;
    for (const auto& b : bonds)
        if (b.a < n && b.b < n && b.a != b.b && b.strength > 0) {
            e.add(b.a, b.b, 0);
            e.add(b.b, b.a, 0);
        }
    std::vector<std::uint8_t> live(anchor.begin(), anchor.end());
    const ThreadMemory memory;
    nemi_fdg_process_reach(all(live), all(e.from), all(e.to));
    return bits(live);
}
bool spread(std::vector<I>& mass, std::size_t places, const std::vector<Flow>& flows, const std::vector<I>& lean, DiffusionActivity* activity) {
    Ends e;
    for (const auto& f : flows) e.add(f.from, f.to, f.cap);
    std::int32_t work[3]{};
    const ThreadMemory memory;
    if (!nemi_fdg_process_spread(all(mass), std::int32_t(places), all(e.from), all(e.to), all(e.cap), all(lean), items(std::span(work)))) return false;
    if (activity) *activity = {flows.size(), std::size_t(work[0]), std::size_t(work[1]), std::size_t(work[2])};
    return true;
}
bool diffuse(std::vector<I>& mass, const std::vector<Flow>& flows) { return spread(mass, mass.size(), flows); }
bool relax(I& pos, I rest, I stiffness) { return nemi_fdg_process_relax(pos, rest, stiffness, &pos) == 0; }
std::vector<I> audibility(std::size_t n, std::size_t source, I power, const std::vector<AcousticEdge>& edges) {
    if (source >= n) return {};
    Ends e;
    for (const auto& x : edges) e.add(x.from, x.to, x.loss);
    const ThreadMemory memory;
    fl_arr_long out{};
    if (nemi_fdg_process_loudness(std::int32_t(n), std::int32_t(source), power, all(e.from), all(e.to), all(e.cap), &out) != 0) return {};
    return copiedAs<I>(out);
}
std::vector<I> assignSlots(const std::vector<std::vector<std::size_t>>& preferences, std::size_t slots) {
    std::vector<std::int32_t> first{0}, wish;
    for (const auto& list : preferences) {
        for (const auto s : list) wish.push_back(Ends::place(s));
        first.push_back(std::int32_t(wish.size()));
    }
    const ThreadMemory memory;
    const auto out = copiedAs<std::int32_t>(nemi_fdg_process_given(all(first), all(wish), std::int32_t(slots)));
    return {out.begin(), out.end()};
}
bool erode(I& depth, I wear) {
    if (depth < 0 || wear < 0) return false;
    return nemi_fdg_process_aged(depth, wear, 1, &depth) == 0;
}
std::vector<bool> energize(std::size_t n, const std::vector<bool>& sources, const std::vector<std::pair<std::size_t, std::size_t>>& wires) {
    if (sources.size() != n) return {};
    Ends e;
    for (const auto& [a, b] : wires) e.add(a, b, 0);
    std::vector<std::uint8_t> live(sources.begin(), sources.end());
    const ThreadMemory memory;
    if (!nemi_fdg_process_reach(all(live), all(e.from), all(e.to))) return {};
    return bits(live);
}
bool settle(std::vector<I>& cells, std::size_t width, std::size_t height, I capacity) {
    if (width > std::size_t(INT32_MAX) || height > std::size_t(INT32_MAX)) return false;
    return nemi_fdg_process_fall(all(cells), std::int32_t(width), std::int32_t(height), capacity);
}
bool age(I& durability, I lossPerTick, I ticks) { return nemi_fdg_process_aged(durability, lossPerTick, ticks, &durability) == 0; }
std::vector<bool> shareKnowledge(std::vector<bool> known, const std::vector<std::pair<std::size_t, std::size_t>>& contacts) {
    const auto start = known;
    for (const auto& [from, to] : contacts) {
        if (from >= known.size() || to >= known.size()) return {};
        if (start[from]) known[to] = true;
    }
    return known;
}
} // namespace lib::worldprocess
} // namespace nemi

// Seats, damage and roads of vehicles over vehicle_seats.fdg, vehicle_harm.fdg and road_grip.fdg. The digests come from the C++ that they took the
// place of.
#include "engine/core/Hash.h"
#include "engine/mechanics/VehicleSeats.h"
#include "engine/mechanics/VehicleSurfaces.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
long steps = 0, refused = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }
Vec3 point(int64_t low, int64_t high) {
    const auto x = part(low, high), y = part(low, high), z = part(low, high);
    return {x, y, z};
}

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(v.bits()); }
void add(Vec3 v) { add(v.x); add(v.y); add(v.z); }
void add(const std::vector<VehicleEvent>& events) { for (const auto& e : events) for (const auto v : {int64_t(e.kind), e.subject, e.actor, e.value}) add(uint64_t(v)); }
VehicleState vehicle() {
    VehicleState v;
    v.position = point(-5000, 5000);
    v.velocity = once(2) ? Vec3{} : point(-300, 300);
    v.yaw = part(-50, 50);
    return v;
}

void harm() {
    VehicleDamageDef d;
    const auto many = pick(once(20) ? 0 : 1, once(200) ? 33 : 6);
    for (int64_t i = 1; i <= many; ++i) {
        VehicleZoneDef z;
        z.id = once(300) ? 1 : i * 2;
        z.center = point(-300, 300);
        z.half = point(once(300) ? 0 : 1, 200);
        z.health = pick(once(300) ? 0 : 1, 1000);
        z.armor = part(0, once(300) ? 10001 : 200);
        z.critical = once(3);
        for (auto n = pick(0, once(200) ? 9 : 3); n > 0; --n) z.penalties.push_back({VehicleStat(pick(0, once(400) ? 5 : 4)), part(0, once(400) ? 101 : 100)});
        d.zones.push_back(z);
    }
    add(uint64_t(valid(d)));
    auto s = makeVehicleDamage(d);
    if (once(100) && !s.zones.empty()) s.zones.begin()->second.health += 1;
    if (once(100)) s.zones[77] = {1, false};
    uint32_t tick = uint32_t(pick(0, 9));
    int64_t next = 0;
    for (int i = 0; i < 40; ++i) {
        std::vector<VehicleDamageInput> in(size_t(pick(0, 5)));
        for (auto& x : in) x = {++next, once(2) ? 0 : pick(1, 7) * 2, point(-600, 600), once(4) ? pick(-400, 0) : pick(0, 400)};
        if (once(4) && in.size() > 1) std::swap(in[0].id, in[1].id);
        if (once(200) && in.size() > 1) in[0].id = in[1].id;
        if (once(20) && !in.empty()) in[0].id = 1;
        const auto out = stepVehicleDamage(d, s, tick, in);
        ++steps;
        add(uint64_t(out.has_value()));
        if (!out) ++refused;
        else add(*out);
        for (const auto& [id, z] : s.zones) { add(uint64_t(id)); add(uint64_t(z.health)); add(uint64_t(z.destroyed)); }
        for (const auto v : {s.lastInput, int64_t(s.lastTick), int64_t(s.disabled), int64_t(s.initialized)}) add(uint64_t(v));
        const auto p = vehiclePerformance(d, s);
        for (const auto v : {p.engine, p.grip, p.steering, p.brakes, p.lift}) add(v);
        add(uint64_t(vehicleZoneAt(d, point(-600, 600))));
        const auto v = vehicle();
        const auto at = point(-900, 900);
        add(vehicleLocalPoint(v, at));
        add(vehicleWorldPoint(v, at));
        tick += uint32_t(once(100) ? 0 : pick(1, 3));
    }
}

void seats() {
    VehicleSeatsDef d;
    const auto many = pick(once(50) ? 0 : 1, once(200) ? 33 : 5);
    for (int64_t i = 1; i <= many; ++i) {
        VehicleSeatDef x;
        x.id = once(300) ? 1 : i * 3;
        x.role = VehicleSeatRole(pick(0, once(400) ? 3 : 2));
        x.entry = point(-200, 200);
        x.enterRadius = part(once(400) ? 0 : 50, 400);
        for (auto n = pick(0, once(300) ? 17 : 3); n > 0; --n) x.exits.push_back(point(-300, 300));
        d.seats.push_back(x);
    }
    d.maxEnterSpeed = part(once(400) ? -1 : 0, 400);
    d.maxExitSpeed = part(0, 500);
    add(uint64_t(valid(d)));
    VehicleSeatState s;
    if (once(100)) s.occupants[99] = 1;
    uint32_t tick = uint32_t(pick(0, 9));
    int64_t next = 0;
    for (int i = 0; i < 40; ++i) {
        const auto v = vehicle();
        std::vector<VehicleSeatRequest> in(size_t(pick(0, 5)));
        for (auto& x : in) {
            const auto entry = d.seats.empty() ? v.position : vehicleWorldPoint(v, d.seats[size_t(pick(0, many - 1))].entry);
            x = {++next, pick(1, 6), VehicleSeatAction(pick(0, 5)), once(2) ? 0 : pick(1, once(9) ? 7 : 5) * 3, VehicleSeatRole(pick(0, 2)), entry + point(-60, 60), pick(0, 2)};
        }
        if (once(4) && in.size() > 1) std::swap(in[0].id, in[1].id);
        if (once(200) && in.size() > 1) in[0].id = in[1].id;
        if (once(20) && !in.empty()) in[0].id = 1;
        const auto out = stepVehicleSeats(d, s, tick, v, in, [&](Vec3 at, int64_t actor) { add(at); add(uint64_t(actor)); return !once(3); });
        ++steps;
        add(uint64_t(out.has_value()));
        if (!out) ++refused;
        else {
            add(out->events);
            for (const auto& e : out->exits) { add(uint64_t(e.actor)); add(uint64_t(e.seat)); add(e.position); }
        }
        for (const auto& [seat, actor] : s.occupants) { add(uint64_t(seat)); add(uint64_t(actor)); }
        for (const auto x : {s.team, s.lastRequest, int64_t(s.lastTick), int64_t(s.locked), int64_t(s.initialized), vehicleDriver(d, s), vehicleSeatOf(s, 2)}) add(uint64_t(x));
        add(uint64_t(valid(s)));
        tick += uint32_t(once(100) ? 0 : pick(1, 3));
    }
}

void roads() {
    auto t = defaultVehicleSurfaces();
    for (const auto& x : t.surfaces) { add(uint64_t(x.id)); Hasher h; h.str(x.name); add(h.value()); add(x.grip); add(x.rolling); }
    add(uint64_t(valid(t)));
    for (int64_t i = 0, n = pick(0, 5); i < n; ++i) t.surfaces.push_back({t.surfaces.back().id + pick(once(100) ? 0 : 1, 5), once(100) ? "ice" : "own" + std::to_string(i), part(0, once(100) ? 401 : 400), part(0, 1600)});
    add(uint64_t(valid(t)));
    std::vector<VehicleSurfaceZone> zones(size_t(pick(0, 12)));
    for (auto& z : zones) { z.minX = part(-3000, 3000); z.minZ = part(-3000, 3000); z.maxX = z.minX + part(0, 3000); z.maxZ = z.minZ + part(0, 3000); z.surface = pick(0, 25); }
    VehicleControllerDef d;
    if (once(10)) d.kind = VehicleKind::Hover;
    for (int i = 0; i < 30; ++i) {
        auto v = vehicle();
        v.position = point(-3000, 3000);
        VehicleContacts k;
        k.grounded = !once(3);
        vehicleWheelSurfaces(d, v, t, zones, k, once(2) ? 0 : pick(-1, 25), once(9) ? Real{} : part(10, 300));
        ++steps;
        for (const auto& w : k.wheels) { add(uint64_t(w.grounded)); add(w.grip); add(w.rolling); add(w.height); add(uint64_t(w.surface)); }
        const auto x = part(-3000, 3000), z = part(-3000, 3000);
        add(uint64_t(vehicleSurfaceAt(zones, x, z, 3)));
        const auto* found = vehicleSurface(t, pick(-1, 30));
        add(uint64_t(found ? found - t.surfaces.data() : -1));
        add(uint64_t(vehicleSurfaceId(t, "mud")));
    }
}

} // namespace

int main(int argc, char** argv) {
    const uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const int runs = std::atoi(argv[2]);
    const struct { const char* name; void (*run)(); } all[] = {{"harm", harm}, {"seats", seats}, {"roads", roads}};
    for (const auto& part : all) {
        const auto start = std::chrono::steady_clock::now();
        const long before = steps, off = refused;
        for (int i = 0; i < runs; ++i) {
            state = splitMix64(seed * 1000003 + uint64_t(i));
            sum = 0;
            part.run();
            if (argc < 4) std::printf("%s %d %llx\n", part.name, i, (unsigned long long)sum);
        }
        if (argc > 3) std::printf("%s %.1f us\n", part.name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / runs);
        else std::printf("%s steps %ld refused %ld\n", part.name, steps - before, refused - off);
    }
}

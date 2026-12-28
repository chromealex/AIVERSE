// The Fledge code of the computer player (games/bunker-wars/fledge) without a simulation: made-up battles, the orders that AI6 gives in
// them, and the losses at towers. The recorded numbers are of the code whose matches were the same, to the bit, as those of the C++ before it.
#include "games/bunker-wars/fledge/Call.h"
#include "engine/core/Fixed.h"
#include <algorithm>
#include <array>
#include <cstdio>

using namespace nemi;
using namespace nemi::fledge::detail;
using namespace nemi_bunker_wars_c;

namespace {
int failed = 0;
void check(bool ok, const char* what) {
    if (ok) return;
    std::printf("FAILED: %s\n", what);
    ++failed;
}

struct Dice {
    uint64_t state;
    int operator()(int from, int to) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        return from + int((state >> 33) % uint64_t(to - from + 1));
    }
};

template <class S> S part(int a, int b) { return S(Fixed::fromRatio(a, b)); }

template <class S> struct Battle {
    struct Scene { S time, row, release; int32_t rows, slots, me, spare; } scene;
    struct Spot { S defense, next, production, screen; int32_t kind, owner, role, level, units, room, leaving, on; };
    struct Plan { int32_t upgrading, dominates, hill, next, house, tower, smithy, cost, houseCost, towerCost, smithyCost, smithies; };
    struct Gun { S x, z, range, cooldown; int32_t shoots, spare; };
    struct Side { S damage, speed, morale; int32_t alive, neutral, team, units, room, smithies, level, unit; };
    struct March { S nearest, farthest, length; int32_t id, owner, from, to, outside, inside, fake, spare; };
    struct Mind {
        S safety, reserve, scan, defendTime, tower, smithy, distance, upgradeAfter, frostEvery, frostRest, develop, near, far, hill;
        int32_t least, attacks, defenses, oneUpgrade, structured, converts, frostAttacks, frostDefenses, custom, mode, state, target, attacking, own, players, spare;
    } mind;
    struct State { S available, attackComing, defenseComing, attack, defense; int32_t coming, attackers, defenders, enemy; };
    struct Times { S list[4]; };
    struct Corner { S x, z; };
    struct Order { S wait; int32_t kind, from, to, units; };
    std::vector<Spot> spots;
    std::vector<Plan> plans;
    std::vector<Gun> guns;
    std::vector<Side> sides;
    std::vector<March> marches;
    std::vector<uint8_t> allied, open;
    std::vector<S> length, after, factor, hill;
    std::vector<int32_t> at, cover, beside, reserved, coming, slots, side;
    std::vector<Corner> corners;
    std::vector<Times> times;

    Battle(uint64_t seed) {
        Dice dice{seed};
        const int n = 10, players = 3;
        scene = {part<S>(dice(40, 4000), 20), part<S>(7, 4), part<S>(40, 1), dice(0, 1), players + 1, 1, 0};
        const int mode = dice(0, 2);
        for (int i = 0; i < n; ++i) {
            const int role = dice(1, 3), units = dice(0, 60);
            spots.push_back({part<S>(dice(8, 16), 10), part<S>(dice(10, 18), 10), part<S>(dice(0, 20), 10), part<S>(dice(0, 900), 10), 5, dice(0, players), role,
                             dice(1, 4), units, dice(20, 80), dice(0, 9), dice(0, 9) > 0});
            plans.push_back({dice(0, 9) == 0, mode == 1 && dice(0, 2) == 0, mode == 2 && i == 4, dice(-1, 9), role == 1 ? -1 : 11, role == 2 ? -1 : 12, role == 3 ? -1 : 13,
                             dice(5, 30), dice(5, 30), dice(5, 30), dice(5, 30), dice(0, 3)});
            guns.push_back({part<S>(dice(0, 640), 10), part<S>(dice(0, 640), 10), part<S>(dice(40, 90), 10), part<S>(dice(3, 15), 10), role == 2, 0});
        }
        for (int i = 0; i <= players; ++i)
            sides.push_back({part<S>(dice(8, 14), 10), part<S>(dice(15, 40), 10), S{}, 1, i == 0, i, dice(20, 200), 300, dice(0, 5), 0, 1});
        for (int a = 0; a <= players; ++a)
            for (int b = 0; b <= players; ++b) allied.push_back(a == b || (seed % 4 == 0 && a + b == 5 && a && b));
        at.push_back(0);
        length.assign(n * n, S(Fixed::fromInt(-1)));
        open.assign(n * n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                if (i < j && dice(0, 5) > 0) {
                    const Gun &a = guns[size_t(i)], &b = guns[size_t(j)];
                    corners.push_back({a.x, a.z});
                    corners.push_back({part<S>(dice(0, 640), 10), part<S>(dice(0, 640), 10)});
                    corners.push_back({b.x, b.z});
                    length[size_t(i * n + j)] = length[size_t(j * n + i)] = part<S>(dice(80, 900), 10);
                    open[size_t(i * n + j)] = open[size_t(j * n + i)] = dice(0, 9) > 0;
                }
                at.push_back(int32_t(corners.size()));
            }
        for (int i = dice(0, 8); i > 0; --i) {
            const int from = dice(0, n - 1), way = dice(80, 600), left = dice(1, way);
            marches.push_back({part<S>(left, 10), part<S>(left + 20, 10), part<S>(way, 10), i, dice(1, players), from, (from + dice(1, n - 1)) % n, dice(1, 40), dice(0, 12), 0, 0});
        }
        cover.assign(n * n * n, -1);
        beside.assign(n, -1);
        coming.assign(size_t(n * scene.slots), 0);
        times.resize(n);
        for (int i = 0; i < n; ++i) {
            reserved.push_back(dice(0, 9) == 0 ? 5 : 0);
            after.push_back(part<S>(dice(0, 4) == 0 ? 60 : 0, 1));
            factor.push_back(part<S>(dice(8, 12), 10));
        }
        for (int i = 1; i <= players; ++i) {
            slots.push_back(i);
            hill.push_back(part<S>(dice(0, 200), 1));
        }
        side = {2, 5};
        const int own = int(std::count_if(spots.begin(), spots.end(), [](const Spot& s) { return s.owner == 1; }));
        mind = {part<S>(dice(0, 4), 4), part<S>(dice(0, 2), 2), part<S>(1, 1), part<S>(dice(5, 15), 10), part<S>(1, 1), part<S>(1, 1), part<S>(1, 1), part<S>(20, 1),
                part<S>(20, 1), part<S>(2, 1), part<S>(40, 1), part<S>(5, 1), part<S>(60, 1), part<S>(300, 1),
                dice(4, 16), dice(0, 3), dice(0, 3), dice(0, 1), dice(0, 1), dice(0, 3) > 0, 1, 1, dice(0, 2), mode, dice(0, 2), 3, dice(0, 3) > 0, own, players, 0};
    }

    template <class T> static Items in(const std::vector<T>& list) { return items(std::span<const T>(list)); }

    std::vector<Order> orders() {
        const auto known = copiedAs<State>(pick<S>(nemi_bw_look, nemi_bw_look_float)(value(scene), in(spots), in(plans), in(guns), in(sides), in(marches), in(allied),
            in(length), in(open), in(at), in(corners), in(cover), in(beside), in(reserved), value(mind.near), in(coming), in(times)));
        check(known.size() == spots.size(), "a state for each point");
        return copiedAs<Order>(pick<S>(nemi_bw_think, nemi_bw_think_float)(value(scene), in(spots), in(plans), in(guns), in(sides), in(marches), in(allied),
            in(length), in(open), in(at), in(corners), in(cover), in(beside), value(mind), in(known), in(coming), in(after), in(factor), in(slots), in(hill), in(side)));
    }

    std::vector<int> losses(int from, int to, int count) {
        const auto row = pick<S>(nemi_bw_losses, nemi_bw_losses_float)(value(scene), in(spots), in(guns), in(sides), in(allied), in(length), in(open), in(at), in(corners),
            in(cover), in(beside), from, to, count, 1);
        return {row.ptr, row.ptr + row.len};
    }
};
} // namespace

int main() {
    const BunkerWarsMemory memory;
    uint64_t digest = 0xCBF29CE484222325u;
    const auto mix = [&](int64_t v) { digest = (digest ^ uint64_t(v)) * 0x100000001B3u; };
    std::array<int, 4> kinds{};
    int same = 0;
    constexpr int kBattles = 600;
    for (int seed = 1; seed <= kBattles; ++seed) {
        Battle<Fixed> exact{uint64_t(seed)};
        Battle<FloatReal> quick{uint64_t(seed)};
        const auto a = exact.orders();
        const auto b = quick.orders();
        bool alike = a.size() == b.size();
        for (size_t i = 0; i < a.size(); ++i) {
            const auto& o = a[i];
            mix(int64_t(o.wait.bits())), mix(o.kind), mix(o.from), mix(o.to), mix(o.units);
            ++kinds.at(size_t(o.kind));
            alike = alike && o.kind == b[i].kind && o.from == b[i].from && o.to == b[i].to && o.units == b[i].units;
            if (o.kind == 0 || o.kind == 2) check(o.units > 0 && exact.spots[size_t(o.from)].owner == 1 && o.units <= 80, "a group comes out of an own point");
        }
        same += alike;
        const auto lost = exact.losses(1, 2, 30);
        int sum = 0;
        for (size_t i = 1; i + 1 < lost.size(); i += 2) sum += lost[i + 1];
        check(sum == lost[0], "the losses are the sum of those at each tower");
        for (int n : lost) mix(n);
        // a table that is filled already gives the same
        check(exact.losses(1, 2, 30) == lost && exact.losses(2, 1, 30) == lost, "losses are the same again and the other way");
    }
    std::printf("orders: %d sends, %d upgrades, %d later, %d states; as doubles %d of %d alike; digest %016llx\n", kinds[0], kinds[1], kinds[2], kinds[3], same, kBattles,
                static_cast<unsigned long long>(digest));
    check(kinds[0] > 50 && kinds[1] > 50 && kinds[2] > 20 && kinds[3] > 5, "battles of every kind");
    check(same > kBattles * 9 / 10, "both numbers of the simulation decide alike");
    check(digest == 0x813ac4654706c915u, "recorded orders");
    std::puts(failed ? "FAILED" : "ok");
    return failed ? 1 : 0;
}

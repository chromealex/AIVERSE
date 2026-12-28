// The Fledge code of the computer player (games/bunker-wars/fledge) without a simulation: made-up battles, what AI6, Bishop and
// Ashley decide in them, and the losses at towers. The recorded numbers are of the code whose matches were the same, to the bit, as those of the C++ before it.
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
    struct Gun { S x, height, z, range, cooldown; int32_t shoots, spare; };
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
            guns.push_back({part<S>(dice(0, 640), 10), S{}, part<S>(dice(0, 640), 10), part<S>(dice(40, 90), 10), part<S>(dice(3, 15), 10), role == 2, 0});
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
        const auto known = copiedAs<State>(ask(pick<S>(nemi_bw_look, nemi_bw_look_float), in(reserved), value(mind.near), in(coming), in(times)));
        check(known.size() == spots.size(), "a state for each point");
        return copiedAs<Order>(ask(pick<S>(nemi_bw_think, nemi_bw_think_float), value(mind), in(known), in(coming), in(after), in(factor), in(slots), in(hill), in(side)));
    }

    template <class F, class... More> auto ask(F function, const More&... more) {
        return function(value(scene), in(spots), in(plans), in(guns), in(sides), in(marches), in(allied), in(length), in(open), in(at), in(corners), in(cover), in(beside), more...);
    }

    struct Scan { S list[8]; };
    struct Outlook { S list[4]; int32_t point, attacked, own, spare; };
    struct Planner {
        S attackShare, defenseShare, attackDelay, defenseDelay, breeds, pause, mistake;
        int32_t attackLeast, defenseLeast, attackPoints, defensePoints, extra, mostAttacks, attacks, everything, supports, morale, picked, helps, converts, denied;
    };
    struct Errand { S wait; int32_t task, kind, from, to, units, spare; };
    struct Step { int32_t kind, from, to, units; };

    // The groups that Bishop plans and what it builds, as numbers
    std::vector<int64_t> bishop(Dice dice) {
        Planner m{part<S>(dice(5, 50), 1), part<S>(dice(5, 50), 1), part<S>(1, 2), part<S>(1, 2), part<S>(2, 1), part<S>(1, 2), part<S>(dice(0, 3), 10),
                  dice(1, 8), dice(1, 8), dice(0, 3), dice(0, 3), dice(0, 4), dice(0, 2), 0, dice(0, 9) == 0, 1, 1, dice(0, 9) == 0, 1, dice(0, 1), dice(0, 3)};
        std::vector<Outlook> outlook(spots.size());
        const std::vector<int32_t> ignore(size_t(dice(0, 1)), 7), sources{1, 2, 3, 4}, targets(size_t(dice(0, 1)), 5);
        const auto scans = copiedAs<Scan>(ask(pick<S>(nemi_bw_scan, nemi_bw_scan_float), value(m.breeds), value(m.attackDelay), in(ignore), in(outlook)));
        check(scans.size() + ignore.size() == spots.size(), "a look at each point but the ignored");
        outlook.resize(scans.size());
        const auto clusters = copiedAs<int32_t>(ask(pick<S>(nemi_bw_clusters, nemi_bw_clusters_float), value(m.mistake), in(scans), in(outlook)));
        std::vector<int32_t> reserved(scans.size(), 0), tasked(spots.size(), 0), tally{0, 0};
        std::vector<int64_t> out;
        for (const int job : {0, 1})
            for (const auto& e : copiedAs<Errand>(ask(pick<S>(nemi_bw_plan, nemi_bw_plan_float), value(m), job, in(scans), in(outlook), in(clusters), in(reserved),
                                                      in(tasked), in(sources), in(targets), in(ignore), in(tally)))) {
                out.insert(out.end(), {int64_t(e.wait.bits()), e.kind, e.from, e.to, e.units});
                check(spots[size_t(e.from)].owner == 1 && tasked[size_t(e.to)] == 1, "a group of an own point, and its target is known");
            }
        const auto built = ask(pick<S>(nemi_bw_build, nemi_bw_build_float), value(m), in(scans), in(outlook), in(reserved));
        out.insert(out.end(), built.ptr, built.ptr + built.len);
        return out;
    }

    struct Spell {
        S range, duration, percent, amount, castTime, towerRange, mapWidth, mapHeight, viewX, viewZ, viewWidth, viewHeight, luckX, luckZ;
        int32_t skill, levels, role, level, mostMorale, spare;
    };
    struct Aim { S x, height, z; int32_t point, other; };

    // Where skill `skill` is cast by two looks at the same battle, the second one with fewer units about, and what goes with casts
    std::vector<int64_t> skill(int skill, Dice dice) {
        const auto known = copiedAs<State>(ask(pick<S>(nemi_bw_look, nemi_bw_look_float), in(reserved), value(mind.near), in(coming), in(times)));
        Spell spell{part<S>(dice(2, 20), 1), part<S>(dice(4, 60), 1), part<S>(dice(3, 10), 10), part<S>(dice(1, 90), 1), part<S>(dice(5, 30), 1), part<S>(dice(4, 40), 1),
                    part<S>(64, 1), part<S>(64, 1), part<S>(32, 1), part<S>(32, 1), part<S>(dice(0, 3) == 0 ? -1 : 28, 1), part<S>(28, 1), part<S>(1, 2), part<S>(1, 4),
                    skill, -1, 2, 5, 5, 0};
        std::vector<Corner> units;
        std::vector<int32_t> first, charms, marks;
        for (const auto& m : marches) {
            first.push_back(int32_t(units.size()));
            const auto& to = guns[size_t(m.to)];
            for (int i = 0; i < m.outside; ++i) units.push_back({to.x + part<S>(dice(-30, 30), 10), to.z + part<S>(dice(-30, 30), 10)}), charms.push_back(dice(-1, 1));
        }
        first.push_back(int32_t(units.size()));
        for (size_t i = 0; i < spots.size(); ++i) marks.push_back(skill == 3 ? dice(0, 40) == 0 ? -1 : 0 : skill == 29 ? dice(0, 1) : dice(0, 300));
        std::vector<S> memory{part<S>(dice(0, 12), 1)};
        std::vector<int32_t> drawn{0};
        std::vector<int64_t> out;
        for (int look = 0; look < 2; ++look) {
            for (const auto& a : copiedAs<Aim>(ask(pick<S>(nemi_bw_aim, nemi_bw_aim_float), value(spell), in(known), in(times), in(units), in(first), in(charms), in(marks), in(memory), in(drawn)))) {
                out.insert(out.end(), {a.point, a.other, int64_t(a.x.bits()), int64_t(a.z.bits())});
                check(a.point >= -1 && a.point < int(spots.size()) && a.other < int(spots.size()), "an aim is a point or a place");
            }
            for (size_t i = 0; i < units.size(); i += 2) units[i].x = part<S>(-9, 1);   // gone from the map
        }
        const int from = dice(0, 9), to = (from + dice(1, 9)) % 10;
        std::vector<int32_t> best{0, -1};
        ask(pick<S>(nemi_bw_started, nemi_bw_started_float), skill % 2 ? 33 : 34, 2, in(best));
        out.insert(out.end(), {best[0], best[1], ask(pick<S>(nemi_bw_worth_a_gun, nemi_bw_worth_a_gun_float), from, to),
                               ask(pick<S>(nemi_bw_lead_away, nemi_bw_lead_away_float), in(length), from, spots[size_t(from)].owner, dice(1, 90), value(mind.near)),
                               ask(pick<S>(nemi_bw_clicked, nemi_bw_clicked_float), value(guns[size_t(to)].x), value(guns[size_t(to)].z))});
        check(out.back() >= 0, "a click at a point takes one");
        return out;
    }

    struct When { S value, progress; int32_t kind, name, compare, point, from, to, least, outside, who, spare; };
    struct Deed { S value; int32_t kind, name; };
    struct Clock { S left, value; int32_t state, known; };

    // What random triggers do in ten looks, how an opening goes on, giving up and the test of map 11001
    std::vector<int64_t> script(Dice dice) {
        std::vector<int32_t> elements, switches, looks, moves, checks;   // rows of 4, 3, 3, 4 and 3 numbers
        std::vector<When> when;
        std::vector<Deed> deeds;
        for (int e = 0; e < 8; ++e) {
            elements.insert(elements.end(), {e / 2, dice(0, 2) > 0, int32_t(when.size()), int32_t(deeds.size())});
            for (int i = dice(0, 2); i > 0; --i) {
                const int kind = dice(0, 5);
                when.push_back({part<S>(kind == 5 ? dice(0, 200) : dice(0, 3), 1), part<S>(dice(-9, 9), 10), kind, dice(0, 2), dice(0, 5), kind == 4 ? -1 : dice(0, 9), dice(-1, 3), dice(-1, 3), dice(-1, 9), dice(-1, 9), dice(0, 3), 0});
            }
            for (int i = dice(1, 3); i > 0; --i) {
                deeds.push_back({part<S>(dice(0, 3), 1), dice(0, 3) == 0 ? 7 : dice(0, 2), dice(0, 2)});
                if (deeds.back().kind == 7) switches.insert(switches.end(), {int32_t(deeds.size()) - 1, dice(0, 3), dice(0, 2) > 0});
            }
        }
        elements.insert(elements.end(), {0, 0, int32_t(when.size()), int32_t(deeds.size())});
        const auto rows = [](const std::vector<int32_t>& list, size_t wide) { return Items{const_cast<int32_t*>(list.data()), list.size() / wide, wide * 4}; };
        std::vector<uint8_t> groups{1, 1, 0, 1}, done(8, 0), owners, before(spots.size(), 254), taken(3, 0);
        for (const Spot& s : spots) owners.push_back(uint8_t(s.owner));
        std::vector<Clock> clocks(3);
        std::vector<int64_t> out;
        for (int look = 0; look < 10; ++look) {
            spots[size_t(dice(0, 9))].owner = dice(0, 3);
            const auto now = ask(pick<S>(nemi_bw_fire, nemi_bw_fire_float), rows(elements, 4), in(when), in(deeds), rows(switches, 3), in(groups), in(done), in(owners), in(before), in(clocks), value(part<S>(1, 2)));
            for (int64_t i = 0; i < now.len; ++i) {
                check(deeds[size_t(now.ptr[i])].kind == 2, "only deeds of the host come back");
                out.push_back(look * 100 + now.ptr[i]);
            }
        }
        for (const Clock& c : clocks) out.insert(out.end(), {int64_t(c.left.bits()), int64_t(c.value.bits()), c.state, c.known});
        for (int i = 0; i < 2; ++i) looks.insert(looks.end(), {dice(0, 9), dice(0, 9), 5});
        for (int i = 0; i < 5; ++i) moves.insert(moves.end(), {i * 3, dice(0, 2), dice(0, 9), dice(0, 9)});
        const auto opening = ask(pick<S>(nemi_bw_opening, nemi_bw_opening_float), rows(looks, 3), rows(moves, 4), dice(0, 5), dice(0, 9));
        out.insert(out.end(), opening.ptr, opening.ptr + opening.len);
        for (int i = 0; i < 2; ++i) checks.insert(checks.end(), {dice(0, 3), dice(0, 5), dice(-20, 60)});
        out.push_back(ask(pick<S>(nemi_bw_gives_up, nemi_bw_gives_up_float), rows(checks, 3)));
        const std::vector<int32_t> land{2, 5, 7}, bots{1, 3};
        out.push_back(ask(pick<S>(nemi_bw_develops, nemi_bw_develops_float), dice(0, 2), 3, in(land), in(bots), in(taken), true));
        out.insert(out.end(), taken.begin(), taken.end());
        return out;
    }

    std::vector<Step> ashley(Dice dice) {
        std::vector<S> breed;
        std::vector<int32_t> busy, needs{1, dice(0, 40)};
        for (size_t i = 0; i < spots.size(); ++i) breed.push_back(part<S>(dice(5, 20), 10)), busy.push_back(dice(0, 9) == 0);
        return copiedAs<Step>(ask(pick<S>(nemi_bw_ashley, nemi_bw_ashley_float), in(breed), in(busy), in(needs)));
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
    uint64_t digest = 0xCBF29CE484222325u, older = digest;
    const auto mix = [&](int64_t v) { digest = (digest ^ uint64_t(v)) * 0x100000001B3u; };
    const auto mixOlder = [&](int64_t v) { older = (older ^ uint64_t(v)) * 0x100000001B3u; };
    uint64_t casts = digest;
    const auto mixCast = [&](int64_t v) { casts = (casts ^ uint64_t(v)) * 0x100000001B3u; };
    size_t aimed[37] = {}, alikeCasts = 0;
    size_t errands = 0, steps = 0, alikeOlder = 0;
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
        const auto groups = exact.bishop({uint64_t(seed)}), quickGroups = quick.bishop({uint64_t(seed)});
        const auto now = exact.ashley({uint64_t(seed)});
        for (const int64_t v : groups) mixOlder(v);
        for (const auto& s : now) mixOlder(s.kind), mixOlder(s.from), mixOlder(s.to), mixOlder(s.units);
        errands += groups.size() / 5;
        steps += now.size();
        alikeOlder += groups.size() == quickGroups.size() && now.size() == quick.ashley({uint64_t(seed)}).size();
        const int skill = seed % 37;
        const auto cast = exact.skill(skill, {uint64_t(seed)});
        for (const int64_t v : cast) mixCast(v);
        aimed[skill] += cast.size() > 5;
        alikeCasts += cast.size() == quick.skill(skill, {uint64_t(seed)}).size();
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
    uint64_t scripts = 0xCBF29CE484222325u;
    size_t alikeScripts = 0;
    for (int seed = 0; seed < kBattles; ++seed) {
        const auto one = Battle<Fixed>(uint64_t(seed)).script({uint64_t(seed)});
        alikeScripts += one.size() == Battle<FloatReal>(uint64_t(seed)).script({uint64_t(seed)}).size();
        for (const int64_t v : one) scripts = (scripts ^ uint64_t(v)) * 0x100000001B3u;
    }
    std::printf("scripts: as doubles %zu of %d alike; digest %016llx\n", alikeScripts, kBattles, static_cast<unsigned long long>(scripts));
    check(scripts == 0xe879268fe9422d28u && alikeScripts > size_t(kBattles) * 9 / 10, "recorded triggers and openings");
    size_t skills = 0;
    for (const size_t n : aimed) skills += n > 0;
    std::printf("skills: %zu of 37 aim; as doubles %zu of %d alike; digest %016llx\n", skills, alikeCasts, kBattles, static_cast<unsigned long long>(casts));
    check(skills >= 20 && alikeCasts > size_t(kBattles) * 9 / 10, "most skills find a place");
    check(casts == 0x039fa7f6a7602d9bu, "recorded skills");
    std::printf("Bishop: %zu groups, Ashley: %zu steps; as doubles %zu of %d alike; digest %016llx\n", errands, steps, alikeOlder, kBattles, static_cast<unsigned long long>(older));
    check(errands > 100 && steps > 500 && alikeOlder > size_t(kBattles) * 9 / 10, "groups and steps of the older players");
    check(older == 0xbf1d032131130e67u, "recorded groups and steps");
    check(kinds[0] > 50 && kinds[1] > 50 && kinds[2] > 20 && kinds[3] > 5, "battles of every kind");
    check(same > kBattles * 9 / 10, "both numbers of the simulation decide alike");
    check(digest == 0x813ac4654706c915u, "recorded orders");
    std::puts(failed ? "FAILED" : "ok");
    return failed ? 1 : 0;
}
